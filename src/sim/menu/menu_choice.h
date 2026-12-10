/*
 * Menu widgets Ghidra's index missed (reached only through the menu item tables 0x1014bbb0.., 0x10149a78,
 * 0x1013d378..).
 */
#ifndef HG_SIM_UNSORTED_1007_W23_H
#define HG_SIM_UNSORTED_1007_W23_H

#include <stdint.h>
#include "../data/menus.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct Menu;
/*
 * A choice item of a menu: item +8 is the list of choices (+4 count, +8.. the texts), +4 the current one, +0xc the
 * context its callbacks get (+0x10 set-up(menu, item), +0x14 get(ctx), +0x18 changed(ctx, index), +0x1c chosen(ctx,
 * index), +0x20 cancelled(ctx)); bit 0 of +0 takes the current one from get. By the menu's state +0: 1 sets up (the
 * current one from get, or 0), 2 for the selected row ([menu+0x10] == row) steps by the key [0x1015dc18] (0x20 or
 * 0xc8 forward, 0xc9 back, the row's digit key forward), 4 and 5 call chosen / cancelled and end the changes. The
 * current text is drawn at (x, y) on the panel's surface +0 with its font +0x48, by the display's text routine; for
 * the selected row a step of a row of type 4 (or the row's digit key on one of type 5) calls chosen, and changed is
 * called while changes go on. Nothing without a panel, its font or surface, a menu, or the list of choices.
 */
void __cdecl Menu_ChoiceItem(void *panel, MenuOption *item, int32_t row, int32_t x, int32_t y, struct Menu *menu);

#endif
