#include "../hud/gfx_draw_2.h"
#include "../data/shape.h"
#include "../view/screen_types.h"
#include "gfx_int.h"
#include "../util/access.h"
#include "gfx_draw_4.h"

// FUNCTION: HGSIM 0x100ecd13
int32_t __cdecl Gfx_DrawChar(const ScreenRect *pane, int32_t x, int32_t y, const uint8_t *font, int32_t code,
                             const uint8_t *lookaside)
{
    GfxImage *window = GFX_IMAGE(pane);
    int32_t pitch, cx0, cy0, cx1, cy1, d;
    uint32_t height, width, skip, n, rows, k;
    const uint8_t *src;
    uint8_t *dst;

    if (window->maxX < 0 || window->maxY < 0)
        return -1;
    pitch = ADD(window->maxX, 1);
    cx0 = pane->left > 0 ? pane->left : 0;
    cy0 = pane->top > 0 ? pane->top : 0;
    cx1 = pane->right < window->maxX ? pane->right : window->maxX;
    cy1 = pane->bottom < window->maxY ? pane->bottom : window->maxY;
    if (cx1 < cx0 || cy1 < cy0)
        return -2;
    x = ADD(x, pane->left);
    y = ADD(y, pane->top);
    height = (uint32_t)FONT(font)->height;
    src = FONT_GLYPH(font, code);
    width = (uint32_t)GLYPH(src)->width;
    if (width == 0)
        return 0;
    src += 4;
    n = width;
    d = (int32_t)((uint32_t)cx1 + 1 - n - (uint32_t)x);
    if (d < 0) {
        if (SUM_LE0(n, d))
            return (int32_t)width;
        n += (uint32_t)d;
    }
    d = DIFF(x, cx0);
    if (d < 0) {
        if (SUM_LE0(n, d))
            return (int32_t)width;
        n += (uint32_t)d;
        src -= d;
        x = DIFF(x, d);
    }
    rows = height;
    d = (int32_t)((uint32_t)cy1 + 1 - rows - (uint32_t)y);
    if (d < 0) {
        if (SUM_LE0(rows, d))
            return (int32_t)width;
        rows += (uint32_t)d;
    }
    d = DIFF(y, cy0);
    if (d < 0) {
        if (SUM_LE0(rows, d))
            return (int32_t)width;
        rows += (uint32_t)d;
        y = DIFF(y, d);
        src -= (uint32_t)d * width;
    }
    dst = window->pixels + HG_OFF32((uint32_t)y * (uint32_t)pitch + (uint32_t)x);
    skip = width - n;
    if (lookaside == 0) {
        do {
            for (k = 0; k < n; k++)
                *dst++ = *src++;
            src += skip;
            dst += (uint32_t)pitch - n;
        } while (--rows != 0);
        return (int32_t)(skip + n);
    }
    if (n == 0)
        return (int32_t)width;
    do {
        for (k = 0; k < n; k++) {
            uint8_t c = lookaside[*src++];

            if (c != 0xff)
                *dst = c;
            dst++;
        }
        src += skip;
        dst += (uint32_t)pitch - n;
    } while (--rows != 0);
    return (int32_t)(skip + n);
}

// FUNCTION: HGSIM 0x100ecea6
int32_t __cdecl Gfx_DrawString(const ScreenRect *pane, int32_t x, int32_t y, const uint8_t *font, const uint8_t *text,
                             const uint8_t *lookaside)
{
    int32_t w;

    do {
        w = Gfx_DrawChar(pane, x, y, font, *text, lookaside);
        x += w;
        text++;
    } while (*text != 0);
    return w;
}
