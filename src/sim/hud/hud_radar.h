/*
 * Functions at 0x10063415..0x10068e77 (a timed box on the screen, a sphere-tree search and a box-against-box corner
 * test). The x87 arithmetic is done in double where the original keeps a double (control word 0x27f, 53-bit
 * precision) and rounded to float exactly where the original stores a float, so the results are bit-identical; see
 * world/bits_of.h for the comparison idioms.
 */
#ifndef HG_SIM_UNSORTED_1006_W7N_H
#define HG_SIM_UNSORTED_1006_W7N_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The box at 0x10144f28 (centre +0/+4, half sizes +8/+0xc, +0x1c colour, see Hud_DrawBrackets). A new id (not
 * [0x10144f4c]) restarts it at (x, y) with both half sizes [0x109e3e1c] >> 1, [0x10144f48] = 1 and colour
 * [0x10144f44] = 0xc / 0x14 / 4 for kind 0 / 2 / other, draws it unless `noDraw`, and returns 0. The same id with
 * noDraw 0: while the half height is positive draws it, then shrinks both half sizes by
 * trunc([0x1015dc80] * float [0x10144f38]) and moves it to (x, y); returns 1 unless [0x10144f84] > 0. With noDraw
 * set it returns 0.
 */
int __cdecl Hud_RadarBox(int noDraw, uint32_t id, uint32_t x, uint32_t y, int kind);

#endif
