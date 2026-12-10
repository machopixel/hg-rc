#include "../ai/win_aux.h"
#include "../util/access.h"
#include <stdarg.h>
#include "../../platform/music.h"
#include "../../platform/plat.h"
#include "../data/settings.h"
#include "../data/game9.h"
#include "win_aux.h"

typedef struct {
    int32_t x, y;
} W4wPoint;

// FUNCTION: HGSIM 0x10056210
uint32_t __cdecl Win_JoyGetNumDevs(void)
{
    /* joystick support removed, no joystick slots (the original asks joyGetNumDevs) */
    return 0;
}

// FUNCTION: HGSIM 0x1009eb85
int __cdecl Win_AuxSetVolume(int volume)
{
    /* 1.2's WAV music volume (1.2 0x1001603f, the music table's slot in place of this function): the music of
     * platform/music.h instead of the CD's aux volume */
    Music_SetVolume(volume < 0 ? 0u : (uint32_t)volume);
    return 1;
}

// FUNCTION: HGSIM 0x1009ebeb
int __cdecl Cd_SetVolume(void)
{
    return Win_AuxSetVolume((int)g_settings.musicVolume);
}

// FUNCTION: HGSIM 0x100b8fdb
uint64_t __cdecl Win_TimeGetTime(void)
{
    return Plat_TimeMs();
}

/* Win_ErrorBox (0x100d9fc5: MessageBeep, wvsprintfA, MessageBoxA) is deleted: no caller and no pointer in the DLL. */
