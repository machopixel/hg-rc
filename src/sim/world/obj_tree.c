#include "obj_tree.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "bits_of.h"
#include "../data/renderconst.h"

#define W19_MARKER 0x7f7fc99eu
#define W19_DEPTHS 256

/* the minimum x each depth's last non-leaf call left in its shared frame slot ([ebp-4]) */
typedef struct W19Walk {
    uint32_t flag;
    int set;                /* the bounds set the walk fills: MODEL_BOUNDS_ALT or _TREE */
    uint32_t slot[W19_DEPTHS];
} W19Walk;

static int W19_Node(W19Walk *w, int depth, MdlPtr obj, uint32_t *ox, uint32_t *oy, uint32_t *oz)
{
    NodePtr node;
    uint32_t minx, miny, minz, maxx, maxy, maxz, cx, cy, cz;
    NodePtr child;

    if (obj == 0 || obj->owner == 0) {
        *oz = 0;
        *oy = 0;
        *ox = 0;
        return 0;
    }
    node = obj->owner;
    *oz = *oy = *ox = 0;
    if (node == 0 || node->firstChild == 0) {
        uint32_t left = depth < W19_DEPTHS ? w->slot[depth] : 0;

        if ((obj->flags.u16 & w->flag) != 0)
            return 0;
        cx = obj->bounds[0].world[0].u32;
        cy = obj->bounds[0].world[1].u32;
        cz = obj->bounds[0].world[2].u32;
        obj->bounds[w->set].local[0].u32 = obj->bounds[0].local[0].u32;
        obj->bounds[w->set].local[1].u32 = obj->bounds[0].local[1].u32;
        obj->bounds[w->set].local[2].u32 = obj->bounds[0].local[2].u32;
        obj->bounds[w->set].world[0].u32 = cx;
        obj->bounds[w->set].world[1].u32 = cy;
        obj->bounds[w->set].world[2].u32 = cz;
        *ox = cx;
        *oy = cy;
        *oz = cz;
        return left != W19_MARKER;
    }
    if ((obj->flags.u16 & w->flag) != 0) {
        minx = miny = minz = W19_MARKER;
        maxx = maxy = maxz = 0xff7fc99eu;
    } else {
        minx = maxx = obj->bounds[0].world[0].u32;
        miny = maxy = obj->bounds[0].world[1].u32;
        minz = maxz = obj->bounds[0].world[2].u32;
    }
    for (child = node->firstChild; child != 0; child = child->next) {
        if (child->object == 0)
            continue;
        if (W19_Node(w, depth + 1, child->object, &cx, &cy, &cz) == 0)
            continue;
        if (!(Float_OfBits(cx) >= Float_OfBits(minx)))
            minx = cx;
        if (Float_OfBits(cx) > Float_OfBits(maxx))
            maxx = cx;
        if (!(Float_OfBits(cy) >= Float_OfBits(miny)))
            miny = cy;
        if (Float_OfBits(cy) > Float_OfBits(maxy))
            maxy = cy;
        if (!(Float_OfBits(cz) >= Float_OfBits(minz)))
            minz = cz;
        if (Float_OfBits(cz) > Float_OfBits(maxz))
            maxz = cz;
    }
    if (depth < W19_DEPTHS)
        w->slot[depth] = minx;
    cx = Bits_OfFloat((float)(((double)Float_OfBits(minx) + Float_OfBits(maxx)) * g_renderHalf));
    cy = Bits_OfFloat((float)(((double)Float_OfBits(miny) + Float_OfBits(maxy)) * g_renderHalf));
    cz = Bits_OfFloat((float)(((double)Float_OfBits(minz) + Float_OfBits(maxz)) * g_renderHalf));
    obj->bounds[w->set].local[0].f32 = (float)(((double)Float_OfBits(cx) - obj->bounds[0].world[0].f32) + obj->bounds[0].local[0].f32);
    obj->bounds[w->set].local[1].f32 = (float)(((double)Float_OfBits(cy) - obj->bounds[0].world[1].f32) + obj->bounds[0].local[1].f32);
    obj->bounds[w->set].local[2].f32 = (float)(((double)Float_OfBits(cz) - obj->bounds[0].world[2].f32) + obj->bounds[0].local[2].f32);
    obj->bounds[w->set].world[0].u32 = cx;
    obj->bounds[w->set].world[1].u32 = cy;
    obj->bounds[w->set].world[2].u32 = cz;
    *ox = cx;
    *oy = cy;
    *oz = cz;
    return minx != W19_MARKER;
}

static int W19_Walk(MdlPtr obj, uint32_t *x, uint32_t *y, uint32_t *z, uint32_t flag, int set)
{
    W19Walk w;
    int i;

    w.flag = flag;
    w.set = set;
    for (i = 0; i < W19_DEPTHS; i++)
        w.slot[i] = 0;      /* "not the marker" until a non-leaf call at that depth sets it */
    return W19_Node(&w, 0, obj, x, y, z);
}

// FUNCTION: HGSIM 0x10089066
int __cdecl Obj_TreeCentre(MdlPtr obj, uint32_t *x, uint32_t *y, uint32_t *z)
{
    return W19_Walk(obj, x, y, z, 0x1000, MODEL_BOUNDS_TREE);
}

// FUNCTION: HGSIM 0x1008950e
int __cdecl Obj_TreeBoundsAlt(MdlPtr obj, uint32_t *x, uint32_t *y, uint32_t *z)
{
    return W19_Walk(obj, x, y, z, 0x800, MODEL_BOUNDS_ALT);
}
