#ifndef HG_SIM_MISSION_MATCH_RESET_H
#define HG_SIM_MISSION_MATCH_RESET_H
#include <stdint.h>
#include "../util/hudobj_init.h"

/* Clears the 0x1d4 bytes at 0x101653e0. */
void __cdecl Match_ResetStats(void);

#endif
