/*
 * Functions of 0x100a2b8c..0x100aacd5.
 */
#ifndef HG_SIM_UNSORTED_100A_W5A_H
#define HG_SIM_UNSORTED_100A_W5A_H
#include "../util/access.h"
#include "../weapon/weapon_check.h"

#include <stdint.h>
#include "../files/file_read_2.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Tree of nodes with the first child at +4 and the next sibling at +8. Clears the bits of mask in the word at
 * (dword node + 0x8c) + 2 (when that pointer is not null) for the node and, recursively, all its children.
 */
void __cdecl Node_ClearFlagsTree(NodePtr node, uint32_t mask);
/*
 * Same tree: when bit 0 of the dword at +0x94 is set calls 0x100aa64a(node), otherwise handles every child
 * the same way.
 */
void __cdecl Node_UpdateTree(NodePtr node);
/*
 * Same tree: returns the first node (node itself, then the children depth first) whose pointer at +0x8c is
 * not null and whose word at (that pointer) + 0x26 equals id; NULL if there is none.
 */
NodePtr __cdecl Node_FindLevel(NodePtr node, uint32_t id);


#endif
