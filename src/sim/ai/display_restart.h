/*
 * Original 0x10030228..0x1003cc73: bounding-box/centre maths over the 0x58-byte vertex records of a model, a
 * comparison function, and small state updates. Floats are evaluated in double and stored as float, like the x87
 * original (render/render_defs_3.h).
 *
 * A vertex record is 0x58 bytes; the records of "obj" start at obj+0x18, their position is
 * the three floats at +0xc, +0x10, +0x14. A "part" lists the vertices it uses: word at +2 =
 * count, dword at +4 = offset (from the part) of the byte indices.
 */
#ifndef HG_SIM_UNSORTED_1003_W3R_H
#define HG_SIM_UNSORTED_1003_W3R_H

#include <stddef.h>
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Compares the floats at +4 of the two records (qsort style): -1 when a < b or unordered, 1 when a > b, else 0. */
int __cdecl Entry_CompareDist(const uint8_t *a, const uint8_t *b);

#endif
