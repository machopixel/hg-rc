#ifndef HG_SIM_FILES_CACHE_DUMP_H
#define HG_SIM_FILES_CACHE_DUMP_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/cache_dump.h"

/* Writes "dbugcch<n>.log" (n = [0x1015dc34]++): every node of the 0x3f1 hash chains at [0x1015dc30] (next +8),
 * then the purge list [0x109f13f0] (next +0xc), one line each with the id, 4-char type, lock and HeapSize. */
void __cdecl Cache_DumpLog(void);

/*
 * The cache's UseItem (from its own message): key < 0 gives 0; a cached node (Res_Find) is touched
 * (Res_Unlink) and its data (+0x14) returned. Otherwise (purging [0x109f13f0] with Res_FreeNode while the count
 * [0x109f13e0] is >= 1000 or HeapAlloc fails) loads the item into a new 0x14-byte-header block, hashes it into
 * the 0x3f1 chains and returns its data, or 0.
 */
void *__cdecl Cache_UseItem(uint32_t a, int key, const void *name);

#endif
