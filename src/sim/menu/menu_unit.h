#ifndef HG_SIM_MENU_MENU_UNIT_H
#define HG_SIM_MENU_MENU_UNIT_H
#include <stdint.h>
#include "../ai/fns_1001.h"

/*
 * The record of table 0x109e8b40 that Unit_FindBySlot(arg[0xc]) finds supplies a
 * word at +0x1aa: its low byte indexes, its bits 0xf00 pick the table. 0x100:
 * 0x54 byte entries at 0x109a8668, 0x400: 0x50 byte entries at 0x109e9bb8,
 * 0x200: the block at +0x124 of table entry [index]. Returns 0 when nothing is
 * found, for another table bits, or when the word at +0x1a6 is 5. The other
 * three arguments are not used.
 */
void *__cdecl Menu_UnitStateText(const void *unused1, const void *arg, uint32_t unused3, uint32_t unused4, uint32_t unused5);

#endif
