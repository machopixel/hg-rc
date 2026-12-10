#ifndef HG_SIM_GFX_GFX_SIN_H
#define HG_SIM_GFX_GFX_SIN_H
#include <stdint.h>
#include "../hud/gfx_draw_2.h"

/* ---- gfx/gfx_sin.c: rotation ---- */
/* The two 16.16 wave values of an angle in tenths of a degree (wrapped into 0..3600) from the quarter table in the
   library's code (0x100ebd27). */
void __cdecl Gfx_SinCos(int32_t angle, int32_t *s, int32_t *c);

/*
 * A point {x, y} scaled about `centre` by the 16.16 factors sx / sy and turned by `angle` (0x100ecb3b), rounded
 * 16.16 products: out = {x's - y'c + cx, y's + x'c + cy}. Returns the y'c term (the original's EAX).
 */
int32_t __cdecl Gfx_TransformPoint(const int32_t *in, int32_t *out, const int32_t *centre, int32_t angle, int32_t sx,
                             int32_t sy);

#endif
