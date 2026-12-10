#include "../menu/rect_scale.h"
#include "../view/screen_types.h"
#include "access.h"
#include "rect_scale.h"

/* 16.16 multiply, rounded: the 64-bit product shifted right 16 plus the last bit shifted out (shrd / adc). */
static int32_t FixMul(int32_t a, int32_t b)
{
    int64_t p = (int64_t)a * b;

    return (int32_t)((uint32_t)(p >> 16) + (uint32_t)((p >> 15) & 1));
}

// FUNCTION: HGSIM 0x1008d181
ScreenRect *__cdecl Rect_ScaleAroundCenter(const ScreenRect *rect, ScreenRect *out, int32_t sx, int32_t sy)
{
    int32_t cx = ((int32_t)((uint32_t)rect->right - (uint32_t)rect->left + 1u) >> 1) + rect->left;
    int32_t cy = ((int32_t)((uint32_t)rect->bottom - (uint32_t)rect->top + 1u) >> 1) + rect->top;

    out->left = (int32_t)((uint32_t)rect->left - (uint32_t)cx);
    out->top = (int32_t)((uint32_t)rect->top - (uint32_t)cy);
    out->right = (int32_t)((uint32_t)rect->right - (uint32_t)cx);
    out->bottom = (int32_t)((uint32_t)rect->bottom - (uint32_t)cy);
    out->left = FixMul(out->left, sx);
    out->top = FixMul(out->top, sy);
    out->right = FixMul(out->right, sx);
    out->bottom = FixMul(out->bottom, sy);
    out->left = (int32_t)((uint32_t)out->left + (uint32_t)cx);
    out->top = (int32_t)((uint32_t)out->top + (uint32_t)cy);
    out->right = (int32_t)((uint32_t)out->right + (uint32_t)cx);
    out->bottom = (int32_t)((uint32_t)out->bottom + (uint32_t)cy);
    return out;
}
