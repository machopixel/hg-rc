/*
 * Functions at 0x1003079c and 0x1003129f (bounding boxes and the 7 x 7 cell grid of a model). Floating point follows
 * the original x87 code with the game's control word (53-bit precision); see world/bits_of.h.
 */
#ifndef HG_SIM_UNSORTED_1003_W7L_H
#define HG_SIM_UNSORTED_1003_W7L_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * For an object whose byte +0xa0 is 't' or 'T' and that has a model +0x2c: a new grid (Grid_New) goes to
 * obj+0x98 and is reset (Obj_ResetGrid); every part of the model (0x28-byte parts from model + model[+8], count
 * word +6) is added (List_PushFront) to the cell (0xe0 * gx + 0x20 * gz + 0x24) of its centre from
 * Mesh_PartBounds, gx and gz = trunc((centre - grid +0x18 / +0x20 + f[0x101112e0]) / f[0x101112e4]) in 0..6,
 * and the cell's box (min/max floats at +0..+0x14) grows by the part's box.
 */
void __cdecl Obj_BuildGrid(MdlPtr obj);

/*
 * Unless [g_collide.noModelBox] is set: the box of the points of the model obj+0x2c (word +4 points of 0x58 bytes from
 * +0x18) into a new Grid_NewNode record at obj+0x98, then its four dwords +0x1c.. = 0x10031447(box, k, model).
 */
void __cdecl Obj_BuildModelBox(MdlPtr obj);

#endif
