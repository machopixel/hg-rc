#ifndef HG_SIM_GEAR_GEAR_RUN_H
#define HG_SIM_GEAR_GEAR_RUN_H
#include <stdint.h>
#include "../ai/unit_for.h"

/* For every record whose callback at +0x30 and whose dword +0x28 are both non-zero: calls callback(record). */
void __cdecl Gear_RunMethods(void);

#endif
