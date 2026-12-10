/*
 * Functions in 0x100840dc..0x10089bad (lookup tables of sine and arctangent, the normal of a triangle, a palette
 * fade, the radii of a node tree, the debug grid markers, a small file reader). Floating point follows the original
 * x87 code with the game's control word (53-bit precision): every intermediate is a double and only a store to a
 * float rounds to float. Truncation to int is the runtime's _ftol (Render_Ftol, hud/render_submit.h).
 */
#ifndef HG_SIM_UNSORTED_1008_W8W_H
#define HG_SIM_UNSORTED_1008_W8W_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* fabs and sqrt from OpenLibm (hg_fabs, hg_sqrt), in place of the DLL's C library. */
#define W8W8_FABS hg_fabs
#define W8W8_SQRT hg_sqrt

#endif
