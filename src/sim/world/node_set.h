/*
 * Functions of HGSIM.DLL in 0x100axxxx.
 */
#ifndef HG_SIM_UNSORTED_100A_W5Y_H
#define HG_SIM_UNSORTED_100A_W5Y_H
#include "../util/access.h"
#include "../files/node_set.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Stores Crt_StrDup(text) in the dword at obj+0x90. */
void __cdecl Node_SetName(NodePtr obj, const char *text);
/* Calls Cell_MoveToLast(obj[0x8c]) when that field is set, then does the same for every node of the child chain (first child obj+4, next sibling +8). */
void __cdecl Node_LinkCellsTree(NodePtr obj);
/* Stores the low 16 bits of value at +2 of obj[0x8c] (when set) and does the same for the whole child chain. */
void __cdecl Node_SetFlagsTree(NodePtr obj, int value);
/* Calls Node_UpdateTree(obj); when the dword at g_world.gridOn is set and obj[0] is 0, Cell_ForSceneObject(obj[0x8c]). */
void __cdecl Node_Update(NodePtr obj);
/*
 * Sim_10060d2e(src, obj + 0x7c), clears bit 15 of obj[0x94] and copies the dwords src[0x24..0x2c] to obj[0x70..0x78].
 */
void __cdecl Node_SetWorldQuat(NodePtr obj, const void *src);
/* When a is not NULL calls Node_FindLevelReverse(a[4], b); then *p4 = dword 0x101c64f4 and *p3 = dword 0x101c6504. */
void __cdecl Node_PublishLevel(NodePtr a, uint32_t b, NodePtr *p3, NodePtr *p4);

#endif
