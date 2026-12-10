#include "grid_quad.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/modelentry.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "camera_load.h"
#include "cell_insert.h"
#include "model_point.h"
#include "../gear/model_set.h"
#include "../gear/model_point.h"
#include "model_level.h"
#include "hudobj_hide.h"
#include "cell_relink.h"
#include "../hud/pane_draw.h"
#include "node_world.h"
#include "node_set.h"
#include "node_set_2.h"
#include "node_set_3.h"
#include "../hud/ai_choose.h"
#include "../misc/fns_100d.h"
#include "wtb_read.h"
#include "wtb_set_2.h"
#include "str_compare.h"
#include "../crt/hg_winheap.h"
#include "../hud/cache_load.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gear/gear_reset_2.h"
#include "../gear/model_level.h"
#include "../gear/model_set_3.h"
#include "../gear/wtb_read_2.h"
#include "../gear/wtb_set_2.h"
#include "cell_file.h"

typedef void *(__cdecl *W10_3ModelLoadFn)(const char *name, uint32_t ext, uint32_t *out);
#define W10_3MODEL(rec, i) ((rec)->objects[i])

// FUNCTION: HGSIM 0x1003aecb
uintptr_t __cdecl Slot_LoadModel(int32_t index, int32_t level, NodePtr mode)
{
    ModelEntry *rec = MENTRY_AT(index);
    ModelEntry *other;
    uint32_t loaded = 0, x, y;
    MdlPtr model;
    int32_t count = 0, prev, i;
    uint32_t kind;
    const uint8_t *shape;
    NodePtr sub, node;
    const char *name = rec->names[level];

    if (rec->state.s16 != 0)
        return 1;
    if (rec->level.s32 == level)
        return (uintptr_t)rec;      /* the original returns with the record pointer in eax */
    prev = rec->level.s32;
    rec->level.u32 = 0xffffffffu;
    if (W10_3MODEL(rec, level) == 0) {
        shape = (const uint8_t *)Cache_Load((char *)(name), (char *)FILE_EXT(FX_WTB), &loaded);
        if (shape == 0)
            return 0;
        Wtb_SetScale(1.0f, 1.0f, 1.0f);
        Wtb_SetMarkMask(rec->at064);
        W10_3MODEL(rec, level) = Wtb_Read(shape, &count, (int32_t)loaded, 0);
        if (W10_3MODEL(rec, level) == 0)
            return 0;
        Name_Release((const uint32_t *)(uintptr_t)name, (const char *)FILE_EXT(FX_WTB));
        if (W10_3MODEL(rec, level) == 0)
            return 0;
        if (rec->modelKey == 0) {
            if (rec->word48.s32 == -2) {
                node = UNIT(rec->key.u32)->node;
                if (mode == 0)
                    rec->modelKey = Node_New(NPTR(node), 10);
                else
                    rec->modelKey = Node_InitChild(NPTR(node), mode);
            } else {
                other = MENTRY_AT(rec->word48.u32);
                node = NPTR(other->modelKey);
                if (node == 0)
                    node = Model_Owner(W10_3MODEL(other, level));
                if (mode == 0)
                    sub = Node_New(NPTR(node), 10);
                else
                    sub = Node_InitChild(NPTR(node), mode);
                if (sub == 0)
                    return 0;
                rec->modelKey = sub;
            }
        }
        model = W10_3MODEL(rec, level);
        Node_SetObject(NPTR(rec->modelKey), model);
        Model_SetOwner(model, NPTR(rec->modelKey));
        kind = rec->levelWords[level] & 0xf0u;
        Model_SetFlags2(model, (unsigned short)(kind | 0x100u));
        Model_SetLevel(W10_3MODEL(rec, level), (int16_t)rec->key.u16);
        Model_SetKey(W10_3MODEL(rec, level), rec->word.u16);
        Cell_FileObject(W10_3MODEL(rec, level));
        if (kind == 0xa0)
            Node_SetFlagsTree(NPTR(rec->modelKey), 0x1a0);
        Node_SetLocalPosition(NPTR(rec->modelKey), rec->at068, rec->at06c, rec->at070);
        rec->modelKey->name = (char *)Hg_HeapAlloc(g_heapCurrent, 1, Str_Length(name) + 1);   /* the node's name */
        Str_Copy(rec->modelKey->name, name);
    } else {
        for (i = 0; i < 4; i++)
            if (W10_3MODEL(rec, i) != 0 && ((W10_3MODEL(rec, i))->flags2 & 0xf0) == 0x50)
                return 1;
    }
    Node_SetObject(NPTR(rec->modelKey), W10_3MODEL(rec, level));
    kind = rec->levelWords[level] & 0xf0u;
    if (kind == 0x70) {
        Cell_Unlink(W10_3MODEL(rec, level));
        Cell_Hide(W10_3MODEL(rec, level));
    } else {
        Cell_RelinkMoved(W10_3MODEL(rec, level));
        Obj_SetCellState(W10_3MODEL(rec, level), 6);
    }
    if (prev != -1) {
        model = W10_3MODEL(rec, level);
        x = Model_LevelOf(model);
        y = Model_LevelOf(W10_3MODEL(rec, prev));
        /* the original keeps the upper bits of the first value: and cl, 0xf / or ecx, (y & 0xf0) */
        Model_SetLevelWord((uint16_t *)(void *)W10_3MODEL(rec, level), (x & 0xffffff0fu) | (y & 0xf0u));
        Cell_Unlink(W10_3MODEL(rec, prev));
        Cell_Hide(W10_3MODEL(rec, prev));
    }
    if ((UNIT(rec->key.u32)->flags.s16 & 0x4000) != 0) {
        Node_UnlinkTree(UNIT(rec->key.u32)->node);
        Node_UnlinkCellsTree(UNIT(rec->key.u32)->node);
        UNIT(rec->key.u32)->flags.u16 |= 0x800;
    }
    Node_Update(NPTR(rec->modelKey));
    rec->level.u32 = (uint32_t)level;
    return 1;
}
