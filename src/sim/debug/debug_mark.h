#ifndef HG_SIM_DEBUG_DEBUG_MARK_H
#define HG_SIM_DEBUG_DEBUG_MARK_H
#include <stdint.h>
#include "../world/grid_quad.h"

struct ModelObject;
/* Debug overlay: marks the objects of list (from +8, next at +8) on the screen. The name filter 0x1015e508 is
 * read from object.dat ("%s") the first time and when [0x10179cc0] is set (default "TRHP"). Objects of kind 0x50
 * (word +2 & 0xf0), or with bit 0x100 of +2 and without bit 0x800 of +0, that the filter function [0x1014cb40]
 * accepts (0) are projected (View_TransformPoint; with [0x1015e550] set, only those whose name +0xa4 or whose leader's
 * name matches, at the position +0x7c.. instead of +0x44..), boxed (0x100eb6e8, colour 15 for a name match, else
 * 7) and labelled with their name (font [0x1015e554], loaded once). */
void __cdecl Debug_MarkObjects(struct ModelObject *list);

#endif
