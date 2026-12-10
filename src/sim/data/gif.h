/* GIF records (the writer's records went with it, "GIF writer deleted"):
   - the file's image descriptor as the readers find it (Gif_ImageSize, the decoder's set-up: width +5, height +7);
   - a shape's palette (Gfx_ShapePalette: a count, then {index, red, green, blue} entries). */
#ifndef HG_SIM_DATA_GIF_H
#define HG_SIM_DATA_GIF_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#pragma pack(push, 1)
typedef struct GifImageDesc {
    uint8_t separator;
    uint16_t left, top;
    uint16_t width;         /* +0x5 */
    uint16_t height;        /* +0x7 */
    uint8_t flags;          /* +0x9 */
} GifImageDesc;

typedef struct ShapePaletteEntry {
    uint8_t index;
    uint8_t red, green, blue;
} ShapePaletteEntry;
#pragma pack(pop)

typedef char GifImageDesc_width_At[offsetof(GifImageDesc, width) == 5 ? 1 : -1];
typedef char GifImageDesc_Size[sizeof(GifImageDesc) == 0xa ? 1 : -1];

#define GIFDESC(p) ((const GifImageDesc *)(const void *)(p))

#endif
