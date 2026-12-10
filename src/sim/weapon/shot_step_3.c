#include "../data/segment.h"
#include "shot_step_2.h"
#include "../data/matchstats.h"
#include "../data/targetrecord.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "blast_damage.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../world/collide_nearest.h"
#include "obj_box.h"
#include "../world/obj_bounds.h"
#include "../world/collide_segment.h"
#include "shot_add.h"
#include "../ai/radio_expire.h"
#include "../ai/unit_pick.h"
#include "../misc/fns_1004.h"
#include "../gear/gearflags_bit10.h"
#include "../hud/render_submit.h"
#include "../ai/group_profile.h"
#include "damage_part.h"
#include "gear_explode.h"
#include "../fx/vec_length.h"
#include "../gear/obj_tree.h"
#include "fx_new.h"
#include "../ai/segment_compute.h"
#include <stdint.h>
#include "cd_drive.h"
#include "../fx/fx_step.h"
#include "../ai/segment_advance.h"
#include "../world/node_set.h"
#include "../world/sceneobj_all.h"
#include "../libm/hg_math.h"
#include "../data/shots.h"
#include "../data/weapons.h"
#include "../data/netgame.h"
#include "../data/hud.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../ai/group_leader_3.h"
#include "../ai/target_damage.h"
#include "../fx/fx_new.h"
#include "../gear/gear_explode.h"
#include "../input/force_request12.h"
#include "../render/light_set_3.h"
#include "../sound/radio_send.h"
#include "../util/math_atan.h"
#include "../util/segment_advance.h"
#include "../util/segment_step.h"
#include "../util/vec_length.h"
#include "shot_release.h"
#include "../world/box_set.h"
#include "../view/camera_shake.h"

typedef double(__cdecl *W29FmodFn)(double x, double y);

#define W29_SELF() g_playerSelf

typedef union {
    float f;
    uint32_t u;
} W29Bits;

/* one axis of the shot's step, as Shot_StepGrenade: pos += (dt * acc * 0.5 + vel) * dt and vel += (float)(dt * acc) */
static void W29_Step(int32_t dt, float acc, float *vel, float *pos)
{
    double d = (double)dt * (double)acc;
    float t = (float)d;

    *pos = (float)((d * (double)g_shotKHalfC + (double)*vel) * (double)dt + (double)*pos);
    *vel = (float)((double)*vel + (double)t);
}

// FUNCTION: HGSIM 0x100232d7
void __cdecl Shot_StepProjectile(int idx)
{
    ShotRecord *p = &g_shots[idx];
    int32_t dt = ((s32a)g_frameTime);
    W29Bits n0, n1, n2;                      /* the node's position this frame (the path's end) */
    W29Bits ix, iy, iz;                      /* the impact point */
    W29Bits bx, by, bz;                      /* a point just before it */
    W29Bits px, py, pz;                      /* the position the shot moves on from */
    float vx, vy, vz;
    Segment seg;
    uint32_t loc[4];
    uint32_t tgt = 0xffffffffu; MdlPtr hitrec = 0;
    uint16_t flags = 0;
    int forced = 0, found = 0;

    Node_GetPosition(p->node, &n0.u, &n1.u, &n2.u);
    Box_Set(&seg, p->pos[0].f, p->pos[1].f, p->pos[2].f, n0.f, n1.f, n2.f);
    Segment_ComputeLength(&seg);
    if ((p->active.u & 0x8000) != 0) {
        forced = 1;
        if (p->aim[1].u == 0x200)
            hitrec = Node_Object(UNIT(p->aim[0].u)->node);
        else if (p->aim[1].u == 0x400)
            hitrec = (SceneObj_Object((int)TGT_AT(p->aim[0].u)->object.u32));
        bx = ix = n0;
        by = iy = n1;
        bz = iz = n2;
    } else {
        MdlPtr hitword = 0;

        found = Collide_SegmentCells(&seg, &hitword, (int)p->owner.u);
        hitrec = hitword;
        if (found != 0) {
            ix.f = seg.endX.f32;
            iy.f = seg.endY.f32;
            iz.f = seg.endZ.f32;
            bx.f = (float)((double)ix.f - (double)g_shotKHundred * (double)seg.dirX.f32);
            by.f = (float)((double)iy.f - (double)g_shotKHundred * (double)seg.dirY.f32);
            bz.f = (float)((double)iz.f - (double)g_shotKHundred * (double)seg.dirZ.f32);
        } else {
            ix.u = iy.u = iz.u = 0;          /* not read on this path (set again below before any use) */
            bx = ix;
            by = iy;
            bz = iz;
        }
    }
    p->pos[0].f = n0.f;
    p->pos[1].f = n1.f;
    p->pos[2].f = n2.f;
    vx = p->vel[0].f;
    vy = p->vel[1].f;
    vz = p->vel[2].f;
    px = n0;
    py = n1;
    pz = n2;

    if ((forced != 0 || found != 0) && hitrec != 0) {
        MdlPtr hr = hitrec;

        flags = hr->flags2;
        g_shotHitter = p->owner.u;
        if ((flags & 0x100) != 0) {
            GearPtr rec;
            UnitPtr unit;
            float ang;

            tgt = hr->level;
            if ((Weapon_Get((int32_t)(p->weapon.u))->flags86.u & 8) != 0 && Rand_Mod(100) < 10) {
                rec = UNIT(tgt)->gearRec;
                if (rec->mode.u32 == 2 && rec->atbb7[2] == 0 && (rec->stateFlags & 0x20) == 0) {
                    if (tgt == W29_SELF())
                        Radio_SendOrder(0x2a, -1);
                    else
                        Unit_StartAction(rec->unit, 10, 0, 1);
                    rec->noShotCount = 0x21f;
                }
            }
            UNIT(tgt)->effectNumber.u32 &= 0x7fffffffu;
            UNIT(tgt)->effectNumber.u32 = (uint32_t)(int32_t)(int16_t)g_shotHitter & 0xffffu;
            p->kindCopy.u |= 0x100;
            if ((p->flags7e.u & 0x40) != 0)
                p->kindCopy.u |= 0x1000;
            /* the heading difference wrapped by fmod; the original never reads the wrapped value back */
            unit = PTRTAB(tgt);
            ang = (float)((double)unit->heading.f32 - Math_AtanTable(p->vel[0].f, p->vel[2].f));
            ang = (float)hg_fmod((double)ang, 360.0);
            /* 1.2 (0x10019f1d): a force-feedback jolt from that heading when the own unit is hit (1.2 also turns a copy
               to 0..360 and by 180, and never reads it) */
            if (g_forceFeedback != 0 && tgt == W29_SELF())
                Force_Request12(0xf, Render_Ftol((double)ang), 0x32, 0);
            if (g_shotHitter == W29_SELF()) {
                switch (Unit_SideOf((int)tgt)) {
                case 0: STATS->at019++; break;
                case 1: STATS->at015++; break;
                case 2: STATS->at017++; break;
                }
            }
            if (((int32_t)g_shotHitter) >= 0 && (PTRTAB(g_shotHitter))->group.u32 == (PTRTAB(W29_SELF()))->group.u32) {
                switch (Unit_SideOf((int)tgt)) {
                case 0: STATS->at02e++; break;
                case 1: STATS->at032++; break;
                case 2: STATS->at030++; break;
                }
            }
            if (tgt == W29_SELF())
                STATS->at01b++;
            if ((PTRTAB(tgt))->group.u32 == (PTRTAB(W29_SELF()))->group.u32)
                STATS->at034++;
            if (g_netRole == 0 || (UNIT(tgt)->driver.u32 == 3 && UNIT(tgt)->owner.u32 == W29_SELF()) ||
                (tgt == W29_SELF() && g_shotHitter != W29_SELF())) {
                rec = UNIT(tgt)->gearRec;
                rec->heat.f32 = (float)((double)rec->heat.f32 + (double)p->value5c.f);
                Damage_Apply((int32_t)p->owner.u, UNIT(tgt)->gearRec, 1, p, (int32_t)hr->key);
            }
            if (tgt == W29_SELF()) {
                p->kindCopy.u |= 0x4000;
                if (hr->key == 1 || hr->key == 2)
                    p->kindCopy.u |= 0x2000;
                Camera_Shake(vx, vy, vz);
            }
            Unit_SetFlagsNamed((int)p->owner.u, tgt);
        } else if ((flags & 0x200) != 0) {
            p->kindCopy.u |= 0x200;
            Target_Damage(p->owner.u, (const void *)(uintptr_t)hitrec, (float)(double)p->value70.u, ix.u, iy.u,
                         iz.u);
        } else if ((flags & 0x400) != 0) {
            p->kindCopy.u |= 0x200;
        } else {
            p->kindCopy.u |= 0x400;
        }
    } else if (!((double)n1.f >= (double)g_shotKZero)) {
        float g = (float)Cell_TestPoint(n0.f, n1.f, n2.f);

        if (!((double)n1.f >= (double)g)) {
            forced = 1;
            p->kindCopy.u |= 0x400;
            /* deliberate fix: with no hit found the original cuts a segment it never built
               ([ebp-0xdc]); the impact point is where the shot's own path (seg) meets the ground, as with a hit */
            Segment_StepTo(&seg, g);
            bx.f = ix.f = seg.endX.f32;
            by.f = iy.f = seg.endY.f32;
            bz.f = iz.f = seg.endZ.f32;
        }
    }

    if (forced != 0 || found != 0) {
        if ((flags & 0x100) != 0) {
            if (tgt == W29_SELF() && (p->kind.u == 0x3e || p->kind.u == 0x3f))
                STATS->at10e++;
            Shot_Release(hitrec, idx, 1, ix.u, iy.u, iz.u, Bits_OfFloat(vx), Bits_OfFloat(vy), Bits_OfFloat(vz));
        } else {
            Shot_Release(hitrec, idx, 1, ix.u, iy.u, iz.u, bx.u, by.u, bz.u);
        }
        return;
    }
    if (p->value34.i <= 0) {
        Shot_Release(hitrec, idx, 0, px.u, py.u, pz.u, px.u, py.u, pz.u);
        return;
    }
    if (p->kind.u == 0x3e || p->kind.u == 0x3f) {
        int i;

        if (Unit_SideOf((int)p->owner.u) == 1 && p->active.u != 0) {
            Node_GetPosition(p->node, (uint32_t *)&g_hudShotMarkAt->x, (uint32_t *)&g_hudShotMarkAt->y,
                         (uint32_t *)&g_hudShotMarkAt->z);
            g_hudShotMarkAt->owner = p->owner.u;
            g_hudShotMarkAt->active = 1;
        }
        for (i = 0; i < 0x200; i++) {
            ShotRecord *q = &g_shots[i];
            W29Bits a, b, c, d, e, f;
            double dist;

            if (q->active.u == 0 || q->kind.u != 5)
                continue;
            Node_GetPosition(p->node, &a.u, &b.u, &c.u);
            Node_GetPosition(q->node, &d.u, &e.u, &f.u);
            dist = Vec_Length((float)((double)a.f - d.f), (float)((double)b.f - e.f), (float)((double)c.f - f.f));
            if (!(dist >= (double)g_shotK500)) {
                /* the original compares its unset [ebp-0x2c] here (no unit hit on this path); no shipped data
                   makes a type-5 shot, so this never runs; tgt is -1 here */
                if (tgt == W29_SELF())
                    STATS->at10c++;
                p->active.u |= 0x8000;
            }
        }
    }
    if (p->value152.u == 0) {
        W29_Step(dt, p->accel[0].f, &vx, &px.f);
        W29_Step(dt, p->accel[1].f, &vy, &py.f);
        W29_Step(dt, p->accel[2].f, &vz, &pz.f);
    } else {
        p->value152.u = 0;
    }
    if (p->aim[1].u != 0 && p->value30.i > p->homing.i)
        Shot_AimAtTarget(p, px.f, py.f, pz.f, &vx, &vy, &vz);
    Node_SetLocalPosition(p->node, px.u, py.u, pz.u);
    Node_Update(p->node);
    p->vel[0].f = vx;
    p->vel[1].f = vy;
    p->vel[2].f = vz;
    loc[1] = px.u;
    loc[2] = py.u;
    loc[3] = pz.u;
    Light_Set((int32_t)p->light.u, 1, loc);
    if (p->watched.u != 0) {
        g_shotWatch.watched = (uint32_t)idx;
        g_missileView.from[0] = px.u;
        g_missileView.from[1] = py.u;
        g_missileView.from[2] = pz.u;
        g_missileView.angle = (float)Math_AtanTable(vx, vz);
        g_missileView.word20 = 0;
        g_missileView.word24 = 0;
        g_missileView.started = 1;
    }
    {
        float dx = (float)((double)px.f - n0.f), dy = (float)((double)py.f - n1.f), dz = (float)((double)pz.f - n2.f);

        switch (p->kind.u) {
        case 0x38:
        case 0x39:
            Fx_NewSmoke(n0.u, n1.u, n2.u, dx, dy, dz);
            break;
        case 0x3f:
            Fx_NewDustFast(n0.f, n1.f, n2.f, dx, dy, dz);
            Fx_NewTrailScatter(n0.f, n1.f, n2.f, dx, dy, dz);
            break;
        case 0x40:
        case 0x41:
        case 0x46:
        case 0x47:
        case 0x48:
            Fx_NewTrailScatter(n0.f, n1.f, n2.f, dx, dy, dz);
            break;
        case 0x45:
            Fx_NewDustFast(n0.f, n1.f, n2.f, dx, dy, dz);
            break;
        case 0x3d:
        case 0x3e:
        case 0x42:
        case 0x43:
        case 0x44:
            if ((p->flags7e.u & 0x40) != 0)
                Fx_NewTrailScatter(n0.f, n1.f, n2.f, dx, dy, dz);
            else
                Fx_NewDustFast(n0.f, n1.f, n2.f, dx, dy, dz);
            break;
        }
    }
}
