#ifndef HG_SIM_WORLD_NODE_SET_7_H
#define HG_SIM_WORLD_NODE_SET_7_H
#include <stdint.h>

/*
 * Stores nine floats at 0x10150800..0x10150820: the first three arguments, the next three times the float at
 * 0x1012babc (rounded as double, then to float), the last three. Integers convert with plain rounding to float.
 */
void __cdecl Node_SetTransform(int a, int b, int c, int d, int e, int f, int g, int h, int i);

#endif
