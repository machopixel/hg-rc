#include "obj_reset.h"
#include "../data/grid.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../ai/ai_defs.h"

#define EMPTY_MIN 0x7f7fc99eu
#define EMPTY_MAX 0xff7fc99eu

/* min = v when v is below it or unordered; max = v when v is above it. */
static void Widen(uint32_t *lo, uint32_t *hi, const HgWord *coord)
{
    float v = coord->f32;

    if (!(v >= BitsToFloat(*lo)))
        *lo = coord->u32;
    if (v > BitsToFloat(*hi))
        *hi = coord->u32;
}

// FUNCTION: HGSIM 0x100303ea
void __cdecl Vertex_Bounds(const MeshBlock *list, float *cx, float *cy, float *cz, uint32_t *minX, uint32_t *maxX,
                          uint32_t *minY, uint32_t *maxY, uint32_t *minZ, uint32_t *maxZ)
{
    uint32_t loX = EMPTY_MIN, hiX = EMPTY_MAX, loY = EMPTY_MIN, hiY = EMPTY_MAX, loZ = EMPTY_MIN, hiZ = EMPTY_MAX;
    int i, count;

    if (!list || !cx || !cy || !cz || !minX || !maxX || !minY || !maxY || !minZ || !maxZ)
        return;
    count = list->vertexCount.s16;
    for (i = 0; i < count; i++) {
        const SceneVertex *vertex = MESH_VERTS(list) + i;

        Widen(&loX, &hiX, &vertex->world[0]);
        Widen(&loY, &hiY, &vertex->world[1]);
        Widen(&loZ, &hiZ, &vertex->world[2]);
    }
    *cx = (float)(((double)BitsToFloat(loX) + (double)BitsToFloat(hiX)) * 0.5);
    *cy = (float)(((double)BitsToFloat(loY) + (double)BitsToFloat(hiY)) * 0.5);
    *cz = (float)(((double)BitsToFloat(loZ) + (double)BitsToFloat(hiZ)) * 0.5);
    *minX = loX;
    *minY = loY;
    *minZ = loZ;
    *maxX = hiX;
    *maxY = hiY;
    *maxZ = hiZ;
}

// FUNCTION: HGSIM 0x10030672
void __cdecl Obj_ResetGrid(MdlPtr obj)
{
    ModelGrid *block;
    int i, j;

    if (obj == 0 || obj->box == 0)
        return;
    block = obj->box;
    Vertex_Bounds(obj->firstBlock, &block->centre[0].f32, &block->centre[1].f32,
                 &block->centre[2].f32, &block->bounds[0].u32, &block->bounds[1].u32,
                 &block->bounds[2].u32, &block->bounds[3].u32,
                 &block->bounds[4].u32, &block->bounds[5].u32);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            ModelGridCell *cell = &block->cells[i][j];

            cell->bounds[4].u32 = EMPTY_MIN;
            cell->bounds[2].u32 = EMPTY_MIN;
            cell->bounds[0].u32 = EMPTY_MIN;
            cell->bounds[5].u32 = EMPTY_MAX;
            cell->bounds[3].u32 = EMPTY_MAX;
            cell->bounds[1].u32 = EMPTY_MAX;
            cell->items = 0;
            cell->count = 0;
        }
    }
}
