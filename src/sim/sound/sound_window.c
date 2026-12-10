#include "../util/sound_window.h"
#include "../ai/fns.h"
#include "../gear/sound_play.h"
#include "../util/access.h"
#include "../data/keys.h"
#include "sound_play.h"
#include "sound_random.h"
#include "sound_window.h"
static const char g_soundWindowResume[12] = "AFXHDWPS";  /* "AFXHDWPS": resumed (Sound_WindowResume) (was 0x1014b95c) */
static const char g_soundWindowPause[12] = "AFXHDWPS";  /* "AFXHDWPS": the window paused (Sound_WindowPause) (was 0x1014b950) */

// FUNCTION: HGSIM 0x1008b757
void __cdecl Sound_WindowPause(void)
{
    Sound_PlayNamed(g_soundWindowPause, 0, 0, Sound_RandomDistance());
}

// FUNCTION: HGSIM 0x1008b773
void __cdecl Sound_WindowResume(void)
{
    Sound_PlayNamed(g_soundWindowResume, 0, 0, Sound_RandomDistance());
}
