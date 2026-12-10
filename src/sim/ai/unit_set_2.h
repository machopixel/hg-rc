#ifndef HG_SIM_AI_UNIT_SET_2_H
#define HG_SIM_AI_UNIT_SET_2_H
#include <stdint.h>
#include "../menu/input_key.h"
#include <stddef.h>

/* With index < [0x1015dc64] and value < 8: stores value in the dword at +0x10 of the record 0x109e8b40[index] and returns 1; otherwise returns 0. */
int __cdecl Unit_SetSlot(unsigned index, unsigned value);

#endif
