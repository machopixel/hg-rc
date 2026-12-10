#include "../gear/obj_tree.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../render/render_clip_3.h"
#include "collide_nearest.h"
#include "../files/crt_str.h"
#include "bits_of.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "obj_tree.h"
#include "../data/world.h"
#include "../data/display.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "obj_tree_2.h"
static const float g_renderZero = 0.0f;  /* (was 0x1012b8ec) */
static const float g_renderTwo = 2.0f;  /* (was 0x1012b8f4) */
static const float g_renderTiny = 1.00000001e-07f;  /* (was 0x1012b8f0) */

/*
 * The common part of Obj_TreeRadius and Obj_TreeRadius2: the centre and the result are those of the bounds set `set`, flag bit in the
 * word +0; `self` is the function itself (the children are measured with it).
 */
static float NodeRadius(MdlPtr obj, int set, uint32_t flag, int scaleW,
                        float(__cdecl *self)(MdlPtr))
{
    NodePtr block;
    NodePtr node;
    MdlPtr child;
    float cx, cy, cz, dx, dy, dz, best, radius;
    double sum;

    if (obj == 0)
        return g_renderZero;
    block = obj->owner;
    if (block == 0) {
        obj->bounds[set].radius.u32 = obj->bounds[0].radius.u32;
        if (obj->flags.u16 & flag)
            return g_renderZero;
        return obj->bounds[set].radius.f32;
    }
    if (block->firstChild == 0) {
        obj->bounds[set].radius.u32 = obj->bounds[0].radius.u32;
        if (obj->flags.u16 & flag)
            return g_renderZero;
    } else {
        cx = obj->bounds[set].world[0].f32;
        cy = obj->bounds[set].world[1].f32;
        cz = obj->bounds[set].world[2].f32;
        if (obj->flags.u16 & flag) {
            best = Float_OfBits(0);
        } else {
            dx = (float)((double)obj->bounds[0].world[0].f32 - (double)cx);
            dy = (float)((double)obj->bounds[0].world[1].f32 - (double)cy);
            dz = (float)((double)obj->bounds[0].world[2].f32 - (double)cz);
            best = (float)(W8W8_SQRT((double)dx * (double)dx + (double)dy * (double)dy + (double)dz * (double)dz) +
                           (double)obj->bounds[0].radius.f32);
        }
        for (node = block->firstChild; node != 0; node = node->next) {
            child = node->object;
            if (child == 0)
                continue;
            radius = self(child);
            if (!((double)radius > (double)g_renderTiny))
                continue;
            dx = (float)((double)child->bounds[set].world[0].f32 - (double)cx);
            dy = (float)((double)child->bounds[set].world[1].f32 - (double)cy);
            dz = (float)((double)child->bounds[set].world[2].f32 - (double)cz);
            sum = W8W8_SQRT((double)dx * (double)dx + (double)dy * (double)dy + (double)dz * (double)dz) +
                  (double)radius;
            if (sum > (double)best)
                best = (float)sum;
        }
        obj->bounds[set].radius.f32 = best;
    }
    if (scaleW && obj->name[0] == 0x57)
        obj->bounds[set].radius.f32 = (float)((double)obj->bounds[set].radius.f32 * (double)g_renderTwo);
    return obj->bounds[set].radius.f32;
}

// FUNCTION: HGSIM 0x10088e37
float __cdecl Obj_TreeRadius(MdlPtr obj)
{
    return NodeRadius(obj, MODEL_BOUNDS_TREE, 0x1000, 1, Obj_TreeRadius);
}

// FUNCTION: HGSIM 0x10089325
float __cdecl Obj_TreeRadius2(MdlPtr obj)
{
    return NodeRadius(obj, MODEL_BOUNDS_ALT, 0x800, 0, Obj_TreeRadius2);
}

// FUNCTION: HGSIM 0x100897c7
void __cdecl Obj_UpdateBounds(MdlPtr obj)
{
    float a, b, c;

    if (obj == 0)
        return;
    /* the original first adds a constant to an uninitialised local when the byte +0xa0 is 'g'; that local is
       overwritten by the call below, so the addition has no effect */
    if (!(obj->at094.u32 & 2)) {
        Obj_TreeCentre(obj, (uint32_t *)(&a), (uint32_t *)(&b), (uint32_t *)(&c));
        Obj_TreeRadius(obj);
        obj->at094.u32 |= 2;
    }
    if (!(obj->at094.u32 & 1)) {
        Obj_TreeBoundsAlt(obj, (uint32_t *)(&a), (uint32_t *)(&b), (uint32_t *)(&c));
        Obj_TreeRadius2(obj);
        obj->at094.u32 |= 1;
    }
}
