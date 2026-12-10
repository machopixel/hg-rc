#ifndef HG_SIM_GEAR_MODEL_GET_H
#define HG_SIM_GEAR_MODEL_GET_H
#include "../util/access.h"
#include <stdint.h>
#include "../render/model_get.h"

/*
 * With link = dword obj+0x30 (nothing happens when 0): stores the signed 16-bit
 * link+4 in *a and the signed 16-bit link+6 in *b, each only when the pointer is not 0.
 */
void __cdecl Model_GetBlockOffsets(MdlPtr obj, int32_t *a, int32_t *b);

#endif
