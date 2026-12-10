#ifndef HG_SIM_GEAR_MODEL_ADD_H
#define HG_SIM_GEAR_MODEL_ADD_H
#include "../util/access.h"
#include <stdint.h>
#include "../debug/model_add.h"

/*
 * The object's current block gets one more polygon: the entry after the last one is filled in (kind = value,
 * owner = obj, no corner yet, flags 0), the count grows by one and the entry is returned. 0 when the object has no
 * current block.
 */
struct ModelPoly *__cdecl Model_AddFace(MdlPtr obj, unsigned short value);

#endif
