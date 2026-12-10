#include "../weapon/shot_add.h"
#include "../data/modelobject.h"
#include "../data/gameconfig.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../util/hudobj_init.h"
#include "../world/obj_floor.h"
#include "../weapon/cache_use.h"
#include "../world/obj_bounds.h"
#include "../world/collide_segment.h"
#include "../world/model_get.h"
#include "../ai/unit_pick.h"
#include "../gear/gear_defer.h"
#include "../files/input_free.h"
#include "../ai/debug_file.h"
#include "vec_length.h"
#include "../world/node_next.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../debug/fns.h"
#include "../weapon/weapon_set.h"
#include "../world/look_alloc.h"
#include "fx_move.h"
#include "../weapon/weapon_check.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../world/cache_dump.h"
#include "../weapon/shot_step.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_step_2.h"
#include "../gear/obj_tree.h"
#include "../world/keyboard_flush.h"
#include "palette_load.h"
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
#include "../ai/target_update.h"
#include "effectslot_tick.h"
#include "../render/palette_busy.h"
#include "../render/palette_load_2.h"
#include "../render/render_defs.h"
#include "../render/texture_set_4.h"
#include "effectslot_clear.h"

// FUNCTION: HGSIM 0x1002528f
void __cdecl EffectSlot_TickAll(void)
{
    int i;

    for (i = 0; i < 0x100; i++) {
        EffectSlot *e = &g_effectSlots[i];
        const EffectDef *d;
        int go, restore;

        if (e->active == 0)
            continue;
        d = &g_effectDefs[e->code];
        if ((d->flags & 1) != 0 && e->follow != 0) {
            Node_GetPosition(NPTR(e->follow), &e->pos[0].u, &e->pos[1].u,
                         &e->pos[2].u);
            Node_SetLocalPosition((void *)(uintptr_t)e->object, e->pos[0].u,
                         Bits_OfFloat((float)((double)e->pos[1].f - (double)g_shotK300)), e->pos[2].u);
        }
        if (d->blast != 0) {
            uint32_t vx = e->pos[0].u, vy = e->pos[1].u, vz = e->pos[2].u;
            union { uint32_t u; float f; } t;

            if (e->code == 0x16) {
                if (e->timer == d->life)
                    Palette_Fade(0x12, e->timer, 2);
                t.f = (float)((double)(int32_t)(d->life - e->timer) * (double)(*(f32o *)&g_shotKFour));
            } else if (e->code == 0x2c) {
                t.f = (float)((double)(int32_t)(d->life - e->timer) * (double)(*(f32o *)&g_shotK16));
            } else {
                t.u = e->object->object->bounds[0].radius.u32;
            }
            if (GAMECFG->splashDamage != 0 || e->code == 0x2c || e->code == 0x2d)
                Blast_DamageUnits((int32_t)e->owner, Float_OfBits(vx), Float_OfBits(vy), Float_OfBits(vz), Float_OfBits(t.u), Float_OfBits(d->blastRate.u));
            Target_UpdateAll(e->owner, Float_OfBits(vx), Float_OfBits(vy), Float_OfBits(vz), t.f,
                         Float_OfBits(d->blastRate.u));
        }
        e->timer -= g_frameTime;
        if ((int32_t)e->timer > 0)
            continue;
        go = 1;
        restore = 0;
        if (e->movedCamera != 0 && g_effectView.blastHit != 0 && ((int32_t)g_effectView.cameraSlot) == i) {
            if (Palette_Busy() == 0)
                restore = 1;
            else
                go = 0;
        }
        if (go == 0)
            continue;
        if (restore != 0) {
            g_pluginPick = 1;
            g_camera->light[0] = g_effectView.viewSaved.light[0];
            g_camera->light[1] = g_effectView.viewSaved.light[1];
            g_camera->light[2] = g_effectView.viewSaved.light[2];
            g_camera->lightOn = (uint16_t)Render_Ftol(g_effectView.viewSaved.lightOn);
            g_camera->ambient = (uint16_t)g_effectView.viewSaved.ambient;   /* 1.2 reads its low half (0x1001c6b0) */
            g_renderOptions.effectsHold = g_effectView.viewSaved.effectsHold;
            e->movedCamera = 0;
            g_effectView.blastHit = 0;
            g_effectView.cameraSlot = 0xffffffffu;
        }
        if (e->object != 0) {
            if (Node_Parent(NPTR(e->object)) != 0)
                Node_Detach(NPTR(e->object));
            Node_UnlinkTree(NPTR(e->object));
        }
        if ((int32_t)e->markIndex > 0) {
            Texture_SetMode((short)(uint16_t)e->markIndex, 0);
            Texture_SetFrame((int)(uint16_t)e->markIndex, 0);
        }
        EffectSlot_Clear(i);
    }
}
