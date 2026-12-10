#ifndef HG_SIM_GEAR_MODEL_GET_2_H
#define HG_SIM_GEAR_MODEL_GET_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../world/model_get.h"

/*
 * p = dword obj+0x30. When p is non-zero and index < short p+6: the short at p + dword (p+8) + 0x28 * index
 * = value (low 16 bits).
 */
void __cdecl Model_SetFaceWord(MdlPtr obj, int index, unsigned value);


#endif
