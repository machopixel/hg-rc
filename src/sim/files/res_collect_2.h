#ifndef HG_SIM_FILES_RES_COLLECT_2_H
#define HG_SIM_FILES_RES_COLLECT_2_H
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_height.h"


/*
 * The hash table of 0x3f1 chains at [0x1015dc30] (nothing when that is NULL): for every node (next pointer at +8,
 * read before the call) whose word +0 is 0xf000 or more runs 0x10027fb8(node).
 */
void __cdecl Res_CollectAll(void);

#endif
