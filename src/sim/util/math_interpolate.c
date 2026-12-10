#include "../files/archive_alloc.h"
#include "../world/bits_of.h"
#include "../data/scene.h"
#include "../files/draw_alloc.h"
#include "../data/renderconst.h"
#include "math_interpolate.h"
static const float g_renderHalfD = 0.5f;  /* (was 0x1012ba54) */

static int Lerp(int base, int delta, float t)
{
    return (int)((uint32_t)base + (uint32_t)Render_Ftol((double)delta * t + g_renderHalfD));
}
