/*
 * A doubly linked list with its ends in the globals g_fxPool.first (first) and g_fxPool.last (last), and a pool of
 * 0x57e-byte records at 0x10217c20 that is taken from it, plus two getters.
 */
#ifndef HG_SIM_UNSORTED_1009_W2L_H
#define HG_SIM_UNSORTED_1009_W2L_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Unlinks node (prev dword +0, next dword +4) from the list whose first and last nodes are in g_fxPool.first and
 * g_fxPool.last, fixing those two when node was at an end, and clears its two links. Does nothing for a NULL node or
 * when either end is NULL.
 */
struct FxRecord;
void __cdecl Fx_ListUnlink(struct FxRecord *node);
/*
 * Unless [0x10215ae8] is [g_fxPool.capacity] - 1 or index is outside 0..[g_fxPool.capacity] - 1: increments [0x10215ae8],
 * stores index in the dword array at 0x10216b80 under the new value, Fx_ListUnlink on the record at
 * 0x10217c20 + 0x57e * index and returns that record. Otherwise returns NULL.
 */
void *__cdecl Fx_Free(int index);

#endif
