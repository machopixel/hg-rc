#include "../hud/hudobj_replay_2.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "fns.h"
#include "../hud/animplayer_play.h"
#include "../hud/screen_state.h"
#include "../data/hud9.h"
#include "screen_state.h"
#include "screen_toggle.h"

// FUNCTION: HGSIM 0x10074c3d
int __cdecl Screen_Toggle(int32_t key)
{
    int result = 0;
    int answer = Screen_State(key);

    if (answer == 0) {
        Screen_Request(key);
        result = 1;
    } else if (answer == 1) {
        Screen_Release(key);
    }
    return result;
}
