#ifndef HG_SIM_WORLD_OBJ_BOX_H
#define HG_SIM_WORLD_OBJ_BOX_H
#include "../util/access.h"
#include <stdint.h>
#include "../weapon/obj_box.h"

/*
 * After Obj_EnsureBox(obj): 1 when the float a lies within the first two floats of the block at obj + 0x98
 * and the float b within its floats +0x10 and +0x14 (limits included), otherwise 0 (0 without a block).
 * The third argument is not used.
 */
int __cdecl Obj_BoxContainsXZ(MdlPtr obj, float a, int unused, float b);

/*
 * Gives the block at obj + 0x98 (when the object is not null and the word at +0 does not have bit 0x200)
 * its 0x18-byte block if it has none (Box_New), calls 0x1002fba5(obj, block, block + 4, +8, +0xc,
 * +0x10, +0x14) and sets bit 0x200 of the word at obj + 0.
 */
void __cdecl Obj_EnsureBox(MdlPtr obj);

/*
 * Frees the block at obj + 0x98 according to the dword obj + 0x34: 0 HeapFree, 5 Grid_FreeTree, 8
 * Grid_Free, any other value nothing; then clears obj + 0x98. Nothing for a null object or block.
 */
void __cdecl Obj_FreeBox(MdlPtr obj);

#endif
