#include "../ai/display_restart.h"
#include "../data/units.h"
#include "render_defs_3.h"
#include "../data/display.h"
#include "../data/netconst.h"
#include "../platform/drivers.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "display_restart.h"
static const float g_net0Point0296 = 0.0296f;  /* (was 0x101114f8) */

// FUNCTION: HGSIM 0x10037c6c
void __cdecl Display_Restart(void)
{
    if (g_screenDriver != 0)
        Screen_Close();
    if (g_displayDriver != 0)
        Display_Start();
    g_displayShowPending = 1;
}

// FUNCTION: HGSIM 0x1003c970
void __cdecl Sky_SetupDay(void)
{
    int32_t q;

    g_day.flag = 1;
    q = g_dayLength / 0x18;
    g_day.multiples[0] = (int32_t)((uint32_t)q * 5u);
    g_day.multiples[1] = (int32_t)((uint32_t)q * 7u);
    g_day.multiples[2] = (int32_t)((uint32_t)q * 0x11u);
    g_day.multiples[3] = (int32_t)((uint32_t)q * 0x13u);
    if (g_skyPhase != -1)
        g_day.time = g_day.multiples[g_skyPhase];
    g_day.timeStart = g_day.time;
    g_skyPhase = -1;
    g_massScale = (float)((double)g_gravity / (double)g_net0Point0296);
}
