#include "hudobj_replay.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../crt/crt_c.h"
#include "animplayer_play.h"
#include "../ai/hud_draw_2.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "../gear/animplayer_play_2.h"

// FUNCTION: HGSIM 0x100c81b5
void __cdecl HudObj_Replay(HudPtr obj)
{
    if (obj->shown.s16 != 0) {
        obj->viewMode = g_hudView.mode;
        AnimPlayer_PlayCall((void *)obj->pane, 0, 0, 0);
    }
}
