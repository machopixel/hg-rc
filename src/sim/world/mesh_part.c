#include "../ai/display_restart.h"
#include "../world/bits_of.h"
#include "../data/entries.h"
#include "../data/modelobject.h"
#include "../render/render_defs_3.h"
#include "../data/consts9.h"
#include "../data/consts10.h"
#include "../data/mesh.h"
#include "mesh_part.h"
static const float g_shotKHalfE = 0.5f;  /* (was 0x101112dc) */
static const float g_meshKOne = 1.0f;  /* (was 0x10111320) */

// FUNCTION: HGSIM 0x10030228
void __cdecl Mesh_PartBounds(const MeshBlock *obj, const ModelPoly *part, float *cx, float *cy, float *cz, uint32_t *minx, uint32_t *maxx,
                          uint32_t *miny, uint32_t *maxy, uint32_t *minz, uint32_t *maxz)
{
    uint32_t mn[3] = {0x7f7fc99eu, 0x7f7fc99eu, 0x7f7fc99eu};
    uint32_t mx[3] = {0xff7fc99eu, 0xff7fc99eu, 0xff7fc99eu};
    int i, k;

    if (obj == NULL || part == NULL || cx == NULL || cy == NULL || cz == NULL || minx == NULL || maxx == NULL ||
        miny == NULL || maxy == NULL || minz == NULL || maxz == NULL)
        return;
    for (i = 0; i < (int)part->count; i++) {
        const SceneVertex *vertex = &MESH_VERTS(obj)[POLY_CORNERS(part)[i]];

        for (k = 0; k < 3; k++) {
            float value = vertex->world[k].f32;

            if (!(value >= Float_OfBits(mn[k])))
                mn[k] = vertex->world[k].u32;
            if (value > Float_OfBits(mx[k]))
                mx[k] = vertex->world[k].u32;
        }
    }
    *cx = (float)(((double)Float_OfBits(mn[0]) + (double)Float_OfBits(mx[0])) * (double)g_shotKHalfE);
    *cy = (float)(((double)Float_OfBits(mn[1]) + (double)Float_OfBits(mx[1])) * (double)g_shotKHalfE);
    *cz = (float)(((double)Float_OfBits(mn[2]) + (double)Float_OfBits(mx[2])) * (double)g_shotKHalfE);
    *minx = mn[0];
    *miny = mn[1];
    *minz = mn[2];
    *maxx = mx[0];
    *maxy = mx[1];
    *maxz = mx[2];
}

// FUNCTION: HGSIM 0x10033744
int __cdecl Obj_AverageVertex(uint8_t *obj)
{
    float sum[3] = {0.0f, 0.0f, 0.0f};
    float scale;
    MeshBlock *block;
    int32_t count, i;

    EntryRecord *e = (EntryRecord *)(void *)obj;   /* Entry_Fill's entry */

    if (obj == NULL || e->object == 0)
        return 0;
    block = e->object->block;
    if (block == NULL)
        return 0;
    count = block->vertexCount.s16;
    for (i = 0; i < count; i++) {
        const SceneVertex *vertex = &MESH_VERTS(block)[i];

        if (vertex == NULL)
            return 0;
        sum[0] = (float)((double)sum[0] + (double)vertex->world[0].f32);
        sum[1] = (float)((double)sum[1] + (double)vertex->world[1].f32);
        sum[2] = (float)((double)sum[2] + (double)vertex->world[2].f32);
    }
    scale = (float)((double)g_meshKOne / (double)count);
    e->pos[0] = (float)((double)sum[0] * (double)scale);
    e->pos[1] = (float)((double)sum[1] * (double)scale);
    e->pos[2] = (float)((double)sum[2] * (double)scale);
    e->pos[0] = (float)((double)e->pos[0] + (double)e->centre[0].f32);
    e->pos[1] = (float)((double)e->pos[1] + (double)e->centre[1].f32);
    e->pos[2] = (float)((double)e->pos[2] + (double)e->centre[2].f32);
    return 1;
}
