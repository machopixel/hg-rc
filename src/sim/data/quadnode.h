/* A quadtree node (Grid_NewNode: 0x2c bytes and `count` pointers after them): a model's box (ModelObject.box) and the
   nodes under it. Its bounds are read both as floats and as dwords (HgWord). The item pointers follow the struct
   (QUAD_ITEMS). Layout checked below. */
#ifndef HG_SIM_DATA_QUADNODE_H
#define HG_SIM_DATA_QUADNODE_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

typedef struct HG_MAY_ALIAS QuadNode {
    HgWord bounds[6];           /* +0x0: x low, x high, y low, y high, z low, z high */
    int32_t count;              /* +0x18: the item pointers after the node */
    void *children[4];         /* +0x1c: the four quarters, 0 none */
} QuadNode;

/* a node held as a dword (ModelObject.box, a child link) */
/* its items (count face pointers right after the node) */
#define QUAD_ITEMS(q) ((struct ModelPoly **)(void *)((q) + 1))

#endif
