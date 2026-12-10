/*
 * Functions in 0x10024548..0x1002fd4c.
 */
#ifndef HG_SIM_UNSORTED_1002_W6D_H
#define HG_SIM_UNSORTED_1002_W6D_H

#include "../util/access.h"
#include <stdint.h>
#include "../routines.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Obj_EnsureBox(obj), then with the box b = obj[0x98]: inside = x in [b0, b4] and z in [b10, b14] (x87 compares: a
 * NaN bound at +4 or +0x14 lets it pass); *in = inside, *value = b[0xc] when inside, and *above = inside and y in
 * [b8, bc]. All 0 without a box.
 */
void __cdecl Obj_BoxTest(MdlPtr obj, float x, float y, float z, int *above, int *in, uint32_t *value);
void __cdecl Obj_Bounds(MdlPtr obj, float *min_x, float *max_x, float *min_y, float *max_y, float *min_z,
                          float *max_z);

#endif
