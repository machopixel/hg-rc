#include "../data/segment.h"
#include "blast_damage.h"
#include "../data/matchstats.h"
#include "../data/targetrecord.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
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
#include "../fx/fx_switch.h"
#include "../libm/hg_math.h"
#include "../data/shots.h"
#include "../data/weapons.h"
#include "../data/netgame.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/state9.h"
#include "../ai/group_leader_3.h"
#include "../fx/fx_new.h"
#include "../gear/gear_explode.h"
#include "../render/light_set_3.h"
#include "../sound/radio_send.h"
#include "../util/math_atan.h"
#include "../util/segment_advance.h"
#include "../util/segment_compute.h"
#include "../util/segment_step.h"
#include "../util/vec_length.h"
#include "shot_release.h"
#include "../world/box_set.h"
#include "../view/camera_shake.h"
static const float g_shotKTwo = 2.0f;  /* (was 0x1011123c) */
static const float g_shotK250 = 250.0f;  /* (was 0x10111244) */

typedef double(__cdecl *W10_2SFmodFn)(double x, double y);

#define W10_2S_SELF() g_playerSelf

typedef union {
    float f;
    uint32_t u;
} W10_2SBits;

/* one axis of the shot's step: pos += (dt * acc * 0.5 + vel) * dt and vel += (float)(dt * acc), in the x87's
 * double precision with the product kept unrounded for the position */
static void W10_2S_Step(int32_t dt, float acc, float *vel, float *pos)
{
    double d = (double)dt * (double)acc;
    float t = (float)d;

    *pos = (float)((d * (double)g_shotKHalfC + (double)*vel) * (double)dt + (double)*pos);
    *vel = (float)((double)*vel + (double)t);
}

// FUNCTION: HGSIM 0x100225c7
void __cdecl Shot_StepGrenade(int idx)
{
    ShotRecord *p = &g_shots[idx];
    int32_t dt = ((s32a)g_frameTime);
    W10_2SBits sx, sy, sz, ex, ey, ez;
    float vx, vy, vz;
    Segment seg;
    uint32_t loc88[4];
    MdlPtr hitrec = 0;
    uint16_t flags = 0;
    int hit, hitUnit = 0;
    double len;

    Node_GetPosition(p->node, &sx.u, &sy.u, &sz.u);
    vx = p->vel[0].f;
    vy = p->vel[1].f;
    vz = p->vel[2].f;
    ex = sx;
    ey = sy;
    ez = sz;
    W10_2S_Step(dt, p->accel[0].f, &vx, &ex.f);
    W10_2S_Step(dt, p->accel[1].f, &vy, &ey.f);
    W10_2S_Step(dt, p->accel[2].f, &vz, &ez.f);
    Box_Set(&seg, sx.f, sy.f, sz.f, ex.f, ey.f, ez.f);
    len = Vec_Length((float)((double)ex.f - sx.f), (float)((double)ey.f - sy.f), (float)((double)ez.f - sz.f));
    if (len > (double)g_shotK3000)
        Segment_ComputeLength(&seg);
    else
        Segment_Compute(&seg);

    if ((p->active.u & 0x8000) != 0) {
        hit = 1;
        if (p->aim[1].u == 0x200)
            hitrec = Node_Object(UNIT(p->aim[0].u)->node);
        else if (p->aim[1].u == 0x400)
            hitrec = (SceneObj_Object((int)TGT_AT(p->aim[0].u)->object.u32));
    } else {
        MdlPtr found = 0;

        hit = Collide_SegmentCells(&seg, &found, (int)p->owner.u);
        hitrec = found;
    }

    if (hit != 0 && hitrec != 0) {
        MdlPtr hr = hitrec;

        flags = hr->flags2;
        g_shotHitter = p->owner.u;
        if ((flags & 0x100) != 0) {
            uint32_t tgt = hr->level;
            GearPtr rec;
            UnitPtr unit;
            float ang;

            hitUnit = 1;
            if ((Weapon_Get((int32_t)(p->weapon.u))->flags86.u & 8) != 0 && Rand_Mod(100) < 10) {
                rec = UNIT(tgt)->gearRec;
                if (rec->mode.u32 == 2 && rec->atbb7[2] == 0 && (rec->stateFlags & 0x20) == 0) {
                    if (tgt == W10_2S_SELF())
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
            /* the heading difference wrapped by fmod; the original never reads the result back */
            unit = PTRTAB(tgt);
            ang = (float)((double)unit->heading.f32 - Math_AtanTable(p->vel[0].f, p->vel[2].f));
            (void)hg_fmod((double)ang, 360.0);

            if (g_shotHitter == W10_2S_SELF()) {
                (UNIT(tgt)->gearRec)->atc41 = hr->owner;
                switch (Unit_SideOf((int)tgt)) {
                case 0: STATS->at019++; break;
                case 1: STATS->at015++; break;
                case 2: STATS->at017++; break;
                }
            }
            if (((int32_t)g_shotHitter) >= 0 && (PTRTAB(g_shotHitter))->group.u32 == (PTRTAB(W10_2S_SELF()))->group.u32) {
                switch (Unit_SideOf((int)tgt)) {
                case 0: STATS->at02e++; break;
                case 1: STATS->at032++; break;
                case 2: STATS->at030++; break;
                }
            }
            if (tgt == W10_2S_SELF())
                STATS->at01b++;
            if ((PTRTAB(tgt))->group.u32 == (PTRTAB(W10_2S_SELF()))->group.u32)
                STATS->at034++;
            if (g_netRole == 0 || (UNIT(tgt)->driver.u32 == 3 && UNIT(tgt)->owner.u32 == W10_2S_SELF()) ||
                (tgt == W10_2S_SELF() && g_shotHitter != W10_2S_SELF())) {
                rec = UNIT(tgt)->gearRec;
                rec->heat.f32 = (float)((double)rec->heat.f32 + (double)p->value5c.f);
                Damage_Apply((int32_t)p->owner.u, UNIT(tgt)->gearRec, 1, p, (int32_t)hr->key);
            }
            if (tgt == W10_2S_SELF()) {
                p->kindCopy.u |= 0x4000;
                if (hr->key == 1 || hr->key == 2)
                    p->kindCopy.u |= 0x2000;
                Camera_Shake(vx, vy, vz);
            }
            Unit_SetFlagsNamed((int)p->owner.u, tgt);
        } else if ((flags & 0x200) != 0) {
            vx = -vx;
            vz = -vz;
        } else if ((flags & 0x400) != 0) {
            p->kindCopy.u |= 0x200;
        } else if ((flags & 0x800) != 0) {
            p->kindCopy.u |= 0x400;
            vx = (float)((double)vx / (double)g_shotKTwo);
            vz = (float)((double)vz / (double)g_shotKTwo);
            vy = -(float)((double)vy / (double)g_shotKTwo);
            /* 1.2 (0x100191d7): dust where the grenade bounces, by the ground kind +0x8e */
            if (W32_PARTICLES())
                BounceDust_Start(sx.f, sy.f, sz.f, vx, vy, vz, 2, (int32_t)p->weapon.u);
        } else {
            vx = -vx;
            vz = -vz;
        }
    } else if (!((double)ey.f >= (double)g_shotKZero)) {
        /* below the ground plane: the ground height comes back as the new y; the original then tests y below it,
         * which only an unordered height passes */
        float g = (float)Cell_TestPoint(ex.f, ey.f, ez.f);

        ey.f = g;
        if (!(ey.f >= g)) {
            p->kindCopy.u |= 0x400;
            Segment_StepTo(&seg, g);
        }
    }

    if (p->value34.i <= 0 || hitUnit != 0) {
        Shot_Release(hitrec, idx, 1, ex.u, ey.u, ez.u, ex.u, ey.u, ez.u);
        return;
    }
    if (p->kind.u == 0x3e || p->kind.u == 0x3f) {
        int i;

        for (i = 0; i < 0x200; i++) {
            ShotRecord *q = &g_shots[i];
            W10_2SBits a, b, c, d, e, f;
            double dist;

            if (q->active.u == 0 || q->kind.u != 5)
                continue;
            Node_GetPosition(p->node, &a.u, &b.u, &c.u);
            Node_GetPosition(q->node, &d.u, &e.u, &f.u);
            dist = Vec_Length((float)((double)a.f - d.f), (float)((double)b.f - e.f), (float)((double)c.f - f.f));
            if (!(dist >= (double)g_shotK250))
                p->active.u |= 0x8000;
        }
    }
    if (p->aim[1].u != 0 && p->value30.i > p->homing.i)
        Shot_AimAtTarget(p, ex.f, ey.f, ez.f, &vx, &vy, &vz);
    if (!(Cell_TestPoint(ex.f, ey.f, ez.f) >= (double)ey.f))
        Node_SetLocalPosition(p->node, ex.u, ey.u, ez.u);
    Node_Update(p->node);
    p->vel[0].f = vx;
    p->vel[1].f = vy;
    p->vel[2].f = vz;
    loc88[1] = ex.u;
    loc88[2] = ey.u;
    loc88[3] = ez.u;
    Light_Set((int32_t)p->light.u, 1, loc88);
    if (p->watched.u != 0) {
        g_shotWatch.watched = (uint32_t)idx;
        g_missileView.from[0] = ex.u;
        g_missileView.from[1] = ey.u;
        g_missileView.from[2] = ez.u;
        g_missileView.angle = (float)Math_AtanTable(vx, vz);
        g_missileView.word20 = 0;
        g_missileView.word24 = 0;
        g_missileView.started = 1;
    }
    {
        float dx = (float)((double)ex.f - sx.f), dy = (float)((double)ey.f - sy.f), dz = (float)((double)ez.f - sz.f);

        switch (p->kind.u) {
        case 0x38:
        case 0x39:
            Fx_NewSmoke(sx.u, sy.u, sz.u, dx, dy, dz);
            break;
        case 0x3f:
            Fx_NewDustFast(sx.f, sy.f, sz.f, dx, dy, dz);
            Fx_NewTrailScatter(sx.f, sy.f, sz.f, dx, dy, dz);
            break;
        case 0x40:
        case 0x41:
            Fx_NewTrailScatter(sx.f, sy.f, sz.f, dx, dy, dz);
            break;
        case 0x3d:
        case 0x3e:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
            if ((p->flags7e.u & 0x40) != 0)
                Fx_NewTrailScatter(sx.f, sy.f, sz.f, dx, dy, dz);
            else
                Fx_NewDustFast(sx.f, sy.f, sz.f, dx, dy, dz);
            break;
        }
    }
}
