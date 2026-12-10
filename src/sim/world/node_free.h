/*
 * Small functions at 0x100d1510..0x100d3830 (tree nodes of 0x18 bytes, two printf calls, the loader of a named file).
 */
#ifndef HG_SIM_UNSORTED_100D_W5X_H
#define HG_SIM_UNSORTED_100D_W5X_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif


struct ChainNode;
/* Frees a node tree: the nodes at +0xc and +8 first, then the block the first dword points at (when non-zero), then the node. NULL is ignored. */
void __cdecl Node_FreeChain(struct ChainNode *node);

#endif
