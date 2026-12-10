/* A transform node (0x7c bytes; g_nodeRecords holds 32): one level of the world file's transform stack
   (Model_PushTransform). Its box and centre are float bits read both ways (HgWord); its matrix is the scene matrix the
   stack's models are placed with. Layout checked below. */
#ifndef HG_SIM_DATA_TRANSFORMNODE_H
#define HG_SIM_DATA_TRANSFORMNODE_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

typedef struct HG_MAY_ALIAS TransformNode {
    HgWord box[6];              /* +0x0: x, y, z low, then x, y, z size; Model_PushTransform makes the sizes highs */
    HgWord centre[3];           /* +0x18: the box's middle */
    uint32_t scale[3];          /* +0x24: from g_nodeTransform (float bits) */
    uint32_t turn[3];           /* +0x30: angles */
    uint32_t turn2[3];          /* +0x3c: second angles */
    float matrix[12];           /* +0x48: the 3x4 scene matrix */
    int32_t parent;             /* +0x78: the node below it on the stack, -1 none */
} TransformNode;
typedef char TransformNode_matrix_At[offsetof(TransformNode, matrix) == 0x48 ? 1 : -1];
typedef char TransformNode_Size[sizeof(TransformNode) == 0x7c ? 1 : -1];

#endif
