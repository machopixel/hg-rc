#include "../misc/menu_key.h"
#include "../misc/fns.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "sdl_sound.h"
#include "../data/debug.h"
#include "../data/game9.h"
#include "../crt/str_compare.h"
#include "sound_init.h"
#include "sound_set3d.h"


// FUNCTION: HGSIM 0x10039aca
int __cdecl Sound_Init(uint32_t voices, uint32_t window)
{
    uint32_t i;

    if (g_soundState != 0)
        return -1;
    g_soundState = (SoundState *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(SoundState));   /* 0x374 bytes on 32-bit */
    if (g_soundState == 0)
        return -3;
    Mem_Fill(g_soundState, 0, sizeof(SoundState));
    /* the voice count at +4 is at most 11 (unsigned compare) */
    if (voices <= 0xb)
        g_soundState->count = voices;
    else
        g_soundState->count = 0xb;
    Sound_Set3d(0);
    SndSdl_1003a0e4(&g_soundDevice, window);
    if (g_soundDevice == 0) {
        Hg_HeapFree(g_heapCurrent, 1, g_soundState);
        g_soundState = 0;
        return -4;
    }
    for (i = 0; i < g_soundState->count; i++) {
        g_soundState->state[i] = 0;
        g_soundState->startTick[i] = 0xffffffffu;
        g_soundState->position[i] = 0;
        g_soundState->pan[i] = 0;
    }
    return 1;
}
