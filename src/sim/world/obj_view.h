#ifndef HG_SIM_WORLD_OBJ_VIEW_H
#define HG_SIM_WORLD_OBJ_VIEW_H
#include <stdint.h>
#include "../debug/camera_update.h"

struct ModelPoly;
struct SceneVertex;
/*
 * The colour word of an object for the current view mode [0x1014cb1c] (0 normal, 1..4 sensor modes) and overlay
 * [0x1014cb20]: `colour` is the object's own word (kind in bits 12..15, two nibbles below), the flags are the word +2
 * of the record at obj +0x24 (its word +0 holds a level in bits 4..7, its dword +0x34 a class). Modes 1..4 answer
 * fixed palette indices (0x17 for flag 0x200, 7 for 0x400, 0x1f / 4 / 0x10 / 0x17 by level, 1 otherwise); mode 3 adds
 * (Light_ShadeLevel(obj, b, 0xff, d) * 48 / 15) >> 4 and 0x1000, mode 4 answers 0x10 for a Rand_Mod(100) above 20 when
 * [0x10179ca4] is set. Otherwise (and in the other modes) the colour's kind picks the shading: kind 0 keeps the nibbles
 * (lo >> 4, mid >> 4; [0x1014cb28]: lo >> 6 and 0xf0); 0x8000 / 0x9000 keep the colour; 0x3000 keeps it unless
 * [0x1014cb38] has a flag bit (then kind 0x1000, level = colour & 0xf0); 0x2000, 0x5000..0x7000, 0xb000..0xe000 use
 * level 0xff (kind 0x1000 when [0x1014cb38] is set, else the low byte is kept); the rest use the low byte and keep the
 * colour for flag 0x400. The shade is 0xf for flag 0x400, else Light_ShadePolygon(obj, b, &list 0x101c76a0, level) is run
 * and the shade is trunc(first vertex dword +0x3c / 31 * 7 + 0.5). Outside mode 3, for flag 0x100 or level flags 0x50
 * with a level > 0: [g_collide.shadeByLevel] set adds trunc(level * (15 - shade) / 15) to the shade and likewise to every listed
 * vertex +0x3c; else they are scaled by trunc((16 - level) / 16) (an int) and masked to 0xf. The result is
 * kind | hi | mid | shade (shade << 8 and no mid for the 0xff-level kinds; mid 0xf0 with [0x1014cb28], else
 * (colour & 0xf00) >> 4). Floats are computed in double: the original's x87 ran at 53-bit precision, so the result is
 * bit-exact.
 */
uint32_t __cdecl Obj_ViewColour(const struct ModelPoly *obj, const struct SceneVertex *b, uint32_t colour, uint32_t d);

#endif
