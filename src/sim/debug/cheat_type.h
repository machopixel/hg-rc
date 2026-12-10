#ifndef HG_SIM_DEBUG_CHEAT_TYPE_H
#define HG_SIM_DEBUG_CHEAT_TYPE_H
#include <stdint.h>
#include "../view/camera_path_2.h"

/*
 * When the high byte of the 16-bit value is 7: moves the 0x3e bytes at 0x109b9481 down to 0x109b9480 (Sim_100fdf00),
 * stores the low byte of the value at 0x109b94be and returns 1. Otherwise returns 0.
 */
int __cdecl Cheat_TypeKey(short value);

#endif
