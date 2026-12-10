#ifndef HG_SIM_GEAR_MODEL_POP_2_H
#define HG_SIM_GEAR_MODEL_POP_2_H
#include <stdint.h>
#include "../world/sceneobj_frame.h"

/*
 * Decrements dword 0x1017d224. When the result is below 0 calls the original 0x100bc280(0x22, 0), else stores the
 * dword at index 0x1017d224 of the table at 0x101c4220 in dword 0x101507f8. The argument is not used.
 */
void __cdecl Model_PopTransform(const void *unused);

#endif
