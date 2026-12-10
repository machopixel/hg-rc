/*
 * The shell's picture library (gfx.h), ported from 1.2 hgshell.dll as it is, but for the surface's 32-bit pixels: where
 * 1.2 wrote a colour index the port writes the index's colour (surface->colours). Deviation: the PCX reader stops at
 * the end of the file's data (bytes past
 * it read as 0); 1.2 read on into whatever followed a short or damaged file.
 */
#include <cstddef>
#include <cstring>

#include "gfx.h"

/* 0x102411c1: one decoded PCX line (1.2's buffer; a run may run past the line's end) */
static uint8_t g_pcxLine[0x10000 + 0x40];

int Gfx_PutLine(const ShellView *view, int y, const uint8_t *line, int count)
{
    const ShellSurface *surface = view->surface;
    int pitch = surface->maxX + 1;
    int rows = surface->maxY + 1;
    int left, top, right, bottom, x;

    if (pitch <= 0 || rows <= 0)
        return -1;
    left = view->x0 > 0 ? view->x0 : 0;
    top = view->y0 > 0 ? view->y0 : 0;
    right = view->x1 < pitch - 1 ? view->x1 : pitch - 1;
    bottom = view->y1 < rows - 1 ? view->y1 : rows - 1;
    if (right < left || bottom < top)
        return -2;
    x = view->x0;
    y += view->y0;
    int over = right - x + 1 - count;
    if (over < 0) {
        count += over;
        if (count <= 0)
            return 0;
    }
    int before = x - left;
    if (before < 0) {
        count += before;
        if (count <= 0)
            return 0;
        line -= before;
        x -= before;
    }
    if (bottom - y < 0 || y - top < 0)
        return 0;
    {
        uint32_t *to = surface->bits + y * pitch + x;     /* 1.2: memcpy of the indices */

        for (int i = 0; i < count; i++)
            to[i] = surface->colours[line[i]];
    }
    return 0;
}

/* the port's: Gfx_PutLine's clipping (0x10183575) with 32-bit colours copied */
int Gfx_PutLineRgba(const ShellView *view, int y, const uint32_t *line, int count)
{
    const ShellSurface *surface = view->surface;
    int pitch = surface->maxX + 1;
    int rows = surface->maxY + 1;
    int left, top, right, bottom, x;

    if (pitch <= 0 || rows <= 0)
        return -1;
    left = view->x0 > 0 ? view->x0 : 0;
    top = view->y0 > 0 ? view->y0 : 0;
    right = view->x1 < pitch - 1 ? view->x1 : pitch - 1;
    bottom = view->y1 < rows - 1 ? view->y1 : rows - 1;
    if (right < left || bottom < top)
        return -2;
    x = view->x0;
    y += view->y0;
    int over = right - x + 1 - count;
    if (over < 0) {
        count += over;
        if (count <= 0)
            return 0;
    }
    int before = x - left;
    if (before < 0) {
        count += before;
        if (count <= 0)
            return 0;
        line -= before;
        x -= before;
    }
    if (bottom - y < 0 || y - top < 0)
        return 0;
    memcpy(surface->bits + y * pitch + x, line, (size_t)count * sizeof(uint32_t));
    return 0;
}

void Gfx_PcxPalette(const uint8_t *data, uint32_t size, uint8_t *palette)
{
    const uint8_t *p = data + size - 0x300;

    for (int i = 0; i < 0x300; i++)
        palette[i] = (uint8_t)(p[i] >> 2);
}

void Gfx_PaletteColours(const uint8_t *palette, uint32_t *colours)
{
    for (int i = 0; i < 256; i++)
        colours[i] = (uint32_t)(uint8_t)(palette[i * 3] << 2) | (uint32_t)(uint8_t)(palette[i * 3 + 1] << 2) << 8 |
                     (uint32_t)(uint8_t)(palette[i * 3 + 2] << 2) << 16 | 0xff000000u;
}

static uint16_t Get16(const uint8_t *p)
{
    return (uint16_t)(p[0] | p[1] << 8);
}

int Gfx_PcxDraw(const ShellView *view, const uint8_t *data, uint32_t size)
{
    uint32_t lines = (uint16_t)(Get16(data + 0xa) - Get16(data + 6));
    uint32_t perLine = Get16(data + 0x42);
    uint32_t at = 0x80;

    for (uint32_t y = 0; y <= lines; y++) {
        uint8_t *out = g_pcxLine;
        uint8_t *end = g_pcxLine + perLine;

        do {
            uint8_t b = at < size ? data[at] : 0;

            at++;
            if ((b & 0xc0) == 0xc0) {
                uint32_t n = b & 0x3f;
                uint8_t v = at < size ? data[at] : 0;

                at++;
                memset(out, v, n);
                out += n;
            } else {
                *out++ = b;
            }
        } while (out < end);
        Gfx_PutLine(view, (int)y, g_pcxLine, (int)perLine);
    }
    return 0;
}

/* ---- lines ---- */

/* 1.2's line drawer works in 32-bit registers: the sums and differences below wrap as they did there */
static int32_t Line_Sub(int32_t a, int32_t b)
{
    return (int32_t)((uint32_t)a - (uint32_t)b);
}

static int32_t Line_Add(int32_t a, int32_t b)
{
    return (int32_t)((uint32_t)a + (uint32_t)b);
}

/* SUB / SHL 1 / ADC: the sign bit of a - b */
static uint32_t Line_Below(int32_t a, int32_t b)
{
    return (uint32_t)Line_Sub(a, b) >> 31;
}

/* CDQ / XOR / SUB */
static uint32_t Line_Abs(int32_t v)
{
    uint32_t s = (uint32_t)(v >> 31);

    return ((uint32_t)v ^ s) - s;
}

/* XOR / SUB with a sign mask (0 or -1): v, or -v when the mask is -1 */
static int32_t Line_Sign(uint32_t v, uint32_t mask)
{
    return (int32_t)((v ^ mask) - mask);
}

/* MUL slope / ADD 0x80000000 / ADC 0: n * slope / 2^32 rounded to nearest */
static uint32_t Line_MulRound(int32_t n, uint32_t slope)
{
    return (uint32_t)(((uint64_t)(uint32_t)n * slope + 0x80000000u) >> 32);
}

/* EDX:EAX = n << 32 | 0x80000000, DIV slope (1.2's DIV faults when the quotient passes 32 bits, at coordinates far
   past the picture; here its low 32 bits); the quotient less 1 when it divides exactly (CMP EDX, 1 / SBB EAX, 0) */
static uint32_t Line_DivDown(int32_t n, uint32_t slope)
{
    uint64_t num = (uint64_t)(uint32_t)n << 32 | 0x80000000u;

    return (uint32_t)(num / slope) - (num % slope == 0 ? 1u : 0u);
}

/* EDX = n - 1, then as Line_DivDown plus 1 (SBB EAX, -1) */
static uint32_t Line_DivUp(int32_t n, uint32_t slope)
{
    return Line_DivDown(Line_Sub(n, 1), slope) + 1u;
}

/*
 * FUNCTION: HGSHELL 0x1017ed1d (hand-written in 1.2), its placing and clipping: the line from (x0, y0) to (x1, y1),
 * both ends included, from the view's corner (x0, y0 of the view added to both ends), clipped to the view's rectangle
 * and the surface (both edges included). A line with both ends inside: 1.2 wrote it as a run of whole pixels from
 * (x0, y0), the longer axis stepped by 1 and the other by the slope (the shorter length * 2^32 / the longer,
 * 0xffffffff when they are equal) in a 32-bit fraction that starts at one half. An end outside is moved onto the
 * rectangle's side it passes first (the left, right, top, bottom of the start, then of the end, one per round until
 * both are inside), the other coordinate from the start's along the slope, rounded as 1.2 rounded it; a line wholly
 * beyond one side is not drawn. Upright and level lines are cut to the rectangle directly. The port's: the run's
 * pixels are not written but handed in 1.2's order to pixel(context, x, y), (x, y) in the surface (the outline goes
 * through Vulkan, each of 1.2's pixels as a point); 1.2 stepped a
 * pixel offset (+-1 a column, +-the row length a row), here x and y (the same pixels: the run stays inside the
 * rectangle). -1 for an empty surface, -2 for a view outside it, 2 for a line not drawn, else 1 when an end was
 * outside, 0 when not. 1.2's mode argument (0 from every caller of the shell: the plain write) also offered a write
 * through a colour table (1) and a routine per pixel (2 and more); those are not ported, as nothing uses them. For an
 * upright or level line 1.2 returned an unset value (nothing reads it): 0 here.
 */
int Gfx_LineRun(const ShellView *view, int x0, int y0, int x1, int y1, GfxLinePixel pixel, void *context)
{
    const ShellSurface *surface = view->surface;
    int32_t pitch = surface->maxX + 1;
    int32_t rows = surface->maxY + 1;
    int32_t left, top, right, bottom;
    int32_t dx, dy, sx, sy, adx, ady, sxy, colStep, rowStep, stepX, stepY;
    int32_t cx0, cy0, cx1, cy1, x, y;
    uint32_t slope, frac, count, clipped = 0;

    if (pitch <= 0 || rows <= 0)
        return -1;
    left = view->x0 > 0 ? view->x0 : 0;
    top = view->y0 > 0 ? view->y0 : 0;
    right = view->x1 < pitch - 1 ? view->x1 : pitch - 1;
    bottom = view->y1 < rows - 1 ? view->y1 : rows - 1;
    if (right < left || bottom < top)
        return -2;
    x0 = Line_Add(x0, view->x0);
    x1 = Line_Add(x1, view->x0);
    y0 = Line_Add(y0, view->y0);
    y1 = Line_Add(y1, view->y0);
    dx = Line_Sub(x1, x0);
    sx = dx >> 31;
    adx = (int32_t)Line_Abs(dx);
    dy = Line_Sub(y1, y0);
    sy = dy >> 31;
    ady = (int32_t)Line_Abs(dy);
    cx0 = x0;
    cx1 = x1;
    cy0 = y0;
    cy1 = y1;
    /* 1.2's steps: a column (+-1) and a row (+-the row length, rowStep in 1.2), here as x and y */
    colStep = (sx + 1) | sx;
    rowStep = (sy + 1) | sy;

    if (dx == 0) {
        /* 0x1017f533: upright */
        int32_t v;

        if (x0 < left || x0 > right)
            return 2;
        if ((y0 > y1 ? y0 : y1) < top || (y0 < y1 ? y0 : y1) > bottom)
            return 2;
        v = y0 > top ? y0 : top;
        cy0 = v < bottom ? v : bottom;
        v = y1 > top ? y1 : top;
        cy1 = v < bottom ? v : bottom;
        stepX = 0;
        stepY = rowStep;
        count = Line_Abs(Line_Sub(cy1, cy0)) + 1u;
    } else if (dy == 0) {
        /* 0x1017f5be: level */
        int32_t v;

        if (y0 < top || y0 > bottom)
            return 2;
        if ((x0 > x1 ? x0 : x1) < left || (x0 < x1 ? x0 : x1) > right)
            return 2;
        v = x0 > left ? x0 : left;
        cx0 = v < right ? v : right;
        v = x1 > left ? x1 : left;
        cx1 = v < right ? v : right;
        stepX = colStep;
        stepY = 0;
        count = Line_Abs(Line_Sub(cx1, cx0)) + 1u;
    } else {
        sxy = sx ^ sy;
        if (adx == ady)
            slope = 0xffffffffu;
        else if (adx < ady)
            slope = (uint32_t)(((uint64_t)(uint32_t)adx << 32) / (uint32_t)ady);
        else
            slope = (uint32_t)(((uint64_t)(uint32_t)ady << 32) / (uint32_t)adx);
        /* 0x1017ee42: the ends' outcodes (8 left of, 4 right of, 2 above, 1 below the rectangle), one end moved a
           round */
        for (;;) {
            uint32_t out0 = Line_Below(cx0, left) << 3 | Line_Below(right, cx0) << 2 | Line_Below(cy0, top) << 1 |
                            Line_Below(bottom, cy0);
            uint32_t out1 = Line_Below(cx1, left) << 3 | Line_Below(right, cx1) << 2 | Line_Below(cy1, top) << 1 |
                            Line_Below(bottom, cy1);

            clipped |= out0 | out1 << 8;
            if ((out0 | out1) == 0)
                break;
            if ((out0 & out1) != 0)
                return 2;
            if (adx >= ady) {
                /* 0x1017eeaf: x the longer */
                if (out0 & 8) {
                    cx0 = left;
                    cy0 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(left, x0), slope), (uint32_t)sxy), y0);
                } else if (out0 & 4) {
                    cx0 = right;
                    cy0 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(x0, right), slope), ~(uint32_t)sxy), y0);
                } else if (out0 & 2) {
                    cy0 = top;
                    cx0 = Line_Add(Line_Sign(Line_DivUp(Line_Sub(top, y0), slope), (uint32_t)sxy), x0);
                } else if (out0 & 1) {
                    cy0 = bottom;
                    cx0 = Line_Add(Line_Sign(Line_DivUp(Line_Sub(y0, bottom), slope), ~(uint32_t)sxy), x0);
                } else if (out1 & 8) {
                    cx1 = left;
                    cy1 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(x0, left), slope), ~(uint32_t)sxy), y0);
                } else if (out1 & 4) {
                    cx1 = right;
                    cy1 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(right, x0), slope), (uint32_t)sxy), y0);
                } else if (out1 & 2) {
                    cy1 = top;
                    cx1 = Line_Add(Line_Sign(Line_DivDown(Line_Sub(y0, top), slope), ~(uint32_t)sxy), x0);
                } else {
                    cy1 = bottom;
                    cx1 = Line_Add(Line_Sign(Line_DivDown(Line_Sub(bottom, y0), slope), (uint32_t)sxy), x0);
                }
            } else {
                /* 0x1017eefc: y the longer */
                if (out0 & 8) {
                    cx0 = left;
                    cy0 = Line_Add(Line_Sign(Line_DivUp(Line_Sub(left, x0), slope), (uint32_t)sxy), y0);
                } else if (out0 & 4) {
                    cx0 = right;
                    cy0 = Line_Add(Line_Sign(Line_DivUp(Line_Sub(x0, right), slope), ~(uint32_t)sxy), y0);
                } else if (out0 & 2) {
                    cy0 = top;
                    cx0 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(top, y0), slope), (uint32_t)sxy), x0);
                } else if (out0 & 1) {
                    cy0 = bottom;
                    cx0 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(y0, bottom), slope), ~(uint32_t)sxy), x0);
                } else if (out1 & 8) {
                    cx1 = left;
                    cy1 = Line_Add(Line_Sign(Line_DivDown(Line_Sub(x0, left), slope), ~(uint32_t)sxy), y0);
                } else if (out1 & 4) {
                    cx1 = right;
                    cy1 = Line_Add(Line_Sign(Line_DivDown(Line_Sub(right, x0), slope), (uint32_t)sxy), y0);
                } else if (out1 & 2) {
                    cy1 = top;
                    cx1 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(y0, top), slope), ~(uint32_t)sxy), x0);
                } else {
                    cy1 = bottom;
                    cx1 = Line_Add(Line_Sign(Line_MulRound(Line_Sub(bottom, y0), slope), (uint32_t)sxy), x0);
                }
            }
        }
        /* 0x1017f201: the run from (cx0, cy0) */
        x = cx0;
        y = cy0;
        if (adx > ady) {
            /* 0x1017f395: x stepped by 1, a row on each carry of the fraction */
            count = Line_Abs(Line_Sub(cx1, cx0)) + 1u;
            frac = Line_Abs(Line_Sub(cx0, x0)) * slope + 0x80000000u;
            do {
                uint32_t carry;

                pixel(context, x, y);
                x = Line_Add(x, colStep);
                carry = frac + slope < frac ? 1u : 0u;
                frac += slope;
                if (carry != 0)
                    y = Line_Add(y, rowStep);
            } while (--count != 0);
            return clipped != 0 ? 1 : 0;
        }
        if (adx < ady) {
            /* 0x1017f22d: a row each pixel, x stepped on each carry of the fraction */
            count = Line_Abs(Line_Sub(cy1, cy0)) + 1u;
            frac = Line_Abs(Line_Sub(cy0, y0)) * slope + 0x80000000u;
            do {
                uint32_t carry;

                pixel(context, x, y);
                carry = frac + slope < frac ? 1u : 0u;
                frac += slope;
                y = Line_Add(y, rowStep);
                x = Line_Add(x, sx == -1 ? -(int32_t)carry : (int32_t)carry);
            } while (--count != 0);
            return clipped != 0 ? 1 : 0;
        }
        /* 0x1017f644: diagonal */
        stepX = colStep;
        stepY = rowStep;
        count = Line_Abs(Line_Sub(cx1, cx0)) + 1u;
    }
    /* 0x1017f664: a straight run of count pixels from (cx0, cy0) */
    x = cx0;
    y = cy0;
    do {
        pixel(context, x, y);
        x = Line_Add(x, stepX);
        y = Line_Add(y, stepY);
    } while (--count != 0);
    return clipped != 0 ? 1 : 0;
}

/* ---- SHP ---- */

static int32_t Shp_Get32(const uint8_t *data, uint32_t size, uint32_t at, int *ok)
{
    int32_t v;

    if (at > size || size - at < 4) {
        *ok = 0;
        return 0;
    }
    memcpy(&v, data + at, 4);
    return v;
}

/*
 * The file: at +8 + frame * 8 the frame's offset. A frame: +0x08 left, +0x0c top, +0x10 right, +0x14 bottom (from
 * the drawing point, both edges included), then from +0x18 each row's tokens: a byte b, n = b >> 1 -
 *   n != 0, b & 1 == 0: n copies of the next byte;   n != 0, b & 1: the next n bytes as they are;
 *   b == 1: the next byte is a count of pixels left as they are;   b == 0: the row ends.
 * 1.2 drew a frame wholly inside the clip without checks (0x1017fc5c) and clipped the others run by run; here every
 * pixel is checked against the clip, which writes the same pixels (each index as its colour). Deviation: the
 * reads stop at the end of the file, as the PCX reader's.
 */
int Gfx_ShpDraw(const ShellView *view, const uint8_t *data, uint32_t size, int frame, int dx, int dy)
{
    const ShellSurface *surface = view->surface;
    int maxX = surface->maxX, maxY = surface->maxY;
    int pitch = maxX + 1;
    int left, top, right, bottom, fx0, fy0, fx1, fy1, ok = 1, c0, c1, x, y;
    uint32_t at, end;

    if (pitch == 0 || maxX < -1 || maxY < 0)
        return -1;
    left = view->x0 > 0 ? view->x0 : 0;
    top = view->y0 > 0 ? view->y0 : 0;
    right = view->x1 < maxX ? view->x1 : maxX;
    bottom = view->y1 < maxY ? view->y1 : maxY;
    if (right < left || bottom < top)
        return -2;
    dx += view->x0;
    dy += view->y0;
    at = (uint32_t)Shp_Get32(data, size, 8u + (uint32_t)frame * 8u, &ok);
    fx0 = Shp_Get32(data, size, at + 0x08, &ok) + dx;
    fy0 = Shp_Get32(data, size, at + 0x0c, &ok) + dy;
    fx1 = Shp_Get32(data, size, at + 0x10, &ok) + dx;
    fy1 = Shp_Get32(data, size, at + 0x14, &ok) + dy;
    if (!ok)
        return 0;
    if (fx1 < fx0 || fy1 < fy0)
        return -4;
    /* 1.2's outcodes: 8 left of the clip, 4 right of it, 2 above, 1 below */
    c0 = (fx0 < left) << 3 | (right < fx0) << 2 | (fy0 < top) << 1 | (bottom < fy0);
    c1 = (fx1 < left) << 3 | (right < fx1) << 2 | (fy1 < top) << 1 | (bottom < fy1);
    if ((c0 & c1) != 0)
        return -3;
    at += 0x18;
    end = size;
    for (y = fy0; y <= fy1 && y <= bottom; y++) {
        uint32_t *row = surface->bits + (ptrdiff_t)y * pitch;
        const uint32_t *colours = surface->colours;
        int inside = y >= top;

        x = fx0;
        for (;;) {
            uint8_t b;
            int n;

            if (at >= end)
                return 0;
            b = data[at++];
            n = b >> 1;
            if (b == 0)
                break;              /* the row ends */
            if (n == 0) {           /* b == 1: a gap */
                if (at >= end)
                    return 0;
                x += data[at++];
            } else if ((b & 1) == 0) {  /* a run of one colour */
                uint8_t c;

                if (at >= end)
                    return 0;
                c = data[at++];
                for (; n > 0; n--, x++)
                    if (inside && x >= left && x <= right)
                        row[x] = colours[c];
            } else {                /* n pixels as they are */
                for (; n > 0; n--, x++) {
                    if (at >= end)
                        return 0;
                    if (inside && x >= left && x <= right)
                        row[x] = colours[data[at]];
                    at++;
                }
            }
        }
    }
    return 0;
}

/* ---------------------------------------------------------------- fonts */

static int32_t FontWord(const uint8_t *p)
{
    int32_t value;

    memcpy(&value, p, 4);
    return value;
}

/* FUNCTION: HGSHELL 0x10183378 */
int Gfx_FontHeight(const uint8_t *font)
{
    return FontWord(font + 8);
}

/* FUNCTION: HGSHELL 0x1018338b */
int Gfx_CharWidth(const uint8_t *font, int c)
{
    return FontWord(font + FontWord(font + 0x10 + c * 4));
}

/* FUNCTION: HGSHELL 0x101833ab (hand-written in 1.2): the glyph clipped on the right, the left, the bottom and the
 * top in that order; a glyph wholly outside draws nothing and still gives its width */
int Gfx_DrawChar(const ShellView *view, int x, int y, const uint8_t *font, int c, const uint8_t *remap)
{
    const ShellSurface *surface = view->surface;
    int pitch = surface->maxX + 1;
    int left, top, right, bottom;
    int height = Gfx_FontHeight(font);
    const uint8_t *glyph = font + FontWord(font + 0x10 + c * 4);
    int width = FontWord(glyph);
    int columns;
    const uint8_t *src;
    uint32_t *dst;
    const uint32_t *colours = surface->colours;
    int d;

    if (pitch == 0 || surface->maxX < -1 || surface->maxY < 0)
        return -1;
    left = view->x0 < 1 ? 0 : view->x0;
    top = view->y0 < 1 ? 0 : view->y0;
    right = surface->maxX <= view->x1 ? surface->maxX : view->x1;
    bottom = surface->maxY <= view->y1 ? surface->maxY : view->y1;
    if (right < left || bottom < top)
        return -2;
    x += view->x0;
    y += view->y0;
    if (width == 0)
        return 0;
    src = glyph + 4;
    columns = width;
    d = right + 1 - width - x;
    if (d < 0) {
        columns = width + d;
        if (columns <= 0)
            return width;
    }
    d = x - left;
    if (d < 0) {
        columns += d;
        if (columns <= 0)
            return width;
        src -= d;
        x -= d;
    }
    d = bottom + 1 - height - y;
    if (d < 0) {
        height += d;
        if (height <= 0)
            return width;
    }
    d = y - top;
    if (d < 0) {
        height += d;
        if (height <= 0)
            return width;
        y -= d;
        src -= d * width;
    }
    dst = surface->bits + y * pitch + x;
    for (; height > 0; height--) {
        if (remap == nullptr) {
            for (int i = 0; i < columns; i++)       /* 1.2: memcpy of the indices */
                dst[i] = colours[src[i]];
        } else {
            for (int i = 0; i < columns; i++) {
                uint8_t pixel = remap[src[i]];

                if (pixel != 0xff)
                    dst[i] = colours[pixel];
            }
        }
        src += width;
        dst += pitch;
    }
    return width;
}

/* FUNCTION: HGSHELL 0x1018353e */
void Gfx_DrawString(const ShellView *view, int x, int y, const uint8_t *font, const char *text, const uint8_t *remap)
{
    do {
        x += Gfx_DrawChar(view, x, y, font, (uint8_t)*text, remap);
        text++;
    } while (*text != '\0');
}
