#include "../ai/input_close.h"
#include "../world/bits_of.h"
#include "../data/input.h"
#include "../platform/drivers.h"
#include "input_close.h"

// FUNCTION: HGSIM 0x100556c2
void __cdecl Input_CloseAll(void)
{
    int i = g_inputMaps.deviceCount;

    while (i-- != 0) {
        if (g_inputMaps.devices.open[i] != 0) {
            Input_DriverClose(g_inputMaps.devices.driver[i], &g_inputMaps.devices.record[i]);
        }
    }
}
