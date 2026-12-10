/*
 * Functions of 0x100579ad..0x1005ae79.
 */
#ifndef HG_SIM_UNSORTED_1005_W5A_H
#define HG_SIM_UNSORTED_1005_W5A_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Once only (the flag [0x101668a4] is set by the first call): copies the 0x7d dwords of a to 0x10143808
 * when a is not null and replaces the 0x7d dwords at 0x10165f60 by 0x100b7834([0x1017d594], b[i])
 * when b is not null.
 */
void __cdecl Input_SetKeyNames(void *const *a, const char *const *b);
/*
 * Searches the tree of nodes (the children are the pointers at +4 and +8) for the first node, node first,
 * then the +4 subtree, then the +8 subtree, whose string at +0x90 contains key; returns it or NULL.
 */
NodePtr __cdecl Tree_FindByName(NodePtr node, const char *key);

#endif
