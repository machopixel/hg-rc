#include "archive_item.h"
#include "../data/modelobject.h"
#include "../data/drawsort.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "render_clip_3.h"
#include "scene_offer.h"
#include "render_draw_2.h"
#include "../view/detail.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "../data/view9.h"
#include "../gear/model_pick.h"
#include "texture_set_4.h"

typedef int(__cdecl *W8yDriverTestFn)(uint32_t);

/* The deferred list: the entries from the base 0x1017d168. */
#define LIST_AT(i) (g_sortListStart + (uint32_t)(i))

static void draw_all(void)
{
    int32_t i;

    if (((int32_t)g_polyDraw.count) > 1)
        View_SortByDepth(g_sortListStart, LIST_AT(g_polyDraw.count) - 1);
    for (i = 0; i < ((int32_t)g_polyDraw.count); i++)
        Render_SubmitPolygon(g_sortListStart[i].record);
}

// FUNCTION: HGSIM 0x100a4f03
void __cdecl Scene_DeferList(MdlPtr list)
{
    MdlPtr obj;

    Scene_ResetSort();
    if (list == 0 || list->cellNext == 0 || list->cellNext == list->cellPrev)
        return;
    g_polyDraw.count = 0;
    g_polyDraw.drawn = 0;
    g_projOk = 1;
    g_polyDraw.sortEntry = g_sortListStart;
    for (obj = list->list2Next; obj != 0; obj = obj->list2Next)
        if (Scene_OfferObject((void *)(obj)) != 0)
            break;
    draw_all();
}

// FUNCTION: HGSIM 0x100a4ff0
void __cdecl Scene_DeferTree(void *node)
{
    g_polyDraw.sortedFirst = 0;
    Scene_ResetSort();
    g_polyDraw.count = 0;
    g_polyDraw.drawn = 0;
    g_polyDraw.sortEntry = LIST_AT(0);
    Scene_CollectTree(node);
    if (((int32_t)g_polyDraw.count) > 1)
        View_SortByDepth(LIST_AT(0), LIST_AT(g_polyDraw.count) - 1);
    g_polyDraw.sortedFirst = g_polyDraw.count;
}

// FUNCTION: HGSIM 0x100a512a
void __cdecl Scene_DeferTreeAt(void *node)
{
    uint32_t first;

    g_polyDraw.sortedSecond = 0;
    first = g_polyDraw.sortedCount;
    g_polyDraw.count = 0;
    g_polyDraw.drawn = 0;
    g_polyDraw.sortEntry = LIST_AT(first);
    Scene_CollectTree(node);
    if (((int32_t)g_polyDraw.count) > 1)
        View_SortByDepth(LIST_AT(first), LIST_AT(first + g_polyDraw.count) - 1);
    g_polyDraw.sortedSecond = g_polyDraw.count;
    g_polyDraw.sortedCount = g_polyDraw.sortedCount + g_polyDraw.count;
}

// FUNCTION: HGSIM 0x100a526b
void __cdecl Scene_CollectTree(NodePtr node)
{
    MdlPtr obj;
    NodePtr child;

    if (node == 0 || g_projOk == 0 || ((int32_t)g_polyDraw.drawn) >= ((int32_t)g_polyLimit))
        return;
    obj = node->object;
    if (obj != 0 && (obj->flags2 & 0xf0) != 0x20) {
        g_polyDraw.objectCount = g_polyDraw.objectCount + 1;
        if ((obj->flags.u16 & 0x1000) == 0 && Render_ObjectFilter(obj) == 0) {
            g_polyDraw.objectsDrawn = g_polyDraw.objectsDrawn + 1;
            Model_PickLod(obj, g_objectDepth);
        }
    }
    for (child = node->firstChild; child != 0; child = child->next)
        Scene_CollectTree(child);
}
