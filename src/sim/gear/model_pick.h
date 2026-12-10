#ifndef HG_SIM_GEAR_MODEL_PICK_H
#define HG_SIM_GEAR_MODEL_PICK_H
#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../render/render_clip_3.h"

/*
 * Model +0x2c is a chain (next +0xc) of level-of-detail records (float distance +0); the record used is the
 * first when its distance equals the float at 0x1012ba68, else the last one before the first whose distance
 * times the camera's +0xb8 exceeds `range`. Stores it at +0x30, refreshes the model (Node_TransformMesh) when +0x9c
 * differs from the record's +0x10, clears +0x2c and bit 2 of +0x30 of each of its vertices (count word +4,
 * 0x58 bytes from +0x18), sets the view matrix (node +0x28 +0x4c, or 0x1014ccf0), and draws its polygons
 * (count word +6, from record + dword +8, 0x28 bytes each) with 0x100a65e7 while [0x101c9ea4] stays set, with
 * [0x101cc2b0] = flags & 0x10f and [0x1017d12c] = +0xb0 (both cleared after, and +0xb0). Returns 1 when there
 * is nothing to draw, else 0.
 */
int __cdecl Model_PickLod(MdlPtr obj, float range);

#endif
