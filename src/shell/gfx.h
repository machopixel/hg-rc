/*
 * The shell's picture library (1.2 hgshell.dll 0x10183575 .. 0x10183d42): drawing surfaces, clipped views and the
 * picture formats the shell reads. 1.2's surface held 8-bit colour indices, coloured by the screen's palette when the
 * picture was shown; the port's surface holds 32-bit colours:
 * every 8-bit drawing turns its indices into colours through the surface's colour table (the screen's palette) as it
 * writes them. Transparent or skipped pixels stay as they are.
 */
#ifndef HG_SHELL_GFX_H
#define HG_SHELL_GFX_H

#include <cstdint>

/* a drawing surface (0x14 bytes in 1.2): 32-bit pixels here (8-bit in 1.2), rows of maxX + 1 pixels */
struct ShellSurface {
    uint32_t *bits;     /* +0x00: bytes R, G, B, A in memory order (r | g << 8 | b << 16 | 0xff000000) */
    int32_t maxX;       /* +0x04: the width less 1 (the row length less 1) */
    int32_t maxY;       /* +0x08: the height less 1 */
    int32_t unknownC;   /* +0x0c */
    int32_t unknown10;  /* +0x10 */
    /* the port's: the screen's 256 colours (Gfx_PaletteColours of the screen palette), which every 8-bit drawing
       turns its indices into as it writes them */
    const uint32_t *colours;
};

/* a view: a rectangle of a surface (x1, y1 included); drawing is offset by (x0, y0) and clipped to it */
struct ShellView {
    ShellSurface *surface;  /* +0x00 */
    int32_t x0, y0;         /* +0x04, +0x08 */
    int32_t x1, y1;         /* +0x0c, +0x10 */
};

/* 0x10183575: count pixels of line at (x, y) of the view (offset by its corner), clipped; each index written as its
 * colour (the surface's colours). -1 for an empty surface, -2 for a view outside it, else 0 (1.2 left a meaningless
 * value there; nothing reads it) */
int Gfx_PutLine(const ShellView *view, int y, const uint8_t *line, int count);
/* the port's: as Gfx_PutLine with a line of 32-bit colours copied as they are (the territory map's composed picture,
 * which 1.2 drew as a PCX file through 0x10183575) */
int Gfx_PutLineRgba(const ShellView *view, int y, const uint32_t *line, int count);

/* 0x1018396d: the palette of a PCX file (its last 0x300 bytes) as 6-bit values */
void Gfx_PcxPalette(const uint8_t *data, uint32_t size, uint8_t *palette);

/* the port's: a 6-bit palette (0x300 bytes) as 256 32-bit colours, each value << 2 as 1.2's driver set them (the same
 * table as picture_hgvk.c's Pic_SetPalette) */
void Gfx_PaletteColours(const uint8_t *palette, uint32_t *colours);

/* 0x101838eb: draws a PCX file (8-bit, run-length) into the view. size bounds the reads (see gfx.cpp). */
int Gfx_PcxDraw(const ShellView *view, const uint8_t *data, uint32_t size);

/* a pixel of a line's run, (x, y) in the surface */
typedef void (*GfxLinePixel)(void *context, int32_t x, int32_t y);

/*
 * 0x1017ed1d without its pixel writes: the line (x0, y0) .. (x1, y1) from the view's corner, both ends included,
 * placed and clipped to the view and the surface as 1.2 placed and clipped it (gfx.cpp); each pixel of the run 1.2
 * wrote handed to pixel(context, x, y) in 1.2's order, for the Vulkan renderer to draw.
 * -1 an empty surface, -2 a view outside it, 2 a line not drawn, else 1 when an end was outside, 0 when not.
 */
int Gfx_LineRun(const ShellView *view, int x0, int y0, int x1, int y1, GfxLinePixel pixel, void *context);

/*
 * 0x1017f858: draws picture `frame` of a SHP file (run-length sprites with transparent gaps) into the view, at
 * (dx, dy) from its corner plus the frame's own place, clipped to the view and the surface. 0 when drawn (or partly),
 * -1 an empty surface, -2 a view outside it, -3 a frame wholly outside, -4 an empty frame. size bounds the reads.
 */
int Gfx_ShpDraw(const ShellView *view, const uint8_t *data, uint32_t size, int frame, int dx, int dy);

/*
 * The shell's bitmap fonts (*.FNT, 1.2 0x10183378 .. 0x1018353e): the height at +8, at +0x10 one 32-bit offset per
 * character (from the font's start) of its glyph: a 32-bit width, then width x height pixels, row by row.
 */
int Gfx_FontHeight(const uint8_t *font);               /* 0x10183378 */
int Gfx_CharWidth(const uint8_t *font, int c);         /* 0x1018338b: c is 0 .. 255 */
/* 0x101833ab: draws character c at (x, y) from the view's corner, clipped to the view and the surface; with a remap
 * table each pixel goes through it and 0xff is not drawn, without one the glyph is copied (either way each index is
 * written as its colour, the surface's colours). The character's width,
 * -1 for an empty surface, -2 for a view outside it. */
int Gfx_DrawChar(const ShellView *view, int x, int y, const uint8_t *font, int c, const uint8_t *remap);
/* 0x1018353e: draws the characters of text from (x, y) on, one after the other (the first one even when it is the
 * end; the callers never pass an empty text) */
void Gfx_DrawString(const ShellView *view, int x, int y, const uint8_t *font, const char *text, const uint8_t *remap);

#endif
