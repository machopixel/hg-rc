/*
 * The view records' routines by name. The view records (the list [0x1014c4c8]) name four routines (+0x7c, +0x80,
 * +0x84, +0x88) by their number in the original's routine table 0x1014bf08; the original replaced each number by the
 * table's routine address when it set the view up (View_LayoutMode). The number now stays, and these call the routine
 * of that number by name (0 and the table's empty numbers: none).
 */
#ifndef HG_SIM_UNSORTED_1009_VIEWCALLS_H
#define HG_SIM_UNSORTED_1009_VIEWCALLS_H

#include <stdint.h>

#ifndef _WIN32
#ifndef __cdecl
#define __cdecl
#endif
#endif

#endif
