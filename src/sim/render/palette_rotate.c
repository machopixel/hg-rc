#include "../world/cell_relink.h"
#include "../data/palettefade.h"
#include "../ai/ai_fp.h"
#include "../util/util.h"
#include "../world/cell_insert.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "palette_rotate.h"

// FUNCTION: HGSIM 0x1008c5e0
void __cdecl Palette_Rotate(void *obj)
{
    uint8_t *first = BYTES(PRANGE(obj)->copy) + (uint32_t)PRANGE(obj)->first * 3;
    uint8_t *p = first;
    uint8_t saved[3];
    int i;

    for (i = 0; i < 3; i++)
        saved[i] = *p++;
    p = first;
    for (i = 0; i < (int32_t)((PRANGE(obj)->count - 1u) * 3u); i++) {
        *p = p[3];
        p++;
    }
    for (i = 0; i < 3; i++)
        *p++ = saved[i];
    Display_SetPalette2D((const uint8_t *)(uintptr_t)PRANGE(obj)->copy);
}
