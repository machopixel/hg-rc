#ifndef HG_SIM_CORE_GAME_TOGGLE_H
#define HG_SIM_CORE_GAME_TOGGLE_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/cell_for.h"

/*
 * Switches between the paused and the running state ([0x1017b92c]): pausing hides the cursor, prints
 * "WinMain(3): pause_timer(false)" and calls 0x100e46d0(0x80, 0), Music_ResumeCall and Input_PollAllOn; resuming shows the
 * cursor (unless 0x100766ca(5) or [0x1015e9bc] is 1), calls 0x100e46d0(0x80, 1), Audio_MissionPause and Input_PollAllOff.
 * [0x1017b930] / the word [0x1015fd4c] select Sound_WindowResume / Sound_WindowPause first.
 */
void __cdecl Game_TogglePause(void);

#endif
