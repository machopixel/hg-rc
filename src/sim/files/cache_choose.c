#include "../world/keyboard_flush.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../data/effects.h"
#include "../data/platform.h"
#include "cache_choose.h"

// FUNCTION: HGSIM 0x100b8f30
int __cdecl Cache_ChooseClock(void)
{
    /* deliberate change: no cpuid; the vendor words of an AMD processor, so the file cache takes the millisecond clock
       everywhere */
    g_cpuId.ebx = 0x68747541u; /* "Auth" */
    g_cpuId.edx = 0x69746e65u; /* "enti" */
    g_cpuId.ecx = 0x444d4163u; /* "cAMD" */
    return 1;
}
