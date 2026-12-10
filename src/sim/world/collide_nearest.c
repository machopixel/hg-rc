#include "../data/segment.h"
#include "collide_nearest.h"
#include "../data/modelobject.h"
#include "../data/units.h"
#include "collide_segment.h"
#include "../ai/gearcalls.h"
#include "poly_contains.h"
#include "obj_ensure.h"
#include "obj_floor.h"
#include "obj_ray.h"
#include "../fx/vec_length.h"
#include "../ai/segment_compute.h"
#include "bits_of.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/collide.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "../misc/misc_kinds.h"
#include "../util/segment_compute.h"
#include "../util/vec_length.h"
#include "world_cells.h"
static const float g_shotKThousand = 1000.0f;  /* (was 0x101112c8) */

/* The three original tests of cell objects, by the type dword at +0x34 (they are jump thunks). */
typedef int(__cdecl *CellTest)(void *node, float x, float y, float z, float *result);

// FUNCTION: HGSIM 0x1002d961
double __cdecl Cell_TestPoint(float x, float y, float z)
{
    int n = 0;
    uint32_t bestBits = 0xff7fc99eu;    /* the nearest hit that is within the float at 0x101112c8 of y */
    uint32_t anyBits = 0xff7fc99eu;     /* the largest hit */
    MdlPtr cell;

    g_rayNode = 0;
    World_CellsNear(x, z);
    cell = CELL_MODEL(g_visibleCells[(uint32_t)n]);
    while (cell != 0) {
        MdlPtr node;

        n++;
        for (node = cell->listPrev; node != 0; node = node->listPrev) {
            CellTest test;
            float out;
            uint32_t type = node->at034.u32;

            /* the original calls them through the DLL's jump table (0x100035df, 0x10001e1f, 0x10002775) */
            if (type == 5)
                test = Obj_FloorAtXZ;
            else if (type == 8)
                test = (CellTest)Obj_FloorAt;
            else if (type == 0)
                test = Obj_FloorUnderBox;
            else
                continue;
            if (test((void *)(uintptr_t)node, x, y, z, &out) == 0)
                continue;
            g_rayNode = node;
            if (bestBits == 0xff7fc99eu && out > Float_OfBits(anyBits)) {
                anyBits = Bits_OfFloat(out);
                g_collide.best[0].u = g_collide.normal[0].u;
                g_collide.best[1].u = g_collide.normal[1].u;
                g_collide.best[2].u = g_collide.normal[2].u;
            }
            if ((double)out + g_shotKThousand > y && !((double)out - g_shotKThousand >= y) && out > Float_OfBits(bestBits)) {
                bestBits = Bits_OfFloat(out);
                g_collide.best[0].u = g_collide.normal[0].u;
                g_collide.best[1].u = g_collide.normal[1].u;
                g_collide.best[2].u = g_collide.normal[2].u;
            }
        }
        cell = CELL_MODEL(g_visibleCells[(uint32_t)n]);
    }
    if (Float_OfBits(bestBits) > g_shotKMinusHuge)
        return Float_OfBits(bestBits);
    if (Float_OfBits(anyBits) > g_shotKMinusHuge)
        return Float_OfBits(anyBits);
    return g_shotKZeroD;
}

// FUNCTION: HGSIM 0x1002dc60
int __cdecl Collide_NearestSegment(float x, float y, float z, void **found)
{
    *found = Collide_NearestNode((void *)(uintptr_t)g_world.currentCell, x, y, z);
    if (*found != 0 && Collide_KindTest(*found, x, y, z) != 0)
        return 1;
    return 0;
}

// FUNCTION: HGSIM 0x1002dcb3
void *__cdecl Collide_NearestNode(MdlPtr first, float x, float y, float z)
{
    void *best = 0;
    int n = 0;
    float bestLen = Float_OfBits(0x7f7fc99eu);
    CellHead *cell;

    if (first == 0)
        return 0;
    World_CellsNear(x, z);
    cell = g_visibleCells[0];
    while (cell != 0) {
        MdlPtr node;

        n++;
        for (node = first->chainNext; node != 0; node = node->chainNext) {
            double len = Obj_SphereDistance((void *)(uintptr_t)node, x, y, z);

            if (!(len >= bestLen)) {
                bestLen = (float)len;
                best = (void *)(uintptr_t)node;
            }
        }
        cell = g_visibleCells[(uint32_t)n];
    }
    return best;
}

// FUNCTION: HGSIM 0x1002dd6c
int __cdecl Collide_KindTest(MdlPtr obj, float x, float y, float z)
{
    uint32_t kind = obj->at034.u32;

    if (!W7l_HasPointTest(kind))        /* the kind's point test by name (misc/misc_kinds.c; the original's table) */
        return 1;
    return W7l_PointTest(kind, obj, x, y, z);
}

// FUNCTION: HGSIM 0x1002e6de
void __cdecl Collide_SetNormal(MdlPtr obj, Segment *vec, float t)
{
    if (t > g_shotKZeroD)
        Segment_PointAt(vec, t);
    if (Bits_OfFloat(t) == 0x41200000u) {
        g_collide.normal[0].f = (float)((double)vec->startX - obj->bounds[0].world[0].f32);
        g_collide.normal[1].f = (float)((double)vec->startY - obj->bounds[0].world[1].f32);
        g_collide.normal[2].f = (float)((double)vec->startZ - obj->bounds[0].world[2].f32);
    } else {
        g_collide.normal[0].f = (float)((double)vec->endX.f32 - obj->bounds[0].world[0].f32);
        g_collide.normal[1].f = (float)((double)vec->endY.f32 - obj->bounds[0].world[1].f32);
        g_collide.normal[2].f = (float)((double)vec->endZ.f32 - obj->bounds[0].world[2].f32);
    }
    Vec_NormaliseTable(&g_collide.normal[0].f, &g_collide.normal[1].f, &g_collide.normal[2].f);
}
