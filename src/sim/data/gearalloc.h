/* A gear block's allocation (Gear_AllocRecord, Gear_AllocControl, Gear_AllocControlHeaders): the block, then its 8
   weapon slots, its 17 part records and its 36 link records, which the block points to as slots / parts / links
   (Gear_LinkControlHeaders). 1.2 asks for 0xc51 + 0x940 + 0x3fc + 0x510 bytes (Gear_ControlSize) and finds the three
   tables by those numbers; here they are the record's members. */
#ifndef HG_SIM_DATA_GEARALLOC_H
#define HG_SIM_DATA_GEARALLOC_H

#include "gearblock.h"
#include "gearparts.h"
#include "unitparts.h"

typedef struct GearAlloc {
    GearBlock block;
    WeaponSlot slots[8];
    GearPart parts[17];
    GearLink links[36];
} GearAlloc;

#endif
