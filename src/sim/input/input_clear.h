#ifndef HG_SIM_INPUT_INPUT_CLEAR_H
#define HG_SIM_INPUT_INPUT_CLEAR_H
#include <stdint.h>
#include "../world/light_free.h"

/* Clears the four dwords at 0x1015e650. */
void __cdecl Input_ClearModifiers(void);

#endif
