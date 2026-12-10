/* The 2D shape tables and fonts. Byte streams with headers:
   - a shape table: ShapeTable, then `count` ShapeTableEntry {shape, palette} offsets from the table's start;
   - a shape: ShapeHeader (its box x0..x1 / y0..y1 relative to the draw point), then its run-length rows;
   - a font: FontHeader (its height), then the glyph offsets from the font's start by code; a glyph is its width,
     then its pixels.
   atNNN: meaning not clear yet. */
#ifndef HG_SIM_DATA_SHAPE_H
#define HG_SIM_DATA_SHAPE_H

#include <stdint.h>
#include "../util/access.h"

typedef struct ShapeTable {
    uint32_t at000;
    int32_t count;          /* +0x4 */
} ShapeTable;

typedef struct ShapeTableEntry {
    uint32_t shape;         /* from the table's start */
    uint32_t palette;       /* from the table's start, 0 none (a count, then {index, r, g, b} entries) */
} ShapeTableEntry;

typedef struct ShapeHeader {
    uint32_t header;        /* +0x0: Gfx_ShapeHeader */
    uint32_t at004;
    int32_t x0, y0;         /* +0x8 */
    int32_t x1, y1;         /* +0x10: inclusive */
} ShapeHeader;              /* the rows follow (SHAPE_ROWS) */

typedef struct FontHeader {
    uint8_t at000[8];
    int32_t height;         /* +0x8 */
    uint32_t at00c;
} FontHeader;               /* the glyph offsets follow, by code */

typedef struct Glyph {
    int32_t width;
} Glyph;                    /* its pixels follow (GLYPH_PIXELS) */

typedef char ShapeTable_Size[sizeof(ShapeTable) == 8 ? 1 : -1];
typedef char ShapeTableEntry_Size[sizeof(ShapeTableEntry) == 8 ? 1 : -1];
typedef char ShapeHeader_Size[sizeof(ShapeHeader) == 0x18 ? 1 : -1];
typedef char FontHeader_Size[sizeof(FontHeader) == 0x10 ? 1 : -1];

#define SHTAB(t) ((const ShapeTable *)(const void *)(t))
#define SHTAB_ENTRY(t, n) (&((const ShapeTableEntry *)(const void *)((const uint8_t *)(t) + sizeof(ShapeTable)))[(n)])
/* shape `n` of table `t` */
#define SHAPE_AT(t, n) ((const uint8_t *)(t) + SHTAB_ENTRY(t, n)->shape)
#define SHAPE(p) ((const ShapeHeader *)(const void *)(p))
/* the same, written (the shape encoder) */
#define SHAPE_W(p) ((ShapeHeader *)(void *)(p))
#define SHAPE_ROWS(p) ((const uint8_t *)(p) + sizeof(ShapeHeader))
#define FONT(f) ((const FontHeader *)(const void *)(f))
/* the glyph of `code` in font `f` */
#define FONT_GLYPH(f, code) ((const uint8_t *)(f) + ((const u32a *)(const void *)((const uint8_t *)(f) + sizeof(FontHeader)))[(code)])
#define GLYPH(g) ((const Glyph *)(const void *)(g))
#define GLYPH_PIXELS(g) ((const uint8_t *)(g) + sizeof(Glyph))

#endif
