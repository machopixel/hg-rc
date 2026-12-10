/*
 * Input through SDL3 (docs/input.md). The sim's message loop, keyboard and mouse functions
 * (src/sim/input/keyboard_flush.c) use the platform input layer (platform/input.h): SDL3 runs the message loop
 * around the game's window, the key events go to the sim's own key handling, the mouse is captured and its
 * movement kept in the game's screen-mode box. This file only starts and ends that per run of the sim and logs it.
 */
#include <windows.h>

#include "../launcher/debug.h"
#include "../platform/input.h"
#include "../sim/world/keyboard_flush.h"
#include "../sim/hud/cache_load.h"
#include "hook.h"
#include "../sim/gear/anim_loading.h"
#include "../sim/input/keyboard_flush.h"

static int g_active;

void HooksInput_OnSimLoaded(void)
{
    g_active = 1;                       /* the sim's platform is always the SDL3 one */
    g_w8yLoadPoll = W28_AnimPoll;
    W28_InputReset();
    DebugPrintf("sim: SDL3 platform on (message loop, keyboard, mouse)\n");
}

/* Called when the sim has returned. */
void HooksInput_OnSimExit(void)
{
    InputStats stats;

    if (!g_active || !Input_IsOpen())
        return;
    Input_GetStats(&stats);
    DebugPrintf("input: sim exit: %u key down, %u key up, %u mouse motion, %u mouse button\n", stats.keyDown,
                stats.keyUp, stats.mouseMotion, stats.mouseButton);
    W28_InputExit();
}
