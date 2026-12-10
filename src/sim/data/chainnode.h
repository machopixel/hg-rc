/* A chain node (Node_NewChainNode, 0x18 bytes): a tree of doubly linked sibling lists, each
   node pointing at its parent and its first / last child, with one data block it owns (freed with it). Used by
   Node_ChainInsertFirst / Last, Node_SetOwnerChain, Node_FreeChain and List_Unlink (none with a caller in the port;
   kept as 1.2 has them, "Chain node functions kept"). */
#ifndef HG_SIM_DATA_CHAINNODE_H
#define HG_SIM_DATA_CHAINNODE_H

#include <stdint.h>
#include "../util/access.h"

typedef struct ChainNode {
    void *data;          /* +0x0: its block (Heap_FreeBlock'd with it), 0 none */
    void *prev;          /* +0x4 */
    void *next;          /* +0x8 */
    void *first;         /* +0xc: its first child */
    void *last;          /* +0x10: its last child */
    void *parent;        /* +0x14 */
} ChainNode;



#endif
