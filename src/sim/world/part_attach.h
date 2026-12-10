#ifndef HG_SIM_WORLD_PART_ATTACH_H
#define HG_SIM_WORLD_PART_ATTACH_H
#include "../util/access.h"
#include <stdint.h>
#include "../misc/plugin_load.h"
#include <stdarg.h>

/* (record, key, skip): attaches the part found by Part_Find to the unit's "RAHN" node; 1 on success. */
int __cdecl Part_Attach(GearPtr rec, int32_t key, int skip);

/* Allocates 0xa4 bytes (the size 0x100ab1f2 gives) for each 0x7e-byte entry at 0x109b9e20 that belongs to the
 * unit +4 and fills each entry's block with 0x1003aecb(entry, slot 3..0, block); 0 when the allocation fails. */
int __cdecl Slot_AllocBlocks(UnitPtr unit);

#endif
