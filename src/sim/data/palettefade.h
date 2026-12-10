/* The 2D palette's fade and rotation records: g_paletteFrom
   holds a fade (Fade_NewPalette / Fade_StepPalette), g_paletteRange a colour range (Fade_NewRange, rotated by
   Palette_Rotate, put back by Fade_Release). Packed: the original's records have dwords at odd offsets. */
#ifndef HG_SIM_DATA_PALETTEFADE_H
#define HG_SIM_DATA_PALETTEFADE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

typedef struct PaletteFade {
    uint8_t *colours;           /* +0x0: the faded palette (one block with delta and accum, freed at the end) */
    uint8_t *delta;             /* +0x4: per colour byte, target - start (signed bytes) */
    uint8_t *accum;             /* +0x8: per colour byte, the 16-bit remainder */
    HgWord steps;               /* +0xc */
    HgWord step;                /* +0x10: the steps done */
    uint8_t first;              /* +0x14: the first colour */
    HgWord count;               /* +0x15: the colours */
} PaletteFade;
typedef struct PaletteRange {
    uint8_t *palette;           /* +0x0: the palette it came from */
    uint8_t *copy;              /* +0x4: the colours, copied (rotated by Palette_Rotate) */
    uint8_t first;              /* +0x8 */
    uint32_t count;             /* +0x9 */
} PaletteRange;


#define PFADE(x) ((PaletteFade *)(void *)(x))
#define PRANGE(x) ((PaletteRange *)(void *)(x))

#endif
