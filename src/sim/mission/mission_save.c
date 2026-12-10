#include "mercs_load.h"
#include "../data/missionfile.h"
#include "../data/missions.h"
#include "../menu/menu_is.h"
#include "../menu/panel_open.h"
#include "../menu/objective_add.h"
#include "../gear/net_on.h"
#include "../menu/rect_scale.h"
#include "../hud/camera_pop.h"
#include "../hud/cell_for.h"
#include "../hud/ai_choose.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../../platform/plat.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../files/camera_mode.h"
#include "../menu/menu_draw.h"
#include "../hud/pane_angle.h"
#include "../hud/pane_draw.h"
#include "../world/keyboard_flush.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/objtext.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "match_winner.h"

// FUNCTION: HGSIM 0x1007c89b
int32_t __cdecl Mission_SaveConfig(void)
{
    ObjectivesFile block;
    int32_t count = 0;
    int32_t i;
    MissionSide *side = &g_missions.sides[g_ownSide];
    MissionRow *member;
    ObjectiveOut *entry;
    CrtStream *file;

    Mem_Fill(&block, 0, sizeof(block));
    Mem_Move(block.tag, g_tagObjectivesFile, 4);
    block.startTime = (uint32_t)side->startTime;
    block.endTime = (uint32_t)side->endTime;
    block.outcome = side->outcome;
    for (i = 0; i < side->rowCount; i++) {
        member = &side->rows[i];
        if (member->visible == 0)
            continue;
        entry = &block.entries[count];
        entry->done = member->state == 5;
        entry->category = member->category;
        entry->startTime = (uint32_t)member->startTime;
        entry->endTime = (uint32_t)member->endTime;
        entry->mandatory = member->mandatory;
        Str_Copy(entry->text, member->text);
        count++;
    }
    block.count = (uint32_t)count;
    if (g_netActive != 0)
        block.outcome = Match_WinnerSide() & 0xff;
    file = Crt_FOpen(g_nameObjectivesFile, g_modeObjectivesFile);
    if (file == 0)
        return 0;
    Crt_FWrite(&block, sizeof(block), 1, file);
    Crt_FClose(file);
    return 1;
}
