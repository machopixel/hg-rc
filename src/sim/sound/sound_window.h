#ifndef HG_SIM_SOUND_SOUND_WINDOW_H
#define HG_SIM_SOUND_SOUND_WINDOW_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../util/sound_window.h"

/* Sound_PlayNamed(g_soundWindowPause, 0, 0, Sound_RandomDistance()). */
void __cdecl Sound_WindowPause(void);

/* Sound_PlayNamed(g_soundWindowResume, 0, 0, Sound_RandomDistance()). */
void __cdecl Sound_WindowResume(void);

#endif
