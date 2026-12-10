#include "../ai/unit_for.h"
#include "../data/modelobject.h"
#include "poly_contains.h"
#include "obj_ensure.h"
#include "obj_floor.h"
#include "../ai/ai_fp.h"
#include "cell_relink.h"
#include "../data/world.h"
#include "../data/collide.h"
#include "../data/consts9.h"
#include "terrain_height.h"

/* Per-type tests of an object: f(object, x, y, z, &result), non-zero when they produced a result. */
typedef int(__cdecl *ObjectTest)(void *, float, float, float, float *);
/* the original calls them through the DLL's jump table (0x100035df, 0x10001e1f, 0x10002775) */
#define TEST_TYPE_5 Obj_FloorAtXZ
#define TEST_TYPE_8 ((ObjectTest)Obj_FloorAt)
#define TEST_TYPE_0 Obj_FloorUnderBox

// FUNCTION: HGSIM 0x1002db2d
float __cdecl Terrain_HeightAt(float x, float y, float z)
{
    MdlPtr cell;
    MdlPtr object;
    float best;
    float result;

    if (g_world.gridOn != 0)
        cell = CELL_MODEL(World_CellAt(x, z));
    else
        cell = CELL_MODEL(g_world.currentCell);
    if (cell == 0)
        return g_shotKZeroD;

    best = -3.4e38f; /* bits 0xff7fc99e, the value of the float at 0x101112cc */
    for (object = cell->chainNext; object != 0; object = object->chainNext) {
        ObjectTest test;

        switch (object->at034.s32) {
        case 5:
            test = TEST_TYPE_5;
            break;
        case 8:
            test = TEST_TYPE_8;
            break;
        case 0:
            test = TEST_TYPE_0;
            break;
        default:
            continue;
        }
        if (test(object, x, y, z, &result) != 0 && result > best) {
            best = result;
            g_collide.best[0].u = g_collide.normal[0].u;
            g_collide.best[1].u = g_collide.normal[1].u;
            g_collide.best[2].u = g_collide.normal[2].u;
        }
    }
    if (best > g_shotKMinusHuge)
        return best;
    return 0.0f;
}
