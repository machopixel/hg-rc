#include "../files/ptrarray_create.h"
#include "../data/sceneobject.h"
#include "sceneobj_reset.h"
#include "../gear/model_alloc.h"
#include "../hud/ai_choose.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../ai/clock_aux.h"
#include "../files/res_collect.h"
#include "obj_bounds.h"
#include "part_list.h"
#include "../ai/game_shutdown.h"
#include "../ai/input_close.h"
#include "../files/input_free.h"
#include "../files/mem_move30.h"
#include "hud_shake.h"
#include "node_set_3.h"
#include "look_alloc.h"
#include "str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../mem/mem.h"
#include "../crt/hg_rest.h"
#include "../files/crt_f.h"
#include "../hud/hud_draw_8.h"
#include "../hud/cache_load.h"
#include "cache_dump.h"
#include "../data/pack.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../util/mat_from.h"
#include "../util/mem_move30.h"
#include "node_add.h"
#include "node_index.h"
#include "sceneobj_link_2.h"

// FUNCTION: HGSIM 0x100b39c3
int __cdecl Node_AddNamed(int key, const char *name, uint32_t m0, uint32_t m1, uint32_t m2, uint32_t r0, uint32_t r1,
                         uint32_t r2, uint32_t r3, uint32_t r4, uint32_t r5, uint32_t value, int32_t parent,
                         uint32_t unused, uint32_t low, uint32_t high, uint32_t last)
{
    uint8_t block[0x30];
    SObjPtr entry;
    int index = Node_IndexOfValue(key);

    (void)unused;
    if (index == -1)
        index = SceneObj_Add((uint32_t)key);
    if (index == -1)
        return index;
    entry = SOBJ_AT(index);
    Mat_FromAngles((float *)block, r0, r1, r2, r3, r4, r5);
    Mem_Move30(block, SOADDR(entry, at054));
    entry->at030.u32 = m0;
    entry->at034.u32 = m1;
    entry->at038.u32 = m2;
    entry->at03c = r0;
    entry->at040.u32 = r1;
    entry->at044 = r2;
    entry->at048.u32 = r3;
    entry->at04c.u32 = r4;
    entry->at050.u32 = r5;
    Str_Copy(entry->name, name);
    entry->parentIndex.u32 = (uint32_t)parent;
    entry->value = value;
    entry->object = 0;
    if (parent == -2)
        entry->node = 0;
    else if (parent == -1)
        entry->node = Node_New(0, 10);
    else
        entry->node = Node_New(
            (SOBJ_AT(parent))->node, 10);
    entry->flags |= low & 0x1ff;
    entry->flags |= (high << 12) & 0xf000;
    entry->at01c = last;
    SceneObj_PropagateHidden();
    return index;
}
