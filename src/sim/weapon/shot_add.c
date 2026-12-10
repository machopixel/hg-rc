#include "shot_add.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../util/hudobj_init.h"
#include "../world/obj_floor.h"
#include "cache_use.h"
#include "../world/obj_bounds.h"
#include "../world/collide_segment.h"
#include "../world/model_get.h"
#include "../ai/unit_pick.h"
#include "../gear/gear_defer.h"
#include "../files/input_free.h"
#include "../ai/debug_file.h"
#include "../fx/vec_length.h"
#include "../world/node_next.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../debug/fns.h"
#include "weapon_set.h"
#include "../world/look_alloc.h"
#include "../fx/fx_move.h"
#include "weapon_check.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../world/cache_dump.h"
#include "shot_step.h"
#include "blast_damage.h"
#include "shot_step_2.h"
#include "../gear/obj_tree.h"
#include "../world/keyboard_flush.h"
#include "../fx/palette_load.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/radio.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "../util/math_atan.h"
#include "../util/vec_length.h"
#include "../world/fields.h"
static const double g_shotK57Point2958 = 57.29577951308232;  /* (was 0x10111258) */
static const float g_shotK0Point95 = 0.949999988f;  /* (was 0x10111254) */

// FUNCTION: HGSIM 0x10021d65
void __cdecl Shot_TickAll(void)
{
    int i;

    if (g_hudShotMarkAt != 0)
        g_hudShotMarkAt->active = 0;
    for (i = 0; i < 0x200; i++) {
        ShotRecord *e = &g_shots[i];

        if (e->active.u == 0 || e->node == 0)
            continue;
        e->value30.u += g_frameTime;
        e->value34.u -= g_frameTime;
        if (e->value4c.u == 0)
            Shot_StepProjectile(i);
        else if (e->value4c.u == 3)
            Shot_StepGrenade(i);
    }
    if (g_simRunning != 0)
        return;
    for (i = 0; i < 0x14; i++) {
        ShotRecord *e = &g_beams[i];

        if (e->active.u == 0)
            continue;
        e->value30.u += g_frameTime;
        e->value34.u -= g_frameTime;
        Shot_StepBeam(i);
    }
}

// FUNCTION: HGSIM 0x100241ed
void __cdecl Shot_AimAtTarget(ShotRecord *obj, float x, float y, float z, float *p, float *q, float *r)
{
    union { uint32_t u; float f; } tx, ty, tz, ox, oy, oz;
    float dx, dy, dz, len, height, angle;
    double l, s;

    if (obj->aim[0].i < 0)
        return;
    if (obj->aim[1].u == 0x200) {
        UnitPtr t = PTRTAB(obj->aim[0].u);

        if ((t->flags.s16 & 2) != 0 || (t->flags.s16 & 4) != 0) {
            obj->accel[2].u = 0;
            obj->accel[1].u = 0;
            obj->accel[0].u = 0;
            obj->aim[1].u = 0;
            return;
        }
        tx.u = t->posX.u32;
        ty.u = t->posY.u32;
        tz.u = t->posZ.u32;
    } else if (obj->aim[1].u == 0x400) {
        TargetRecord *e = TGT_AT(obj->aim[0].u);

        if ((e->flags.s16 & 4) != 0) {
            obj->accel[2].u = 0;
            obj->accel[1].u = 0;
            obj->accel[0].u = 0;
            obj->aim[1].u = 0;
            return;
        }
        SceneObj_GetPosition((int)e->object.u32, &tx.u, &ty.u, &tz.u);
    } else {
        return;
    }
    dx = (float)((double)tx.f - (double)x);
    dy = (float)((double)ty.f - (double)y);
    dz = (float)((double)tz.f - (double)z);
    l = Vec_Length(dx, dy, dz);
    len = (float)l;
    if (!(l > (double)g_shotKHundred))
        obj->active.u |= 0x8000;
    dx = (float)((double)dx / (double)len);
    dy = (float)((double)dy / (double)len);
    dz = (float)((double)dz / (double)len);
    if (!((double)len >= (double)g_shotK3000)) {
        *p = (float)((double)*p * (double)g_shotK0Point95);
        *q = (float)((double)*q * (double)g_shotK0Point95);
        *r = (float)((double)*r * (double)g_shotK0Point95);
    }
    ox.u = obj->vel[0].u;
    oy.u = obj->vel[1].u;
    oz.u = obj->vel[2].u;
    Vec_NormaliseTable(&ox.f, &oy.f, &oz.f);
    if ((obj->weaponFlags.u & 0x10) != 0) {
        float k = (float)(int32_t)(g_frameTime * 4u * 0xb5u);
        float sx = (float)(((double)dx - (double)ox.f - (double)obj->accel[0].f) * (double)k);
        float sy = (float)(((double)dy - (double)oy.f - (double)obj->accel[1].f) * (double)k);
        float sz = (float)(((double)dz - (double)oz.f - (double)obj->accel[2].f) * (double)k);

        obj->accel[0].f = (float)((double)obj->accel[0].f + (double)sx);
        if ((obj->flags7e.u & 0x20) == 0 && (obj->flags7e.u & 1) != 0)
            obj->accel[1].f = (float)((double)obj->accel[1].f + (double)sy);
        obj->accel[2].f = (float)((double)obj->accel[2].f + (double)sz);
    } else {
        obj->accel[0].f = (float)((double)dx - (double)ox.f);
        if ((obj->flags7e.u & 0x20) == 0 && (obj->flags7e.u & 1) != 0)
            obj->accel[1].f = (float)((double)dy - (double)oy.f);
        obj->accel[2].f = (float)((double)dz - (double)oz.f);
    }
    height = (float)((double)Math_AtanTable(ox.f, oz.f));
    s = W8T_CALL_100fcc74((double)oy.f) * g_shotK57Point2958;
    angle = (float)-s;
    if ((obj->flags7e.u & 0x20) != 0 && (obj->flags7e.u & 1) != 0)
        Node_SetRotation(obj->node, Bits_OfFloat(angle), 0, 0, 0);
    else
        Node_SetRotation(obj->node, Bits_OfFloat(angle), Bits_OfFloat(height), 0, 0);
}
