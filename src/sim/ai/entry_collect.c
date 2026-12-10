#include "entry_collect.h"
#include "../data/modelobject.h"
#include "../misc/fns.h"
#include "display_restart.h"
#include "entry_nearest.h"
#include "../world/poly_contains.h"
#include "../world/obj_bounds.h"
#include "../world/str_compare.h"
#include "../view/view.h"
#include "../world/collide_nearest.h"
#include "segment_compute.h"
#include <stdint.h>
#include "segment_advance.h"
#include "../crt/crt_f.h"
#include "../world/grid_quad.h"
#include "../data/view.h"
#include "../data/collide.h"
#include "../data/entries.h"
#include "../data/consts9.h"
#include "../data/screen9.h"
#include "entry_claim.h"
#include "../crt/str_compare.h"
#include "../world/mesh_part.h"
#include "../world/world_all.h"
#include "../gear/model_bounding.h"

// FUNCTION: HGSIM 0x100339e8
int __cdecl Entry_Fill(EntryRecord *rec, const struct ModelObject *obj)
{
    uint32_t type;
    int r;

    if (rec == 0 || obj == 0)
        return 0;
    type = obj->flags2 & 0xf0u;
    if (type == 0xd0)
        rec->kind = 1;
    else if (type == 0xe0)
        rec->kind = 2;
    else
        rec->kind = 0;
    rec->centre[0].u32 = obj->bounds[0].world[0].u32;
    rec->centre[1].u32 = obj->bounds[0].world[1].u32;
    rec->centre[2].u32 = obj->bounds[0].world[2].u32;
    rec->used = 0;
    rec->key = 0xffffffffu;
    rec->object = (MdlPtr)obj;
    rec->radius.u32 = obj->bounds[0].radius.u32;
    r = Obj_AverageVertex((uint8_t *)rec);
    Model_BoundingBox((void *)obj, &rec->box[0].f32, &rec->box[1].f32, &rec->box[2].f32, &rec->box[3].f32,
                 &rec->box[4].f32, &rec->box[5].f32);
    return r;
}

// FUNCTION: HGSIM 0x10033aeb
int __cdecl Entry_Rebuild(void)
{
    int ok = 1;
    int r;
    int32_t list_index = 0;
    int32_t count = 0;
    MdlPtr list;
    MdlPtr node;

    Mem_Fill(&g_entries, 0, sizeof(g_entries));
    World_AllCells();
    for (list = CELL_MODEL(g_visibleCells[list_index]); list != 0; list = CELL_MODEL(g_visibleCells[list_index])) {
        list_index++;
        for (node = list->chainNext; ok != 0 && node != 0; node = node->chainNext) {
            if (count >= 200)
                continue;
            if ((node->flags2 & 0xf0) != 0xd0 && (node->flags2 & 0xf0) != 0xe0)
                continue;
            r = Entry_Fill(&g_entries.rec[count], node);   /* the entries are filled in order */
            g_entries.count = g_entries.count + 1;
            count++;
            if (r == 0 || count >= 200)
                ok = 0;
        }
    }
    return ok;
}

// FUNCTION: HGSIM 0x10033eb3
int __cdecl Entry_CollectNear(float x, float y, float z, float radius, u32a **list)
{
    int32_t total = g_entries.count;
    int32_t count = 0;
    int32_t i;
    float limit, dist;
    double d;
    CollidePair *pair = g_collide.pairs;
    uint8_t *rec;

    if (total == 0)
        return 0;
    if (list == 0)
        return 0;
    Mem_Fill(((void *)g_screen.order), 0, 0x320);
    Mem_Fill(g_collide.pairs, 0, 0x320);     /* (the first 100 of its 200 pairs, as the original) */
    limit = (float)((double)radius * (double)radius);
    for (i = 0; i < total; i++) {
        rec = (uint8_t *)&g_entries.rec[i];
        if (Entry_InUse(rec) != 0)
            continue;
        d = Entry_DistSq(rec, x, y, z);
        dist = (float)d;
        if (!(d >= (double)limit)) {
            pair->entry = (uint32_t)i;
            pair->distance = dist;
            pair++;
            count++;
        }
    }
    /* sorted by the comparison routine behind the thunk at 0x10001488 */
    Crt_QSort((uint8_t *)g_collide.pairs, (uint32_t)count, 8, (W7qCompareFn)(((void *)(uintptr_t)Entry_CompareDist)));
    for (i = 0; i < count; i++)
        ((u32a *)g_screen.order)[i] = g_collide.pairs[i].entry;
    *list = (u32a *)(void *)g_screen.order;
    return count;
}
