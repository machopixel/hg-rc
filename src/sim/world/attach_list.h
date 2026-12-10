/*
 * Leaf functions of HGSIM.DLL around 0x100a0000..0x100b0000.
 */
#ifndef HG_SIM_UNSORTED_100A_W2J_H
#define HG_SIM_UNSORTED_100A_W2J_H

#include "../util/access.h"
#include "../data/attach.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Appends node to the list whose first and last node are held in *head and
 * *tail (node+0xc = previous, node+0x10 = next). Does nothing for a null node.
 */
void __cdecl Attach_ListAppend(AttachItem *node, AttachItem **head, AttachItem **tail);
/*
 * When the signed dword 0x1017d1c4 is >= 0 takes the node with that index from
 * the table of dword indexes at 0x101c56c0 (0x34-byte nodes at 0x101c57e0),
 * appends it with Attach_ListAppend to the list at dwords 0x1017d1d0 (first) and
 * 0x1017d1d4 (last), and decrements the dword 0x1017d1c4. Returns the node, or 0.
 */
AttachItem *__cdecl Attach_Take(void);

#endif
