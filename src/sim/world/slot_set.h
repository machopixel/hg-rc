#ifndef HG_SIM_WORLD_SLOT_SET_H
#define HG_SIM_WORLD_SLOT_SET_H
#include <stdint.h>

/* Dword at 0x109b9e20 + 0x7e * index = value (the table of 0x7e-byte rows read by Gear_NextModelSlot). */
void __cdecl Slot_SetKey(int index, uint32_t value);

#endif
