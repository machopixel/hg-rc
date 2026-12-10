#ifndef HG_SIM_AI_TARGET_STEP_3_H
#define HG_SIM_AI_TARGET_STEP_3_H
#include <stdint.h>
#include "../hud/hudobj_replay.h"

/* 0x100ca670(record, value, 0x40008) with record = the pointer table entry (0x109e8b40) indexed by [0x1017b8c8]. */
void __cdecl Target_StepCurrentBy(uint32_t value);

#endif
