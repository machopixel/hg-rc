/*
 * Functions around 0x100a78fd..0x100aab8e.
 */
#ifndef HG_SIM_UNSORTED_100A_W5B_H
#define HG_SIM_UNSORTED_100A_W5B_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Runs 0x100aa8cb(node); then itself on every child (next sibling read before the call); then, when node[0x8c] and `callback`
 * are not 0, callback(node[0x8c]); and when bit 4 of dword node[0x94] is set frees the node itself with HeapFree(heap [0x1017b8f8], 1, node).
 */
void __cdecl Node_DetachTree(NodePtr node, void(__cdecl *callback)(void *));

#endif
