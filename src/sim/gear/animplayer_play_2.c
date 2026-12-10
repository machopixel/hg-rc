#include "../hud/animplayer_play.h"
#include "../misc/filerec_copy.h"
#include "animplayer_play.h"
#include "animplayer_play_2.h"

// FUNCTION: HGSIM 0x1002c8cb
void __cdecl AnimPlayer_PlayCall(void *a, uint32_t b, uint32_t c, uint32_t d)
{
    AnimPlayer_Play((void *)(a), (int32_t)b, c, d);
}
