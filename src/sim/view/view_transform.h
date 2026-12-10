#ifndef HG_SIM_VIEW_VIEW_TRANSFORM_H
#define HG_SIM_VIEW_VIEW_TRANSFORM_H
#include <stdint.h>
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../fx/palette_load.h"

/* ---- points to the screen ---- */
/*
 * Moves the point (*x, *y, *z) to the view: subtracts the floats 0x10185c48 / 44 / 4c and takes the dot products
 * with the rows 0x10185bfc.. 0x10185c1c (float results). *z gets the depth; a depth not above [0x10185c50] is
 * mirrored (negative) or set to 1.0 (|depth| below [0x1012bcc4]) and gives 0. *x, *y become the screen point
 * trunc(x / depth) + [0x10185bd4], [0x10185be0] - [0x10185bf0] - (trunc(y / depth) + [0x10185bf4]) as floats;
 * returns 1 when it is inside [0x10185bd0]..[0x10185bec] x [0x10185bf0]..[0x10185be0], else 0.
 */
int __cdecl View_TransformPoint(float *x, float *y, float *z);

#endif
