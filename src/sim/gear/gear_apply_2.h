#ifndef HG_SIM_GEAR_GEAR_APPLY_2_H
#define HG_SIM_GEAR_GEAR_APPLY_2_H
#include <stdint.h>
#include "../input/input_add.h"

struct DesignRecord;
/*
 * For entry `index` of the 0x20-byte table at [obj+0x88]+0x7c (the next entry when the name starts with 'g' or
 * 'G'): Gear_DeferPart(entry name, value, -1, -1, word [obj+0x88]+0x10, 0x100, transform, index) with the transform
 * (1, 1, 1, 0, 0, 0, -x, -y, -z) of the floats at [obj+0x88]+0x15c, then 0x1005ab44.
 */
void __cdecl Gear_ApplyPart(struct DesignRecord *obj, int index, int value);

#endif
