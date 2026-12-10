/* The resource cache's item header (0x14 bytes ahead of each cached item, Cache_UseItem).
   Items are found through g_resItems.hashChains (RES_BUCKETS chains on hashNext, by id + the type's 4 characters) and, while
   unlocked, sit on the purge list g_resItems.first .. g_resItems.last (lruNext / lruPrev), which frees from the front. */
#ifndef HG_SIM_DATA_RESNODE_H
#define HG_SIM_DATA_RESNODE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#define RES_BUCKETS 0x3f1

typedef struct ResNode {
    uint16_t id;        /* +0x0: the item's id (0xf000 and up: Res_CollectAll frees them) */
    HgHalf lock;        /* +0x2: 1 locked; 0 on the purge list */
    uint32_t type;      /* +0x4: 4 characters */
    struct ResNode *hashNext;
    struct ResNode *lruNext;    /* towards g_resItems.last */
    struct ResNode *lruPrev;    /* towards g_resItems.first */
} ResNode;              /* the item follows the node: RES_ITEM(node) */

/* the cached item of a node: the bytes right after it in the same allocation */
#define RES_ITEM(node) ((uint8_t *)&(node)[1])


/* chain `i` of g_resItems.hashChains (RES_BUCKETS dwords) */
#define RES_CHAIN(i) (g_resItems.hashChains[(i)])

#endif
