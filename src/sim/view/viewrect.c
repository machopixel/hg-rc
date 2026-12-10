#include <string.h>
#include "view.h"
#include "../data/screen9.h"

/* Display size - 1, see view.h. */
#define MAX_X ((int32_t *)&g_screen.lastX)
#define MAX_Y ((int32_t *)&g_screen.lastY)

/* 16.16 multiply, rounded: the 64-bit product shifted right 16 plus the last bit shifted out (shrd / adc). */
static int32_t FixMul(int32_t a, int32_t b)
{
    int64_t p = (int64_t)a * b;

    return (int32_t)((uint32_t)(p >> 16) + (uint32_t)((p >> 15) & 1));
}

// FUNCTION: HGSIM 0x1008ca50
ScreenRect *__cdecl View_ScaleRect(void *unused, const ScreenRect *rect, ScreenRect *out)
{
    (void)unused;
    out->left = FixMul(*MAX_X, rect->left);
    out->top = FixMul(*MAX_Y, rect->top);
    out->right = FixMul(*MAX_X, rect->right);
    out->bottom = FixMul(*MAX_Y, rect->bottom);
    return out;
}

// FUNCTION: HGSIM 0x1008ccad
ScreenPoint *__cdecl View_ScalePoint(void *unused, const ScreenPoint *point, ScreenPoint *out)
{
    (void)unused;
    out->x = FixMul(*MAX_X, point->x);
    out->y = FixMul(*MAX_Y, point->y);
    return out;
}

// FUNCTION: HGSIM 0x1008d0da
ScreenRect *__cdecl View_CenterRect(void *unused, const ScreenRect *rect, ScreenRect *out)
{
    ScreenRect r;
    int32_t offX, offY;

    (void)unused;
    r = *rect;
    r.right = (int32_t)((uint32_t)r.right - (uint32_t)r.left);
    r.left = 0;
    r.bottom = (int32_t)((uint32_t)r.bottom - (uint32_t)r.top);
    r.top = 0;
    /* width and height of the rect, counted in pixels (inclusive) */
    offX = (int32_t)((uint32_t)*MAX_X - ((uint32_t)r.right - (uint32_t)r.left + 1) - 1) / 2;
    offY = (int32_t)((uint32_t)*MAX_Y - ((uint32_t)r.bottom - (uint32_t)r.top + 1) - 1) / 2;
    out->left = (int32_t)((uint32_t)r.left + (uint32_t)offX);
    out->right = (int32_t)((uint32_t)r.right + (uint32_t)offX);
    out->top = (int32_t)((uint32_t)r.top + (uint32_t)offY);
    out->bottom = (int32_t)((uint32_t)r.bottom + (uint32_t)offY);
    return out;
}
