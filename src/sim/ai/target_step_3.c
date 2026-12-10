#include "../hud/hudobj_replay.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../crt/crt_c.h"
#include "../hud/animplayer_play.h"
#include "hud_draw_2.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "target_step_3.h"

// FUNCTION: HGSIM 0x100cbe68
void __cdecl Target_StepCurrentBy(uint32_t value)
{
    Target_StepSelection((void *)(PTRTAB(g_playerSelf)), value, 0x40008);
}
