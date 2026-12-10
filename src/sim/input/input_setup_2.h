#ifndef HG_SIM_INPUT_INPUT_SETUP_2_H
#define HG_SIM_INPUT_INPUT_SETUP_2_H
#include <stdint.h>
#include "../ai/gear_apply.h"

/*
 * Calls 0x100579ad with the two pointers at [0x10144230]+2 and +6, then fills the record: "keyboard" at +0 and
 * +0x4c, the string at [0x101c4fdc] at +0xc, 0x7d at +0x5c, the tables 0x10165f60 and 0x10143808 at +0x68 and +0x6c,
 * 0 elsewhere. Returns 0.
 */
int __cdecl Input_SetupKeyboard(uint32_t unused, char *rec);

#endif
