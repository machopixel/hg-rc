#include "obj_build.h"
#include "../data/grid.h"
#include "../data/mesh.h"
#include "../data/quadnode.h"
#include "../data/modelobject.h"
#include "../ai/display_restart.h"
#include "obj_reset.h"
#include "grid_free.h"
#include "part_list.h"
#include "bits_of.h"
#include "grid_quad.h"
#include "../data/collide.h"
#include "../data/consts9.h"
#include "mesh_part.h"
#include "../util/list_free.h"

/* The runtime's truncation 0x100fcb08 (fistp of a 64-bit integer, low 32 bits; 0 for NaN and out of range). */
static int32_t W7l_Ftol(double d)
{
    if (!(d >= -9223372036854775808.0 && d < 9223372036854775808.0))
        return 0;
    return (int32_t)(uint32_t)(uint64_t)(int64_t)d;
}

// FUNCTION: HGSIM 0x1003079c
void __cdecl Obj_BuildGrid(MdlPtr obj)
{
    ModelGrid *grid;
    MeshBlock *model;
    int i;

    if (obj == 0 || (obj->name[0] != 't' && obj->name[0] != 'T'))
        return;
    grid = Grid_New();
    model = obj->firstBlock;
    if (model == 0 || grid == 0)
        return;
    obj->box = grid;
    Obj_ResetGrid(obj);
    for (i = 0; i < model->polyCount.s16; i++) {
        ModelPoly *part = MESH_POLYS(model) + i;
        float cx, cy, cz;
        uint32_t minx, maxx, miny, maxy, minz, maxz;
        int32_t gx, gz;
        ModelGridCell *cell;

        Mesh_PartBounds(model, part, &cx, &cy, &cz, &minx, &maxx, &miny, &maxy, &minz, &maxz);
        gx = W7l_Ftol(((double)cx - grid->centre[0].f32 + g_shotK28000) / g_shotK8000);
        gz = W7l_Ftol(((double)cz - grid->centre[2].f32 + g_shotK28000) / g_shotK8000);
        if (gx < 0 || gx >= 7 || gz < 0 || gz >= 7)
            continue;
        cell = &grid->cells[gx][gz];
        List_PushFront(cell, part);
        if (!(Float_OfBits(minx) >= cell->bounds[0].f32))
            cell->bounds[0].u32 = minx;
        if (Float_OfBits(maxx) > cell->bounds[1].f32)
            cell->bounds[1].u32 = maxx;
        if (!(Float_OfBits(miny) >= cell->bounds[2].f32))
            cell->bounds[2].u32 = miny;
        if (Float_OfBits(maxy) > cell->bounds[3].f32)
            cell->bounds[3].u32 = maxy;
        if (!(Float_OfBits(minz) >= cell->bounds[4].f32))
            cell->bounds[4].u32 = minz;
        if (Float_OfBits(maxz) > cell->bounds[5].f32)
            cell->bounds[5].u32 = maxz;
    }
}

// FUNCTION: HGSIM 0x1003129f
void __cdecl Obj_BuildModelBox(MdlPtr obj)
{
    MeshBlock *model;
    const SceneVertex *p;
    QuadNode *box;
    int i, k;

    if (g_collide.noModelBox != 0)
        return;
    model = obj->firstBlock;
    if (model == 0)
        return;
    p = MESH_VERTS(model);
    box = (QuadNode *)Grid_NewNode(p->world[0].u32, p->world[0].u32, p->world[1].u32, p->world[1].u32, p->world[2].u32, p->world[2].u32, 0);
    obj->box = box;
    if (box == 0)
        return;
    for (i = 1; i < model->vertexCount.s16; i++) {
        p++;
        if (p->world[0].f32 > box->bounds[1].f32)
            box->bounds[1].u32 = p->world[0].u32;
        if (!(p->world[0].f32 >= box->bounds[0].f32))
            box->bounds[0].u32 = p->world[0].u32;
        if (p->world[2].f32 > box->bounds[5].f32)
            box->bounds[5].u32 = p->world[2].u32;
        if (!(p->world[2].f32 >= box->bounds[4].f32))
            box->bounds[4].u32 = p->world[2].u32;
        if (p->world[1].f32 > box->bounds[3].f32)
            box->bounds[3].u32 = p->world[1].u32;
        if (!(p->world[1].f32 >= box->bounds[2].f32))
            box->bounds[2].u32 = p->world[1].u32;
    }
    for (k = 0; k < 4; k++)
        box->children[k] = Grid_QuadCell(box, k, model);
}
