#include "../menu/input_key.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/input.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "input_key.h"

// FUNCTION: HGSIM 0x1005571d
void __cdecl Input_PollAllOn(void)
{
    g_inputMaps.pollAll = 1;
}

// FUNCTION: HGSIM 0x1005572c
uint32_t __cdecl Input_KeyByte(int index)
{
    int16_t i = (int16_t)index;

    return ((uint32_t)(int32_t)i & 0xFFFF0000u) | g_gameKeyMap[i];
}

// FUNCTION: HGSIM 0x10057a43
int __cdecl Keyboard_DriverOpen(void)
{
    return 0;
}

// FUNCTION: HGSIM 0x10057a58
int __cdecl Input_ModifierKeys(uint32_t a, int32_t *b, uint32_t *out)
{
    int i;

    if ((g_modifierKeys[3] & 0x1000000) == 0 && out != NULL) {
        for (i = 0; i < 4; i++)
            out[i] = g_modifierKeys[i];
    }
    return 0;
}
