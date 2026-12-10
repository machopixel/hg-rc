/*
 * Small functions around 0x1002009d..0x1002d3ca.
 */
#ifndef HG_SIM_UNSORTED_1002_W5X_H
#define HG_SIM_UNSORTED_1002_W5X_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* 0x10031ce0([obj+0x98], [obj+0x2c], x) & 1. */
uint32_t __cdecl Obj_SegmentTest(MdlPtr obj, void *x);
/* 0x10031f95([obj+0x98], [obj+0x2c], a, b, c, d). */
int __cdecl Obj_FloorAtXZ(MdlPtr obj, float x, float y, float z, float *out);

#endif
