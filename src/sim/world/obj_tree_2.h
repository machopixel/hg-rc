#ifndef HG_SIM_WORLD_OBJ_TREE_2_H
#define HG_SIM_WORLD_OBJ_TREE_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/obj_tree.h"
#include "../libm/hg_math.h"

/*
 * Radius of the node tree under obj (stored at obj+0x88 and returned in st(0)): the float at 0x1012b8ec for a
 * null obj; without children (block +0x28 or its first child null) +0x88 = +0x50. Otherwise the largest of
 * (distance of +0x44.. from the centre +0x7c.. plus +0x50, or 0 when the word +0 has 0x1000) and, for every child
 * node whose object (+0x8c) has a radius above the float at 0x1012b8f0, its distance plus its radius. The
 * radius is scaled by the float at 0x1012b8f4 when the byte +0xa0 is 'W'. Word +0 bit 0x1000 makes the leaf
 * case return the float at 0x1012b8ec.
 */
float __cdecl Obj_TreeRadius(MdlPtr obj);

/* As Obj_TreeRadius for the second radius: centre +0x60.., result +0x6c, flag 0x800, no 'W' scaling. */
float __cdecl Obj_TreeRadius2(MdlPtr obj);

/*
 * For a non-null obj: unless bit 2 of obj+0x94 is set, 0x10089066(obj, out values) and Obj_TreeRadius(obj), then
 * bit 2 is set; unless bit 1 is set, 0x1008950e(obj, out values) and Obj_TreeRadius2(obj), then bit 1 is set.
 */
void __cdecl Obj_UpdateBounds(MdlPtr obj);

#endif
