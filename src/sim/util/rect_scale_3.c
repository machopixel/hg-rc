#include "../hud/pane_in.h"
#include "../ai/ai_defs.h"
#include "../hud/render_submit.h"
#include "../data/renderstate.h"
#include "rect_scale_3.h"

/* 16.16 multiply, rounded: the 64-bit product shifted right 16 plus the last bit shifted out (shrd / adc). */
static int32_t FixMul(int32_t a, int32_t b)
{
    int64_t p = (int64_t)a * b;

    return (int32_t)((uint32_t)(p >> 16) + (uint32_t)((p >> 15) & 1));
}

// FUNCTION: HGSIM 0x1008ce40
ScreenRect *__cdecl Rect_ScaleForPane(ScreenRect *rect, float v)
{
    float scale = (float)((double)v / (double)0.833333313f);

    rect->left = FixMul(rect->left, 0x13f);
    rect->top = FixMul(rect->top, 0xc7);
    rect->top = Render_Ftol((double)rect->top * (double)scale);
    rect->right = FixMul(rect->right, 0x13f);
    rect->bottom = FixMul(rect->bottom, 0xc7);
    rect->bottom = Render_Ftol((double)rect->bottom * (double)scale);
    return rect;
}
