#ifndef HG_SIM_CORE_OPTIONS_SET_H
#define HG_SIM_CORE_OPTIONS_SET_H
#include <stdint.h>
#include "../weapon/weapon_check.h"

/*
 * Sets one option: 0x2b -> dword 0x10144fa0, 0x54 -> g_autoEject, 0x58 -> 0x1015f1d8 (= value);
 * 0xc4 -> Sky_SetNight(0, value); 0xc5 -> dword 0x1014cb1c = (value != 0), with Radio_SendOrder(1, 1) when set.
 * Other numbers do nothing.
 */
void __cdecl Options_Set(int option, uint32_t value);

#endif
