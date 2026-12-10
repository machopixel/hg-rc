#include <string.h>
#include "../data/resstream.h"
#include "../data/design.h"
#include "../data/gameconfig.h"
#include "../data/modelobject.h"
#include "../data/sceneobject.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/worldchunk.h"
#include "wc_reader.h"
#include "world_read.h"
#include "../misc/fns_100d.h"
#include "../util/access.h"
#include "../util/util.h"
#include "bits_of.h"
#include "model_get.h"
#include "../gear/sound_play.h"
#include "../ai/anim_step.h"
#include "../gear/anim_parse.h"
#include "../ai/unit_anim.h"
#include "world_interp.h"
#include "../ai/group_pick.h"
#include "../ai/radio_expire.h"
#include "obj_floor.h"
#include "obj_bounds.h"
#include "collide_segment.h"
#include "../weapon/shot_add.h"
#include "../misc/fns.h"
#include "../misc/plugin_load.h"
#include "../net/net_process.h"
#include "../debug/frame_render.h"
#include "../gear/anim_pick.h"
#include "../gear/animplayer_reset.h"
#include "../gear/animplayer_add.h"
#include "../gfx/resource_load.h"
#include "../gear/gear_build.h"
#include "../gear/gear_defer.h"
#include "light_free.h"
#include "../ai/group_profile.h"
#include "../menu/input_key.h"
#include "../gear/pilot_unpack.h"
#include "../ai/gear_apply.h"
#include "../hud/hud_draw_8.h"
#include "../weapon/damage_part.h"
#include "../hud/hud_restore.h"
#include "../menu/objective_add.h"
#include "../gear/obj_tree.h"
#include "../hud/fx_draw.h"
#include "node_turn.h"
#include "../gear/model_push.h"
#include "sceneobj_load.h"
#include "../ai/array_clear.h"
#include "sceneobj_reset.h"
#include "../files/array_insert.h"
#include "sceneobj_list.h"
#include "sceneobj_hide.h"
#include "../input/input_set.h"
#include "../crt/crt_to.h"
#include "sceneobj_frame.h"
#include "../core/timer_remove.h"
#include "world_place.h"
#include "../fx/emitter_set.h"
#include "../ai/group_add.h"
#include "../misc/plane_from.h"
#include "node_free.h"
#include "../ai/group_set_2.h"
#include "../fx/fx_move.h"
#include "../weapon/weapon_check.h"
#include "../fx/palette_load.h"
#include "../misc/gamething_next.h"
#include <stdint.h>
#include "str_compare.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../crt/crt_str_2.h"
#include "cache_dump.h"
#include "../gear/group_renumber.h"
#include "../gear/input_reload.h"
#include "cell_for.h"
#include "node_world.h"
#include "node_set_2.h"
#include "node_set.h"
#include "sceneobj_all.h"
#include "../debug/fns.h"
#include "../hud/ai_choose.h"
#include "../render/render_clip_3.h"
#include "../view/mat3x4_invert.h"
#include "../hud/cache_load.h"
#include "keyboard_flush.h"
#include "../data/groups.h"
#include "../data/collide.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/wtb.h"
#include "../data/hud.h"
#include "../data/views.h"
#include "../data/netgame.h"
#include "../data/pool.h"
#include "../data/worldconst.h"
#include "../data/world.h"
#include "../data/readout.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/gearkinds.h"
#include "../data/records10.h"
#include "../ai/group_renumber.h"
#include "../ai/group_set_3.h"
#include "../ai/target_update.h"
#include "../ai/unit_set_2.h"
#include "../crt/str_compare.h"
#include "../debug/debug_log.h"
#include "../debug/error_system.h"
#include "../files/lang_key.h"
#include "../files/res_free.h"
#include "../files/res_stream.h"
#include "../files/resource_load_2.h"
#include "../gear/gear_apply.h"
#include "../gear/gear_load.h"
#include "../gear/model_pair.h"
#include "../gear/model_pop.h"
#include "../gear/model_pop_2.h"
#include "../gear/model_set_3.h"
#include "../gear/wtb_set_3.h"
#include "../input/input_reload.h"
#include "../menu/screen_load.h"
#include "../mission/mission_set.h"
#include "../mission/namegroup_ensure.h"
#include "../mission/objective_add.h"
#include "../mission/objective_idle.h"
#include "../render/light_free.h"
#include "../render/light_set_3.h"
#include "../render/texture_set_4.h"
#include "../sound/radio_expire.h"
#include "../util/vec_normalise_2.h"
#include "fields.h"
#include "look_load.h"
#include "node_index.h"
#include "node_set_7.h"
#include "obj_tree_2.h"
#include "part_attach.h"
#include "slot_claim.h"
#include "world_add.h"
#include "world_read_2.h"
#include "world_widen.h"
#include "../files/res_parse.h"
#include "../gear/model_transform.h"
static const char g_typeSdfE[4] = "SDF";  /* "SDF" (was 0x10152544) */
static const char g_textWorldTrack[4] = "$";  /* "$" (was 0x10152538) */
static const float g_worldOneOver65536B = 1.52587891e-05f;  /* (was 0x1012bda8) */
static const float g_worldHundred = 100.0f;  /* (was 0x1012bdb8) */
static const double g_world65536 = 65536.0;  /* (was 0x1012bdb0) */
static const float g_world0Point0296 = 0.0296f;  /* (was 0x1012bdac) */


/* The resource loader and the error report. */
#define W15_LOAD ((uint8_t *(__cdecl *)(const void *, const char *, int32_t *))Cache_Load)
#define W15_REPORT(code) Error_System((code), (const char *)(0))
/* The thunk of this function, the visitor INCL hands NameRecord_Build (as the original does). */
#define W15_GEAR() g_worldLoad.gear


/* The locals of one call that outlive a chunk. */
typedef struct W15State {
    ResStream *file;
    uint32_t ok;          /* [ebp-4] */
    uint32_t track;       /* [ebp-0x10], 0x1007950a of the current name */
    uint32_t track0;      /* [ebp-8] */
    const char *name;     /* [ebp-0x1c] */
    const char *name0;    /* [ebp-0x18] */
    uint32_t order;       /* [ebp-0x24], set by AFFL */
    UnitPtr gp;           /* [ebp-0xcc], the GP case's unit record (unset in the original) */
} W15State;

static float W15_F(uint32_t bits)
{
    float f;

    memcpy(&f, &bits, 4);
    return f;
}

static uint32_t W15_B(float f)
{
    uint32_t bits;

    memcpy(&bits, &f, 4);
    return bits;
}

/* a - b of two floats at the original's 53-bit x87 precision, stored as a float. */
static float W15_Sub(uint32_t a, uint32_t b)
{
    return (float)((double)W15_F(a) - (double)W15_F(b));
}

/* The gear type d (an entry of g_gearKinds) as gear number [0x1015dc64]: shared by GP and GPS. */
static UnitPtr W15_NewGear(const void *d)
{
    UnitPtr gear;

    Unit_AllocRecord(g_unitCount, ((const GearKind *)d)->init);
    gear = PTRTAB(((u32a)g_unitCount));
    if (gear == 0)
        W15_REPORT(0xd);
    else if (gear->gearRec == 0)
        W15_REPORT(0xe);
    gear->kind.u32 = (uint32_t)((const GearKind *)d)->kind;
    gear->at030 = ((const GearKind *)d)->method30.id;
    gear->at034 = ((const GearKind *)d)->method34.id;
    gear->at038 = ((const GearKind *)d)->method38.id;
    gear->at044 = ((const GearKind *)d)->method44.id;
    gear->at020.u32 = g_worldLoad.gearWord;
    gear->at024 = 0xffffffffu;
    if (((u32a)g_unitCount) == g_playerSelf) {
        gear->driver.u32 = 0;
        gear->at03c = ((const GearKind *)d)->method3c.id;
        gear->at040 = ((const GearKind *)d)->method40.id;
    } else {
        gear->at03c = 0;
        gear->at040 = 0;
    }
    gear->number.u32 = ((u32a)g_unitCount);
    g_unitCount = (int32_t)(u32a)((u32a)g_unitCount + (1));
    g_worldLoad.gear = gear;
    return gear;
}

/* The entry of g_gearKinds for kind (11 entries; report 0x30 and entry 0 when none matches). */
static const GearKind *W15_GearType(int32_t kind)
{
    int32_t i, found = -1;

    for (i = 0; i <= 10; i++) {
        if (kind == g_gearKinds[i].kind) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        W15_REPORT(0x30);
        found = 0;
    }
    return &g_gearKinds[found];
}

static void W15_Plnt(const WcPlnt *c)
{
    int32_t v = (GAMECFG->gravity != 0 && g_netActive != 0) ? GAMECFG->gravity : c->gravity;

    g_gravity = (float)((double)v * (double)g_worldOneOver65536B * (double)g_world0Point0296);
    g_yearDays = (int32_t)(u32a)(c->yearDays);
    g_dayLength = (int32_t)(u32a)(c->dayLength);
    if (((u32a)g_dayLength) == 0)
        g_dayLength = (int32_t)(u32a)(1);
    if (GAMECFG->temperature != 0 && g_netActive != 0)
        g_temperature = (int32_t)(u32a)(GAMECFG->temperature);
    else
        g_temperature = (int32_t)(u32a)(c->temperature);
    g_dayKeyHold = c->noDayKey == 0;
    g_collide.shadeByLevel = c->shadeByLevel;
    g_effectCameraOn = c->noEffectCamera == 0;
    g_renderOptions.skyOn = c->noSky == 0;
    g_renderOptions.groundOn = c->noGround == 0;
    if (c->heightLimit > 0)
        g_moveHeightLimit = (float)c->heightLimit;
    if (c->depthFar != 0 || c->depthOffset != 0) {
        g_depthFar = (int32_t)(u32a)(c->depthFar);
        g_depthOffset = c->depthOffset;
    }
    if (c->slopeLimit > 0)
        g_moveSlopeLimit = (float)((double)c->slopeLimit * (double)g_worldOneOver65536B);
}

static void W15_Palg(uint8_t *c)
{
    int32_t n = 0, i;
    uint8_t *p = c + 8;

    if (g_renderOptions.lightLevel != 0) {
        /* the original names every slot of the first three rows with the last row (+0x138) */
        for (i = 0; i < 3; i++) {
            Screen_LoadSlotImage((const char *)c + 0x138, n);
            Screen_LoadSlotImage((const char *)c + 0x138, n + 1);
            Screen_LoadSlotImage((const char *)c + 0x138, n + 2);
            Screen_LoadSlotImage((const char *)c + 0x138, n + 3);
            n += 4;
            p += 0x40;
        }
        Screen_LoadSlotImage((const char *)p, n);
        Screen_LoadSlotImage((const char *)p + 0x10, n + 1);
        Screen_LoadSlotImage((const char *)p + 0x20, n + 2);
        Screen_LoadSlotImage((const char *)p + 0x30, n + 3);
    } else {
        for (i = 0; i < 4; i++) {
            Screen_LoadSlotImage((const char *)p, n);
            Screen_LoadSlotImage((const char *)p + 0x10, n + 1);
            Screen_LoadSlotImage((const char *)p + 0x20, n + 2);
            Screen_LoadSlotImage((const char *)p + 0x30, n + 3);
            n += 4;
            p += 0x40;
        }
    }
    Screen_LoadSlotImage((const char *)c + 0x108, 0x10);
    Screen_LoadSlotImage((const char *)c + 0x118, 0x11);
    Screen_LoadSlotImage((const char *)c + 0x128, 0x12);
    Screen_LoadSlotImage((const char *)c + 0x138, 0x13);
}

static void W15_Lite(const WcLite *c)
{
    g_mainCamera.light[0] = (float)c->light[0];
    g_mainCamera.light[1] = (float)c->light[1];
    g_mainCamera.light[2] = (float)c->light[2];
    if ((uint32_t)c->light[0] == 999999 && (uint32_t)c->light[1] == 999999 && (uint32_t)c->light[2] == 999999) {
        g_lightsOn = 0;
    } else if ((uint32_t)c->light[0] == 0xd9038 && (uint32_t)c->light[1] == 0xd9038 && (uint32_t)c->light[2] == 0xd9038) {
        g_lightsOn = 0;
        g_lightAlways = 1;
    }
    g_mainCamera.lightOn = c->lightOn;
    g_camera->ambient = c->cameraWord;
    g_renderOptions.lightFalloff = c->falloff;
    if ((int32_t)g_renderOptions.lightFalloff > 0)
        g_renderOptions.effectsHold = 1;
    if ((int16_t)g_mainCamera.lightOn != 0)
        Vec_Normalise(&g_mainCamera.light[0], &g_mainCamera.light[1], &g_mainCamera.light[2]);
}

/* one VWSP view rect from the chunk reader: the five dwords, the 0xc unused bytes skipped; 0 when the chunk ran out */
static int Wc_ReadViewRect(WcReader *r, WcViewRect *out)
{
    out->slot = Wc_I32(r);
    out->x = Wc_U32(r);
    out->y = Wc_U32(r);
    out->width = Wc_U32(r);
    out->height = Wc_U32(r);
    Wc_Skip(r, WC_VIEW_RECT_FILE_SIZE - 0x14);
    return r->ok;
}

/* VWSP (a 1.2 bug fixed: 1.2 read the dword +0x8 as the records' address, 0x100c18e3 /
   0x100c1936): the records after the 8-byte header, through a reader that stops at the chunk's and the file's end.
   Otherwise as 1.2: (size - 8) >> 5 records, more than 8 reports 0x27; a slot outside 0..8 reports 0x27 and the next
   record is read; a record cut short reports 0x27 and ends the chunk. */
static void W15_Vwsp(WcReader *r)
{
    WcViewRect v;
    uint32_t n, i;

    Wc_Skip(r, 4);                                  /* the tag */
    n = (Wc_U32(r) - 8) >> 5;                       /* the size word */
    if (!r->ok || n > 8) {
        W15_REPORT(0x27);
        return;
    }
    for (i = 0; i < n; i++) {
        if (!Wc_ReadViewRect(r, &v)) {
            W15_REPORT(0x27);
            return;
        }
        if (v.slot <= 8 && v.slot >= 0) {
            g_viewRects[v.slot].left = v.x;
            g_viewRects[v.slot].top = v.y;
            g_viewRects[v.slot].right = v.x + v.width - 1;
            g_viewRects[v.slot].bottom = v.y + v.height - 1;
        } else {
            W15_REPORT(0x27);
        }
    }
}

static void W15_Vwst(const WcVwst *c)
{
    g_mainCamera.x = (float)c->x;
    g_mainCamera.y = (float)c->y;
    g_mainCamera.z = (float)c->z;
    g_mainCamera.rot[0] = (float)((double)c->rot[0] * (double)g_worldOneOver65536B);
    g_mainCamera.rot[1] = (float)((double)c->rot[1] * (double)g_worldOneOver65536B);
    g_mainCamera.rot[2] = (float)((double)c->rot[2] * (double)g_worldOneOver65536B);
    g_mainCamera.fov.f32 = (float)((double)c->rot[3] * (double)g_worldOneOver65536B);
}

static void W15_Scrg(const WcKey *c)
{
    int key = World_AddOffset(c->key);
    MdlPtr obj = Model_PairFind((uint32_t)key);
    NodePtr node;

    if (obj == 0) {
        int idx = Node_IndexOfValue(key);

        if (idx != -1 && SceneObj_LoadModel(idx, (int32_t)(SOBJ_AT(idx))->value) != 0)
            obj = SceneObj_Object(idx);
    }
    if (obj != 0 && (node = Model_Owner(obj)) != 0)
        Follower_Place((void *)(uintptr_t)node);
    else
        W15_REPORT(0x2e);
}

static void W15_Gp(W15State *s, const WcKey *c)
{
    int32_t key = c->key, kind = c->value;
    MdlPtr obj;
    const GearKind *d;
    NodePtr node;

    key = World_AddOffset(key);
    if (kind < 0 || kind > 10) {
        W15_REPORT(0x30);
        return;
    }
    obj = Model_PairFind((uint32_t)key);
    if (obj == 0) {
        g_worldLoad.gear = 0;
        /* the original stores through its unset gear pointer here; C starts it as 0 and then stores nothing */
        if (s->gp != 0)
            s->gp->node = 0;
        return;
    }
    node = Model_Owner(obj);
    if (node == 0)
        return;
    d = W15_GearType(kind);
    s->gp = W15_NewGear(d);
    s->gp->node = NPTR(node);
    s->gp->at04c = NPTR(node);
    Slot_ClaimFree(s->gp);
    Slot_AllocBlocks(s->gp);
}

/* PITF / VPTF: a nested file named by the chunk, read with this function (report `missing` when it does not open). */
static void W15_Nested(W15State *s, const WcName *c, uint32_t missing)
{
    union { uint8_t b[0x40]; ResKey k; } key;     /* a ResKey; the name may run on into the buffer (0x40) */
    ResStream rec;
    ResStream *f;

    if (g_worldLoad.gear == 0 || (W15_GEAR())->driver.u32 != 0)
        return;
    key.k.id = (int16_t)c->key;
    Str_Copy(key.k.name, WC_TEXT(c));
    f = Res_ParseEntry(key.b, &rec);
    if (f == 0) {
        W15_REPORT(missing);
        return;
    }
    s->ok &= World_ReadFile(f);
    Res_FreeData(f);
}

static void W15_Mgdf(const uint8_t *c)
{
    GearPtr u;

    if (g_worldLoad.gear == 0)
        return;
    u = (W15_GEAR())->gearRec;
    Resource_LoadFloats((const int16_t *)(c + 8), (float *)(GADDR(u, speedLimit)), (float *)(GADDR(u, at524[0])), (float *)(GADDR(u, at524[1])),
                 (float *)(GADDR(u, at524[2])), (float *)(GADDR(u, at524[3])), (float *)(GADDR(u, at534)), (float *)(GADDR(u, radius)));
    u->savedSpeed.u32 = u->speedLimit.u32;
}

static void W15_Gt(W15State *s, const WcGt *c)
{
    int32_t neg = c->count, idx, k0, k1, a, b;
    uint32_t flags = World_WidenFlags(c->flags);
    TargetRecord *r;

    idx = GameThing_NextIndex();
    if (idx == -1)
        return;
    r = TGT_AT((uint32_t)idx);
    r->flags.u16 = c->thingFlags;
    r->at002 = 0;
    if (neg < 0) {
        neg = -neg;
        if ((neg & 1) != 0)
            r->at002 |= 1;
        else
            r->at002 |= 2;
    }
    r->hits.u32 = neg == 32000 ? 0 : (uint32_t)neg;
    r->order = s->order;
    Str_CopyN(r->name, c->name, 0x16);
    r->name[0x15] = 0;
    Str_CopyN(r->label, c->label, 0x16);
    r->label[0x15] = 0;
    k0 = c->key0;
    k1 = c->key1;
    a = -1;
    if (k0 != -1) {
        k0 = World_AddOffset(k0);
        a = Node_IndexOfValue(k0);
        if (a == -1)
            a = SceneObj_Add((uint32_t)k0);
        b = -1;
        if (k1 != -1) {
            k1 = World_AddOffset(k1);
            b = Node_IndexOfValue(k1);
            if (b == -1)
                b = SceneObj_Add((uint32_t)k1);
        }
        if (a != -1) {
            int32_t size = 0;
            uint8_t *res;

            SceneObj_Hide(a, b, idx);
            res = W15_LOAD(SOBJ_AT(a), g_typeSdfD, &size);
            if (res != 0) {
                const uint8_t *p = res + 0x1d4;

                r->at044 = U32(p, 8) != 0 ? U32(p, 8) : 0;
                if (U32(p, 0xc) != 0 && r->hits.u32 == 0)
                    r->at048 = U32(p, 0xc);
                else
                    r->at048 = r->hits.u32;
                if (r->hits.u32 == 0 && neg != 32000)
                    r->hits.u32 = r->at044 + r->at048;
                Name_Release((const uint32_t *)SOBJ_AT(a), g_typeSdfE);
            } else {
                r->at044 = 0;
                r->at048 = (uint32_t)neg;
            }
        }
        if (neg == 32000) {
            r->at044 = 0;
            r->at048 = 0;
            r->hits.u32 = 0;
        }
    }
    r->object.u32 = (uint32_t)a;
    if (s->track != 0)
        Objective_AddIds(s->name, flags, ((uint32_t)idx & 0xff) | 0x400);
}

/* A shot slot of g_shots ([0x1017e818] the next one) for the object key. */
static void W15_ShotSlot(int32_t key, uint32_t value)
{
    MdlPtr obj;
    NodePtr node;

    if (((int32_t)g_worldLoad.shotSlotNext) >= 0x200 || ((int32_t)g_worldLoad.shotSlotNext) <= -1)
        return;
    key = World_AddOffset(key);
    if (g_shots[g_worldLoad.shotSlotNext].node == 0 && (obj = Model_PairFind((uint32_t)key)) != 0 &&
        (node = Model_Owner(obj)) != 0) {
        g_shots[g_worldLoad.shotSlotNext].kind.u = value;
        g_shots[g_worldLoad.shotSlotNext].node = node;
        g_shots[g_worldLoad.shotSlotNext].value4c.u = 0;
        Node_UnlinkTree(NPTR(node));
        Node_UnlinkCellsTree(NPTR(node));
        Node_SetFlagsTree(NPTR(node), 0x400);
    }
    g_worldLoad.shotSlotNext += 1;
}

/* An explosion slot of g_effectSlots ([0x1017e81c] the next one) for the object key. */
static void W15_BlastSlot(int32_t key, int32_t count, int32_t kind, int32_t fallback)
{
    EffectSlot *e;
    MdlPtr obj;
    NodePtr node;

    if (((int32_t)g_worldLoad.effectSlotNext) < 0 || ((int32_t)g_worldLoad.effectSlotNext) >= 0x100)
        return;
    if (kind < 0 || kind >= 0x4d)
        kind = fallback;
    e = &g_effectSlots[g_worldLoad.effectSlotNext];
    if (e->object == 0) {
        if (key != -1) {
            key = World_AddOffset(key);
            obj = Model_PairFind((uint32_t)key);
            if (obj != 0 && (node = Model_Owner(obj)) != 0) {
                e->object = node;
                Node_UnlinkTree(NPTR(node));
                Node_UnlinkCellsTree(NPTR(node));
                Node_SetFlagsTree(NPTR(node), 0x20);
                e->markIndex = (uint32_t)count;
                if (count > 0)
                    Texture_SetMode((short)(uint16_t)e->markIndex, 2);
            }
        }
        e->code = (uint32_t)kind;
        e->active = 0;
    }
    g_worldLoad.effectSlotNext += 1;
}

/* An OBJ chunk image for World_PlaceObject, as HGBT / HGXP build it on the stack. The original never writes +0..+7, the
 * dword +0x34 (the colour World_PlaceObject reads) or the bytes after the name; C has them 0. */
static void W15_PoolRecord(WcObj *rec, const WcPool *p)
{
    int i;

    memset(rec, 0, sizeof(*rec));
    rec->parent = -1;
    rec->kind = p->kind;
    for (i = 0; i < 3; i++) {
        rec->pos[i] = p->pos[i];
        rec->angle[i] = (int32_t)((double)p->angle[i] / g_world65536);
        rec->scale[i] = p->scale[i];
    }
    rec->flags = p->flags;
}

static void W15_Hgbt(uint8_t *c)
{
    WcObj rec;
    int32_t n, i, key;
    const WcHgbt *h = WCHUNK(c, WcHgbt);

    W15_PoolRecord(&rec, &h->pool);
    n = h->count;
    rec.count = (int16_t)n;
    Str_Copy(rec.name, h->name);
    for (i = 0; i < n; i++) {
        rec.key = (int16_t)h->keys[i];
        key = rec.key;
        World_PlaceObject((uint8_t *)&rec, 0, 0, ((int32_t)g_slotCount), ((int32_t)g_worldLoad.gearKind), g_worldLoad.gearWord);
        W15_ShotSlot(key, (uint32_t)(int32_t)h->slot);
    }
}

static void W15_Hgxp(uint8_t *c)
{
    WcObj rec;
    int32_t n, i, key;
    const WcHgxp *h = WCHUNK(c, WcHgxp);

    W15_PoolRecord(&rec, &h->pool);
    n = h->count;
    rec.count = (int16_t)n;
    Str_Copy(rec.name, h->name);
    for (i = 0; i < n; i++) {
        rec.key = (int16_t)h->keys[i];
        key = rec.key;
        World_PlaceObject((uint8_t *)&rec, 0, 0, ((int32_t)g_slotCount), ((int32_t)g_worldLoad.gearKind), g_worldLoad.gearWord);
        W15_BlastSlot(key, h->blastA, h->blastB, 0x3e);
    }
}

static void W15_Navp(W15State *s, const WcNavp *c)
{
    NavPoint *e;
    float v[3];
    uint32_t flags, word;

    if (((int32_t)g_nav.count) >= 0x80 || ((int32_t)g_nav.count) == -1)
        return;
    e = &g_nav.points[g_nav.count];
    v[0] = (float)c->pos[0];
    v[1] = (float)c->pos[1];
    v[2] = (float)c->pos[2];
    Model_TransformPoint(v);
    e->pos[0] = W15_B(v[0]);
    e->pos[1] = W15_B(v[1]);
    e->pos[2] = W15_B(v[2]);
    e->state = c->state;
    e->flags = c->navFlags;
    e->group = c->group;
    e->owner = (uint32_t)(int32_t)c->owner;
    e->value14 = W15_B((float)((double)c->value * (double)g_worldOneOver65536B));
    e->radius = (float)((double)c->radius * (double)g_worldHundred);
    e->node = 0;
    Str_CopyN(e->name, c->name, 0x15);
    e->name[0x15] = 0;
    flags = World_WidenFlags(c->flags);
    word = (uint32_t)(uint8_t)g_nav.count | 0x100;
    g_nav.count += 1;
    if (s->track != 0)
        Objective_AddIds(s->name, flags, word);
}

static void W15_Navo(W15State *s, const WcNavo *c)
{
    uint32_t a, b, cc, flags, word;
    MdlPtr obj;
    NodePtr node;
    int32_t key, idx, found = 0;

    if (((int32_t)g_nav.count) >= 0x80 || ((int32_t)g_nav.count) == -1)
        return;
    key = World_AddOffset(c->key);
    idx = Node_IndexOfValue(key);
    if (idx != -1) {
        SceneObj_GetPosition(idx, &a, &b, &cc);
        g_nav.points[g_nav.count].pos[0] = a;
        g_nav.points[g_nav.count].pos[1] = b;
        g_nav.points[g_nav.count].pos[2] = cc;
        found = 1;
    } else if ((obj = Model_PairFind((uint32_t)key)) != 0 && (node = Model_Owner(obj)) != 0) {
        Node_WorldPoint(NPTR(node), (float *)&a, (float *)&b,
                     (float *)&cc);
        g_nav.points[g_nav.count].node = node;
        g_nav.points[g_nav.count].value14 = b;
        found = 1;
    }
    if (!found)
        return;
    g_nav.points[g_nav.count].radius = (float)c->radius;
    g_nav.points[g_nav.count].state = 1;
    g_nav.points[g_nav.count].flags = 0;
    g_nav.points[g_nav.count].owner = 0;
    flags = World_WidenFlags(c->flags);
    word = (uint32_t)(uint8_t)g_nav.count | 0x100;
    g_nav.count += 1;
    if (s->track != 0)
        Objective_AddIds(s->name, flags, word);
}

/* The task routine of a TSK chunk's kind 0..5, by name (the original reads it from its table at 0x10152468,
   entries 0x10001faf, 0x10001e2e, 0x100023fb, 0, 0x10001e74, 0x1000262b: jump stubs to these functions; kind 3 has
   none). */
static WorldTaskRt W15_TaskRoutine(int32_t kind)
{
    switch (kind) {
    case 0:
        return WorldTaskRt_Of(RT_Anim_ParseMotionRecord);
    case 1:
        return WorldTaskRt_Of(RT_Anim_ParseNumberRecord);
    case 2:
        return WorldTaskRt_Of(RT_Anim_ParseTurnRecord);
    case 4:
        return WorldTaskRt_Of(RT_Anim_ParseNameRecord);
    case 5:
        return WorldTaskRt_Of(RT_Task_FollowPath);
    default:
        return WorldTaskRt_None();
    }
}

static void W15_Tsk(WcTsk *c)
{
    int32_t kind = c->kind, key = -1, idx;
    uint32_t interval = c->interval;
    char *text = WC_TEXT(c);
    char *semi = Crt_StrChr(text, 0x3b);
    WorldTaskRt cb;

    if (semi != 0) {
        *semi = 0;
        key = Crt_AToI(text);
        key = World_AddOffset(key);
        *semi = 0x3b;
    }
    if (kind < 0 || kind >= 6) {
        W15_REPORT(0x33);
        return;
    }
    idx = Node_IndexOfValue(key);
    cb = W15_TaskRoutine(kind);
    if (idx != -1)
        SceneObj_AddTask(idx, cb, interval, text);
    else
        Timer_Add((&g_worldTimer), cb, interval, text);
}

/* POS (rotate 0) and ROT (rotate 1): the position or angles of an object's node. */
static void W15_Place(const WcPlace *c, int rotate)
{
    int32_t key = c->key;
    uint32_t x = W15_B((float)c->x), y = W15_B((float)c->y), z = W15_B((float)c->z);
    MdlPtr obj;
    NodePtr node;

    key = World_AddOffset(key);
    obj = Model_PairFind((uint32_t)key);
    if (obj == 0 || (node = Model_Owner(obj)) == 0)
        return;
    if (rotate)
        Node_SetRotation(NPTR(node), x, y, z, 0);
    else
        Node_SetLocalPosition(NPTR(node), x, y, z);
    Node_Update(NPTR(node));
}

/* The positions the GPS cases read: X1 / Y1 / Z1 of a part, X2 / Y2 / Z2 of the gear's model. */
typedef struct W15Pos {
    uint32_t x1, y1, z1, x2, y2, z2;
} W15Pos;

/* The gear's view node (gear +0x4c) from the part `part` of the model, or `fallback` when the part is missing. */
static void W15_ViewNode(UnitPtr gp, NodePtr model, char *part, NodePtr fallback)
{
    SceneNode copy;         /* a copy nothing reads, as in 1.2 */

    gp->at04c = Tree_FindByNameUpper(model, part);
    if (gp->at04c == 0) {
        gp->at04c = fallback;
    } else {
        Mem_Move(&copy, gp->at04c, sizeof(SceneNode));
        Node_SetFlagsTree(gp->at04c, 0x70);
    }
}

/* The gun part (both gun slots +0x4c0 / +0x4c4) and the eye height +0x520 from it; returns the part. */
static NodePtr W15_Gun(GearPtr u, NodePtr model, char *name)
{
    NodePtr gun = Tree_FindByNameUpper(model, name);

    if (gun == 0) {
        W15_REPORT(0x56);
    } else {
        u->at4c0 = gun;
        u->at4c4 = gun;
        Node_SetFlagsTree(gun, 0x70);
    }
    return gun;
}

static void W15_Offsets(NodePtr part, NodePtr model, W15Pos *p, GearPtr u)
{
    Node_GetPosition(part, &p->x1, &p->y1, &p->z1);
    Node_GetPosition(model, &p->x2, &p->y2, &p->z2);
    u->speedLimit.f32 = W15_Sub(p->y2, p->y1);
    u->savedSpeed.u32 = u->speedLimit.u32;
}

static void W15_Part(NodePtr part, W15Pos *p)
{
    Node_GetLocalPosition(part, &p->x1, &p->y1, &p->z1);
}

/* GPS types 3, 4 and 10. */
static void W15_GpsTank(UnitPtr gp, GearPtr u, NodePtr model, int32_t type)
{
    W15Pos p;
    NodePtr gun = W15_Gun(u, model, g_partSol);

    W15_Offsets(NPTR(gun), model, &p, u);
    u->radius.f32 = Obj_TreeRadius2(model->object);
    u->at490 = Tree_FindByNameUpper(model, g_partBarl);
    if (u->at490 == 0) {
        u->at490 = 0;
    } else {
        W15_Part(u->at490, &p);
        u->at524[2] = W15_Sub(p.x1, p.x2);
        u->at524[1] = W15_Sub(p.y1, p.y2);
        u->at524[3] = W15_Sub(p.x1, p.x2);
    }
    u->at534.u32 = 0x43b40000;
    u->at48c = Tree_FindByNameUpper(model, g_partTurt);
    if (u->at48c == 0 && type == 3)
        u->at48c = model->firstChild;
    gp->at04c = Tree_FindByNameUpper(model, g_partEye);
    if (gp->at04c == 0) {
        if (u->at490 != 0)
            gp->at04c = u->at490;
        else if (u->at48c != 0)
            gp->at04c = u->at48c;
        else
            gp->at04c = NPTR(model);
    } else {
        SceneNode copy;     /* a copy nothing reads, as in 1.2 */

        Mem_Move(&copy, gp->at04c, sizeof(SceneNode));
        Node_SetFlagsTree(gp->at04c, 0x70);
    }
    W15_Part(gp->at04c, &p);
    u->at524[0] = W15_Sub(p.y1, p.y2);
}

/* GPS types 1 and 9 (the walking gears). */
static void W15_GpsGear(UnitPtr gp, GearPtr u, NodePtr model)
{
    W15Pos p;
    NodePtr left, right;
    const uint8_t *code = BYTES(model->name);

    switch ((int8_t)code[0]) {
    case 0x44:
    case 0x64:
        g_missionHasGearD = 1;
        break;
    case 0x47:
    case 0x67:
        g_missionHasGearG = 1;
        break;
    case 0x53:
    case 0x73:
        switch ((int8_t)code[1]) {
        case 0x41:
        case 0x61:
            g_missionHasGearSA = 1;
            break;
        case 0x4e:
        case 0x6e:
            g_missionHasGearSN = 1;
            break;
        }
        break;
    }
    u->aimNode = Tree_FindByNameUpper(model, g_partDumHdhd);
    if (u->aimNode == 0)
        u->aimNode = Tree_FindByNameUpper(model, g_part1Hdhd);
    if (u->aimNode == 0)
        u->aimNode = Tree_FindByNameUpper(model, g_part2Hdhd);
    left = Tree_FindByNameUpper(model, g_partSolLlft);
    right = Tree_FindByNameUpper(model, g_partSolRlft);
    if (left == 0 || right == 0) {
        W15_REPORT(0x56);
    } else {
        u->at4c0 = NPTR(left);
        u->at4c4 = NPTR(right);
        Node_SetFlagsTree(NPTR(left), 0x70);
        Node_SetFlagsTree(NPTR(right), 0x70);
    }
    W15_Offsets(NPTR(left), model, &p, u);
    u->radius.f32 = -W15_F(p.y1);
    W15_ViewNode(gp, model, g_partEyeHdhd, model);
    W15_Part(gp->at04c, &p);
    u->at524[0] = W15_Sub(p.y1, p.y2);
    u->at490 = Tree_FindByNameUpper(model, g_partLash);
    if (u->at490 == 0)
        W15_REPORT(0x56);
    W15_Part(u->at490, &p);
    u->at524[2] = W15_Sub(p.x1, p.x2);
    u->at490 = Tree_FindByNameUpper(model, g_partDumRash);
    if (u->at490 == 0) {
        u->at490 = Tree_FindByNameUpper(model, g_partRash);
        if (u->at490 == 0)
            W15_REPORT(0x56);
    }
    W15_Part(u->at490, &p);
    u->at524[1] = W15_Sub(p.y1, p.y2);
    u->at524[3] = W15_Sub(p.x1, p.x2);
    u->at534.u32 = 0x43340000;
    u->at48c = Tree_FindByNameUpper(model, g_partDumTrso);
    if (u->at48c == 0) {
        if (Crt_StrNICmp(BYTES(model->name), (const uint8_t *)g_partSn, 2) == 0) {
            u->at48c = 0;
        } else {
            u->at48c = Tree_FindByNameUpper(model, g_partTrso);
            if (u->at48c == 0)
                W15_REPORT(0x56);
        }
    }
}

/* GPS types 5 and 8. */
static void W15_GpsCraft(UnitPtr gp, GearPtr u, NodePtr model)
{
    W15Pos p;
    NodePtr gun;

    if (Crt_StrNICmp(BYTES(model->name), (const uint8_t *)g_partV13, 3) == 0)
        g_missionHasV13 = 1;
    else if (Crt_StrNICmp(BYTES(model->name), (const uint8_t *)g_partV63, 3) == 0)
        g_missionHasV63 = 1;
    gun = W15_Gun(u, model, g_partSolB);
    W15_Offsets(NPTR(gun), model, &p, u);
    u->speedLimit.u32 = 0x457a0000;
    u->radius.f32 = Obj_TreeRadius2(model->object);
    u->speedMode = 0;
    W15_ViewNode(gp, model, g_partEyeB, model);
    W15_Part(gp->at04c, &p);
    u->at524[0] = W15_Sub(p.y1, p.y2);
    u->at48c = Tree_FindByNameUpper(model, g_partTurtB);
    u->at490 = Tree_FindByNameUpper(model, g_partBarlB);
    if (u->at490 != 0) {
        W15_Part(u->at490, &p);
        u->at524[2] = W15_Sub(p.x1, p.x2);
        u->at524[1] = W15_Sub(p.y1, p.y2);
        u->at524[3] = W15_Sub(p.x1, p.x2);
    }
    u->at534.u32 = u->at48c != 0 ? 0x43b40000 : 0;
}

/* GPS, every other type. */
static void W15_GpsOther(UnitPtr gp, GearPtr u, NodePtr model)
{
    W15Pos p;
    NodePtr gun = W15_Gun(u, model, g_partSolC);

    W15_Offsets(NPTR(gun), model, &p, u);
    u->radius.f32 = Obj_TreeRadius2(model->object);
    W15_ViewNode(gp, model, g_partEyeC, model);
    W15_Part(gp->at04c, &p);
    u->at524[0] = W15_Sub(p.y1, p.y2);
    u->at490 = 0;
    u->at534.u32 = 0;
    u->at48c = 0;
}

/* GPS: a gear from its GDF design. Returns 0 when the gear table is full (the reading stops, result 0). */
static int W15_Gps(W15State *s, WcGps *c)
{
    char design_name[0x100];
    char n1[9], n2[9];
    uint32_t state = c->state, group = c->group, lead = c->lead, flags;
    const GearKind *d;
    NodePtr model;
    DesignRecord *design;
    int32_t type, gear_index = 0;
    UnitPtr gp;
    GearPtr u;

    if (g_netActive != 0) {
        /* 1.2 (0x100c1152), network games only: a gear whose type name holds "tank" comes as infantry */
        Str_CopyN(design_name, c->name, 0x16);
        design_name[0x15] = 0;
        Crt12_StrLwr(design_name);
        if (Crt_StrStr(design_name, "tank") != 0) {
            c->at008 = 0;
            c->at00a = 0;
            Str_CopyN(c->design, "d01infnt", 8);
            Str_CopyN(c->design2, "mmb00std", 8);
            Str_CopyN(c->name, "Infantry", 0x16);
            Str_CopyN(c->name2, "GREL", 0x16);
        }
    }
    Mem_Fill(design_name, 0, sizeof(design_name));
    Str_CopyN(n1, c->design, 8);
    n1[8] = 0;
    Str_CopyN(n2, c->design2, 8);
    n2[8] = 0;
    if (group >= 0x10)
        group = 0;
    if (state == 0) {
        g_ownSide = group;
        g_worldLoad.ownGearPending = 1;
        if (g_netActive == 0)
            g_playerSelf = ((u32a)g_unitCount);
    }
    flags = World_WidenFlags(c->flags);
    Str_Copy(design_name, n1);
    design = Gear_LoadDesign(design_name);
    g_worldLoad.gearWord = 0;
    if (design == 0)
        W15_REPORT(0x55);
    g_worldLoad.gearWord = (uint32_t)(Gear_ApplyParts(design) - 1);
    if (g_unitCount >= 0x19) {
        s->ok = 0;
        return 0;
    }
    type = (int32_t)design->tail.at028;
    if (type == 2)
        type = 4;
    d = W15_GearType(type);
    gp = W15_NewGear(d);
    Slot_ClaimFree(gp);
    Slot_AllocBlocks(gp);
    model = Slot_Key((int)g_worldLoad.lastGearModel);
    g_worldLoad.lastGearModel = g_deferredCount;
    Node_Update(NPTR(model));
    gp->node = NPTR(model);
    gp->at04c = NPTR(model);
    if (g_worldLoad.gear == 0) {
        W15_REPORT(0x43);
        return 1;
    }
    gear_index = (W15_GEAR())->number.s32;
    {
        int i;

        for (i = 0; i < 8; i++)
            (*(u16a *)(UADDR(W15_GEAR(), at188) + (uint32_t)i * 2)) = c->words[i];
    }
    if (GAMECFG->damageLevel == 0)
        (W15_GEAR())->at194.u16 = 0;
    (W15_GEAR())->driver.u32 = state;
    (W15_GEAR())->flags.u16 = c->unitFlags;
    if (g_netActive != 0 && (W15_GEAR())->number.u32 != g_playerSelf)
        (W15_GEAR())->flags.u16 |= 0x4000;
    Str_CopyN((W15_GEAR())->name, c->name, 0x16);
    (W15_GEAR())->name[0x15] = 0;
    Str_CopyN((W15_GEAR())->name2, c->name2, 0x16);
    (W15_GEAR())->name2[0x15] = 0;
    if (g_netActive != 0 && (W15_GEAR())->driver.u32 == 2) {
        (W15_GEAR())->driver.u32 = 3;
        (W15_GEAR())->flags.u16 &= 0xb7ff;
        (W15_GEAR())->owner.u32 = 0xffffffffu;
    }
    if (s->track != 0)
        Objective_AddIds(s->name, flags, ((uint32_t)gear_index & 0xff) | 0x200);
    u = (W15_GEAR())->gearRec;
    switch (type) {
    case 3:
    case 4:
    case 10:
        W15_GpsTank(gp, u, NPTR(model), type);
        break;
    case 1:
    case 9:
        W15_GpsGear(gp, u, NPTR(model));
        break;
    case 5:
    case 8:
        W15_GpsCraft(gp, u, NPTR(model));
        break;
    default:
        W15_GpsOther(gp, u, NPTR(model));
        break;
    }
    if (u != 0 && Gear_BuildDesign(u, design) == 0) {
        Model_FreeRecord(design);
        design = 0;
        W15_REPORT(0x43);
        s->ok = 0;
    }
    Str_Copy(u->designName, design_name);
    if (design != 0)
        Model_FreeRecord(design);
    (W15_GEAR())->group.u32 = group;
    if (((W15_GEAR())->kind.u32 == 2 || (W15_GEAR())->kind.u32 == 8) && g_ownSide == group &&
        g_groups[group].hasExtra == 0) {
        Unit_SetSlot((unsigned)gear_index, GROUP_EXTRA_MEMBER);
        g_groups[group].members[GROUP_EXTRA_MEMBER] = (uint32_t)gear_index;
        g_groups[group].hasExtra = 1;
    } else {
        Unit_SetSlot((unsigned)gear_index, (uint32_t)g_groups[group].memberCount);
        (W15_GEAR())->at280.u32 = (W15_GEAR())->slot.u32;
        g_groups[group].members[g_groups[group].memberCount] = (uint32_t)gear_index;
        g_groups[group].memberCount += 1;
    }
    if (lead == 1)
        Group_SetLeader((int)group, gear_index);
    return 1;
}

static void W15_Mlit(const WcInts *c)
{
    uint32_t src[12];
    int32_t idx = Light_FreeOne();

    memset(src, 0, sizeof(src));
    src[0] = 1;
    src[1] = W15_B((float)c->v[0]);
    src[2] = W15_B((float)c->v[1]);
    src[3] = W15_B((float)c->v[2]);
    src[11] = W15_B((float)c->v[3]);
    Light_Set(idx, 7, src);
}

static void W15_Camo(const WcInts *c)
{
    int32_t a = c->v[0], b = c->v[1];

    if (a < 1)
        a = 0;
    else if (a >= 8)
        a = 7;
    if (b < 1)
        b = 0;
    else if (b >= 8)
        b = 7;
    g_layerMap[a] = (uint32_t)b;
}

/* One chunk. Returns 0 when the reading stops. */
static int W15_Chunk(W15State *s, uint8_t *c)
{
    uint32_t tag = WCHUNK(c, WcHead)->tag;

    if (tag == g_worldChunks.tags[3]) {
        W15_Plnt(WCHUNK(c, WcPlnt));
    } else if (tag == g_worldChunks.tags[6]) {
        g_dayLimit = (int32_t)(u32a)((uint32_t)(int32_t)WCHUNK(c, WcDays)->dayLimit);
    } else if (tag == g_worldChunks.tags[68]) {
        Str_Copy((g_readoutText), WC_TEXT(WCHUNK(c, WcHead)));
    } else if (tag == g_worldChunks.tags[59]) {
        g_mainCamera.nearRange.f32 = (float)WCHUNK(c, WcInts)->v[0];
        /* 1.2 (0x100c1152): the second value two and a half times */
        g_mainCamera.farPlane.f32 = (float)((double)WCHUNK(c, WcInts)->v[1] * 2.5);
    } else if (tag == g_worldChunks.tags[65]) {
        /* the luma table's name ([0x10a3ae80]): not kept, the table was removed (FOG.TBL) */
    } else if (tag == g_worldChunks.tags[63]) {
        Str_CopyN((g_cdTitle), WC_TEXT(WCHUNK(c, WcName)), 8);
        g_cdTitle[0x8] = 0;
        Str_Copy((g_worldTitle), WC_TEXT(WCHUNK(c, WcName)));
    } else if (tag == g_worldChunks.tags[64]) {
        if (g_worldLoad.gear != 0 && (W15_GEAR())->driver.u32 == 0)
            Str_Copy((char *)UADDR(W15_GEAR(), at098), WC_TEXT(WCHUNK(c, WcName)));
    } else if (tag == g_worldChunks.tags[61]) {
        s->order = (uint32_t)WCHUNK(c, WcInts)->v[0];
    } else if (tag == g_worldChunks.tags[5]) {
        /* TERR: nothing */
    } else if (tag == g_worldChunks.tags[10]) {
        if (g_netActive != 0 && g_gameConfig != 0)
            g_skyPhase = (int32_t)(u32a)(GAMECFG->skyPhase);
        else
            g_skyPhase = (int32_t)(u32a)(WCHUNK(c, WcSky)->skyPhase);
        g_dayCount = (int32_t)(u32a)((uint32_t)(int32_t)WCHUNK(c, WcSky)->dayCount);
    } else if (tag == g_worldChunks.tags[4]) {
        W15_Palg(c);
    } else if (tag == g_worldChunks.tags[7]) {
        W15_Lite(WCHUNK(c, WcLite));
    } else if (tag == g_worldChunks.tags[20]) {
        World_ReadBlockHeader(c, &g_groundColour, 0, 0);
    } else if (tag == g_worldChunks.tags[19]) {
        World_ReadBlockHeader(c, &g_horizonColour, &g_viewPointX, 0);
    } else if (tag == g_worldChunks.tags[21]) {
        World_ReadBlockHeader(c, &g_skyColour, 0, 0);
    } else if (tag == g_worldChunks.tags[8]) {
        WcReader r = Wc_ReaderForChunk(c, s->file->base + s->file->size);

        W15_Vwsp(&r);
    } else if (tag == g_worldChunks.tags[9]) {
        W15_Vwst(WCHUNK(c, WcVwst));
    } else if (tag == g_worldChunks.tags[93]) {
        Str_Copy(g_worldTrackName, WC_TEXT(WCHUNK(c, WcHead)));
        s->track = Objective_MarkAll(g_worldTrackName);
        s->name = g_worldTrackName;
    } else if (tag == g_worldChunks.tags[94]) {
        g_worldTrackName[0] = 0;
        s->track = s->track0;
        s->name = s->name0;
    } else if (tag == g_worldChunks.tags[11]) {
        Mission_SetData(WCHUNK(c, struct ChunkHead));
    } else if (tag == g_worldChunks.tags[58]) {
        Group_SetRecords(WCHUNK(c, struct ChunkHead));
    } else if (tag == g_worldChunks.tags[66]) {
        World_AddPlanePacket(c);
    } else if (tag == g_worldChunks.tags[67]) {
        Group_AddRecord(c);
    } else if (tag == g_worldChunks.tags[12]) {
        Mission_SetSideData(WCHUNK(c, struct ChunkHead));
        s->track = Objective_MarkAll(g_textWorldTrack);
        s->name = g_textWorldTrackName;
    } else if (tag == g_worldChunks.tags[18]) {
        int16_t a = WCHUNK(c, WcKey)->key, b = WCHUNK(c, WcKey)->value, d = WCHUNK(c, WcKey)->value2;

        if (a == -1)
            a = 1;
        if (b == -1)
            b = 0;
        if (d != -1)
            AnimPlayer_Register((uint32_t)(int32_t)d, a, b);
    } else if (tag == g_worldChunks.tags[22]) {
        const WcInts *w = WCHUNK(c, WcInts);

        Wtb_SetOffset(w->v[0], w->v[1], w->v[2]);
    } else if (tag == g_worldChunks.tags[23]) {
        const WcInts *w = WCHUNK(c, WcInts);

        Node_SetTransform(w->v[0], w->v[1], w->v[2], w->v[3], w->v[4], w->v[5], w->v[6], w->v[7], w->v[8]);
    } else if (tag == g_worldChunks.tags[24]) {
        if (g_worldLoad.gearKind == 0) {
            int32_t i;

            g_worldLoad.gearKind = 1;
            g_worldLoad.gearWord = 0;
            g_deferredCount = 0;
            for (i = 0; i < ((s32a)g_deferredLimit); i++)
                ((u32a *)(uintptr_t)g_deferredKeys)[(uint32_t)i] = 0xffffffffu;
        } else {
            g_worldLoad.gearWord += 1;
        }
    } else if (tag == g_worldChunks.tags[25]) {
        g_worldLoad.gearKind = 0;
    } else if (tag == g_worldChunks.tags[26]) {
        Model_PushTransform((const int32_t *)c);
    } else if (tag == g_worldChunks.tags[27]) {
        Model_PopTransformNone();
    } else if (tag == g_worldChunks.tags[28]) {
        Model_PopTransform(s->file);
    } else if (tag == g_worldChunks.tags[29]) {
        World_PlaceObject(c, 0, 0, ((int32_t)g_slotCount), ((int32_t)g_worldLoad.gearKind), g_worldLoad.gearWord);
    } else if (tag == g_worldChunks.tags[30]) {
        if (Sound_PairLookup((int16_t *)(c + 8)) == 0)
            W15_REPORT(0x4f);
    } else if (tag == g_worldChunks.tags[31]) {
        W15_Scrg(WCHUNK(c, WcKey));
    } else if (tag == g_worldChunks.tags[32]) {
        int key = World_AddOffset(WCHUNK(c, WcKey)->key);

        if (g_worldLoad.gearModelCount < 0x96) {
            int v = Gear_DeferredKey((uint32_t)key);

            if (v != -1) {
                g_worldLoad.gearModelSlots[((u32a)g_worldLoad.gearModelCount)] = (uint32_t)v;
                g_worldLoad.gearModelCount = (int32_t)(u32a)((u32a)g_worldLoad.gearModelCount + (1));
            } else {
                W15_REPORT(0x2f);
            }
        }
    } else if (tag == g_worldChunks.tags[33]) {
        if (g_unitCount >= 0x19)
            return 0;
        W15_Gp(s, WCHUNK(c, WcKey));
    } else if (tag == g_worldChunks.tags[34]) {
        /* CPTF: nothing */
    } else if (tag == g_worldChunks.tags[35]) {
        W15_Nested(s, WCHUNK(c, WcName), 0x31);
    } else if (tag == g_worldChunks.tags[36]) {
        W15_Nested(s, WCHUNK(c, WcName), 0x32);
    } else if (tag == g_worldChunks.tags[37]) {
        if (g_worldLoad.gear != 0 && g_worldLoad.ownGearPending != 0) {
            Resource_LoadInts((const int16_t *)(c + 8));
            g_worldLoad.ownGearPending = 0;
        }
    } else if (tag == g_worldChunks.tags[38]) {
        W15_Mgdf(c);
    } else if (tag == g_worldChunks.tags[39]) {
        if (g_worldLoad.gear != 0) {
            int key = World_AddOffset(WCHUNK(c, WcKey)->key);
            int idx = Gear_DeferredKey((uint32_t)key);
            NodePtr v;

            if (idx >= 0 && (v = Slot_Key(idx)) != 0)
                (W15_GEAR())->at04c = NPTR(v);
        }
    } else if (tag == g_worldChunks.tags[60]) {
        if (g_worldLoad.gear != 0) {
            int key = World_AddOffset(WCHUNK(c, WcKey)->key);
            GearPtr u = (W15_GEAR())->gearRec;
            NodePtr v;
            int idx = Gear_DeferredKey((uint32_t)key);

            if (idx >= 0 && (v = Slot_Key(idx)) != 0)
                u->mountNodes[(int32_t)WCHUNK(c, WcKey)->value] = NPTR(v);
        }
    } else if (tag == g_worldChunks.tags[40]) {
        W15_Gt(s, WCHUNK(c, WcGt));
    } else if (tag == g_worldChunks.tags[41]) {
        int key = World_AddOffset(WCHUNK(c, WcKey)->key), v = WCHUNK(c, WcKey)->value, idx;

        if (v != -1 && (idx = Gear_DeferredKey((uint32_t)key)) != -1)
            Slot_SetWord(idx, (uint16_t)v);
    } else if (tag == g_worldChunks.tags[42]) {
        W15_ShotSlot(WCHUNK(c, WcKey)->key, (uint32_t)(int32_t)WCHUNK(c, WcKey)->value);
    } else if (tag == g_worldChunks.tags[96]) {
        W15_Hgbt(c);
    } else if (tag == g_worldChunks.tags[43]) {
        W15_BlastSlot(WCHUNK(c, WcKey)->key, WCHUNK(c, WcKey)->value, WCHUNK(c, WcKey)->value2, 3);
    } else if (tag == g_worldChunks.tags[95]) {
        W15_Hgxp(c);
    } else if (tag == g_worldChunks.tags[44]) {
        W15_Navp(s, WCHUNK(c, WcNavp));
    } else if (tag == g_worldChunks.tags[45]) {
        W15_Navo(s, WCHUNK(c, WcNavo));
    } else if (tag == g_worldChunks.tags[46]) {
        int32_t key = WCHUNK(c, WcKey)->key, idx;

        if (key != -1) {
            key = World_AddOffset(key);
            idx = Node_IndexOfValue(key);
            if (idx != -1) {
                g_pickOn = 1;
                g_pluginPick = 1;
                g_pluginIndex = (int32_t)(u32a)((uint32_t)idx);
            }
        }
    } else if (tag == g_worldChunks.tags[47]) {
        W15_Tsk(WCHUNK(c, WcTsk));
    } else if (tag == g_worldChunks.tags[48]) {
        W15_Place(WCHUNK(c, WcPlace), 0);
    } else if (tag == g_worldChunks.tags[49]) {
        W15_Place(WCHUNK(c, WcPlace), 1);
    } else if (tag == g_worldChunks.tags[50]) {
        s->ok &= (uint32_t)NameRecord_Build(c, ((W7qVisitFn)World_ReadFile));
    } else if (tag == g_worldChunks.tags[51]) {
        Group_SetNames(c);
    } else if (tag == g_worldChunks.tags[52]) {
        return W15_Gps(s, WCHUNK(c, WcGps));
    } else if (tag == g_worldChunks.tags[53]) {
        World_SetOffset(0);
    } else if (tag == g_worldChunks.tags[54]) {
        g_worldLoad.stamp += 0x10000;
        World_SetOffset((int)g_worldLoad.stamp);
    } else if (tag == g_worldChunks.tags[57]) {
        AnimPlayer_Add((uint32_t)(int32_t)WCHUNK(c, WcKey)->key, (uint32_t)(int32_t)WCHUNK(c, WcKey)->value, WCHUNK(c, WcKey)->value2,
                     (const int16_t *)(c + 0xe));
    } else if (tag == g_worldChunks.tags[86]) {
        Emitter_SetAll(c + 8);
    } else if (tag == g_worldChunks.tags[88]) {
        W15_Mlit(WCHUNK(c, WcInts));
    } else if (tag == g_worldChunks.tags[89]) {
        W15_Camo(WCHUNK(c, WcInts));
    } else if (tag == g_worldChunks.tags[91]) {
        Look_LoadMlt(WC_TEXT(WCHUNK(c, WcName)));
    } else if (tag == g_worldChunks.tags[92]) {
        Look_LoadTlt(WC_TEXT(WCHUNK(c, WcName)));
    } else if (tag != g_worldChunks.tags[1] && tag != g_worldChunks.tags[2]) {
        W15_REPORT(8);
    }
    return 1;
}

// FUNCTION: HGSIM 0x100dcc12
uint32_t __cdecl World_ReadFile(ResStream *file)
{
    W15State s;
    uint8_t *c;

    s.file = file;
    s.ok = 1;
    s.order = 0xffffffffu;
    s.gp = 0;
    s.track = Objective_MarkAll(file->name);
    s.track0 = s.track;
    s.name = file->name;
    s.name0 = s.name;
    while ((c = Res_StreamNextBlock(file)) != 0) {
        Net_ProcessMessages();
        if (!W15_Chunk(&s, c))
            break;
    }
    if (s.track != 0)
        Objective_IdleLoop();
    return s.ok;
}
