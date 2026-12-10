#ifndef HG_SIM_CORE_OPTIONS_GET_H
#define HG_SIM_CORE_OPTIONS_GET_H
#include <stdint.h>
#include "../weapon/weapon_set.h"

/*
 * A lookup on a code: 0x2b -> [0x10144fa0], 0x54 -> [g_autoEject],
 * 0x58 -> [0x1015f1d8], 0xc4 -> Sky_NightFlag(0), 0xc5 -> 1 when [0x1014cb1c]
 * is 1 (else 0); every other value -> 0.
 */
int32_t __cdecl Options_Get(uint32_t code);

#endif
