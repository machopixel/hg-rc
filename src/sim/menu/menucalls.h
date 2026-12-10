/*
 * The in-game menus' routines by name. The menu records (data/menus.h) name their routines by number
 * (src/sim/routines.h): an option's setup / get / set / index / ctx routines (+0x10..+0x20), an option list's text
 * routine (+0), a menu item's drawing routine (+8). These call the routine of that number by name; for 0 (or a number
 * the slot never holds) nothing is called and 0 returned.
 */
#ifndef HG_SIM_UNSORTED_1007_MENUCALLS_H
#define HG_SIM_UNSORTED_1007_MENUCALLS_H

#include <stdint.h>
#include "../routines.h"

#ifndef _WIN32
#ifndef __cdecl
#define __cdecl
#endif
#endif

#endif
