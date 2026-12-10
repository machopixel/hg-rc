#ifndef HG_SIM_WORLD_FIELDS_H
#define HG_SIM_WORLD_FIELDS_H
#include <stdint.h>
#include "../debug/fns.h"

/*
 * Entry `index` (0x88 bytes each) of the table at 0x101a2100, valid for
 * 0 <= index <= the signed dword at 0x1017d218. Writes three dwords to a, b, c:
 * from +0x44/+0x48/+0x4c of the block pointed to by entry+0x28 if that is
 * non-zero, else what Node_GetPosition reads from the object at entry+0x2c if that
 * is non-zero; zero in every other case.
 */
void __cdecl SceneObj_GetPosition(int index, uint32_t *a, uint32_t *b, uint32_t *c);

#endif
