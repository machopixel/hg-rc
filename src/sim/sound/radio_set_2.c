#include "../world/debris_find.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/debris.h"
#include "../data/radio.h"
#include "../data/records9.h"
#include "radio_set_2.h"

// FUNCTION: HGSIM 0x10020456
void __cdecl Radio_SetVolume(int number, int value)
{
    int32_t n = (int32_t)((uint32_t)number - 1u);

    if (value == 0xffff)
        value = 0;
    else if (value < 9)
        value = value + 1;
    else
        value = value - 1;
    if (n < 0 || n >= 5 || value < 0 || value >= 0x14 || n == 3)
        return;
    g_radioSpeakers[n].bank = value;
}
