#include "model_radius.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../ai/ai_fp.h"
#include "../data/sight.h"
#include "../gear/model_radius.h"

/* One component of the transform: ((m0 * x + m1 * y) + m2 * z) + t, evaluated in double like the x87 unit. */
static float Dot3(const float *m, const HgWord v[3], double t)
{
    return (float)((((double)m[0] * (double)v[0].f32 + (double)m[1] * (double)v[1].f32) +
                    (double)m[2] * (double)v[2].f32) + t);
}

// FUNCTION: HGSIM 0x10009a53
void __cdecl Obj_TransformVectors(MdlPtr obj, const float *m)
{
    obj->flags.u16 &= 0xfdff;
    obj->bounds[0].world[0].f32 = Dot3(m, obj->bounds[0].local, (double)m[9]);
    obj->bounds[0].world[1].f32 = Dot3(m + 3, obj->bounds[0].local, (double)m[10]);
    obj->bounds[0].world[2].f32 = Dot3(m + 6, obj->bounds[0].local, (double)m[11]);
    obj->bounds[1].world[0].f32 = Dot3(m, obj->bounds[1].local, (double)m[9]);
    obj->bounds[1].world[1].f32 = Dot3(m + 3, obj->bounds[1].local, (double)m[10]);
    obj->bounds[1].world[2].f32 = Dot3(m + 6, obj->bounds[1].local, (double)m[11]);
    obj->bounds[2].world[0].f32 = Dot3(m, obj->bounds[2].local, (double)m[9]);
    obj->bounds[2].world[1].f32 = Dot3(m + 3, obj->bounds[2].local, (double)m[10]);
    obj->bounds[2].world[2].f32 = Dot3(m + 6, obj->bounds[2].local, (double)m[11]);
    obj->at09c.u32 = obj->at09c.u32 + 1;
}

// FUNCTION: HGSIM 0x10009c55
void __cdecl Obj_Transform(MdlPtr obj, const float *m)
{
    MeshBlock *child;

    Obj_TransformVectors(obj, m);
    for (child = obj->firstBlock; child != 0; child = child->next) {
        Model_TransformBlock(child, m);
        child->stamp = obj->at09c.u32;
    }
}
