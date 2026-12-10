/*
 * Three functions of HGSIM.DLL around 0x100aa190..0x100abbe8: a record copy and a doubly linked list with a head and
 * a tail pointer.
 */
#ifndef HG_SIM_UNSORTED_100A_W2K_H
#define HG_SIM_UNSORTED_100A_W2K_H

#include "../util/access.h"
#include "../data/attach.h"
#include <stddef.h>
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Copies the four dwords at src to obj+0x3c, clears bit 0x4000 and sets bit 1 of the dword at obj+0x94. */
void __cdecl Node_SetQuatLocal(NodePtr obj, const uint32_t *src);
/*
 * Takes node out of the list whose head and tail pointers are *head and *tail
 * (previous link at +0xc, next link at +0x10) and clears the node's two links.
 * Does nothing when node, *head or *tail is 0.
 */
void __cdecl Attach_ListUnlink(AttachItem *node, AttachItem **head, AttachItem **tail);
/*
 * With the dwords n = 0x1017d1c4 and limit = 0x1017d1c8: unless n == limit - 1 or
 * index is outside 0..limit-1, takes the 0x34-byte entry 0x101c57e0 + index * 0x34
 * out of the list (head 0x1017d1d0, tail 0x1017d1d4) with Attach_ListUnlink, pushes index
 * on the stack of dwords at 0x101c56c0 (n is incremented first) and returns the
 * entry. Otherwise returns 0.
 */
AttachItem *__cdecl Attach_Free(int index);

#endif
