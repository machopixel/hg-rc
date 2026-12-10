#include "../world/model_radius.h"
#include "../data/modelobject.h"
#include "../ai/ai_fp.h"
#include "../data/sight.h"
#include "../data/mesh.h"
#include "model_radius.h"

/* One component of the transform: ((m0 * x + m1 * y) + m2 * z) + t, evaluated in double like the x87 unit. */
static float Dot3(const float *m, const HgWord v[3], double t)
{
    return (float)((((double)m[0] * (double)v[0].f32 + (double)m[1] * (double)v[1].f32) +
                    (double)m[2] * (double)v[2].f32) + t);
}

static float Dot3Only(const float *m, const HgWord v[3])
{
    return (float)(((double)m[0] * (double)v[0].f32 + (double)m[1] * (double)v[1].f32) +
                   (double)m[2] * (double)v[2].f32);
}

// FUNCTION: HGSIM 0x100098bb
void __cdecl Model_TransformBlock(MeshBlock *block, const float *m)
{
    SceneVertex *v = MESH_VERTS(block);
    ModelPoly *n = MESH_POLYS(block);
    int count = block->vertexCount.s16;

    while (count != 0) {
        v->world[0].f32 = Dot3(m, v->local, (double)m[9]);
        v->world[1].f32 = Dot3(m + 3, v->local, (double)m[10]);
        v->world[2].f32 = Dot3(m + 6, v->local, (double)m[11]);
        v++;
        count--;
    }
    count = block->polyCount.s16;
    while (count != 0) {
        n->worldNormal[0].f32 = Dot3Only(m, n->normal);
        n->worldNormal[1].f32 = Dot3Only(m + 3, n->normal);
        n->worldNormal[2].f32 = Dot3Only(m + 6, n->normal);
        n++;
        count--;
    }
}
