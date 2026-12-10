#include "objective_add.h"
#include "../data/textpanels.h"
#include "../data/screenkey.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/missions.h"
#include "menucalls.h"
#include "../net/hud_save.h"
#include "../misc/misc_defs_3.h"
#include "panel_open.h"
#include "../mission/panel_close.h"
#include "../gear/sound_pan.h"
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
#include "mercs_load.h"
#include "panel_close.h"

// FUNCTION: HGSIM 0x10075585
void __cdecl Screen_UpdateAll(void)
{
    ScreenKey *e = g_screenKeys.listHead;
    int done = 0;

    while (e != 0 && done == 0) {
        int32_t state = e->state;
        int32_t wanted = e->wanted;

        if (state != wanted) {
            if (wanted == 1) {
                if (Panel_Open(e) != 0)
                    state = 1;
            } else if (wanted == 0) {
                Panel_Close(e);
                state = 0;
            }
        }
        e->state = state;
        e->wanted = wanted;
        if (state == 1) {
            if ((((const TextPanel *)(uintptr_t)e->panel)->flags & 2) == 0 || g_screen.refresh == 0) {
                if (Screen_DrawPanel((uint8_t *)(uintptr_t)e->panel) == 0)
                    e->wanted = 0;
            }
            done = 1;
        }
        e = e->next;
    }
}
