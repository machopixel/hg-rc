#include "blast_damage.h"
#include "../data/shots.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../world/collide_segment.h"
#include "../util/vec_normalise.h"
#include "../hud/hud_draw_12.h"
#include "../hud/hud_damage_2.h"
#include "../fx/vec_length.h"
#include "../files/settings_set.h"
#include "../fx/fx_step_2.h"
#include "../util/hudobj_init.h"
#include "../world/poly_contains.h"
#include "../hud/hud_layout.h"
#include "../gear/gear_eject.h"
#include "../mission/mercs_load.h"
#include "../input/view_layout.h"
#include "damage_part.h"
#include "../world/obj_bounds.h"
#include "../hud/render_submit.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "../hud/hud_draw_10.h"
#include "../hud/hud_draw_3.h"
#include "../hud/hudobj_replay_2.h"
#include "../menu/objective_add.h"
#include "../mission/objective_evaluate.h"
#include "../ai/hud_draw.h"
#include "../ai/ai_state_2.h"
#include "../hud/hudobj_replay.h"
#include "../hud/hud_draw_7.h"
#include "../hud/hud_draw_5.h"
#include "../hud/hud_draw_14.h"
#include "../view/view.h"
#include "../view/detail.h"
#include "../data/collide.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../hud/hudobj.h"
#include "../routines.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../ai/target_update.h"
#include "../util/vec_length.h"

/* The original's fcomp tests: "not below" fails for an unordered compare, "equal" holds for it. */

typedef union {
    float f;
    uint32_t u;
} W10_2Word;

typedef void(__cdecl *W10_2CameraFn)(void *camera);
typedef void(__cdecl *W10_2PanelFn)(uint32_t panel);
typedef double(__cdecl *W10_2FmodFn)(double, double);


typedef void(__cdecl *W10_2PanelArgFn)(uint32_t panel, uint32_t arg);
typedef void(__cdecl *W10_2ReadIntFn)(void *table, int32_t *in, int32_t *out);


// FUNCTION: HGSIM 0x100255de
void __cdecl Blast_DamageUnits(int32_t killer, float x, float y, float z, float radius, float rate)
{
    ShotRecord shotRec;       /* the original's shot record at ebp-0x164 (0x156 bytes, as the shots g_beams) */
    ShotRecord *shot = &shotRec;
    int32_t i = g_unitCount, part;
    UnitPtr unit;
    GearPtr rec;
    float dx, dy, dz, r;

    while (i-- != 0) {
        unit = PTRTAB(i);
        if (g_netRole != 0 && !(unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf) &&
            (uint32_t)i != g_playerSelf)
            continue;
        rec = unit->gearRec;
        if ((rec->stateFlags & 0x100) != 0)
            continue;
        dx = (float)((double)*(float *)BYTES(UADDR(unit, posX)) - x);
        dy = (float)((double)*(float *)BYTES(UADDR(unit, posY)) - y);
        dz = (float)((double)*(float *)BYTES(UADDR(unit, posZ)) - z);
        r = (float)((double)rec->radius.f32 + radius);
        if (!(Vec_Length(dx, dy, dz) >= (double)r)) {
            /* a blast: parts 2..6 take the frame's damage, part 1 a quarter of it */
            shot->sound = 0;
            shot->value70.u = (uint32_t)Render_Ftol((double)((s32a)g_frameTime) * rate);
            shot->value74.u = 0x3dcccccd;
            shot->value78.u = 0;
            shot->word7c = 1;
            for (part = 2; part <= 6; part++)
                Damage_Apply(killer, rec, 0, shot, part);
            shot->value70.u >>= 2;
            Damage_Apply(killer, rec, 0, shot, 1);
        }
    }
}

