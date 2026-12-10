#include "../debug/mono_clear.h"   /* g_monoScreen */
#include "../data/mesh.h"
#include "../data/grid.h"
#include "grid_floor.h"
#include "poly_contains.h"
#include "../hud/render_submit.h"
#include "../util/util_defs.h"
#include "../data/keys.h"
#include "../data/consts9.h"

#define GRID_K1 g_shotK28000
#define GRID_K2 g_shotK8000
#define POLY_MIN g_shotKZeroE

/* Cell number of a coordinate: (value - origin + K1) / K2 truncated. */
static int CellIndex(float value, float origin)
{
    double d = ((double)value - (double)origin + (double)GRID_K1) / (double)GRID_K2;

    return Render_Ftol(d);
}

/* The cell at column ix, row iz. */
#define CELL(grid, ix, iz) (&(grid)->cells[(ix)][(iz)])

/* The point is inside the x and z ranges of the bounds `box` (a grid's or a cell's). */
static int InRanges(const HgWord box[6], float x, float z)
{
    if (X87_BELOW(x, box[0].f32))
        return 0;
    if (X87_ABOVE(x, box[1].f32))
        return 0;
    if (X87_BELOW(z, box[4].f32))
        return 0;
    if (X87_ABOVE(z, box[5].f32))
        return 0;
    return 1;
}

// FUNCTION: HGSIM 0x100310e2
int __cdecl Grid_PointRelation(const struct ModelGrid *grid, const MeshBlock *mesh, float x, float y, float z)
{
    int ix, iz;
    const ModelGridCell *cell;
    const SceneVertex *verts;
    ModelGridItem *node;

    if (grid == 0 || mesh == 0)
        return 0;
    if (!InRanges(grid->bounds, x, z))
        return 0;
    if (X87_ABOVE(y, grid->bounds[3].f32))
        return 2;
    if (X87_BELOW(y, grid->bounds[2].f32))
        return 3;
    ix = CellIndex(x, grid->centre[0].f32);
    iz = CellIndex(z, grid->centre[2].f32);
    if (ix < 0 || ix >= 7 || iz < 0 || iz >= 7)
        return 0;
    cell = CELL(grid, ix, iz);
    if (cell->items == 0 || cell->count == 0)
        return 0;
    verts = MESH_VERTS(mesh);
    for (node = cell->items; node != 0; node = node->next) {
        const ModelPoly *poly = node->value;
        float height;

        if (poly == 0)
            continue;
        if (!X87_ABOVE(poly->worldNormal[1].f32, POLY_MIN))
            continue;
        if (!Poly_ContainsXZ(poly, verts, x, z))
            continue;
        return Poly_HeightAt(poly, verts, x, y, z, &height) ? 3 : 2;
    }
    return 2;
}

// FUNCTION: HGSIM 0x100309aa
int __cdecl Grid_FloorAt(const struct ModelGrid *grid, const MeshBlock *mesh, float x, float y, float z, float *out)
{
    int ix, iz;
    const ModelGridCell *cell;
    const SceneVertex *verts;
    ModelGridItem *node;

    if (grid == 0 || mesh == 0 || out == 0)
        return 0;
    if (!InRanges(grid->bounds, x, z))
        return 0;
    ix = CellIndex(x, grid->centre[0].f32);
    iz = CellIndex(z, grid->centre[2].f32);
    if (ix < 0 || ix > 7 || iz < 0 || iz > 7)
        return 0;
    if (ix == 7)
        ix = 6;
    if (iz == 7)
        iz = 6;
    cell = CELL(grid, ix, iz);
    if (!InRanges(cell->bounds, x, z)) {
        int found = 0;
        int a, b;

        for (a = ix - 1; a < ix + 2 && !found; a++) {
            if (a < 0 || a >= 7)
                continue;
            for (b = iz - 1; b < iz + 2 && !found; b++) {
                if (b < 0 || b >= 7)
                    continue;
                cell = CELL(grid, a, b);
                if (InRanges(cell->bounds, x, z))
                    found = 1;
            }
        }
        if (!found)
            return 0;
    }
    if (cell->items == 0 || cell->count == 0)
        return 0;
    verts = MESH_VERTS(mesh);
    for (node = cell->items; node != 0; node = node->next) {
        const ModelPoly *poly = node->value;

        if (poly == 0)
            continue;
        if (X87_ABOVE(poly->worldNormal[1].f32, POLY_MIN) && Poly_ContainsXZ(poly, verts, x, z)) {
            Poly_HeightAt(poly, verts, x, y, z, out);
            return 1;
        }
    }
    *out = 0;
    return 1;
}
