/*
 * 0x100b5bcb and the resource cache loader 0x100bb405.
 */
#ifndef HG_SIM_UNSORTED_100B_W9C_H
#define HG_SIM_UNSORTED_100B_W9C_H
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../hud/cache_load.h"

#include <stdint.h>
#include "../data/cachetype.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- files/settings_set.c ---- */
/* [0x1015084c] = 1 and dword +0x24 of the record [0x1015d1b8] = value. The first argument is not used. */
void __cdecl Settings_SetModel(uint32_t unused, uint32_t value);

/* ---- files/cache_load.c ---- */
/* The caller's fixup of a loaded block: (block, in/out size) -> a replacement block, or 0 to keep it. */
typedef void *(__cdecl *W9cItemFixupFn)(void *block, uint32_t *size);
/*
 * Upper-cases name and ext in place and returns the cached block for them (Cache_Find) when there is one.
 * Otherwise loads it: the file "name.ext" ("rb"), else the pack file (0x100bca49) while [0x1017d5fc] is set,
 * else the search path (Cache_OpenLoose); a file is read whole into a Heap_Malloc block (_assert "item" at
 * syscache.c line 0x598, or 0x5cd for the search path, when the allocation fails) and closed. Then the fixup, when
 * given, may replace the block (the old one is freed), the type record of ext (Array_BinarySearch on [0x1017d604])
 * takes `arg` at +0x20 and the block is filed under (name, ext, size) with Cache_Add. Returns the block, or 0
 * when nothing could be opened.
 *
 * Not referenced anywhere in the DLL. Without a fixup the original tests an uninitialised local as the
 * replacement block; here it is 0 (no replacement).
 */

/*
 * Resource cache. A cache type (0x24 bytes): +0 hash size, +4 byte limit, +8 item count, +0xc bytes, +0x10 hash
 * table (dwords), +0x14 pointer array, +0x18 name (8), +0x20 free function. An item (0x24 bytes): +0 key (8 bytes),
 * +8 in use, +0xc size, +0x10/+0x14 time stamp, +0x18 data, +0x1c next, +0x20 previous in its hash chain; the
 * chain of key k starts at hash[(int)(key[0] ^ key[1]) % hash size]. The types are in the array 0x1017d604.
 */
/*
 * Writes the cache status log to the file name ("w"): per type its name, hash size, item count and bytes, the hash
 * chains of 5 or more items, the items in use and the free ones; then the bytes in use, free and in all.
 */
void __cdecl Cache_WriteLog(const char *name);

/*
 * Drops the free items (in use <= 0, at most 0x400) of the cache type named type (upper-cased first): they are
 * unlinked, counted off and freed (Cache_FreeObject with the type's free function). The heap 0x1017b914 is chosen from
 * the name first (see pick_heap); at the end, when it is the "WTB" heap 0x1017b904, that heap is destroyed
 * (HeapDestroy) and cleared; 0x1017b914 is cleared. Returns 1 when the type exists, else 0.
 */
int __cdecl Cache_DropFree(char *type);

/*
 * Adds data (size bytes) under the 8-byte key to the cache type named type, making the type first when it is
 * missing (hash 0x400, limit 0x100000, sorted in with 0x100b9db0); room is made (0x100b9203) when the bytes would
 * reach the limit. The new item (in use 1) is put first in its chain, its key copied as a string (8), and it is
 * stamped with the 64-bit time of the function 0x1017d60c; returns the low word of that stamp.
 */
uint32_t __cdecl Cache_Add(void *data, const uint32_t *key, const char *type, uint32_t size);

/*
 * Cache start: 0x1017d608 = 1 when 0x100b8f30 answers and the vendor text it leaves (copied to 0x101991a0) is
 * "GenuineIntel" (no case); the time function 0x1017d60c is 0x100034d1 then, else 0x10002b62. With a pack name the
 * pack is opened (Pack_OpenArchive(name, 0x100023c4, 0x100b9dde())) into 0x1017d5fc, else that is 0; without a pack
 * the directory list is read (Cache_ReadWhere). Then the cache types are read from cacheFile (Cache_ReadTypes).
 */
void __cdecl Cache_Start(char *packName, const char *cacheFile);

/*
 * Reads the file "where": lines (not starting with '#') of the form type=dir;dir;... make a record per type
 * (name (8), +8 pointer array; in the array 0x1017d600 of 0x40) and add a copy of each directory to it.
 */
void __cdecl Cache_ReadWhere(void);

/*
 * Makes the array of cache types 0x1017d604 (0x20) and reads the types from the file name: lines (not starting
 * with '#') "type hashsize limit" (-1 for the defaults 0x400 and 0x100000); a line with a word missing frees the
 * type (also one that existed). New types are inserted with the compare function 0x100b9db0.
 */
void __cdecl Cache_ReadTypes(const char *name);

void *__cdecl Cache_Load(char *name, char *ext, uint32_t *outSize);

#endif
