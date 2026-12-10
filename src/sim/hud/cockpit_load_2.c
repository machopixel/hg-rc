#include "../menu/objective_add.h"
#include "../data/menus.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/missions.h"
#include "../menu/menucalls.h"
#include "../net/hud_save.h"
#include "../misc/misc_defs_3.h"
#include "../menu/panel_open.h"
#include "../mission/panel_close.h"
#include "../gear/sound_pan.h"
#include "hudobj_set_2.h"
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
#include "hud_draw_3.h"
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
#include "../gear/anim_frame.h"
#include "cockpit_load.h"
#include "cockpit_load_2.h"
#include "../menu/mercs_load.h"
#include "../misc/menucalls.h"
#include "../util/list_insert.h"

// FUNCTION: HGSIM 0x1007520b
void __cdecl Cockpit_Load(void)
{
    GearPtr block = UNIT(g_playerSelf)->gearRec;
    int i, k, count, ok;

    Cockpit_LoadLayout(block->cockpitLayout.s32);
    Cockpit_ScaleRects();
    for (i = 0; i <= 0xd; i++) {
        TextPanel *entry = g_timerObjects[i];
        Menu *checks;

        if (entry == 0)
            continue;
        ok = 0;
        if (entry->frame != 0 && entry->text != 0) {
            entry->text->image = &g_screen.rect;
            entry->frame->image = entry->text->image;
            Menu_DrawTextPanel((uint8_t *)(entry), i);
            checks = entry->checks;
            if (checks != 0) {
                ok = 1;
                if (checks->check.id != 0)
                    ok &= Menu_Check(checks->check, entry, checks);
                count = checks->count.s32;
                for (k = 0; k < count; k++) {
                    Menu *sub = MENU_ITEMS(checks)[k].submenu;   /* item k (+0x18 + k * 0x14) +0x10 */

                    if (sub != 0 && sub->check.id != 0)
                        ok &= Menu_Check(sub->check, entry, sub);
                }
            }
        }
        if (ok != 1)
            g_timerObjects[i] = 0;
    }
}

// FUNCTION: HGSIM 0x10078950
void __cdecl Hud_DrawPaneRect(HudPtr obj)
{
    ScreenRect savedEntry, savedRect;
    AnimPair *pair;
    ScreenRect *rect;

    if (obj->shown.s16 == 0 || obj->mode.u32 == 0 || obj->mode.u32 == 2 || obj->mode.u32 == 1)
        return;
    pair = obj->pair;
    if (pair != 0) {
        if (obj->viewMode != 1)
            Pair_Start(pair);
        rect = Anim_FrameRectAlt(0, pair);
        if (rect != 0) {
            savedEntry = g_viewRects[obj->view.s32];
            savedRect = *obj->pane;
            g_viewRects[obj->view.s32] = *rect;
            *obj->pane = *rect;
            Hud_DrawViewPane(obj);
            g_viewRects[obj->view.s32] = savedEntry;
            *obj->pane = savedRect;
        } else {
            Hud_DrawViewPane(obj);
        }
    }
    obj->viewMode = g_hudView.mode;
}
