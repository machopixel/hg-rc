#include "../hud/gfx_draw_2.h"
#include "../data/gif.h"
#include "../data/shape.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "gfx_shape.h"

#define COLOURS g_colourTable16

// FUNCTION: HGSIM 0x100ecce0
int32_t __cdecl Gfx_FontHeight(const uint8_t *font)
{
    return FONT(font)->height;
}

// FUNCTION: HGSIM 0x100ed8c3
int32_t __cdecl Gfx_ShapeCount(const uint8_t *table)
{
    return SHTAB(table)->count;
}

// FUNCTION: HGSIM 0x100eccf3
int32_t __cdecl Gfx_GlyphWidth(const uint8_t *font, int32_t code)
{
    return GLYPH(FONT_GLYPH(font, code))->width;
}

// FUNCTION: HGSIM 0x100ed743
uint32_t __cdecl Gfx_ShapeHeader(const uint8_t *table, int32_t number)
{
    return (uint32_t)SHAPE(SHAPE_AT(table, number))->header;
}

// FUNCTION: HGSIM 0x100f1f86
uint32_t __cdecl Gfx_ShapeOrigin(const uint8_t *table, int32_t number)
{
    const uint8_t *shape = SHAPE_AT(table, number);

    return (uint32_t)SHAPE(shape)->x0 << 16 | (uint16_t)SHAPE(shape)->y0;
}

// FUNCTION: HGSIM 0x100ed7bc
uint32_t __cdecl Gfx_ShapeOriginB(const uint8_t *table, int32_t number)
{
    const uint8_t *shape = SHAPE_AT(table, number);

    return (uint32_t)SHAPE(shape)->x0 << 16 | (uint16_t)SHAPE(shape)->y0;
}

// FUNCTION: HGSIM 0x100f1f52
uint32_t __cdecl Gfx_ShapeSize(const uint8_t *table, int32_t number)
{
    const uint8_t *shape = SHAPE_AT(table, number);
    uint32_t w = (uint32_t)SHAPE(shape)->x1 - (uint32_t)SHAPE(shape)->x0 + 1;
    uint32_t h = (uint32_t)SHAPE(shape)->y1 - (uint32_t)SHAPE(shape)->y0 + 1;

    return w << 16 | (h & 0xffff);
}

// FUNCTION: HGSIM 0x100ed788
uint32_t __cdecl Gfx_ShapeSizeB(const uint8_t *table, int32_t number)
{
    const uint8_t *shape = SHAPE_AT(table, number);
    uint32_t w = (uint32_t)SHAPE(shape)->x1 - (uint32_t)SHAPE(shape)->x0 + 1;
    uint32_t h = (uint32_t)SHAPE(shape)->y1 - (uint32_t)SHAPE(shape)->y0 + 1;

    return w << 16 | (h & 0xffff);
}

// FUNCTION: HGSIM 0x100ed7e6
void __cdecl Gfx_ShapePalette(const uint8_t *table, int32_t number, uint8_t *rgb)
{
    uint32_t off = SHTAB_ENTRY(table, number)->palette;
    const uint8_t *p;
    uint32_t n;

    if (off == 0)
        return;
    p = table + off;
    n = *(const u32a *)(const void *)p;      /* the entry count */
    p += 4;
    do {
        const ShapePaletteEntry *e = (const ShapePaletteEntry *)(const void *)p;
        uint32_t k = (uint32_t)e->index * 3;

        rgb[k] = e->red;
        rgb[k + 1] = e->green;          /* the original copies green and blue as one word */
        rgb[k + 2] = e->blue;
        p += 4;
    } while (--n != 0);
}

// FUNCTION: HGSIM 0x100f01ea
uint32_t __cdecl Gfx_GetColour(int32_t index)
{
    return ((uint32_t)index & 0xffff0000u) | COLOURS[index];
}

// FUNCTION: HGSIM 0x100f01cc
int32_t __cdecl Gfx_SetColour(int32_t index, uint32_t colour)
{
    COLOURS[index] = (uint16_t)colour;
    return index;
}

// FUNCTION: HGSIM 0x100f01ad
void __cdecl Gfx_SetColourTable(const uint32_t *table)
{
    u32a *dst = (u32a *)COLOURS;
    int k;

    for (k = 0; k < 0x80; k++)
        dst[k] = ((const u32a *)table)[k];
}

/* The GIF colour table size of a flags byte: 3 * 2^(bits 0..2 + 1). */
