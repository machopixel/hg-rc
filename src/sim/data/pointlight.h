/* The point lights: g_linkNodes holds g_lightPool.count 0x4c-byte records,
   the lit ones chained from g_lighting.list (Light_Give / Light_Take move them between the chain and the free stack).
   Light_Set copies a caller's 0x38-byte parameter block into one by mask; Light_Transform puts its position into the
   drawn model's frame; Light_ShadePolygon and Poly_TouchesCube read it. Fields read both ways are HgWords. */
#ifndef HG_SIM_DATA_POINTLIGHT_H
#define HG_SIM_DATA_POINTLIGHT_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

/* the block Light_Set copies (its callers' uint32_t light[14]) */
typedef struct LightParams {
    uint32_t kind;              /* +0x0: 1 a point light (mask 2) */
    HgWord pos[3];              /* +0x4: the world position (mask 1) */
    float local[3];             /* +0x10: the position in the drawn model's frame (Light_Transform) */
    uint32_t at01c[3];          /* +0x1c (mask 0x20) */
    uint32_t at028;             /* +0x28 (mask 0x40) */
    HgWord radius;              /* +0x2c (mask 4): its reach (Poly_TouchesCube) */
    uint32_t at030;             /* +0x30 (mask 0x10) */
    uint32_t life;              /* +0x34: its time to live, 0xffffffff for ever (mask 8, else for ever) */
} LightParams;

typedef struct PointLight {
    struct PointLight *next; /* +0x0: the chain from g_lighting.list */
    struct PointLight *prev; /* +0x4 */
    uint32_t enabled;           /* +0x8: mask 0x80 (Light_Enable) */
    uint32_t number;            /* +0xc: its index */
    LightParams p;              /* +0x10 */
    uint32_t age;               /* +0x48: the time it has been lit */
} PointLight;

typedef char LightParams_Size[sizeof(LightParams) == 0x38 ? 1 : -1];
typedef char LightParams_radius_At[offsetof(LightParams, radius) == 0x2c ? 1 : -1];

#define PLIGHT_AT(i) (&g_linkNodes[(i)])

#endif
