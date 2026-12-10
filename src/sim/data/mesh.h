/* A model's mesh block: Model_NewBlock allocates the block and its two lists, the scene vertices (data/vertex.h) and
   the polygons;
   a polygon carries its corner numbers itself. A model object (obj->firstBlock) chains its blocks by LOD range
   through `next`; obj->block is the one in use. Fields read both as words and as numbers are HgWords / HgHalfs.
   Nothing depends on the size of these records or on where a field sits. */
#ifndef HG_SIM_DATA_MESH_H
#define HG_SIM_DATA_MESH_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"
#include "vertex.h"

/* the corners a polygon has room for: the .WTB format holds 7 at most (data/wtbfile.h), the game's own polygons 3 or 4 */
#define POLY_MAX_CORNERS 8

typedef struct HG_MAY_ALIAS ModelPoly {
    uint16_t kind;              /* the type in the top four bits (0xb000..0xe000 textured), the colour below */
    uint16_t count;             /* corners */
    uint8_t corners[POLY_MAX_CORNERS];  /* its corners: the numbers of the block's vertices */
    uint32_t flags;             /* bit 0 picks the first triangle texture table */
    HgWord normal[3];           /* the model-space normal */
    HgWord worldNormal[3];      /* the world normal (Model_TransformBlock) */
    MdlPtr owner;               /* the model object (Model_AddFace) */
} ModelPoly;

typedef struct HG_MAY_ALIAS MeshBlock {
    HgWord range;               /* the LOD key, a float distance (Model_PickLod: chosen while range * scale is
                                   beyond the camera distance) */
    HgHalf vertexCount;
    HgHalf polyCount;
    SceneVertex *points;        /* its vertices: room for the `n` Model_NewBlock was given, vertexCount in use */
    ModelPoly *polys;           /* its polygons: room for the `m` Model_NewBlock was given, polyCount in use */
    struct MeshBlock *next;     /* the next block, by range */
    uint32_t stamp;             /* the transform stamp its world positions were made with (MDL at09c) */
    uint16_t word14;            /* Model_BlockWord14 */
    uint16_t at016;
} MeshBlock;

/* its vertex list */
#define MESH_VERTS(m) ((m)->points)
/* its polygon list */
#define MESH_POLYS(m) ((m)->polys)
/* a polygon's corners (vertex numbers) */
#define POLY_CORNERS(p) ((p)->corners)

#endif
