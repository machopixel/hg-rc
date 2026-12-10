/*
 * Functions around 0x10033000..0x10039000 (entry table accessors, the preset selector, an object list).
 */
#ifndef HG_SIM_UNSORTED_1003_W2B_H
#define HG_SIM_UNSORTED_1003_W2B_H

#include "../misc/fns.h"
#include "../misc/fns_100d.h"
#include "../util/util.h"

/*
 * Finds the object in the list at [0x109e3760] (next pointer at +0x690) whose
 * first dword equals `id` and copies Node_GetPosition(id) into its +0x680..+0x688.
 */
void __cdecl Part_UpdatePosition(const void *id);

#endif
