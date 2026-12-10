#include "../hud/camera_pop.h"
#include "../menu/rect_scale.h"
#include "../hud/pane_fit.h"
#include "../core/game_pause.h"
#include "access.h"
#include "../hud/gfx_draw_2.h"
#include "../crt/crt_c.h"
#include "../data/effects.h"
#include "../data/display.h"
#include "../data/fxdata.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../gfx/gfx_shape.h"
#include "rect_scale.h"
#include "vec_length_2.h"

// FUNCTION: HGSIM 0x10084b8c
double __cdecl Vec_LengthDouble(float x, float y, float z)
{
    double a = x;
    double b = y;
    double c = z;

    return W6F_SQRT(a * a + b * b + c * c);
}

/*
 * The original's `cdq; shld edx, eax, 16; shl eax, 16; idiv d`: the 64-bit value x * 65536 divided by d,
 * truncated. x is a 16-bit quantity here (|x| <= 0xffff), so the dividend's magnitude fits 32 bits. Where
 * idiv raises a divide error (d == 0 or a quotient outside int32) the same error is raised.
 */
static int32_t FixedDiv16(int32_t x, int32_t d)
{
    uint32_t mag = (x < 0 ? 0u - (uint32_t)x : (uint32_t)x) << 16;
    uint32_t dmag = d < 0 ? 0u - (uint32_t)d : (uint32_t)d;
    uint32_t q;

    if (d == 0 || ((x < 0) == (d < 0) ? mag / dmag > 0x7fffffffu : mag / dmag > 0x80000000u)) {
        volatile int32_t n = INT32_MIN, m = -1;

        return n / m;       /* idiv overflow: the divide error the original raises */
    }
    q = mag / dmag;
    return (int32_t)((x < 0) == (d < 0) ? q : 0u - q);
}

// FUNCTION: HGSIM 0x1008d2d0
ScreenRect *__cdecl Rect_ScaleByEntry(const ScreenRect *rect, ScreenRect *out, void *table, int32_t index)
{
    int32_t size = Gfx_ShapeHeader((const uint8_t *)(table), index);
    int32_t sx = size >> 16;
    int32_t sy = size & 0xffff;

    sx = FixedDiv16(sx, (int32_t)((uint32_t)rect->right - (uint32_t)rect->left + 1u));
    sy = FixedDiv16(sy, (int32_t)((uint32_t)rect->bottom - (uint32_t)rect->top + 1u));
    Rect_ScaleAroundCenter(rect, out, sx, sy);
    return out;
}
