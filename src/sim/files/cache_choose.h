#ifndef HG_SIM_FILES_CACHE_CHOOSE_H
#define HG_SIM_FILES_CACHE_CHOOSE_H
#include <stdint.h>
#include "../world/keyboard_flush.h"

/*
 * The file cache's clock choice (deliberate change): the original's CPU check stores the processor's cpuid vendor
 * words (0x10199194, 0x1019917c, 0x10199190); the cache start takes the cycle counter for "GenuineIntel", else the
 * millisecond clock, only to stamp cache entries (+0x10/+0x14, never read back). Here the vendor words are always
 * those of an AMD processor and the result 1; the cycle counter returns Plat_TicksMs (no rdtsc).
 */
int __cdecl Cache_ChooseClock(void);

#endif
