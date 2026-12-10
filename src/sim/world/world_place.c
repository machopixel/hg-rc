#include "world_place.h"
#include "../data/sdffile.h"
#include "../data/worldchunk.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../misc/fns_100d.h"
#include "../util/access.h"
#include "../util/util.h"
#include "bits_of.h"
#include "model_radius.h"
#include "hudobj_hide.h"
#include "../debug/mono_clear.h"
#include "obj_build.h"
#include "hud_shake.h"
#include "../hud/pane_draw.h"
#include "node_clear.h"
#include "node_set_2.h"
#include "node_set_3.h"
#include "../menu/menu_set.h"
#include "../hud/ai_choose.h"
#include "../files/ptrarray_create.h"
#include "cache_release.h"
#include "wtb_read.h"
#include "wtb_set_2.h"
#include "str_compare.h"
#include "../hud/cache_load.h"
#include "keyboard_flush.h"
#include "../data/worldconst.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "../files/cache_release.h"
#include "../files/lang_key.h"
#include "../gear/gear_reset_2.h"
#include "../gear/model_add_2.h"
#include "../gear/model_pair.h"
#include "../gear/model_radius.h"
#include "../gear/model_set_3.h"
#include "../gear/wtb_read_2.h"
#include "../gear/wtb_set_2.h"
#include "../util/mat_from.h"
#include "cell_file.h"
#include "node_add.h"
#include "node_index.h"
#include "slot_add.h"
#include "world_add.h"
static const char g_typeSdfB[4] = "SDF";  /* "SDF" (was 0x101524f8) */
static const char g_textWorldSdfNumB[4] = "%u";  /* "%u" (was 0x101524f4) */
static const char g_textWorldSdfNumA[4] = "%u";  /* "%u" (was 0x101524f0) */
static const char g_textWorldChunkNum[4] = "%u";  /* "%u" (was 0x101524e0) */
static const char g_tagGridTl1mB[8] = "TL1M";  /* "TL1M" (was 0x101524d8) */
static const char g_tagGridTl1mLow[8] = "tl1m";  /* "tl1m" (was 0x101524d0) */

/* The resource loader and the error report. */
#define W14W_WTB() ((char *)FILE_EXT(FX_WTB))

/* A node for model under parent: placed by the chunk's angles and position. */
static void W14W_Node(NodePtr parent, uint32_t flags, MdlPtr model, const uint32_t *f)
{
    NodePtr node = Node_New(NPTR(parent), flags);

    Node_SetObject(node, model);
    Model_SetOwner(model, node);
    Node_SetRotation(node, f[3], f[4], f[5], 0);
    Node_SetLocalPosition(node, f[6], f[7], f[8]);
    Node_UpdateTree(node);
    Cell_FileObject(model);
}

// FUNCTION: HGSIM 0x100db78b
void __cdecl World_PlaceObject(uint8_t *chunk, uint32_t unused, uint32_t owner, int32_t add, int32_t deferred,
                          uint32_t side)
{
    const WcObj *obj = WCHUNK(chunk, const WcObj);
    /* The OBJ chunk names fit the 10-byte field +0x3a and SDF part names are 9 characters at most, so the original's
       12-byte buffer holds them. */
    char name[12];
    int32_t size = 0, sdf_size = 0, count = 0, report = obj->count, key = obj->key;
    int32_t parent = obj->parent, state = obj->kind, link, i;
    uint32_t colour = obj->colour;
    MdlPtr list[10] = {0};
    const uint8_t *wtb, *part;
    const SdfFile *sdf;
    MdlPtr model;
    NodePtr pnode;
    union {
        float f[9];
        uint32_t u[9];
    } v;
    uint32_t m[12];

    (void)unused;
    if (state < 0 || state >= 9)
        state = 4;
    if (Str_CompareN(obj->name, g_tagGridTl1mLow, 4) == 0 ||
        Str_CompareN(obj->name, g_tagGridTl1mB, 4) == 0)
        state = 8;
    wtb = ((const uint8_t *)Cache_Load((char *)obj->name, W14W_WTB(), (uint32_t *)(&size)));
    if (wtb == 0) {
        Error_System(0x38, g_textWorldChunkNum, report, 0);
        return;
    }
    for (i = 0; i < 3; i++) {
        v.f[i] = (float)obj->pos[i];
        v.f[3 + i] = (float)((double)obj->angle[i] * (double)g_worldOneOver65536);
        v.f[6 + i] = (float)obj->scale[i];
    }
    if (add != 0 && g_nodeNext != -1) {
        link = -1;
        if (parent == -2) {
            link = -2;
        } else if (parent != -1) {
            parent = World_AddOffset(parent);
            link = Node_IndexOfValue(parent);
            if (link == -1)
                Error_System(0x2d, (const char *)(0));
        }
        key = World_AddOffset(key);
        Node_AddNamed(key, obj->name, v.u[0], v.u[1], v.u[2], v.u[3], v.u[4], v.u[5], v.u[6], v.u[7],
                     v.u[8], ((u32a)g_nodeNext), link, owner, 0, (uint32_t)state, colour);
        Name_Release((const uint32_t *)(const void *)obj->name, W14W_WTB());
        return;
    }
    if (deferred != 0 && ((int32_t)g_deferredCount) < ((s32a)g_deferredLimit)) {
        int32_t at, kind;

        ((u32a *)g_deferredIds)[((int32_t)g_deferredCount)] = (uint32_t)World_AddOffset(key);
        kind = Gear_DeferredKey((uint32_t)World_AddOffset(key));
        parent = World_AddOffset(parent);
        at = Gear_DeferredKey((uint32_t)parent);
        ((u32a *)g_deferredKeys)[((int32_t)g_deferredCount)] = (uint32_t)Slot_AddRecord(
            obj->name, v.u[6], v.u[7], v.u[8], (uint32_t)at, (int)side, kind, (unsigned short)colour, 0);
        g_deferredCount += 1;
        Name_Release((const uint32_t *)(const void *)obj->name, W14W_WTB());
        return;
    }
    Wtb_SetScale(v.f[0], v.f[1], v.f[2]);
    Wtb_SetMarkMask(0);
    Str_Copy(name, obj->name);
    if ((name[0] == 'o' || name[0] == 'O') &&
        (sdf = Cache_Load(name, (char *)g_typeSdf, (uint32_t *)(&sdf_size))) != 0) {
        g_wtbKey = sdf->keys[0];
        model = Wtb_Read(wtb, &count, size, 0);
        if (name[1] == 'c' || name[1] == 'C') {
            for (i = 1; i < 10 && sdf->parts[i][0] != 0; i++) {
                Str_Copy(name, sdf->parts[i]);
                part = ((const uint8_t *)Cache_Load(name, W14W_WTB(), (uint32_t *)(&sdf_size)));
                if (part == 0) {
                    Error_System(0x38, g_textWorldSdfNumA, report, 0);
                    return;
                }
                list[i - 1] = Wtb_Read(part, &count, size, 0);
                Name_Release((const uint32_t *)name, W14W_WTB());
            }
        } else {
            for (i = 1; i < 10 && sdf->parts[i][0] != 0; i++) {
                int32_t added = 0;

                g_wtbKey = sdf->keys[i];
                Str_Copy(name, sdf->parts[i]);
                part = ((const uint8_t *)Cache_Load(name, W14W_WTB(), (uint32_t *)(&sdf_size)));
                if (part == 0) {
                    Error_System(0x38, g_textWorldSdfNumB, report, 0);
                    return;
                }
                Wtb_ReadInto(part, &added, sdf_size, 0, model);
                Name_Release((const uint32_t *)name, W14W_WTB());
            }
        }
        Name_Release((const uint32_t *)(const void *)obj->name, g_typeSdfB);
        Cache_Release((char *)obj->name, (char *)g_typeSdfC);
    } else {
        model = Wtb_Read(wtb, &count, size, 0);
    }
    if (model != 0) {
        model->flags2 = (uint16_t)colour;
        if (state >= 0 && state < 9) {
            Obj_SetCellState(model, state);
        } else {
            Obj_SetCellState(model, 4);
            Error_System(0x37, (const char *)(0));
        }
        Model_AddPair(World_AddOffset(key), model);
        if (parent == -2) {
            Mat_FromAngles((float *)m, v.u[3], v.u[4], v.u[5], v.u[6], v.u[7], v.u[8]);
            Obj_Transform(model, (const float *)(void *)m);
            Cell_FileObject(model);
            if (model->at034.s32 == 5)
                Obj_BuildModelBox(model);
            else if (model->at034.s32 == 8)
                Obj_BuildGrid(model);
        } else {
            MdlPtr at;

            pnode = 0;
            parent = World_AddOffset(parent);
            at = Model_PairFind((uint32_t)parent);
            if (at != 0)
                pnode = Model_Owner(at);
            W14W_Node(pnode, 10, model, v.u);
            for (i = 0; i < 10 && list[i] != 0; i++)
                W14W_Node(pnode, 0x14, list[i], v.u);
        }
    }
    Name_Release((const uint32_t *)(const void *)obj->name, W14W_WTB());
}
