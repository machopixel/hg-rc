/*
 * Small functions around 0x100a6009..0x100ae64d (object trees, lists and single-call wrappers).
 */
#ifndef HG_SIM_UNSORTED_100A_W5X_H
#define HG_SIM_UNSORTED_100A_W5X_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The polygon buffers (RenderInit's AllocPolyBuffers): [0x1017d17c] = sortEntries, [0x1014d1a4] = arenaKiB KB, one
 * zeroed block of the arena plus 16 bytes per sort entry ([0x1017d180]; SystemError 0x18 when it fails) laid out as
 * the arena ([0x1017d170] = [0x1017d178], its end less 0x30 at [0x1017d174]) followed by the sort entries
 * ([0x1017d168], [0x1017d16c] = 8 bytes per entry further); then 0x100846e0 and 0x10084a17, whose answer it returns.
 * View_AllocPolyBuffers (view/detail.c) takes its place with larger buffers.
 */
int __cdecl Poly_AllocBuffers(int arenaKiB, int sortEntries);
/* 0x100a9ba7(obj), then 0x10060681(obj + 0x4c, a, b, c). */
void __cdecl Node_WorldPoint(NodePtr obj, float *a, float *b, float *c);
/*
 * Walks the child list of the node (first child at +4, next sibling at +8) and runs Node_UnlinkTree on every child,
 * after Cell_Unlink on the node's dword at +0x8c when that is non-zero.
 */
void __cdecl Node_UnlinkTree(NodePtr node);
/* The same walk with Cell_RelinkFlagged in place of Cell_Unlink, recursing into Node_RelinkCellsTree. */
void __cdecl Node_RelinkCellsTree(NodePtr node);
/*
 * 0x10060d2e(src, dst + 0x3c); clears bit 0x4000 of the dword dst+0x94; copies the three dwords src+0x24..0x2c
 * to dst+0x30..0x38.
 */
void __cdecl Node_SetLocal(NodePtr dst, const void *src);
/* 0x100a9ba7(obj); returns obj + 0x4c. */
void *__cdecl Node_WorldMatrix(NodePtr obj);
/* Post-order walk of a binary tree (children at +8 and +4): 0x100aaf32(node) for every node. NULL is ignored. */
void __cdecl Node_FreeTree(NodePtr node);
/* For 0 <= index < [0x1017d1c8] (signed): Node_UnlinkTree(dword +0x30 of the 0x34-byte record 0x101c57e0 + 0x34 * index), then Attach_Free(index). */
void __cdecl Attach_Unlink(int index);

#endif
