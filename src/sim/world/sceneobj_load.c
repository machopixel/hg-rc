#include "sceneobj_load.h"
#include "../data/sdffile.h"
#include "../data/targetrecord.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/sceneobject.h"
#include "../hud/ai_choose.h"
#include "cache_release.h"
#include "../util/access.h"
#include "../util/util.h"
#include "bits_of.h"
#include "world_interp.h"
#include "../view/mat3x4_invert.h"
#include "../gear/model_point.h"
#include "model_level.h"
#include "model_radius.h"
#include "hudobj_hide.h"
#include "debris_find.h"
#include "collide_nearest.h"
#include "obj_build.h"
#include "../files/mem_move30.h"
#include "../gear/obj_tree.h"
#include "../hud/pane_draw.h"
#include "../fx/node_set.h"
#include "node_set.h"
#include "node_set_2.h"
#include "node_set_3.h"
#include "../misc/fns_100d.h"
#include "wtb_read.h"
#include "wtb_set_2.h"
#include "str_compare.h"
#include "../files/crt_str.h"
#include "../hud/cache_load.h"
#include "keyboard_flush.h"
#include "../data/collide.h"
#include "../data/wtb.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../data/tables9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "../files/cache_release.h"
#include "../files/lang_key.h"
#include "../fx/debris_find.h"
#include "../gear/gear_reset_2.h"
#include "../gear/model_level.h"
#include "../gear/model_radius.h"
#include "../gear/model_set_3.h"
#include "../gear/wtb_read_2.h"
#include "../gear/wtb_set_2.h"
#include "../util/math_atan.h"
#include "../util/mem_move30.h"
#include "cell_file.h"
static const char g_strSDFB[4] = "SDF";  /* SDF (was 0x1015085c) */
static const char g_strFmtUB[4] = "%u";  /* %u (was 0x10150858) */
static const char g_strFmtU[4] = "%u";  /* %u (was 0x10150854) */
static const char g_strBOLDB[8] = "BOLD";  /* BOLD (was 0x1015086c) */
static const char g_strBOLD[8] = "BOLD";  /* BOLD (was 0x10150864) */
static const float g_renderZeroH = 0.0f;  /* (was 0x1012bac0) */
static const float g_renderMinus90 = -90.0f;  /* (was 0x1012bac8) */
static const float g_render90E = 90.0f;  /* (was 0x1012bac4) */

/* The resource loader and the error report. */
#define W14M_WTB() ((char *)FILE_EXT(FX_WTB))

/* The entry's matrix under the scene, its ground height and (for a BOLD object) its turn to the sun. */
static void W14M_Place(SObjPtr e, int32_t scene, float *m, const void *bold)
{
    float r[12];

    Mat3x4_Multiply(g_nodeRecords[scene].matrix, (const float *)(SOADDR(e, at054)), m);
    if (!(m[10] >= g_renderZeroH))
        m[10] = (float)Cell_TestPoint(m[9], m[10], m[11]);
    if (Crt_StrStr(e->name, ((const char *)(bold))) != 0) {
        float a = (float)((double)g_render90E - (double)Math_AtanTable(g_collide.best[1].f, g_collide.best[2].f));
        float c = (float)((double)Math_AtanTable(g_collide.best[1].f, g_collide.best[0].f) + (double)g_renderMinus90);
        union {
            float f;
            uint32_t u;
        } tx, ty, tz;

        tx.f = m[9];
        ty.f = m[10];
        tz.f = m[11];
        Mat3_FromAngles(r, a, e->at040.f32, c, tx.u, ty.u, tz.u, 2);
        Mem_Move30(r, m);
    }
}

/* The node's place from the entry: angles +0x3c..+0x44 and position +0x48..+0x50 (the height raised to the ground). */
static void W14M_Node(SObjPtr e, NodePtr node)
{
    Node_SetRotation(node, e->at03c, e->at040.u32, e->at044, 0);
    if (!(e->at04c.f32 >= g_renderZeroH))
        e->at04c.f32 = (float)Cell_TestPoint(e->at048.f32, e->at04c.f32, e->at050.f32);
    Node_SetLocalPosition(node, e->at048.u32, e->at04c.u32, e->at050.u32);
    Node_Update(node);
}

// FUNCTION: HGSIM 0x100b48de
uint32_t __cdecl SceneObj_LoadModel(int32_t index, int32_t scene)
{
    SObjPtr e = SOBJ_AT(index);
    /* The names are archive names (8 characters at most) and SDF sub-model names (9 at most),
     * so the original's 16-byte buffer holds them. */
    char name[16];
    int32_t size = 0, count = 0, sdf_size = 0, parts = 0;
    MdlPtr list[10] = {0};
    const uint8_t *wtb, *part;
    const SdfFile *sdf;
    NodePtr parent;
    uint32_t i;
    int32_t kind, trigger;
    float m[12];

    if ((e->flags & 0x800) != 0 || e->name[0] == 0)
        return 0;
    trigger = e->recordIndex.s32;
    if (trigger != -1 && (TGT_AT(trigger)->flags.u16 & 0x8000) != 0 && Debris_IsFull() != 0)
        return 0;
    if (e->object != 0 && (Model_LevelOf(e->object) & 0x400) == 0)
        return 1;
    wtb = ((const uint8_t *)Cache_Load(e->name, W14M_WTB(), (uint32_t *)(&size)));
    if (wtb == 0)
        return 0;
    Wtb_SetScale(e->at030.f32, e->at034.f32, e->at038.f32);
    Wtb_SetMarkMask(e->flags & 0x1ff);
    parent = 0;
    if (e->parentIndex.s32 > -1)
        parent = (SOBJ_AT(e->parentIndex.s32))->node;
    if (e->recordIndex.s32 != -1) {
        g_modelOwner.set = 1;
        g_modelOwner.kind = 0x200;
        g_modelOwner.key = e->recordIndex.u32;
    }
    Str_Copy(name, e->name);
    if (name[0] == 'o' || name[0] == 'O') {
        sdf = Cache_Load(name, (g_strSDF), (uint32_t *)(&sdf_size));
        if (sdf == 0) {
            e->object = Wtb_Read(wtb, &count, size, parent);
        } else {
            g_wtbKey = sdf->keys[0];
            e->object = Wtb_Read(wtb, &count, size, parent);
            if (name[1] == 'c' || name[1] == 'C') {
                for (i = 1; i < 10; i++) {
                    count = 0;
                    if (sdf->parts[i][0] == 0)
                        break;
                    Str_Copy(name, sdf->parts[i]);
                    part = ((const uint8_t *)Cache_Load(name, W14M_WTB(), (uint32_t *)(&sdf_size)));
                    if (part == 0) {
                        Error_System(0x38, (g_strFmtU), name, 0);
                    } else {
                        list[i - 1] = Wtb_Read(part, &count, sdf_size, 0);
                        parts++;
                    }
                    Name_Release((const uint32_t *)name, W14M_WTB());
                }
            } else {
                for (i = 1; i < 10; i++) {
                    int32_t added = 0;

                    if (sdf->parts[i][0] == 0)
                        break;
                    g_wtbKey = sdf->keys[i];
                    Str_Copy(name, sdf->parts[i]);
                    part = ((const uint8_t *)Cache_Load(name, W14M_WTB(), (uint32_t *)(&sdf_size)));
                    if (part == 0)
                        Error_System(0x38, (g_strFmtUB), name, 0);
                    else
                        Wtb_ReadInto(part, &added, sdf_size, parent, e->object);
                    Name_Release((const uint32_t *)name, W14M_WTB());
                }
            }
            Name_Release((const uint32_t *)e, (g_strSDFB));
            Cache_Release(e->name, (g_strSDFC));
        }
    } else {
        e->object = Wtb_Read(wtb, &count, size, parent);
    }
    (void)parts;
    g_modelOwner.set = 0;
    Name_Release((const uint32_t *)e, W14M_WTB());
    if (e->object == 0)
        return 0;
    kind = (int32_t)(e->flags & 0xf000) >> 12;
    if (e->parentIndex.s32 == -2) {
        W14M_Place(e, scene, m, (const void *)g_strBOLD);
        Obj_Transform(e->object, m);
        e->node = 0;
        Model_SetFlags2(e->object, (unsigned short)e->at01c);
        if ((e->flags & 0x400) != 0)
            Model_SetLevel(e->object, (int16_t)e->recordIndex.u16);
        else
            Model_SetLevel(e->object, (int16_t)index);
        Obj_SetCellState(e->object, kind);
        Cell_FileObject(e->object);
    } else {
        if (e->node == 0)
            return 0;
        Node_SetObject(e->node, e->object);
        Model_SetOwner(e->object, e->node);
        Cell_FileObject(e->object);
        if (e->parentIndex.s32 == -1) {
            W14M_Place(e, scene, m, (const void *)g_strBOLDB);
            Node_SetWorld(e->node, m);
            Node_Update(e->node);
        } else {
            for (i = 0; i < 10 && list[i] != 0; i++) {
                NodePtr node = Node_New(NPTR(parent), 0x14);

                Node_SetObject(node, list[i]);
                Model_SetOwner(list[i], node);
                W14M_Node(e, node);
                Cell_FileObject(list[i]);
                Obj_SetCellState(list[i], (int32_t)g_modelLayer);
                Model_SetFlags2(list[i], 0x50);
                Node_SetFlagsTree(node, (int)e->at01c);
                Node_SetKeyTree(node, e->recordIndex.u32);
            }
            W14M_Node(e, e->node);
        }
        if ((e->flags & 0x400) != 0) {
            Node_SetFlagsTree(e->node, (int)e->at01c);
            Node_SetKeyTree(e->node, e->recordIndex.u32);
        } else {
            Model_SetFlags2(e->object, (unsigned short)e->at01c);
            Model_SetLevel(e->object, (int16_t)index);
        }
        Node_SetStateTree(e->node, kind);
    }
    if (kind == 5)
        Obj_BuildModelBox(e->object);
    else if (kind == 8)
        Obj_BuildGrid(e->object);
    return 1;
}
