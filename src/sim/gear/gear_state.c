#include "../menu/objective_add.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/missions.h"
#include "../menu/menucalls.h"
#include "../net/hud_save.h"
#include "../misc/misc_defs_3.h"
#include "../menu/panel_open.h"
#include "../mission/panel_close.h"
#include "sound_pan.h"
#include "../hud/hudobj_set_2.h"
#include "../fx/shot_unwatch.h"
#include "../misc/fns_1004.h"
#include "../mission/weapon_selected.h"
#include "../ai/weapon_select_2.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../view/view.h"
#include "../world/cell_insert.h"
#include "../world/bits_of.h"
#include "../files/crt_f.h"
#include "../ai/group_place.h"
#include "../mission/mercs_load.h"
#include "../hud/hud_draw_3.h"
#include "../world/keyboard_flush.h"
#include "../data/objectives.h"
#include "../data/views.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "gear_state.h"
#include "../hud/hud_save.h"
#include "../render/palette_flash.h"
#include "../sound/sound_pan.h"
#include "../view/state.h"
#include "../weapon/weapon_select_2.h"
#include "../weapon/weapon_selected.h"

// FUNCTION: HGSIM 0x10072a6b
void __cdecl Gear_StateTick(GearPtr obj)
{
    if (obj == 0)
        return;
    switch (obj->mode.s32) {
    case 5:
        if (g_stateFiveCount == 0) {
            obj->at4d8.u32 = g_simTime + 0x389;
            g_stateFiveCount = g_stateFiveCount + 1;
        } else if (((s32a)g_simTime) < obj->at4d8.s32) {
            Camera_SetMode(4);
        } else {
            g_missionOver = 1;
        }
        return;
    case 4:
        if (g_onceDone == 0) {
            g_onceDone = 1;
            Palette_Flash();
            g_missionOver = 1;
            Camera_SetMode(1);
        }
        return;
    case 2:
        if (g_unitRequests != 0) {
            if (obj->at504 == 0) {
                Sound_PlayNamedSlot((g_strAFXHDWPS_31), 0, 0, 5, 0x32);
                Weapon_Cycle(obj);
            }
            g_unitRequests = 0;
        }
        if ((int8_t)((obj->unit)->control)->at027 != 0 && obj->at504 == 0) {
            Sound_PlayNamedSlot((g_strAFXHDWPS_32), 0, 0, 5, 0x32);
            g_unitRequests = 1;
            Weapon_Cycle(obj);
            g_unitRequests = 0;
        }
        if ((int8_t)((obj->unit)->control)->at02c != 0 && (int8_t)((obj->unit)->control)->at028 == 0)
            Weapon_SelectNextOwn();
        if (g_key2cPressed != 0) {
            g_key2cPressed = 0;
            Weapon_SelectedAmmo(obj);
        }
        break;
    default:
        break;
    }
    if (((s32a)g_mechKind) == -1) {
        if (obj->mode.s32 != 3) {
            /* The original computes the offset of [obj] +0x58.. from the point [0x1014cae0] into locals it never
             * reads; only the memory reads remain. */
            volatile float offset;

            offset = (obj->unit)->posX.f32 - g_camera->x;
            offset = (obj->unit)->posY.f32 - g_camera->y;
            offset = (obj->unit)->posZ.f32 - g_camera->z;
            (void)offset;
            obj->mode.u32 = 3;
            g_mechKind = 0;
        }
    } else if (((s32a)g_mechKind) == 1) {
        if (((obj->stateFlags & 4) == 0 || (obj->stateFlags & 8) != 0) && obj->mode.s32 == 3) {
            char text[0x30];

            Crt_SPrintf(text, g_text.poweringUp);
            Hud_ShowMessage(text, g_statusText, 0x16a, 0x32);
            obj->mode.u32 = 0;
            (obj->unit)->flags.u16 = (obj->unit)->flags.u16 & 0xffefu;
            g_mechKind = 0;
        }
    }
}
