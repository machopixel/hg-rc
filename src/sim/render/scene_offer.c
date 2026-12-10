#include "scene_offer.h"
#include "../data/modelobject.h"
#include "../data/drawsort.h"
#include "../data/scenenode.h"
#include "render_modes.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "plugindisp_refresh.h"
#include <stdint.h>
#include "render_clip_3.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../view/detail.h"
#include "../data/view.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "plugin.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../gear/model_pick.h"
#include "texture_set_4.h"

typedef int(__cdecl *W8xOfferFn)(void *obj);
#define DISPLAY_OFFER(obj) Render_ObjectFilter((const void *)(obj))

/* Offers obj to the display routine; when it declines, draws it. Returns 1 when drawing has to stop. */
static int W8x_Offer(void *obj)
{
    g_polyDraw.objectCount += 1;
    if (DISPLAY_OFFER(obj) != 0)
        return 0;
    g_polyDraw.objectsDrawn += 1;
    Model_PickLod(obj, Float_OfBits((uint32_t)Bits_OfFloat(g_objectDepth)));
    return g_projOk == 0 || ((int32_t)g_polyDraw.drawn) >= ((int32_t)g_polyLimit);
}

/* The objects of the node's children (+4, next +8, object +0x8c) until one stops drawing. */
static int W8x_Children(NodePtr node)
{
    NodePtr c;

    for (c = node->firstChild; c != 0; c = c->next)
        if (Scene_OfferTree(c->object) != 0)
            return 1;
    return 0;
}

// FUNCTION: HGSIM 0x100a4845
int __cdecl Scene_OfferTree(MdlPtr obj)
{
    int ret = 0;
    NodePtr node;

    if (obj == 0)
        return 0;
    if (!(obj->flags.u16 & 0x1000) && W8x_Offer(obj))
        ret = 1;
    node = obj->owner;
    if (node != 0 && node->firstChild != 0 && W8x_Children(node))
        ret = 1;
    return ret;
}

// FUNCTION: HGSIM 0x100a4933
int __cdecl Scene_OfferObject(MdlPtr obj)
{
    int ret = 0;
    NodePtr node;

    if (obj == 0)
        return 0;
    node = obj->owner;
    if (node == 0 || node->firstChild == 0)
        return W8x_Offer(obj);
    if ((obj->flags2 & 0x100) && obj->level == g_playerSelf && g_ownMarkOn != 0 &&
        ((u32a)g_gameMode) != 4) {
        /*
         * The original tests word +0x24 and [0x1015ef0c] a second time here and, when they differ, projects the
         * object for a size test; nothing changes in between, so that branch cannot run and is left out.
         */
        uint32_t saved = *(uint32_t *)&g_viewProj.nearZ; NodePtr own;

        g_camera->nearRange.u32 = 0x41000000;
        *(uint32_t *)&g_viewProj.nearZ = 0x41000000;
        own = (UNIT(g_playerSelf)->gearRec)->at490;
        if (own != 0)
            Scene_OfferTree(own->object);
        g_camera->nearRange.u32 = saved;
        *(uint32_t *)&g_viewProj.nearZ = saved;
        return 0;
    }
    if (W8x_Offer(obj))
        ret = 1;
    if (W8x_Children(node))
        ret = 1;
    return ret;
}

/* the renderer's state call [0x109e3d40], 1.0's numbering */
#define W8X_STATE SetState
/* an entry's object kind: the top four bits of the object's word +2 */
#define W8X_KIND(e) ((e)->record->flags & 0xf000u)
#define W8X_SPECIAL(k) ((k) == 0x8000u || (k) == 0x9000u)

/*
 * 1.2's sort for its 3DFX / PowerVR mode: one partition pass over the 8-byte entries [first, last] that, around the
 * first entry, separates the objects of kind 0x8000 / 0x9000 from the others, then the depth sort (1.0's
 * 0x100a4700) on both sides. As 1.2, the kind of an entry is only read when its object is set, and kept otherwise.
 */
// FUNCTION: HGSIM12 0x10090a85
void __cdecl Scene_SortRange(SortEntry *first, SortEntry *last)
{
    SortEntry *i, *j;
    DrawRecord *r;
    uint32_t t;
    uint32_t pivot, kind = 0;   /* 1.2 leaves kind unset until an entry with an object is seen */

    if (!(last > first))
        return;
    i = first;
    j = &last[1];
    pivot = W8X_KIND(first);
    for (;;) {
        do {
            i++;
            if (i != 0 && i->record != 0)
                kind = W8X_KIND(i);
        } while (i != 0 && i->record != 0 && !W8X_SPECIAL(pivot) && !W8X_SPECIAL(kind) && i <= last);
        do {
            j--;
            if (j != 0 && j->record != 0)
                kind = W8X_KIND(j);
        } while (j != 0 && j->record != 0 && W8X_SPECIAL(pivot) && W8X_SPECIAL(kind) && j >= first);
        if (!(i < j))
            break;
        r = i->record; i->record = j->record; j->record = r;
        t = i->depth.u32; i->depth.u32 = j->depth.u32; j->depth.u32 = t;
    }
    r = first->record; first->record = j->record; j->record = r;
    t = first->depth.u32; first->depth.u32 = j->depth.u32; j->depth.u32 = t;
    if (first < &j[-1])
        View_SortByDepth(first, &j[-1]);
    if (&j[1] < last)
        View_SortByDepth(&j[1], last);
}

// FUNCTION: HGSIM 0x100a4d8e
void __cdecl Scene_Pass(void)
{
    uint32_t base;
    MdlPtr list;
    MdlPtr o;
    int32_t i;

    if (g_polyDraw.sortedFirst == 0)
        Scene_ResetSort();
    base = g_polyDraw.sortedFirst;
    g_polyDraw.count = 0;
    g_polyDraw.drawn = 0;
    g_projOk = 1;
    g_polyDraw.sortEntry = g_sortListStart + base;
    g_triangleCount = 0;
    g_vertexProjCount = 0;
    View_VisibleCells((const float *)((void *)g_camera));
    i = 0;
    for (;;) {
        list = CELL_MODEL(g_visibleCells[i]);
        if (list == 0)
            break;
        if (list->cellNext == 0 || list->cellNext == list->cellPrev)
            continue;       /* the same entry again: the original never moves on from such a list */
        for (o = list->list2Next; o != 0; o = o->list2Next)
            if (Scene_OfferObject((void *)(uintptr_t)o) != 0)
                break;
        i++;
    }
    if (((int32_t)g_polyDraw.count) > 1) {
        /* 1.2 (0x100911ec): its 3DFX / PowerVR mode with [0x1014cb1c] 0 sorts with its own partition first */
        if (g_renderOptions.drawMode != 0)
            View_SortByDepth(g_sortListStart + base, g_sortListStart + (base + g_polyDraw.count) - 1);
        else
            Scene_SortRange(g_sortListStart + base, g_sortListStart + (base + g_polyDraw.count) - 1);
    }
    g_polyDraw.sortedCount = g_polyDraw.count;
    /* 1.2: with fog on, its 3DFX / PowerVR mode sets the renderer's state 1 (1.0's 2) to 0x200000 */
    if (g_fogSwitch != 0)
        W8X_STATE(RENDER_STATE_FOG, 0x200000);
}

// FUNCTION: HGSIM 0x100a4700
void __cdecl Scene_SortByDepth(SortEntry *first, SortEntry *last)
{
    SortEntry *i, *j;
    float pivot;
    DrawRecord *r;
    uint32_t t;

    if (!(last > first))
        return;
    i = first;
    j = &last[1];
    pivot = first->depth.f32;
    for (;;) {
        do {
            i++;
        } while (i->depth.f32 > pivot && i <= last);
        do {
            j--;
        } while (!(j->depth.f32 >= pivot) && j >= first);
        if (!(i < j))
            break;
        r = i->record, i->record = j->record, j->record = r;
        t = i->depth.u32, i->depth.u32 = j->depth.u32, j->depth.u32 = t;
    }
    r = first->record, first->record = j->record, j->record = r;
    t = first->depth.u32, first->depth.u32 = j->depth.u32, j->depth.u32 = t;
    if (first < &j[-1])
        Scene_SortByDepth(first, &j[-1]);
    if (&j[1] < last)
        Scene_SortByDepth(&j[1], last);
}
