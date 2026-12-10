/*
 * Object link maintenance and two rect animations around 0x10088d74..0x1008f867. An object keeps three pairs of links
 * that are always changed together: the ObjList pair (next +0x14, prev +0x18, see objlist.c), a second pair (prev
 * +0x1c, next +0x20) and a third pair (prev +4, next +8); the cell chain of cell_link.c (prev +0xc, next +0x10) is a
 * fourth.
 */
#ifndef HG_SIM_VIEW_W2L_H
#define HG_SIM_VIEW_W2L_H

#include <stdint.h>
#include "../util/access.h"
#include "../data/world.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Links node after `after` in the list whose links are prev +0x1c / next +0x20.
 * Does nothing when either is NULL, when node already has a link, or when the
 * object at node+0x28 has a non-zero first dword.
 */
void __cdecl ObjList2_InsertAfter(MdlPtr node, CellHead *after);
/* Unlinks node from that list and clears both of its links. NULL is ignored. */
void __cdecl ObjList2_Unlink(MdlPtr node);

/*
 * Removes node from all three lists: the pair at +4 / +8 is relinked around it
 * and cleared, with [g_world.gridOn] set the dwords +0x8c and +0x90 become 9999,
 * then ObjList2_Unlink and ObjList_Unlink.
 */
void __cdecl Cell_UnlinkNode(MdlPtr node);
/* Inserts node after `anchor` in the +4 / +8 pair, then ObjList2_InsertAfter and List_InsertBefore with the same two. */
void __cdecl Cell_InsertAfter(MdlPtr node, CellHead *anchor);
/* Cell_InsertAfter(node, g_world.extra) for a non-NULL node. */
void __cdecl Cell_InsertExtra(MdlPtr node);
/*
 * Unless node is NULL, the value of the dword [g_world.currentCell] or the address g_world.apart: Cell_UnlinkNode(node),
 * then the chain with prev +0xc / next +0x10 is relinked around the node and both of its links are cleared,
 * then ObjList_Unlink(node).
 */
void __cdecl Cell_Remove(MdlPtr node);
/* When [g_world.currentCell] is the address g_world.single and node is not NULL: Cell_UnlinkNode(node), Cell_InsertAfter(node, g_world.last). */
void __cdecl Cell_MoveToLast(MdlPtr node);
/*
 * Unless node is NULL or already has bit 0x1000 in its first word: ObjList_Unlink, sets that bit and, when
 * node+4 is non-zero, Cell_UnlinkNode(node) and Cell_InsertAfter(node, g_world.apart).
 */
void __cdecl Cell_Unlink(MdlPtr node);

#endif
