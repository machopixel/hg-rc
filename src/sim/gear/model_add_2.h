#ifndef HG_SIM_GEAR_MODEL_ADD_2_H
#define HG_SIM_GEAR_MODEL_ADD_2_H
#include <stdint.h>
#include "../menu/menu_set.h"

/*
 * When [0x1017d20c] < [0x1017d210] (signed): stores the pair (a, b) as the
 * entry [0x1017d20c] of the table of 8-byte entries at [0x1017d214], counts
 * [0x1017d20c] up and returns 1; otherwise returns 0.
 */
int __cdecl Model_AddPair(int a, MdlPtr b);

#endif
