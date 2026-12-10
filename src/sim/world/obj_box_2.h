#ifndef HG_SIM_WORLD_OBJ_BOX_2_H
#define HG_SIM_WORLD_OBJ_BOX_2_H
#include <stdint.h>
#include "../weapon/cache_use.h"

/*
 * Calls the original 0x1002ce45(obj, f1, f2, f3, &r, &b, &c) (f1 to f3 are float bit patterns) and
 * returns what it stored in r (the fifth argument).
 */
uint32_t __cdecl Obj_BoxInside(void *obj, uint32_t f1, uint32_t f2, uint32_t f3);

#endif
