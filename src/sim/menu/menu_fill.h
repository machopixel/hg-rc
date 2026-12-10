#ifndef HG_SIM_MENU_MENU_FILL_H
#define HG_SIM_MENU_MENU_FILL_H
#include <stdint.h>
#include "../debug/model_add.h"

/*
 * Same entry layout as Menu_FillSlotEntries (obj+8 is the slot number it tests with
 * Unit_SlotUsable). Returns 0 for a null obj, else 1. When Group_LeaderCount() - 1 is
 * 0 entry 0 is copied from +0xb8, entry 1 from +0xa4 and the count becomes 2.
 * Otherwise, when Unit_SlotUsable(obj[8]) is 0, the entries `count` and
 * `count - 1` are copied to entries 0 and 1 and the count becomes 2.
 * The first argument is not used.
 */
int __cdecl Menu_FillSlotEntry(const void *unused, void *obj);

#endif
