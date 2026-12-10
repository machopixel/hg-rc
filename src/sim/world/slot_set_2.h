#ifndef HG_SIM_WORLD_SLOT_SET_2_H
#define HG_SIM_WORLD_SLOT_SET_2_H
#include <stdint.h>

/* Dword at 0x109b9e68 + 0x7e * index = value. */
void __cdecl Slot_SetWord48(int32_t index, uint32_t value);

#endif
