#ifndef HG_SIM_GEAR_GEAR_LOAD_2_H
#define HG_SIM_GEAR_GEAR_LOAD_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../debug/mono_clear.h"
#include "../sound/mono_clear.h"
#include "../world/grid_floor.h"
#include "../world/mono_clear.h"

struct SlotImage;
/*
 * obj has the pointer at +0x84 to eight 0x128-byte slots and the pointer at +0x8c to
 * 0x32 entries of 0x24 bytes; rec is a block with a 0x128-byte slot image at +0xc and
 * 0x24-byte entries from +0x134. Does nothing unless a slot has dword +4 == -1; then
 * copies rec's image into that slot and fills the free entries of obj from rec.
 */
void __cdecl Gear_LoadSlotImage(GearPtr obj, struct SlotImage *rec);

#endif
