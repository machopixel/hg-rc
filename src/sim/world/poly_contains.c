#include "poly_contains.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "grid_floor.h"
#include "../util/util_defs.h"
#include "../data/collide.h"
#include "../data/consts9.h"

#define CONST_C4 g_shotKZeroD
#define CONST_C0 g_shotKZeroC
#define CONST_D4 g_shotKTinyB

/* Vertex number n of a polygon's vertex list. */
#define LISTED_VERTEX(list, verts, n) (&(verts)[(list)[n]])

// FUNCTION: HGSIM 0x1002d8be
int __cdecl Poly_HeightAt(const ModelPoly *poly, const SceneVertex *verts, float x, float y, float z, float *out)
{
    const ModelPoly *p = poly;
    const SceneVertex *v = &verts[POLY_CORNERS(p)[0]];
    double s = (double)p->worldNormal[0].f32 * ((double)x - (double)v->world[0].f32);

    s = s + (double)p->worldNormal[2].f32 * ((double)z - (double)v->world[2].f32);
    s = (s + (double)CONST_C4) / (double)p->worldNormal[1].f32;
    *out = (float)((double)v->world[1].f32 - s);
    g_collide.normal[0].u = p->worldNormal[0].u32;
    g_collide.normal[1].u = p->worldNormal[1].u32;
    g_collide.normal[2].u = p->worldNormal[2].u32;
    return X87_BELOW(y, *out);
}

/*
 * Shared body of Poly_ContainsXZ / Poly_ContainsXY; `axis` is the index of the second
 * world coordinate in a vertex (2: z, or 1: y), the first one is x.
 */
static int PolygonContains(const ModelPoly *poly, const SceneVertex *verts, float a, float b, unsigned axis)
{
    unsigned count = poly->count;
    const uint8_t *list;
    const SceneVertex *prev;
    const SceneVertex *cur;
    unsigned flags = 0;
    unsigned i;
    int seenBelow = 0; /* the original's [ebp-0x24] */
    int seenAbove = 0; /* the original's [ebp-0x18] */

    if ((int)count < 3)
        return 0;
    list = POLY_CORNERS(poly);

    /* Is there a vertex on every side of the point, in a and in b? */
    for (i = count; i != 0;) {
        i--;
        cur = LISTED_VERTEX(list, verts, i);
        flags |= X87_ABOVE(cur->world[0].f32, a) ? 2 : 1;
        flags |= X87_ABOVE(cur->world[axis].f32, b) ? 8 : 4;
        if (flags == 0xf)
            break;
    }
    if (flags != 0xf)
        return 0;

    prev = LISTED_VERTEX(list, verts, 0);
    for (i = count; i != 0;) {
        double t;
        union {
            float f;
            uint32_t bits;
        } crossing;

        i--;
        cur = LISTED_VERTEX(list, verts, i);
        if (X87_BELOW(cur->world[axis].f32, b) && X87_BELOW(prev->world[axis].f32, b)) {
            prev = cur;
            continue;
        }
        if (X87_ABOVE(cur->world[axis].f32, b) && X87_ABOVE(prev->world[axis].f32, b)) {
            prev = cur;
            continue;
        }
        if (X87_EQUAL(cur->world[axis].f32, b) && X87_EQUAL(prev->world[axis].f32, b)) {
            /* both ends on the line: an edge along it */
            if (X87_BELOW(cur->world[0].f32, a) && X87_BELOW(prev->world[0].f32, a))
                return 0;
            if (X87_NOT_ABOVE(cur->world[0].f32, a) || X87_NOT_ABOVE(prev->world[0].f32, a))
                return 1;
            return 0;
        }
        if (X87_EQUAL(cur->world[axis].f32, b)) {
            prev = cur;
            continue;
        }
        if (X87_BELOW(cur->world[0].f32, a) && X87_BELOW(prev->world[0].f32, a)) {
            /* edge entirely on one side of a */
            if (seenBelow)
                return 0;
            if (seenAbove)
                return 1;
            seenBelow = 1;
            prev = cur;
            continue;
        }
        if (X87_ABOVE(cur->world[0].f32, a) && X87_ABOVE(prev->world[0].f32, a)) {
            if (seenAbove)
                return 0;
            if (seenBelow)
                return 1;
            seenAbove = 1;
            prev = cur;
            continue;
        }
        /* the edge crosses the line through b on both sides of a: where, relative to a? */
        t = ((double)prev->world[0].f32 - (double)cur->world[0].f32) * ((double)b - (double)cur->world[axis].f32);
        t = t / ((double)prev->world[axis].f32 - (double)cur->world[axis].f32);
        t = t + ((double)cur->world[0].f32 - (double)a);
        crossing.f = (float)t;
        if (crossing.bits & 0x80000000u) {
            if (seenBelow)
                return 0;
            if (seenAbove)
                return 1;
            seenBelow = 1;
        } else if (X87_NOT_ABOVE(crossing.f, CONST_D4)) {
            return 1;
        } else {
            if (seenAbove)
                return 0;
            if (seenBelow)
                return 1;
            seenAbove = 1;
        }
        prev = cur;
    }
    return 0;
}

// FUNCTION: HGSIM 0x1002e9f5
int __cdecl Poly_ContainsXZ(const ModelPoly *poly, const SceneVertex *verts, float a, float b)
{
    return PolygonContains(poly, verts, a, b, 2);
}

// FUNCTION: HGSIM 0x1002ed0b
int __cdecl Poly_ContainsXY(const ModelPoly *poly, const SceneVertex *verts, float a, float b)
{
    return PolygonContains(poly, verts, a, b, 1);
}

// FUNCTION: HGSIM 0x1002d276
int __cdecl Mesh_FindFloor(const struct ModelObject *obj, float a, float b, float c)
{
    int i = 0;
    int done = 0;

    while (!done) {
        const MeshBlock *mesh = (obj->block);
        const ModelPoly *p = MESH_POLYS(mesh) + i;

        if (X87_ABOVE(p->worldNormal[1].f32, CONST_C0) && Poly_ContainsXZ(p, MESH_VERTS(mesh), a, c)) {
            float height;

            return Poly_HeightAt(p, MESH_VERTS(mesh), a, b, c, &height) != 0;
        }
        i++;
        if (i == (obj->block)->polyCount.s16)
            done = 1;
    }
    return 0;
}

// FUNCTION: HGSIM 0x1002d4a7
int __cdecl Mesh_AboveCeiling(const struct ModelObject *obj, float a, float b, float c)
{
    int i = 0;
    int done = 0;
    const SceneVertex *verts = MESH_VERTS(obj->block);

    while (!done) {
        const MeshBlock *mesh = (obj->block);
        const ModelPoly *p = MESH_POLYS(mesh) + i;

        if (X87_BELOW(p->worldNormal[1].f32, CONST_C0) && Poly_ContainsXZ(p, verts, a, c)) {
            const SceneVertex *v = &verts[POLY_CORNERS(p)[0]];
            double s = (double)p->worldNormal[0].f32 * ((double)a - (double)v->world[0].f32);
            float height;

            s = s + (double)p->worldNormal[2].f32 * ((double)c - (double)v->world[2].f32);
            s = (s + (double)CONST_C0) / (double)p->worldNormal[1].f32;
            height = (float)((double)v->world[1].f32 - s);
            g_collide.normal[0].u = p->worldNormal[0].u32;
            g_collide.normal[1].u = p->worldNormal[1].u32;
            g_collide.normal[2].u = p->worldNormal[2].u32;
            return X87_ABOVE(b, height);
        }
        i++;
        if (i == (obj->block)->polyCount.s16)
            done = 1;
    }
    return 0;
}

// FUNCTION: HGSIM 0x1002d3f8
int __cdecl Obj_PointBelowFloor(MdlPtr obj, float a, float b, float c)
{
    MeshBlock *mesh = obj->firstBlock;

    if (obj->box != 0)
        return Grid_PointRelation(obj->box, mesh, a, b, c) & 1;
    return Mesh_FindFloor(obj, a, b, c);
}

// FUNCTION: HGSIM 0x1002d479
int __cdecl Obj_FloorAt(MdlPtr obj, float a, float b, float c, float *d)
{
    return Grid_FloorAt(obj->box, obj->firstBlock, a, b, c, d);
}
