#ifndef HG_SIM_CORE_OPTIONS_IS_H
#define HG_SIM_CORE_OPTIONS_IS_H
#include <stdint.h>
#include "../misc/fns.h"
#include "../net/net_on_2.h"

/* Bit set at 0x1014cb38 (starts as 0xb00) and the flag at 0x1014cb34 (starts as 1). */
void __cdecl Options_Toggle(uint32_t mask);

/* 1 when none of the mask bits is set */
void __cdecl Options_SetBits(uint32_t mask, int on);

#endif
