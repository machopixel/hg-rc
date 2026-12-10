#ifndef HG_SIM_AI_TARGET_IS_2_H
#define HG_SIM_AI_TARGET_IS_2_H
#include "fns.h"
#include <stdint.h>
#include "../gear/model_set.h"

/* 1 when bit 0x200 of the 16-bit value is set and its low byte equals the dword at 0x1017b8c8, else 0. */
int __cdecl Target_IsPlayer(int value);

#endif
