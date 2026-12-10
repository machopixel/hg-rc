#include "hudobj_replay_2.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../menu/fns.h"
#include "animplayer_play.h"
#include "screen_state.h"
#include "../data/hud9.h"
#include "../gear/animplayer_play_2.h"

typedef int(__cdecl *Fn100766ca)(int32_t key);
typedef void(__cdecl *Fn1002c8cb)(uint32_t a, uint32_t b, uint32_t c, uint32_t d);

// FUNCTION: HGSIM 0x100788ba
void __cdecl HudObj_ReplayIf(HudPtr obj)
{
    if (obj->shown.s16 == 0 || obj->mode.u32 == 0)
        return;
    obj->viewMode = g_hudView.mode;
    AnimPlayer_PlayCall((void *)obj->pane, 0, 0, 0);
}
