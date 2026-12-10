/* A node tree copy (0x28 bytes, Node_CopyTree): a unit's scene node tree saved for its respawn (g_copyBlock.
   spawnRecords) and rebuilt by Node_FindKey. Layout checked below. */
#ifndef HG_SIM_DATA_NODECOPY_H
#define HG_SIM_DATA_NODECOPY_H

#include <stddef.h>
#include <stdint.h>

struct SceneNode;
typedef struct NodeCopy {
    struct NodeCopy *child;     /* +0x0: the copy of the first child */
    struct NodeCopy *next;      /* +0x4: the copy of the next sibling */
    struct SceneNode *node;     /* +0x8: the node it copies */
    struct SceneNode *parent;   /* +0xc: that node's parent */
    uint32_t pos[3];            /* +0x10: its local position (float bits) */
    uint32_t turn[3];           /* +0x1c: its angles (Node_LocalPoint) */
} NodeCopy;


#endif
