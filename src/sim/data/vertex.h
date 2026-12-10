/* The renderer's three vertex records, as hud/render_submit.h describes them:
   the scene vertex of a model block (the block's `points` list, handed to Render_ClipPolygon), the
   projected vertex of the pool (Poly_PopBlock) and the 0x24-byte plugin vertex the display driver draws. Fields
   read both as words and as floats are HgWords (each member the read the code made before); atNNN: not read. */
#ifndef HG_SIM_DATA_VERTEX_H
#define HG_SIM_DATA_VERTEX_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

struct ProjVertex;

typedef struct HG_MAY_ALIAS SceneVertex {
    HgWord local[3];            /* the model-space position (the light's point, projected +0xc) */
    HgWord world[3];            /* the world position (Model_TransformBlock) */
    HgWord uv[2];               /* the texture coordinates (projected +0x20) */
    HgWord cam[3];              /* the camera-space position (Render_ClipPolygon, once per frame) */
    struct ProjVertex *proj;    /* its projected vertex this frame, NULL none */
    uint8_t clip;               /* 1 nearer than the near plane, 2 beyond the far plane; 4 transformed */
    uint8_t at031[3];
    HgWord colour[3];           /* red, green, blue, 0..1 (a WTB material's colour bytes / 255) */
    HgWord normal[3];           /* the normal (projected +0x30) */
    uint8_t at04c[0xc];
} SceneVertex;

typedef struct HG_MAY_ALIAS ProjVertex {
    HgWord cam[3];              /* the camera-space position */
    HgWord local[3];            /* the scene vertex's model-space position */
    int32_t screenX, screenY;   /* whole pixels */
    HgWord uv[2];               /* +0x20 */
    uint8_t clip;               /* 1 left, 2 right, 4 top, 8 bottom */
    uint8_t flags;              /* 1 projected, 2 lit */
    uint8_t at02a;
    uint8_t fog;                /* +0x2b */
    HgWord height;              /* the scene vertex's world y */
    HgWord normal[3];           /* +0x30 */
    HgWord light;               /* 0..0x1f; 1.2: red, green, blue in the upper three bytes */
} ProjVertex;

typedef struct HG_MAY_ALIAS DrawVertex {
    HgWord x, y, z;             /* +0x0: screen pixels and depth */
    HgWord rhw;                 /* +0xc: 1 / z */
    uint32_t light;             /* +0x10 */
    union {
        uint32_t u32;
        uint8_t b[4];
    } colour;                   /* +0x14: red, green, blue, alpha bytes */
    uint32_t specular;          /* +0x18: the fog in its top byte */
    HgWord u, v;                /* +0x1c */
} DrawVertex;

/* a texture coordinate pair (the polygon texture tables g_polyTexCoordsA / B / C, data/records10.h) */
typedef struct TexCoord {
    float u, v;
} TexCoord;

#define VX_AT(type, member, off) typedef char type##_##member##_At[offsetof(type, member) == (off) ? 1 : -1]
VX_AT(DrawVertex, light, 0x10);
VX_AT(DrawVertex, colour, 0x14);
VX_AT(DrawVertex, specular, 0x18);
VX_AT(DrawVertex, u, 0x1c);
typedef char DrawVertex_Size[sizeof(DrawVertex) == 0x24 ? 1 : -1];
#undef VX_AT

#endif
