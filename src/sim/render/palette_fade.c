#include "palette_fade.h"
#include "../world/cell_relink.h"
#include "../fx/fade_new.h"
#include "../util/access.h"
#include "../fx/palette_load.h"
#include "../data/records10.h"
#include "palette_load_2.h"
#include "palette_rotate.h"
#include "../data/palettefade.h"

// FUNCTION: HGSIM 0x100d3491
void __cdecl Palette_FadeStep(void)
{
    if (((u32a)g_paletteUse.busy) != 0) {
        Fade_StepPalette(&g_paletteFrom);
        g_paletteUse.busy = (int32_t)(u32a)(((u32a)g_paletteUse.busy) - 1);
        if (((u32a)g_paletteUse.busy) == 0) {
            g_paletteUse.active = g_paletteUse.index;
            if (g_paletteUse.hold != 0)
                Palette_Fade((int)g_paletteUse.previous, g_paletteUse.hold, 0);
            else
                g_keep650 = 1;
        }
    }
    if (g_paletteUse.loaded != 0)
        Palette_Rotate(&g_paletteRange);
}
