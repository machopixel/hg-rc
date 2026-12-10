/*
 * Functions of 0x100b39c3..0x100bd85b (the entry table at 0x101a2100, a name lookup, freeing a cache object, opening
 * a file along a directory list, a shutdown sequence and the pointer arrays { int capacity; int count; uint32_t
 * *items } of PtrArray_Insert).
 */
#ifndef HG_SIM_UNSORTED_100B_W7P_H
#define HG_SIM_UNSORTED_100B_W7P_H

#include <stdint.h>
#include "../data/cachetype.h"
#include "../data/crtstream.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct CacheItem;
/*
 * Frees a cache object (_assert(obj, "C:\projx\Code\sim\Mem\syscache.c", 0xd3) when it is null). When its block
 * +0x18 is set: fn(block) when fn is given, else the dword 0x1017b8f8 takes the dword 0x1017b914 when that is
 * set; then the block is freed (Heap_FreeBlock) and 0x1017b8f8 takes the dword 0x1017b900. Then the object is
 * freed.
 */
void __cdecl Cache_FreeObject(struct CacheItem *obj, CacheReleaseFn fn);
/*
 * When the dword 0x1017d600 is set and 0x100ba1c9(it, ext) gives a record: for each of the count (+4) texts in the
 * array at its +8: opens "%s\%s.%s%c" (text, name, ext, the signed byte 0x1017d5f8) and then "%s\%s.%s" with mode
 * "rb" (Crt_FOpen) and returns the first stream that opens. 0 otherwise.
 */
CrtStream *__cdecl Cache_OpenLoose(const char *name, const char *ext);
/*
 * Array_Free(dword g_pack.types, 0x100bd1f3) and clears it when it is set; frees the dword g_pack.groups and clears it
 * when it is set; fclose(dword g_pack.file) when that is set; then Pack_UnloadUnpackers().
 */
void __cdecl Pack_Close(void);
struct PtrArray;
/* Array_Free(obj[4], 0) and obj[4] = 0 when obj[4] is set (obj is read first), then frees obj. */
void __cdecl Pack_FreeType(void *obj);

#endif
