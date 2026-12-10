#include <string.h>
#include "../view/view.h"
#include "../data/screen9.h"
#include "rect_scale_5.h"

/* 16.16 multiply, rounded: the 64-bit product shifted right 16 plus the last bit shifted out (shrd / adc). */
static int32_t FixMul(int32_t a, int32_t b)
{
    int64_t p = (int64_t)a * b;

    return (int32_t)((uint32_t)(p >> 16) + (uint32_t)((p >> 15) & 1));
}

// FUNCTION: HGSIM 0x1008cafb
ScreenRect *__cdecl Rect_ScaleToRect(const ScreenRect *area, const ScreenRect *rect, ScreenRect *out)
{
    int32_t w = (int32_t)((uint32_t)area->right - (uint32_t)area->left);
    int32_t h = (int32_t)((uint32_t)area->bottom - (uint32_t)area->top);

    out->left = FixMul(rect->left, w);
    out->top = FixMul(rect->top, h);
    out->right = FixMul(rect->right, w);
    out->bottom = FixMul(rect->bottom, h);
    out->left = (int32_t)((uint32_t)out->left + (uint32_t)area->left);
    out->top = (int32_t)((uint32_t)out->top + (uint32_t)area->top);
    out->right = (int32_t)((uint32_t)out->right + (uint32_t)area->left);
    out->bottom = (int32_t)((uint32_t)out->bottom + (uint32_t)area->top);
    return out;
}

// FUNCTION: HGSIM 0x1008cdc9
ScreenPoint *__cdecl Rect_ScalePoint(const ScreenRect *area, const ScreenPoint *point, ScreenPoint *out)
{
    int32_t w = (int32_t)((uint32_t)area->right - (uint32_t)area->left);
    int32_t h = (int32_t)((uint32_t)area->bottom - (uint32_t)area->top);

    out->x = FixMul(w, point->x);
    out->y = FixMul(h, point->y);
    return out;
}

// FUNCTION: HGSIM 0x1008f668
ScreenRect *__cdecl Rect_Interpolate(const ScreenRect *a, const ScreenRect *b, ScreenRect *out, int32_t t, int32_t skip)
{
    if (skip != 2) {
        out->left = (int32_t)((uint32_t)a->left + (uint32_t)FixMul(t, (int32_t)((uint32_t)b->left - (uint32_t)a->left)));
        out->right = (int32_t)((uint32_t)a->right + (uint32_t)FixMul(t, (int32_t)((uint32_t)b->right - (uint32_t)a->right)));
    }
    if (skip != 1) {
        out->top = (int32_t)((uint32_t)a->top + (uint32_t)FixMul(t, (int32_t)((uint32_t)b->top - (uint32_t)a->top)));
        out->bottom = (int32_t)((uint32_t)a->bottom + (uint32_t)FixMul(t, (int32_t)((uint32_t)b->bottom - (uint32_t)a->bottom)));
    }
    return out;
}
