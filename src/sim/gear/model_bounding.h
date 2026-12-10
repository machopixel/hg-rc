#ifndef HG_SIM_GEAR_MODEL_BOUNDING_H
#define HG_SIM_GEAR_MODEL_BOUNDING_H
#include "../util/access.h"
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_bounds.h"

/*
 * The bounding box of the 0x58-byte entries (count: word +4) at +0x18 of the block obj[0x2c], from the floats at
 * +0xc, +0x10, +0x14 of each entry (Obj_Bounds: +0, +4, +8); refreshed with Node_TransformMesh first when obj[0x9c]
 * differs from block[0x10]. All six results 0 without a block; start values +-3.3999999521e38.
 */
void __cdecl Model_BoundingBox(MdlPtr obj, float *min_x, float *max_x, float *min_y, float *max_y, float *min_z,
                          float *max_z);

#endif
