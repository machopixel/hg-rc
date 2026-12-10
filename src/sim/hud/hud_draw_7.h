/*
 * Functions of HGSIM.DLL at 0x100c81ed..0x100ccb0d.
 *
 * Entities are the pointers of the table 0x109e8b40 (PTRTAB), the current one is index [0x1017b8c8]; an
 * entity's position is the three floats at +0x58, +0x5c, +0x60. The relative-position functions below copy a
 * target position, subtract the entity position (one float subtraction each, exact in single precision, so the
 * C matches the x87 original bit for bit) and hand the three differences to 0x100cbc6b, which answers four floats
 * through pointers.
 *
 * Callees (original addresses): 0x100c7deb (object) 0x100cbc6b (dx, dy, dz as float bits, four float out pointers)
 * 0x100eccf3 (table, character) -> value
 */
#ifndef HG_SIM_UNSORTED_100C_W7Q_H
#define HG_SIM_UNSORTED_100C_W7Q_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef void(__cdecl *W7qObjectFn)(void *obj);
typedef void(__cdecl *W7qRelativeFn)(uint32_t dx, uint32_t dy, uint32_t dz, uint32_t *a, uint32_t *b, uint32_t *c,
                                     uint32_t *d);
typedef uint32_t(__cdecl *W7qGlyphFn)(void *table, uint32_t c);

/* ---- hud/hud_draw_18.c ---- */
/*
 * For an object with a non-zero word +4 while the dword 0x10151cf8 is set, and a pair pointer at +0xf4: resets
 * the pair (Pair_Start) unless the dword +0xf8 is 1, asks Anim_FrameRectAlt(0, pair) for a five-dword record and,
 * when there is one, runs 0x100c7deb(obj) with that record copied into the dwords at g_viewRects +0x8c and into the
 * record [obj+0xec] (both are put back afterwards); without a record 0x100c7deb runs as is. Then stores the
 * dword 0x109e89d8 in +0xf8 (also when the pair pointer is 0).
 */
void __cdecl Hud_DrawRange(HudPtr obj);
/*
 * Like Hud_DrawRange with Anim_FrameRectAlt(1, pair); the pair is reset unless +0xf8 is 0, 3 or 4, and 0x100c7deb
 * only runs when there is a record.
 */
void __cdecl Hud_DrawRangeAlt(HudPtr obj);

#endif
