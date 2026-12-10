/* Original 0x100d7fc0 and 0x100da4f7. */
#ifndef HG_SIM_UNSORTED_100D_W2E_H
#define HG_SIM_UNSORTED_100D_W2E_H

#include <stdint.h>
#include "../data/looknode.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Inserts node into a structure of 27 lists (table[(first character - 'A')], 26 for any other
 * character). Nodes have next/prev links at +0/+4 ordered by the int key at +0x10 and,
 * for equal keys, links at +8/+0xc ordered by the string at +0x14. Returns 0 when a node with
 * the same key and name is already there, 1 otherwise (also when the node was put in).
 */
int __cdecl Look_Insert(LookNode *node, void **table);

#endif
