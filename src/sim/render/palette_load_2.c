#include <string.h>
#include "../data/palettefade.h"
#include "../fx/palette_load.h"
#include "../gear/gearword_low.h"
#include "../fx/fade_new.h"
#include "../hud/ai_choose.h"
#include "../hud/hud_draw_9.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "plugin.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_shape.h"
#include "palette_apply.h"
#include "palette_load_2.h"
static const float g_aimKHalfC = 0.5f;  /* (was 0x1012bcd0) */

/* The 16-byte palette name number i at 0x10185620 (the original adds i * 16 to the address). */
static char *W8z_PaletteName(int32_t i)
{
    return g_paletteNames[i];
}

#define W8Z_EXT ((const char *)FILE_EXT(FX_COL))

// FUNCTION: HGSIM 0x100d3000
void __cdecl Palette_Load0(void *unused)
{
    uint8_t *pal;
    uint8_t in[3];
    uint8_t out[3];
    uint32_t colour;
    uint32_t word;
    uint32_t i;

    (void)unused;
    pal = ((uint8_t *)Cache_Load(g_paletteNames[0], (char *)(W8Z_EXT), (uint32_t *)(0)));
    if (pal == 0)
        return;
    Display_SetPalette(0, 0x100, (void *)pal, 1);
    for (i = 0; i < 0x100; i++) {
        in[0] = pal[i * 3];
        in[1] = pal[i * 3 + 1];
        in[2] = pal[i * 3 + 2];
        Palette_ApplyVolume(in, out);
        if (i == 0xff)
            colour = 0x808080;
        else
            colour = ((uint32_t)out[0] << 2 << 16) | ((uint32_t)out[1] << 2 << 8) | ((uint32_t)out[2] << 2);
        g_palette[i] = colour;
        word = Gfx_GetColour(i);
        g_hudColours[i] = (uint16_t)word;
    }
    SetTexturePalette(0, (const unsigned *)g_palette);
    Hud_SavePalette();
}

// FUNCTION: HGSIM 0x100d3427
void __cdecl Palette_LoadIndex(int32_t index)
{
    char *name = W8z_PaletteName(index);
    void *pal;

    if (name == 0)
        return;
    pal = Cache_Load((char *)name, (char *)(W8Z_EXT), (uint32_t *)(0));
    if (pal == 0)
        return;
    Palette_Load0((void *)pal);
    Display_SetPalette2D((void *)pal);
    Name_Release((const uint32_t *)(const void *)name, W8Z_EXT);
}

// FUNCTION: HGSIM 0x100d3510
int __cdecl Palette_Fade(int32_t index, int32_t time, int mode)
{
    const uint8_t *from = 0;
    int32_t previous = -1;
    int done = 0;
    void *to;
    int32_t steps;
    int32_t count;

    if (g_paletteUse.busy > 0 && mode == 0) {
        from = g_paletteFrom.colours;
    } else if (g_paletteUse.busy <= 0) {
        previous = ((int32_t)g_paletteUse.active);
        from = (const uint8_t *)Cache_Load(W8z_PaletteName(previous), (char *)(W8Z_EXT), (uint32_t *)(0));
    }
    if (from == 0)
        return 0;
    to = Cache_Load(W8z_PaletteName(index), (char *)(W8Z_EXT), (uint32_t *)(0));
    if (to != 0) {
        g_paletteUse.index = (uint32_t)index;
        g_paletteUse.previous = (uint32_t)previous;
        if (g_frameTime != 0) {
            if (mode == 1)
                time >>= 1;
            if (((int32_t)g_frameTime) > 0)
                count = W8z_Ftol((double)time / (double)((int32_t)g_frameTime) + (double)g_aimKHalfC);
            else
                count = 10;
            steps = count;
            if (steps == 0)
                steps = 1;
        } else {
            steps = 0x14;
        }
        g_paletteUse.busy = (int32_t)(uint32_t)(mode == 2 ? 1u : (uint32_t)steps);
        g_paletteUse.hold = (mode == 1 || mode == 2) ? (uint32_t)steps : 0u;
        Fade_NewPalette((uint8_t *)&g_paletteFrom, from, (const uint8_t *)to, 0,
                     0x100, (uint32_t)steps);
        done = 1;
        Name_Release((const uint32_t *)(const void *)W8z_PaletteName(index), W8Z_EXT);
    }
    if (previous == -1)
        Hg_HeapFree(g_heapCurrent, 1, (void *)(uintptr_t)from);
    else
        Name_Release((const uint32_t *)(const void *)W8z_PaletteName(previous), W8Z_EXT);
    return done;
}

// FUNCTION: HGSIM 0x100d3877
void __cdecl Palette_LoadCustom(int flag)
{
    const char *name = g_paletteNames[16];
    uint8_t *pal;

    if (name != 0 && (pal = ((uint8_t *)Cache_Load((char *)name, (char *)(W8Z_EXT), (uint32_t *)(0)))) != 0) {
        Palette_Load0((void *)pal);
        if (flag == 0) {
            Display_Fade((void *)pal, 0x3c);
            Name_Release((const uint32_t *)(const void *)name, W8Z_EXT);
            Display_SetPalette2D((void *)pal);
        }
    }
    g_paletteUse.active = 0x10;
    g_paletteUse.wanted = 0x10;
}
