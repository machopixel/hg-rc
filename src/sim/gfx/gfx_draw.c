#include "../hud/gfx_draw_2.h"
#include "../data/shape.h"
#include "../view/screen_types.h"
#include "gfx_int.h"
#include "../util/access.h"
#include "../data/gfxdata.h"
#include "gfx_draw.h"

/*
 * The pane cut shared by the drawing routines: {window, x0, y0, x1, y1} against the window {buffer, pitch - 1,
 * height - 1}. -1 for an empty window, -2 for an empty pane, else 0 with the edges.
 */
typedef struct {
    uint8_t *buffer;
    int32_t pitch, x0, y0, cx0, cy0, cx1, cy1;
} W37Clip;

static int32_t W37_Clip(const ScreenRect *pane, W37Clip *c)
{
    GfxImage *window = GFX_IMAGE(pane);

    if (window->maxX < 0 || window->maxY < 0)
        return -1;
    c->pitch = ADD(window->maxX, 1);
    c->x0 = pane->left;
    c->y0 = pane->top;
    c->cx0 = c->x0 > 0 ? c->x0 : 0;
    c->cy0 = c->y0 > 0 ? c->y0 : 0;
    c->cx1 = pane->right < window->maxX ? pane->right : window->maxX;
    c->cy1 = pane->bottom < window->maxY ? pane->bottom : window->maxY;
    if (c->cx1 < c->cx0 || c->cy1 < c->cy0)
        return -2;
    c->buffer = (uint8_t *)(uintptr_t)window->pixels;
    return 0;
}

// FUNCTION: HGSIM 0x100e84f0
int32_t __cdecl Gfx_SetPixel(const ScreenRect *pane, int32_t x, int32_t y, uint32_t colour)
{
    W37Clip c;
    int32_t r = W37_Clip(pane, &c);
    uint8_t *p, old;

    if (r != 0)
        return r;
    x = ADD(x, c.x0);
    y = ADD(y, c.y0);
    if (x < c.cx0 || x > c.cx1 || y < c.cy0 || y > c.cy1)
        return -3;
    p = c.buffer + HG_OFF32((uint32_t)y * (uint32_t)c.pitch + (uint32_t)x);
    old = *p;
    *p = (uint8_t)colour;
    return old;
}

// FUNCTION: HGSIM 0x100eb070
int32_t __cdecl Gfx_FillPane(const ScreenRect *pane, uint32_t colour)
{
    W37Clip c;
    int32_t r = W37_Clip(pane, &c), y;
    uint32_t width, k;
    uint8_t *p;

    if (r != 0)
        return r;
    p = c.buffer + HG_OFF32((uint32_t)c.cy0 * (uint32_t)c.pitch + (uint32_t)c.cx0);
    width = (uint32_t)c.cx1 + 1 - (uint32_t)c.cx0;
    for (y = c.cy0; y <= c.cy1; y++) {
        for (k = 0; k < width; k++)
            *p++ = (uint8_t)colour;
        p += (uint32_t)c.pitch - width;
    }
    return 0;
}

/* A colour through the remap table, when there is one (the library's remapping twins, table 0x10154eac). */
#define MAP(map, b) ((map) != 0 ? (map)[(b)] : (b))
#define REMAP g_gfxRemap

/*
 * One run-length row of a shape at `dst`: code byte 0 ends the row, 1 skips the next byte's count of cells, an even
 * code fills code / 2 cells with the next byte, an odd one copies code / 2 bytes.
 */
static const uint8_t *W37_ShapeRow(const uint8_t *s, uint8_t *dst, const uint8_t *map)
{
    for (;;) {
        uint32_t code = *s++, n = code >> 1, k;

        if (code == 0)
            return s;
        if (code == 1) {
            dst += *s++;
        } else if ((code & 1) == 0) {
            uint8_t v = MAP(map, *s++);

            for (k = 0; k < n; k++)
                *dst++ = v;
        } else {
            for (k = 0; k < n; k++)
                *dst++ = MAP(map, *s++);
        }
    }
}

/* The unclipped shape draw of 0x100e95e0 / 0x100e9b9e. */
static int32_t W37_ShapeRaw(const ScreenRect *pane, const uint8_t *shape, int32_t x, int32_t y, const uint8_t *map)
{
    GfxImage *window = GFX_IMAGE(pane);
    uint32_t pitch, rows;
    uint8_t *row;
    const uint8_t *s;

    x = ADD(x, pane->left);
    y = ADD(y, pane->top);
    if (window->maxX < 0)
        return 0;
    pitch = (uint32_t)window->maxX + 1;
    row = window->pixels + HG_OFF32((uint32_t)SHAPE(shape)->x0 + (uint32_t)x
                                    + ((uint32_t)SHAPE(shape)->y0 + (uint32_t)y) * pitch);
    if (SUB_LE0(ADD(SHAPE(shape)->y1, 1), SHAPE(shape)->y0))
        return 0;
    rows = (uint32_t)SHAPE(shape)->y1 + 1 - (uint32_t)SHAPE(shape)->y0;
    s = SHAPE_ROWS(shape);
    do {
        s = W37_ShapeRow(s, row, map);
        row += pitch;
    } while (--rows != 0);
    return 0;
}

// FUNCTION: HGSIM 0x100e95e0
int32_t __cdecl Gfx_DrawShapeNoClip(const ScreenRect *pane, const uint8_t *shape, int32_t x, int32_t y, int32_t slot)
{
    (void)slot;                         /* the original keeps the pitch in this argument slot */
    return W37_ShapeRaw(pane, shape, x, y, 0);
}

// FUNCTION: HGSIM 0x100e9b9e
int32_t __cdecl Gfx_DrawShapeRemap(const ScreenRect *pane, const uint8_t *shape, int32_t x, int32_t y, int32_t slot)
{
    (void)slot;                         /* the original keeps the pitch in this argument slot */
    return W37_ShapeRaw(pane, shape, x, y, REMAP);
}

/* Signed comparisons of addresses, as the original makes them. */

enum { ROW_PLAIN, ROW_LEFT, ROW_RIGHT, ROW_DISCARD };

/*
 * One run-length row of the clipped shape draw (codes as W37_ShapeRow). ROW_LEFT: runs wholly left of `left` are
 * passed over, the first one that reaches it is cut there and the row goes on as ROW_RIGHT (`both`) or ROW_PLAIN.
 * ROW_RIGHT: a run starting right of `right` ends the drawing (ROW_DISCARD: the rest only read), one reaching past it
 * is cut. The original's four code loops.
 */
static const uint8_t *W37_ClipRow(const uint8_t *s, uint8_t *dst, const uint8_t *map, int mode, int both,
                                  const uint8_t *left, const uint8_t *right)
{
    for (;;) {
        uint32_t code = *s++, n = code >> 1, k;
        int run = (code & 1) == 0;
        int32_t d;

        if (code == 0)
            return s;
        if (code == 1) {
            dst += *s++;
            continue;
        }
        if (mode == ROW_DISCARD) {
            dst += n;
            s += run ? 1 : n;
            continue;
        }
        if (mode == ROW_LEFT) {
            d = (int32_t)(left - dst);
            if (d >= (int32_t)n) {
                dst += n;
                s += run ? 1 : n;
                continue;
            }
            if (d >= 0) {
                dst += d;
                n -= (uint32_t)d;
                if (!run)
                    s += d;
            }
            mode = both ? ROW_RIGHT : ROW_PLAIN;
        }
        if (mode == ROW_RIGHT) {
            int32_t extra;

            if ((int32_t)(dst - right) > 0) {   /* the original's signed address compare */
                dst += n;
                s += run ? 1 : n;
                mode = ROW_DISCARD;
                continue;
            }
            extra = (int32_t)((uint32_t)(dst - right) + n - 1);
            extra = extra < 0 ? 0 : extra;
            n -= (uint32_t)extra;
            if (run) {
                uint8_t v = MAP(map, *s++);

                for (k = 0; k < n; k++)
                    *dst++ = v;
            } else {
                for (k = 0; k < n; k++)
                    *dst++ = MAP(map, *s++);
                s += extra;
            }
            dst += extra;
            continue;
        }
        if (run) {
            uint8_t v = MAP(map, *s++);

            for (k = 0; k < n; k++)
                *dst++ = v;
        } else {
            for (k = 0; k < n; k++)
                *dst++ = MAP(map, *s++);
        }
    }
}

/* The clipped shape draw of 0x100e91dc / 0x100e96c6 (whose unclipped call is 0x100e95e0 / 0x100e9b9e). */
static int32_t W37_Shape(const ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y,
                         const uint8_t *map)
{
    W37Clip c;
    int32_t r = W37_Clip(pane, &c), bx0, by0, bx1, by1, row;
    uint32_t c0, c1, code;
    const uint8_t *shape, *s;
    uint8_t *at, *left, *right;

    if (r != 0)
        return r;
    x = ADD(x, c.x0);
    y = ADD(y, c.y0);
    shape = SHAPE_AT(table, number);
    bx0 = ADD(SHAPE(shape)->x0, x);
    by0 = ADD(SHAPE(shape)->y0, y);
    bx1 = ADD(SHAPE(shape)->x1, x);
    by1 = ADD(SHAPE(shape)->y1, y);
    s = SHAPE_ROWS(shape);
    if (bx1 < bx0 || by1 < by0)
        return -4;
    /* outcodes: left, right, above, below of the box's corners (the signs of the differences) */
    c0 = (uint32_t)(DIFF(bx0, c.cx0) < 0) << 3 | (uint32_t)(DIFF(c.cx1, bx0) < 0) << 2
         | (uint32_t)(DIFF(by0, c.cy0) < 0) << 1 | (uint32_t)(DIFF(c.cy1, by0) < 0);
    c1 = (uint32_t)(DIFF(bx1, c.cx0) < 0) << 3 | (uint32_t)(DIFF(c.cx1, bx1) < 0) << 2
         | (uint32_t)(DIFF(by1, c.cy0) < 0) << 1 | (uint32_t)(DIFF(c.cy1, by1) < 0);
    code = c0 | c1 << 8;
    if ((c0 & c1) != 0)
        return -3;
    if ((c0 | c1) == 0) {
        if (map == 0)
            Gfx_DrawShapeNoClip(pane, shape, DIFF(x, c.x0), DIFF(y, c.y0), c.pitch);
        else
            Gfx_DrawShapeRemap(pane, shape, DIFF(x, c.x0), DIFF(y, c.y0), c.pitch);
        return 0;
    }
    at = c.buffer + HG_OFF32((uint32_t)by0 * (uint32_t)c.pitch + (uint32_t)bx0);
    for (row = by0; row < c.cy0; row++) {
        s = W37_ClipRow(s, at, map, ROW_DISCARD, 0, 0, 0);
        at += c.pitch;
    }
    left = at - bx0 + c.cx0;
    right = at - bx0 + c.cx1;
    for (; row <= by1; row++) {
        if (row > c.cy1)
            return 0;
        if (code & 8)
            s = W37_ClipRow(s, at, map, ROW_LEFT, (code & 0x400) != 0, left, right);
        else if (code & 0x400)
            s = W37_ClipRow(s, at, map, ROW_RIGHT, 0, left, right);
        else
            s = W37_ClipRow(s, at, map, ROW_PLAIN, 0, left, right);
        at += c.pitch;
        left += c.pitch;
        right += c.pitch;
    }
    return 0;
}

// FUNCTION: HGSIM 0x100e91dc
int32_t __cdecl Gfx_DrawShape(const ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y)
{
    return W37_Shape(pane, table, number, x, y, 0);
}

// FUNCTION: HGSIM 0x100e96c6
int32_t __cdecl Gfx_DrawShapeRemapB(const ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y)
{
    return W37_Shape(pane, table, number, x, y, REMAP);
}

// FUNCTION: HGSIM 0x100e85cb
int32_t __cdecl Gfx_GetPixel(const ScreenRect *pane, int32_t x, int32_t y)
{
    W37Clip c;
    int32_t r = W37_Clip(pane, &c);

    if (r != 0)
        return r;
    x = ADD(x, c.x0);
    y = ADD(y, c.y0);
    if (x < c.cx0 || x > c.cx1 || y < c.cy0 || y > c.cy1)
        return -3;
    return c.buffer[(uint32_t)y * (uint32_t)c.pitch + (uint32_t)x];
}

/* The dissolve's shift-register taps by the number of bits (2..32). The original kept them in its code section, the
   dwords 0x100ed99a..0x100eda16 right before the function (it reads [0x100ed992 + bits * 4]; bits is at least 2, so
   entries 0 and 1, the end of the previous function's code there, are never read); the same bytes in 1.2. */
static const uint32_t kDissolveTaps[33] = {
    0, 0, 0x3, 0x6, 0xc, 0x14, 0x30, 0x60, 0xb8, 0x110, 0x240, 0x500, 0xca0, 0x1b00, 0x3500, 0x6000, 0xb400,
    0x12000, 0x20400, 0x72000, 0x90000, 0x140000, 0x300000, 0x420000, 0xd80000, 0x1200000, 0x3880000, 0x7200000,
    0x9000000, 0x14000000, 0x32800000, 0x48000000, 0xa3000000,
};
