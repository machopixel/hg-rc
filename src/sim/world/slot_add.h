#ifndef HG_SIM_WORLD_SLOT_ADD_H
#define HG_SIM_WORLD_SLOT_ADD_H
#include <stdint.h>
#include "../debug/mono_clear.h"
#include "../sound/mono_clear.h"
#include "grid_floor.h"
#include "mono_clear.h"

/*
 * Adds a record to the table of 0x7e-byte entries at 0x109b9e20 (count [0x1015ea80], at
 * most 0x465) or, when a5 is not 0, fills one more name of entry a6. a5 is the
 * index (0..3) of the 8-character name the string goes into. Returns the entry
 * index or -1.
 */
int __cdecl Slot_AddRecord(const char *name, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                         int a5, int a6, unsigned short a7, uint32_t a8);

/* Resets all 0x465 entries of that table, sets the count to 0 and the flag [0x1015ea84] to 1. */
void __cdecl Slot_ResetAll(void);

#endif
