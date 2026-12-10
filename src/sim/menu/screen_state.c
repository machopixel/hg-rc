#include "../hud/screen_state.h"
#include "../data/screenkey.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../view/view.h"
#include "screen_find_3.h"
#include "screen_state.h"

// FUNCTION: HGSIM 0x100766ca
int32_t __cdecl Screen_State(int32_t key)
{
    int32_t value = 0;
    ScreenKey *node = Screen_FindKey(key);

    if (node != 0)
        value = node->state;
    return value;
}
