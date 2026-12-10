#include "../menu/light_enable.h"
#include "../util/access.h"
#include "../data/input.h"
#include "../data/pool.h"
#include "../data/texts.h"
#include "../data/menus9.h"
#include "../data/hud9.h"
#include "input_poll_2.h"

// FUNCTION: HGSIM 0x1005570e
void __cdecl Input_PollAllOff(void)
{
    g_inputMaps.pollAll = 0;
}
