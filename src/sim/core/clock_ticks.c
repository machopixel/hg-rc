#include "../world/keyboard_flush.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../data/effects.h"
#include "../data/platform.h"
#include "clock_ticks.h"

// FUNCTION: HGSIM 0x100b8fb1
uint64_t __cdecl Clock_TicksMs(void)
{
    /* the processor's cycle counter (rdtsc) in the original; only the Intel choice of Cache_ChooseClock reached it */
    return Plat_TicksMs();
}
