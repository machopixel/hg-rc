#include <string.h>
#include "../data/segment.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/targetrecord.h"
#include "../data/animslot.h"
#include "../data/modelobject.h"
#include "../data/shots.h"
#include "../data/scenenode.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"

#include "unit_move.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../weapon/gear_explode.h"
#include "../gear/flashtext_start.h"
#include "../weapon/damage_part.h"
#include "../sound/mono_clear.h"
#include "../gear/sound_pan.h"
#include "../debug/debug_slot.h"
#include "../gear/sound_play.h"
#include "ai_pick.h"
#include "../world/collide_nearest.h"
#include "entry_collect.h"
#include "../misc/plugin_load.h"
#include "../net/net_send.h"
#include "../view/camera_mode.h"
#include "../fx/vec_length.h"
#include "../gear/obj_tree.h"
#include "segment_compute.h"
#include "../fx/fx_step.h"
#include "../gear/camera_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../hud/weapon_range.h"
#include "../hud/weapon_muzzle.h"
#include "../fx/palette_load.h"
#include "../view/view.h"
#include "../render/render_clip_3.h"
#include "../hud/render_submit.h"
#include "../gear/gearflags_bit10.h"
#include "../libm/hg_math.h"
#include "damage_object.h"
#include "../data/collide.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "target_flags.h"
#include "unit_pop.h"
#include "../gear/gear_explode.h"
#include "../input/force_request12.h"
#include "../misc/flashtext_start.h"
#include "../sound/sound_pan.h"
#include "../sound/sound_play.h"
#include "../sound/sound_set.h"
#include "../util/math_atan.h"
#include "../util/segment_compute.h"
#include "../util/value_move_2.h"
#include "../util/vec_length.h"
#include "../weapon/damage_object.h"
#include "../weapon/weapon_muzzle.h"
#include "../weapon/weapon_range.h"
#include "../weapon/weapon_update.h"
#include "../world/node_move.h"
#include "../world/part_attach.h"
#include "../world/part_find.h"
#include "../view/camera_shake.h"
static const char g_strAFXHGWHEE[12] = "AFXHGWHE";  /* AFXHGWHE (was 0x10145464) */
static const char g_strAFXHGWHED[12] = "AFXHGWHE";  /* AFXHGWHE (was 0x1014544c) */
static const char g_strAFXHGWHEC[12] = "AFXHGWHE";  /* AFXHGWHE (was 0x10145434) */
static const char g_strAFXHGWHEB[12] = "AFXHGWHE";  /* AFXHGWHE (was 0x1014541c) */
static const char g_strAFXHGWEN[12] = "AFXHGWEN";  /* AFXHGWEN (was 0x10145428) */
static const char g_strAFXHGWDEB[12] = "AFXHGWDE";  /* AFXHGWDE (was 0x10145458) */
static const char g_strAFXHGWDE[12] = "AFXHGWDE";  /* AFXHGWDE (was 0x10145440) */
static const char g_strAFXHGFLS[12] = "AFXHGFLS";  /* AFXHGFLS (was 0x10145410) */
static const char g_strAFXHGCOOD[12] = "AFXHGCOO";  /* AFXHGCOO (was 0x10145404) */
static const char g_strAFXHGCOOC[12] = "AFXHGCOO";  /* AFXHGCOO (was 0x101453f8) */
static const char g_strAFXHGCOOB[12] = "AFXHGCOO";  /* AFXHGCOO (was 0x101453ec) */
static const char g_strAFXHGCOO[12] = "AFXHGCOO";  /* AFXHGCOO (was 0x101453e0) */
static const char g_strAFXHBEEP[12] = "AFXHBEEP";  /* AFXHBEEP (was 0x101453d4) */
static const float g_moveKThousand = 1000.0f;  /* (was 0x1012b718) */
static const float g_moveKTen = 10.0f;  /* (was 0x1012b734) */
static const double g_moveKOne = 1.0;  /* (was 0x1012b750) */
static const float g_moveKMinus50000 = -50000.0f;  /* (was 0x1012b708) */
static const float g_moveKMinus10000 = -10000.0f;  /* (was 0x1012b6f8) */
static const float g_moveKMinus10 = -10.0f;  /* (was 0x1012b730) */
static const float g_moveKMinus0Point000488281 = -0.00048828125f;  /* (was 0x1012b6b0) */
static const float g_moveK65536 = 65536.0f;  /* (was 0x1012b714) */
static const float g_moveK60 = 60.0f;  /* (was 0x1012b6e8) */
static const double g_moveK57Point2958 = 57.29577951308232;  /* (was 0x1012b740) */
static const float g_moveK50000 = 50000.0f;  /* (was 0x1012b704) */
static const float g_moveK5 = 5.0f;  /* (was 0x1012b6b4) */
static const float g_moveK250 = 250.0f;  /* (was 0x1012b70c) */
static const float g_moveK25 = 25.0f;  /* (was 0x1012b6f4) */
static const float g_moveK2000 = 2000.0f;  /* (was 0x1012b720) */
static const float g_moveK200 = 200.0f;  /* (was 0x1012b71c) */
static const float g_moveK181 = 181.0f;  /* (was 0x1012b724) */
static const float g_moveK150 = 150.0f;  /* (was 0x1012b6a4) */
static const float g_moveK1448 = 1448.0f;  /* (was 0x1012b6d0) */
static const float g_moveK140 = 140.0f;  /* (was 0x1012b710) */
static const float g_moveK13538 = 13538.0f;  /* (was 0x1012b73c) */
static const float g_moveK0Point866 = 0.865999997f;  /* (was 0x1012b6ec) */
static const float g_moveK0Point7071 = 0.707099974f;  /* (was 0x1012b700) */
static const float g_moveK0Point333333 = 0.333333343f;  /* (was 0x1012b6f0) */
static const double g_moveK0Point14 = 0.14;  /* (was 0x1012b758) */
static const float g_moveK0Point08 = 0.0799999982f;  /* (was 0x1012b6d4) */
static const float g_moveK0Point0625 = 0.0625f;  /* (was 0x1012b6e4) */
static const float g_moveK0Point0078125 = 0.0078125f;  /* (was 0x1012b738) */
static const float g_moveK0Point002 = 0.00200000009f;  /* (was 0x1012b6d8) */

/* OpenLibm (src/sim/libm) in place of the C library: fabs, sqrt, fmod, asin (0x100fcb70 / fca04 / fcb30 / fcc74). */
#define W16M_FABS hg_fabs
#define W16M_SQRT hg_sqrt
#define W16M_FMOD hg_fmod
#define W16M_ASIN hg_asin
#define W16M_CODE(node) ((int8_t)((const uint8_t *)(uintptr_t)node->name)[0])

/* The original's __ftol: truncation, 0x80000000 out of range. */
static int32_t W16M_Ftol(double d)
{
    return Render_Ftol(d);
}

static uint32_t W16M_B(float f)
{
    uint32_t b;

    memcpy(&b, &f, 4);
    return b;
}

static float W16M_F(uint32_t b)
{
    float f;

    memcpy(&f, &b, 4);
    return f;
}

/* x87 "equal" (C3), which an unordered compare also sets. */
static int W16M_Eq(double a, double b)
{
    return !(a < b) && !(a > b);
}

/* The locals of 0x1006e22c that cross the helpers (named by their frame offset). */
typedef struct W16Move {
    GearPtr rec;
    UnitPtr unit;
    NodePtr  node;      /* [ebp-0x1e4] */
    int own;            /* [ebp-0x24] */
    AnimStep *slot;     /* [ebp-0x20], 0x10a1d140 + id * 0x38 */
    uint32_t kind;      /* [ebp-0x54] */
    float ground0;      /* [ebp-0x78], the unit's ground height at entry */
    float vx, vy, vz;   /* [ebp-0x1f4] / [ebp-0x204] / [ebp-0x14] */
    float ax, az;       /* [ebp-0x200] / [ebp-0x38] */
    float lift;         /* [ebp-0x10] */
    float drive;        /* [ebp-0x2c], 0 when not written */
    float dx, dy, dz;   /* [ebp-0x20c] / [ebp-0x1c] / [ebp-0x3c] */
    float px, py, pz;   /* [ebp-0x1f8] / [ebp-0x208] / [ebp-0x18] */
    float height;       /* [ebp-0xc] */
    float roll;         /* [ebp-0x1fc] */
    MdlPtr object;      /* [ebp-0x44] */
    UnitPtr gear;       /* [ebp-0x28], the unit it ran into */
} W16Move;

#define W16M_BLK(m) ((m)->unit)->control
#define W16M_R562(m) ((m)->rec)->flags

/* The start: the timers of the record (Value_MoveTimed), the burn marker (+0xc39) and the stun (+0xc3d / +0xc41). */
static void W16M_Timers(W16Move *m)
{
    GearPtr rec = m->rec;

    if (rec->noShotCount == 0) {
        Value_MoveTimed((uint32_t *)(GADDR(rec, ramp04)));
        Value_MoveTimed((uint32_t *)(GADDR(rec, ramp14)));
    }
    Value_MoveTimed((uint32_t *)(GADDR(rec, posZ)));
    Value_MoveTimed((uint32_t *)(GADDR(rec, ramp44)));
    Value_MoveTimed((uint32_t *)(GADDR(rec, ramp54)));
    Value_MoveTimed((uint32_t *)(GADDR(rec, ramp64)));
    Value_MoveTimed((uint32_t *)(GADDR(rec, posY)));
    Value_MoveTimed((uint32_t *)(GADDR(rec, posX)));
    m->vx = rec->at548.f32;
    m->vy = rec->at54c.f32;
    m->vz = rec->at550.f32;
    m->ax = 0.0f;
    m->lift = -g_gravity;
    m->az = 0.0f;
    if (rec->atc39.u32 != 0) {
        if ((rec->stateFlags & 0x20) != 0) {
            uint32_t a, b, c;

            Node_GetPosition(rec->at4c0, &a, &b, &c);
            Fx_NewTrail(m->unit->posX.f32, W16M_F(b), m->unit->posZ.f32, 0.0f, 400.0f, 0.0f);
        } else {
            Fx_NewTrail(m->unit->posX.f32, (float)((double)m->unit->posY.f32 + ((double)g_moveK150)), m->unit->posZ.f32,
                         0.0f, 5.0f, 0.0f);
        }
        rec->atc39.u32 -= g_frameTime;
        if (rec->atc39.s32 <= 0)
            rec->atc39.u32 = 0;
    }
    if (rec->noShotCount == 0)
        return;
    if ((rec->stateFlags & 0x20) != 0) {
        rec->noShotCount = 0;
        rec->atc15.u32 = 1;
        return;
    }
    if (m->own) {
        FlashText_Start(0x15);
        g_hudMap = 0;
    }
    rec->noShotCount -= g_frameTime;
    if (rec->atc41 == 0)
        rec->atc41 = m->node;
    if ((int32_t)rec->noShotCount < 0) {
        rec->noShotCount = 0;
        rec->atc41 = 0;
        if (m->own) {
            g_hudMap = 1;
            Sound_PlayNamedSlot((g_strAFXHBEEP), 0, 0, 5, 0x32);
        } else if ((rec->stateFlags & 0x20) == 0) {
            Unit_PopAction((void *)m->unit, 0);
        }
    }
    if (rec->atc41 != 0) {
        NodePtr p = rec->atc41; NodePtr first;
        NodePtr t;
        int32_t n = 0, i, found = 0;

        if (p->object != 0)
            p->object->at0b0.u32 = 1;
        if ((rec->atc41)->firstChild != 0)
            t = (rec->atc41)->firstChild;
        else if ((rec->atc41)->next != 0)
            t = (rec->atc41)->next;
        else
            t = m->node;
        if (t != 0) {
            first = t;
            for (; t != 0; t = t->next) {
                n++;
                if (t->object != 0)
                    t->object->at0b0.u32 = 1;
            }
            t = first;
            n = Rand_Mod(100) % n;
            for (i = 0; t != 0; t = t->next, i++) {
                if (i == n) {
                    rec->atc41 = t;
                    found = 1;
                }
            }
            if (!found)
                rec->atc41 = m->node;
        }
    }
    g_ownMove.frameCounter += 1;
}

/* The drive (on the ground, not jumping): the target speeds from the record's speed +0x2c and the unit's heading. */
static void W16M_Drive(W16Move *m)
{
    GearPtr rec = m->rec;
    UnitPtr unit = m->unit;
    float fwd, side;
    int32_t dt;

    m->drive = rec->posX.value.f32;
    if ((W16M_R562(m) & 1) != 0)
        m->drive = (float)((double)m->drive * ((double)g_moveKTwo));
    if (!((double)m->drive >= ((double)g_moveK0Point000488281)) && (double)m->drive > ((double)g_moveKMinus0Point000488281))
        m->drive = 0.0f;
    fwd = (float)((double)m->drive * unit->at0d0.f32);
    side = (float)((double)m->drive * unit->at0cc.f32);
    if (unit->at158 != 0) {
        fwd = (float)((double)fwd / ((double)g_moveK5) + fwd);
        side = (float)((double)side / ((double)g_moveK5) + side);
    }
    dt = ((s32a)g_frameTime);
    if (dt < 0x2d) {
        m->ax = (float)(((double)fwd - rec->at548.f32) / ((double)g_moveK45));
        m->az = (float)(((double)side - rec->at550.f32) / ((double)g_moveK45));
    } else if (dt > 0) {
        m->ax = (float)(((double)fwd - rec->at548.f32) / (double)dt);
        m->az = (float)(((double)side - rec->at550.f32) / (double)dt);
    } else {
        m->ax = 0.0f;
        m->az = 0.0f;
    }
}

/* In the air or jumping: the original computes a braking term here that it never uses; only the call remains. */
static void W16M_Air(W16Move *m)
{
    float speed = (float)Vec_Length(m->vx, 0.0f, m->vz);

    (void)speed;
}

/* A side-step: the thrust (sign: +1 left / -1 right on the x axis) and the dust at a foot. */
static void W16M_Step(W16Move *m, double sign, NodePtr foot)
{
    UnitPtr unit = m->unit;
    uint32_t a, b, c;
    double cx = ((double)g_moveK0Point08) * unit->at0cc.f32 + ((double)m->drive * ((double)g_moveK0Point002)) * unit->at0cc.f32;
    double cz = ((double)g_moveK0Point08) * unit->at0d0.f32 + ((double)m->drive * ((double)g_moveK0Point002)) * unit->at0d0.f32;

    m->ax = (float)(sign * cx + m->ax);
    m->az = (float)(-sign * cz + m->az);
    Node_GetPosition(foot, &a, &b, &c);
    if (W16M_Eq((W16M_BLK(m))->at008.f32, ((double)g_moveKZero)))
        Fx_NewTrailA(W16M_F(a), W16M_F(b), W16M_F(c), -m->rec->at548.f32, -m->rec->at54c.f32, -m->rec->at550.f32);
}

/* The jump jets and the side-steps. Returns nothing; the vertical lift goes to m->lift. */
static void W16M_Jets(W16Move *m)
{
    GearPtr rec = m->rec;
    UnitPtr unit = m->unit;

    if (rec->at510.s32 < 0 && (int8_t)(W16M_BLK(m))->jumpjetEnabled != 0) {
        FlashText_Start(rec->at510.s32 == -1 ? 10 : 4);
        return;
    }
    if (((int8_t)(W16M_BLK(m))->jumpjetEnabled != 0 || rec->at518 != 0) && rec->at514.u32 != 0) {
        float boost = 0.0f;

        if ((double)m->vy > ((double)g_unitKTinyD))
            boost = (float)((((double)g_gravity - rec->at540.f32) * ((double)g_moveK1448) * m->vy) /
                            ((double)g_moveHeightLimit));
        m->lift = (float)(((double)boost + rec->at540.f32) + m->lift);
        Fx_NewTrailScatter(unit->posX.f32, unit->posY.f32, unit->posZ.f32, 0.0f, 0.0f, 0.0f);
        return;
    }
    if (W16M_FABS((double)m->vy) >= ((double)g_unitKTinyD) || unit->at080 == 0)
        return;
    m->vy = 0.0f;
    m->lift = 0.0f;
    if (unit->at080 != 0 && rec->mode.u32 == 2 && (int8_t)(W16M_BLK(m))->straffeRight != 0 && W16M_CODE(m->node) != 0x53 &&
        rec->noShotCount == 0 && (W16M_R562(m) & 1) == 0 && (W16M_R562(m) & 0x60e) == 0) {
        W16M_Step(m, 1.0, rec->at4c4);
        W16M_R562(m) |= 0x100;
        rec->atc29 = 1;
        return;
    }
    if ((int8_t)(W16M_BLK(m))->straffeRight == 0 && (W16M_R562(m) & 0x100) != 0 && rec->noShotCount == 0 &&
        (W16M_R562(m) & 0x60e) == 0) {
        W16M_R562(m) &= 0xfeff;
        (W16M_BLK(m))->straffeRight = 0;
        rec->atc2d = 1;
        return;
    }
    if (unit->at080 != 0 && rec->mode.u32 == 2 && (int8_t)(W16M_BLK(m))->straffeLeft != 0 && W16M_CODE(m->node) != 0x53 &&
        rec->noShotCount == 0 && (W16M_R562(m) & 1) == 0 && (W16M_R562(m) & 0x60e) == 0) {
        W16M_Step(m, -1.0, rec->at4c0);
        W16M_R562(m) |= 0x80;
        rec->atc29 = 2;
        return;
    }
    if ((int8_t)(W16M_BLK(m))->straffeLeft == 0 && (W16M_R562(m) & 0x80) != 0 && rec->noShotCount == 0 &&
        (W16M_R562(m) & 0x60e) == 0) {
        W16M_R562(m) &= 0xff7f;
        (W16M_BLK(m))->straffeLeft = 0;
        rec->atc2d = 1;
    }
}

/* One axis of the motion over the frame: the move (d) and the new speed (v) from the acceleration (a). */
static void W16M_Axis(float a, float *v, float *d)
{
    double dt = (double)((s32a)g_frameTime);
    double t = dt * a;
    float step = (float)t;

    *d = (float)((t * ((double)g_moveKHalf) + *v) * dt + *d);
    *v = (float)((double)*v + step);
}

/* The height above the ground after the move (0 for kind 5); sets the unit's +0x15c when well above. */
static void W16M_Height(W16Move *m)
{
    UnitPtr unit = m->unit;

    g_collide.best[2].u = 0;
    g_collide.best[1].u = g_collide.best[2].u;
    g_collide.best[0].u = g_collide.best[1].u;
    unit->at07c.f32 = (float)Cell_TestPoint(m->px, m->py, m->pz);
    if (unit->kind.u32 == 5) {
        m->height = 0.0f;
    } else {
        double t = ((double)m->py - m->rec->speedLimit.f32) - unit->at07c.f32;

        m->height = (float)t;
        if (t >= ((double)g_moveK60))
            unit->at15c = 1;
    }
}

/* 1.2 (0x1005d75c): after a contact sound, the force-feedback bump (kind 0xf) towards the contact direction, at
   strength 100, only with the force-feedback library ([0x1015ef3c]). Bug fix: 1.2 pushes the angle
   (0x1006f4ee, Math_AtanTable's twin, a double) without converting it, so the request gets its low / high dwords as
   angle and strength and 100 as the unused third value; here it gets what that push order means: the angle in whole
   degrees (truncated, as 1.2's other kind-0xf call in the shot does), strength 100, 0. */
static void W16M_Bump(void)
{
    if (g_forceFeedback == 0)
        return;
    Force_Request12(0xf, Render_Ftol((double)Math_AtanTable(g_collide.push[0].f, g_collide.push[2].f)), 0x64, 0);
}

/* The crash sound of a hard contact, its volume from the speed. */
static void W16M_Crash(W16Move *m)
{
    GearPtr rec = m->rec;
    const char *name;
    double d;
    float level;

    g_moveStarted = 1;
    d = Vec_Length(rec->at554[0], rec->at554[1], rec->at554[2]);
    level = (float)d;
    if (!(d > ((double)g_moveK0Point333333)))
        return;
    if (m->gear != 0) {
        if (g_netActive != 0)
            Net_SendPosition((int)m->gear->number.u32, g_collide.push[0].f, g_collide.push[1].f, g_collide.push[2].f);
        name = (g_strAFXHGCOOB);
    } else if (m->object != 0 && (m->object->flags2 & 0x200) != 0) {
        name = (g_strAFXHGCOOC);
    } else {
        name = (g_strAFXHGCOOD);
    }
    if ((double)level > ((double)g_moveK25))
        level = 1.0f;
    else
        level = (float)((double)level / ((double)g_moveK25));
    level = (float)((double)level * ((double)g_moveKZero));
    Sound_PlayNamedSlot(name, (uint32_t)W16M_Ftol((double)level), 0, 5, 0x32);
    Camera_Shake(g_collide.push[0].f, g_collide.push[1].f, g_collide.push[2].f);
    W16M_Bump();
}

/* The move with its collision tests (Unit_Move twice: the move, then the slide along the contact). Returns 0 when
 * the unit was handed to Gear_NetDamage (state 4): the update ends there. */
static int W16M_Collide(W16Move *m)
{
    GearPtr rec = m->rec;
    UnitPtr unit = m->unit;
    uint32_t saved;
    MdlPtr object2 = 0;
    float sx, sy, sz;

    m->px = unit->posX.f32;
    m->py = unit->posY.f32;
    m->pz = unit->posZ.f32;
    m->gear = 0;
    unit->at084.u32 = 0xffffffffu;
    if (Unit_Move(rec, &m->object, &m->gear, m->dx, m->dy, m->dz, &m->px, &m->py, &m->pz) == 0) {
        if (m->own)
            g_moveStarted = 0;
        W16M_Height(m);
        return 1;
    }
    m->dx = (float)((double)m->px - unit->posX.f32);
    m->dy = (float)((double)m->py - unit->posY.f32);
    m->dz = (float)((double)m->pz - unit->posZ.f32);
    m->vx = rec->at548.f32;
    m->vy = rec->at54c.f32;
    m->vz = rec->at550.f32;
    saved = rec->at4f4;
    if (Unit_Move(rec, &object2, &m->gear, m->dx, m->dy, m->dz, &sx, &sy, &sz) != 0) {
        if (object2 != m->object) {
            m->px = unit->posX.f32;
            m->py = unit->posY.f32;
            m->pz = unit->posZ.f32;
        }
        rec->at548.f32 = (float)((double)m->vx * ((double)g_moveKTwo));
        m->vx = rec->at548.f32;
        rec->at54c.f32 = (float)((double)m->vy * ((double)g_moveKTwo));
        m->vy = rec->at54c.f32;
        rec->at550.f32 = (float)((double)m->vz * ((double)g_moveKTwo));
        m->vz = rec->at550.f32;
    }
    rec->at4f4 = saved;
    if (rec->mode.u32 == 4) {
        Gear_NetDamage(rec);
        unit->at080 = 1;
        return 0;
    }
    W16M_Height(m);
    if (g_netActive != 0 && (double)g_collide.push[1].f > ((double)g_moveK0Point866) && m->gear != 0) {
        Net_SendPosition((int)m->gear->number.u32, g_collide.push[0].f, g_collide.push[1].f, g_collide.push[2].f);
        if (m->own && g_ownMarkOn != 0 && g_moveStarted == 0) {
            double d;
            float level;

            g_moveStarted = 1;
            d = Vec_Length(rec->at554[0], rec->at554[1], rec->at554[2]);
            level = (float)d;
            if (d > ((double)g_moveK0Point333333)) {
                if ((double)level > ((double)g_moveK25))
                    level = 25.0f;
                level = (float)((double)g_moveKMinus10000 * level / ((double)g_moveK150) / ((double)g_moveK6));
                Sound_PlayNamedSlot((g_strAFXHGCOO), (uint32_t)W16M_Ftol((double)level), 0, 5, 0x32);
                W16M_Bump();
            }
        }
        return 1;
    }
    if ((double)g_collide.push[1].f > ((double)g_moveK0Point7071) && !((double)m->height >= ((double)g_moveK50000)) &&
        (double)m->height > ((double)g_moveKMinus50000)) {
        rec->at4f4 = 0;
        m->height = -1.0f;          /* 0xbf800000 */
        return 1;
    }
    if (m->own && g_ownMarkOn != 0 && g_moveStarted == 0)
        W16M_Crash(m);
    if (m->gear != 0)
        Damage_UnitCollision(rec, m->gear->gearRec);
    else
        Damage_ObjectCollision(rec, m->object);
    return 1;
}

/* On the ground or falling: the unit's ground flags (+0x88), the landing and its fall damage. Returns 0 when the unit
 * was handed to Gear_NetDamage. */
static int W16M_Land(W16Move *m)
{
    GearPtr rec = m->rec;
    UnitPtr unit = m->unit;

    unit->at080 = 0;
    if (g_rayNode != 0) {
        uint32_t w = g_rayNode->level;
        uint32_t cls = g_rayNode->flags2 & 0xf00u;

        if ((cls & 0x200) != 0 && TGT_AT(w)->hits.u32 == 0x3e8)
            unit->at158 = 1;
    } else {
        unit->at158 = 0;
    }
    if ((double)m->height > (double)rec->speedLimit.f32) {
        unit->at088 &= 0xfffffffeu;
        unit->at088 |= 4;
        if (m->own && g_ownMove.noise != 0)
            g_ownMove.unitHit = 1;
        return 1;
    }
    unit->at088 &= 0xfffffffbu;
    if (!((double)m->height < ((double)g_unitKTinyD)) && !(m->height != m->height))
        return 1;
    {
        float impact = (float)(-(double)rec->at554[1] * ((double)g_moveK6));

        unit->at080 = 1;
        if ((W16M_B(m->height) & 0x80000000u) == 0)
            return 1;
        if ((double)impact > ((double)g_moveK250) && rec->mode.u32 == 4) {
            Gear_NetDamage(rec);
            return 0;
        }
        if ((double)impact > ((double)g_moveK140) && GAMECFG->collisionDamage != 0) {
            ShotRecord shotRec;   /* 1.2 keeps and clears 0x90 bytes: Damage_Apply with flag 0 reads only the fields below +0x90 */
            ShotRecord *shot = &shotRec;

            memset(shot, 0, sizeof(*shot));
            shot->sound = 0;
            shot->value70.u = (uint32_t)W16M_Ftol((double)impact);
            shot->value74.u = 0x3dcccccd;
            shot->value78.u = 0;
            shot->word7c = 1;
            Damage_Apply(((s32a)g_playerSelf), rec, 0, shot, 6);
            Damage_Apply(((s32a)g_playerSelf), rec, 0, shot, 5);
            if (Unit_IsVehicleKind((int32_t)m->kind) == 0)
                Gear_OnHit(rec, m->vy);
        }
        m->vy = 0.0f;
        rec->at54c.f32 = m->vy;
        m->py = (float)((double)unit->at07c.f32 + rec->speedLimit.f32);
    }
    return 1;
}

/* After the move: the drive speed from the slope (for kinds Unit_IsVehicleKind does not count), the body height and
 * angles, the node's position and angles. */
static void W16M_Place(W16Move *m)
{
    GearPtr rec = m->rec;
    UnitPtr unit = m->unit;
    int32_t kind = (int32_t)m->kind;

    if (Unit_IsVehicleKind(kind) == 0 &&
        (W16M_FABS((double)g_collide.best[0].f) >= ((double)g_unitKTinyD) ||
         W16M_FABS((double)g_collide.best[2].f) >= ((double)g_unitKTinyD)) &&
        unit->at080 != 0) {
        double slope = (double)unit->at0cc.f32 * g_collide.best[2].f + (double)unit->at0d0.f32 * g_collide.best[0].f;
        float s = (float)slope;

        if (slope > ((double)g_moveSlopeLimit) || -((double)g_moveSlopeLimit) > (double)s)
            rec->posX.value.f32 = (float)((double)g_gravity * s * (double)((s32a)g_frameTime) / ((double)g_moveK65536) +
                                    rec->posX.value.f32);
    }
    if ((g_netActive == 0 || (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf)) && kind == 2)
        m->py = rec->speedLimit.f32;
    if (Unit_IsVehicleKind(kind) != 0) {
        double drop = (double)unit->at07c.f32 - m->ground0;
        float d270 = (float)drop, up = (float)(drop + ((double)g_moveKThousand));
        float down = (float)((double)d270 - ((double)g_moveKThousand));
        float body;

        if ((W16M_B(up) & 0x80000000u) != 0) {
            unit->at242.f32 = (float)((double)unit->at242.f32 - d270);
        } else if ((double)down > ((double)g_unitKTinyD) &&
                   ((double)unit->posY.f32 - rec->speedLimit.f32) - ((double)g_moveK200) > (double)unit->at07c.f32) {
            unit->at242.f32 = (float)((double)unit->at242.f32 - d270);
        }
        body = (float)((double)unit->at23e.f32 + unit->at242.f32);
        rec->ramp64.target.f32 = (float)((double)unit->at07c.f32 + body);
        if (kind == 8) {
            float rise = (float)((double)rec->ramp64.target.f32 - rec->ramp64.value.f32);
            double q = (double)rec->at548.f32 * rec->at548.f32 + ((double)g_moveKZero);
            float flat;

            q = q + (double)rec->at550.f32 * rec->at550.f32;
            flat = (float)W16M_SQRT(q);
            if (W16M_FABS((double)rise) - ((double)g_moveK2000) > ((double)g_unitKTinyD))
                rec->ramp54.target.f32 = -Math_AtanTable(rise, flat);
            else
                rec->ramp54.target.u32 = 0;
            unit->at064.u32 = rec->ramp54.value.u32;
        }
        /* 1.2 (0x1005d75c): the body's height +0x68 unless [0x10179ce0] is set */
        m->py = g_steerOn != 0 ? rec->ramp64.value.f32 : rec->ramp64.target.f32;
    }
    unit->posX.f32 = m->px;
    unit->posY.f32 = m->py;
    unit->posZ.f32 = m->pz;
    unit->heading.f32 = (float)((double)((s32a)g_frameTime) / ((double)g_moveK181) * rec->posZ.value.f32 + unit->heading.f32);
    unit->heading.f32 = (float)W16M_FMOD((double)unit->heading.f32, 360.0);
    if (Unit_IsVehicleKind(kind) != 0) {
        unit->at06c.u32 = rec->ramp44.value.u32;
        unit->at06c.f32 = (float)W16M_FMOD((double)unit->at06c.f32, 360.0);
    }
    if (kind == 5)
        unit->at064.u32 = rec->ramp54.value.u32;
    if (kind == 1 || kind == 4 || kind == 10) {
        uint32_t sliding = W16M_R562(m) & 0x180u;

        if (kind == 1 && (unit->orderState.s16 == 3 || unit->orderState.s16 == 2 || unit->at15c != 0) && sliding == 0) {
            rec->ramp54.target.u32 = 0;
            rec->ramp44.target.u32 = 0;
        } else {
            rec->ramp54.target.f32 = (float)(((double)g_unitK90B) - (double)Math_AtanTable(g_collide.best[1].f, g_collide.best[2].f));
            rec->ramp44.target.f32 = (float)((double)Math_AtanTable(g_collide.best[1].f, g_collide.best[0].f) + ((double)g_unitKMinus90));
        }
        if (kind == 1 && (sliding == 0 || !W16M_Eq((W16M_BLK(m))->at008.f32, ((double)g_moveKZero)))) {
            if (!((double)rec->ramp54.target.f32 >= ((double)g_moveKMinus10)))
                rec->ramp54.target.u32 = 0xc1200000;
            else if ((double)rec->ramp54.target.f32 > ((double)g_moveKTen))
                rec->ramp54.target.u32 = 0x41200000;
            if (!((double)rec->ramp44.target.f32 >= ((double)g_moveKMinus10)))
                rec->ramp44.target.u32 = 0xc1200000;
            else if ((double)rec->ramp44.target.f32 > ((double)g_moveKTen))
                rec->ramp44.target.u32 = 0x41200000;
        }
        unit->at064.u32 = rec->ramp54.value.u32;
        unit->at06c.u32 = rec->ramp44.value.u32;
    }
    rec->at548.f32 = m->vx;
    rec->at54c.f32 = m->vy;
    rec->at550.f32 = m->vz;
    {
        int counted = Unit_IsVehicleKind(kind) != 0;

        Node_SetLocalPosition(unit->node, unit->posX.u32, unit->posY.u32, unit->posZ.u32);
        Node_SetRotation(unit->node, unit->at064.u32, unit->heading.u32, unit->at06c.u32,
                     counted ? 2 : 0);
    }
}

/* The cockpit node's height from the record's +0x4d0 and the gun part (+0x4c0). */
static void W16M_Eye(W16Move *m)
{
    uint32_t a, b, c;

    Node_Update(m->unit->node);
    Node_GetPosition(m->rec->at4c0, &a, &b, &c);
    Node_MoveLocal(m->unit->node, 0.0f, (float)((double)m->rec->at4d0.f32 - W16M_F(b)), 0.0f);
}

/* The crouch / prone states and the stand-up (+0x562 bits 4 / 0x400 / 0x10, the slot's state). */
static void W16M_Stance(W16Move *m)
{
    GearPtr rec = m->rec;
    const AnimStep *slot = m->slot;
    UnitPtr unit = m->unit;

    if ((int8_t)(W16M_BLK(m))->at01d != 0)
        g_keyFlag28 = 1;
    if ((int8_t)(W16M_BLK(m))->at055 != 0 && (W16M_R562(m) & 8) != 0) {
        (W16M_BLK(m))->at055 = 0;
        if ((rec->stateFlags & 0x20) == 0) {
            W16M_R562(m) |= 0x200;
            W16M_R562(m) &= 0xfff7;
            rec->atc15.u32 = 0;
            rec->atc1d = 1;
            rec->atc19.u32 = 0;
            m->roll = -rec->at564.f32;
        }
    }
    if (rec->atc15.s32 > 0 && (W16M_R562(m) & 4) == 0 && (W16M_R562(m) & 0x400) == 0) {
        uint32_t a, b, c;

        /* 1.2: the force-feedback lean (kind 0x11) to one side or the other */
        if (rec->atc15.s32 == 1) {
            W16M_R562(m) |= 0x400;
            if (m->own && g_forceFeedback != 0)
                Force_Request12(0x11, 0, 0, 0);
        } else {
            W16M_R562(m) |= 4;
            if (m->own && g_forceFeedback != 0)
                Force_Request12(0x11, 0xb4, 0, 0);
        }
        rec->atc19.u32 = rec->atc15.u32;
        rec->atc1d = 0;
        rec->atc15.u32 = 0;
        W16M_R562(m) &= 0xffef;
        Node_Update(unit->node);
        Node_GetPosition(rec->at4c0, &a, &b, &c);
        rec->at4d0.u32 = b;
        (W16M_BLK(m))->at008.u32 = 0;
        (W16M_BLK(m))->at025 = 1;
        if (m->own) {
            Sound_PlayNamedSlot((g_strAFXHGFLS), 0xfffffc18u, 0, 5, 0x50);
            FlashText_Start(0x14);
        }
        m->roll = 0.0f;
        rec->at564.u32 = 0;
        return;
    }
    if ((W16M_R562(m) & 4) != 0 || (W16M_R562(m) & 0x400) != 0 ||
        (slot->blending != 0 && ((slot->prevId & 0xff) == 5 || (slot->prevId & 0xff) == 4))) {
        W16M_Eye(m);
        m->roll = -rec->at564.f32;
        return;
    }
    if (unit->at080 != 0 && ((int8_t)(W16M_BLK(m))->crouch != 0 || (int8_t)(W16M_BLK(m))->at05b != 0) &&
        rec->noShotCount == 0 && (W16M_R562(m) & 0x11) == 0 && (W16M_R562(m) & 0x60e) == 0) {
        uint32_t a, b, c;

        W16M_R562(m) |= 0x10;
        if (unit->driver.u32 != 1 || (unit->driver.u32 == 3 && unit->owner.u32 != g_playerSelf)) {
            (W16M_BLK(m))->crouch = 0;
            rec->atc21 = 1;
            rec->atc25 = 0;
        }
        Node_Update(unit->node);
        Node_GetPosition(rec->at4c0, &a, &b, &c);
        rec->at4d0.u32 = b;
        if (m->own)
            g_ownMove.done = 0;
        return;
    }
    if ((int8_t)(W16M_BLK(m))->crouch == 0 && (int8_t)(W16M_BLK(m))->at05b == 0 && (W16M_R562(m) & 0x10) != 0) {
        W16M_Eye(m);
        W16M_R562(m) &= 0xffef;
        rec->atc25 = 1;
        rec->atc21 = 0;
        return;
    }
    if ((W16M_R562(m) & 0x10) != 0 || (slot->blending != 0 && (slot->prevId & 0xff) == 3)) {
        if ((int8_t)(W16M_BLK(m))->at05b != 0 && slot->done != 0 && m->own && g_ownMove.done == 0) {
            int v;

            if (rec->animKind != 0)
                v = Part_FindHardpoint(rec, -1, 1);
            else
                v = Part_Attach(rec, -1, 0);
            g_ownMove.done = (uint32_t)v;
        }
        W16M_Eye(m);
    }
}

/* The dodge roll (+0x607 / +0x60f) and the evasive jump jets (+0x562 bit 1). */
static void W16M_Dodge(W16Move *m)
{
    GearPtr rec = m->rec;
    UnitPtr unit = m->unit;

    if (rec->at607 != 0) {
        rec->at60f.u32 -= g_frameTime;
        if (unit->driver.u32 == 2 || rec->at60f.s32 <= 0) {
            rec->at607 = 0;
            (W16M_BLK(m))->at008.u32 = 0x3c000000;
            (W16M_BLK(m))->at025 = 1;
            W16M_R562(m) |= 1;
            (W16M_BLK(m))->at056 = 0;
            if (m->own)
                Sound_PlayNamedFlags((g_strAFXHGWHEB), 0xfffff830u, 0, 5, 0x150);
        }
        return;
    }
    if ((int8_t)(W16M_BLK(m))->at056 != 0 && !((double)(W16M_BLK(m))->at008.f32 > ((double)g_moveK0Point0078125)) &&
        !(W16M_CODE(m->node) == 0x53 && (int8_t)((const uint8_t *)(uintptr_t)m->node->name)[1] == 0x41) && rec->noShotCount == 0 &&
        (W16M_R562(m) & 0x60e) == 0) {
        if ((W16M_R562(m) & 1) == 0) {
            (W16M_BLK(m))->at008.u32 = 0;
            (W16M_BLK(m))->at025 = 1;
            rec->at607 = 1;
            rec->at60f.u32 = rec->at60b.u32;
            if (m->own) {
                STATS->at110 = (uint16_t)(STATS->at110 + 1);
                Sound_PlayNamedSlot((g_strAFXHGWEN), 0xfffff830u, 0, 5, 0x50);
            }
        } else {
            if (m->own) {
                Sound_StopByName((g_strAFXHGWHEC));
                Sound_PlayNamedSlot((g_strAFXHGWDE), 0xfffff830u, 0, 5, 0x50);
            }
            W16M_R562(m) &= 0xfffe;
        }
        return;
    }
    if ((W16M_R562(m) & 1) == 0)
        return;
    /* 1.2 (0x1005d75c): +0x560 bit 0x20 cuts the jets whatever the throttle */
    if (((rec->stateFlags & 0x20) != 0 || !((double)(W16M_BLK(m))->at008.f32 > ((double)g_moveKZero))) &&
        (g_netActive == 0 || m->own || (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf))) {
        if (m->own) {
            Sound_StopByName((g_strAFXHGWHED));
            Sound_PlayNamedSlot((g_strAFXHGWDEB), 0xfffff830u, 0, 5, 0x50);
        }
        W16M_R562(m) &= 0xfffe;
        return;
    }
    {
        uint32_t a, b, c;

        Node_GetPosition(rec->at4c0, &a, &b, &c);
        Fx_NewTrailA(W16M_F(a), W16M_F(b), W16M_F(c), -rec->at548.f32, -rec->at54c.f32, -rec->at550.f32);
        Node_GetPosition(rec->at4c4, &a, &b, &c);
        Fx_NewTrailA(W16M_F(a), W16M_F(b), W16M_F(c), -rec->at548.f32, -rec->at54c.f32, -rec->at550.f32);
        if (m->own) {
            double d = Vec_Length(rec->at548.f32, rec->at54c.f32, rec->at550.f32);

            Sound_SetByName((g_strAFXHGWHEE),
                         (uint32_t)W16M_Ftol(d * ((double)g_moveK200) + ((double)g_moveK13538)));
        }
    }
}

/* The turret / torso (+0x490), the head (+0x48c) and the unit's aim angles. */
static void W16M_Aim(W16Move *m)
{
    GearPtr rec = m->rec;
    UnitPtr unit = m->unit;
    int32_t kind = (int32_t)m->kind;
    float tilt;

    if (kind == 1 || kind == 9)
        tilt = (float)((double)rec->ramp14.value.f32 / ((double)g_moveKThree));
    else if (kind == 4 || kind == 10)
        tilt = 0.0f;
    else
        tilt = (float)((double)rec->ramp14.value.f32 * ((double)g_moveKHalf));
    if (rec->at490 != 0) {
        Segment seg;
        uint32_t saved = 0, a, b, c;
        float tx, ty, tz, t2d0, pitch;
        double len, q;

        if ((W16M_R562(m) & 4) != 0 || (W16M_R562(m) & 0x400) != 0) {
            Node_WorldPoint(unit->at04c, (float *)&a, (float *)&b,
                         (float *)&c);
            saved = rec->ramp14.value.u32;
            rec->ramp14.value.f32 = (float)((double)rec->ramp14.value.f32 - W16M_F(a));
        }
        Weapon_MuzzleRay(unit, &seg);
        if ((W16M_R562(m) & 4) != 0 || (W16M_R562(m) & 0x400) != 0)
            rec->ramp14.value.u32 = saved;
        t2d0 = (float)Weapon_RangeOfSlot(unit);
        Segment_PointAt(&seg, t2d0);
        Node_GetPosition(rec->at490, &a, &b, &c);
        tx = (float)((double)seg.endX.f32 - W16M_F(a));
        ty = (float)((double)seg.endY.f32 - W16M_F(b));
        tz = (float)((double)seg.endZ.f32 - W16M_F(c));
        len = Vec_Length(tx, ty, tz);
        q = (double)ty / len;
        q = W16M_ASIN(q) * g_moveK57Point2958;
        pitch = (float)(-q - (double)tilt);
        if (kind == 1 || kind == 9) {
            if (rec->aimNode != 0)
                Node_SetRotation(rec->aimNode,
                             W16M_B((float)((double)pitch / ((double)g_moveKTwo))),
                             W16M_B((float)((double)rec->ramp04.value.f32 / ((double)g_moveKTwo))), 0, 1);
            if (W16M_CODE(m->node) != 0x53)
                Node_SetRotation(rec->at490, W16M_B(pitch),
                             W16M_B((float)((double)rec->ramp04.value.f32 / ((double)g_moveKTwo))), 0, 0);
        } else {
            Node_SetRotation(rec->at490, W16M_B(pitch), 0, 0, 0);
        }
    }
    if (rec->at48c != 0) {
        if (kind == 1 || kind == 9) {
            if ((rec->stateFlags & 0x2000) != 0)
                unit->at070.f32 = (float)((double)rec->ramp14.value.f32 / ((double)g_moveKTwo) + m->roll);
            else
                unit->at070.f32 = m->roll;
        } else {
            if ((rec->stateFlags & 0x2000) != 0)
                unit->at070.f32 = tilt;
            else
                unit->at070.u32 = 0;
        }
        unit->at074.u32 = rec->ramp04.value.u32;
        unit->at078 = 0;
        if (kind == 1 || kind == 9)
            Node_SetRotation(rec->at48c, W16M_B((float)((double)tilt / ((double)g_moveKTwo))),
                         W16M_B((float)((double)rec->ramp04.value.f32 / ((double)g_moveKOneAndHalf))), unit->at078, 1);
        else if (kind == 4 || kind == 10)
            Node_SetRotation(rec->at48c, 0, unit->at074.u32, 0, 1);
        else
            Node_SetRotation(rec->at48c, unit->at070.u32, unit->at074.u32, unit->at078, 1);
    } else {
        unit->at070.f32 = m->roll;
    }
    if (m->own && W16M_CODE(m->node) != 0x53) {
        double k = ((double)g_camera->fov.f32 - g_moveKOne) *
                   g_moveK0Point14 + g_moveKOne;

        unit->at074.f32 = (float)((double)rec->ramp04.value.f32 * k);
    }
}

// FUNCTION: HGSIM 0x1006e22c
void __cdecl Unit_MoveFrame(GearPtr rec)
{
    W16Move m;
    float heading;

    memset(&m, 0, sizeof(m));
    if (rec == 0)
        return;
    m.rec = rec;
    m.unit = rec->unit;
    m.node = m.unit->node;
    if ((rec->mode.u32 == 4 && m.unit->at080 != 0) || (rec->stateFlags & 0x100) != 0)
        return;
    m.own = m.unit->number.u32 == g_playerSelf;
    m.slot = ANIM_STEP_AT(m.unit->number.u32);
    m.unit->at15c = 0;
    m.kind = m.unit->kind.u32;
    m.ground0 = m.unit->at07c.f32;
    W16M_Timers(&m);
    if (m.unit->at080 != 0 && (int8_t)(W16M_BLK(&m))->jumpjetEnabled == 0 && rec->at518 == 0)
        W16M_Drive(&m);
    else
        W16M_Air(&m);
    W16M_Jets(&m);
    W16M_Axis(m.ax, &m.vx, &m.dx);
    W16M_Axis(m.az, &m.vz, &m.dz);
    if (!(W16M_FABS((double)m.vx) >= ((double)g_moveK0Point0625))) {
        m.vx = 0.0f;
        m.dx = 0.0f;
    }
    if (!(W16M_FABS((double)m.vz) >= ((double)g_moveK0Point0625))) {
        m.vz = 0.0f;
        m.dz = 0.0f;
    }
    if ((W16M_Eq(m.vy, ((double)g_moveKZero)) && W16M_Eq(m.lift, ((double)g_moveKZero))) || g_steerOn == 0)
        m.dy = 0.0f;
    else
        W16M_Axis(m.lift, &m.vy, &m.dy);
    rec->at554[0] = m.vx;
    rec->at554[1] = m.vy;
    rec->at554[2] = m.vz;
    if (!W16M_Collide(&m))
        return;
    if (!W16M_Land(&m))
        return;
    W16M_Place(&m);
    W16M_Stance(&m);
    W16M_Dodge(&m);
    Node_Update(m.unit->node);
    if (m.own) {
        if (W16M_CODE(m.node) == 0x53) {
            rec->ramp04.target.u32 = 0;
            rec->ramp04.value.u32 = 0;
        }
        Weapon_UpdateRange((void *)m.unit);
    }
    W16M_Aim(&m);
    heading = m.unit->heading.f32;
    m.unit->at0d0.f32 = Math_SinTable(heading);
    m.unit->at0cc.f32 = Math_SinTable((float)((double)heading + ((double)g_unitK90B)));
}
