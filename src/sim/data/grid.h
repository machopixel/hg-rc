/* A terrain model's collision grid (Grid_New: 0x644 bytes; ModelObject.box of a 't' model, Obj_BuildGrid): its
   bounds, its centre and 7 x 7 cells of the model's polygons, each with its own bounds and a list of ModelGridItems.
   Bounds are read both as floats and as dwords (HgWord), in QuadNode's order (x low, x high, y low, y high, z low,
   z high). */
#ifndef HG_SIM_DATA_GRID_H
#define HG_SIM_DATA_GRID_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#define GRID_CELLS 7

/* a cell's list node (ListNode_Alloc, 8 bytes) */
typedef struct ModelGridItem {
    struct ModelGridItem *next;
    struct ModelPoly *value; /* +0x4: the polygon */
} ModelGridItem;

typedef struct ModelGridCell {
    HgWord bounds[6];
    uint32_t count;             /* +0x18: the items */
    ModelGridItem *items;       /* +0x1c: the first item, 0 none */
} ModelGridCell;

typedef struct ModelGrid {
    HgWord bounds[6];
    HgWord centre[3];           /* +0x18: x, y, z (Vertex_Bounds) */
    ModelGridCell cells[GRID_CELLS][GRID_CELLS]; /* +0x24: [x][z] */
} ModelGrid;



#endif
