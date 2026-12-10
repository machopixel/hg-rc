#include "../gear/obj_tree.h"
#include "../view/screen_types.h"
#include "palette_set.h"
#include "../world/bits_of.h"
#include "../sound/gdi_set.h"
#include "../data/math.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "palette_fade_2.h"
#include "../win/gdi_set.h"
#include "../menu/screen_present.h"

// FUNCTION: HGSIM 0x100840dc
int32_t __cdecl Palette_FadeTo(uint8_t *target, int32_t steps)
{
    double delta[0x100][3];
    uint8_t *current = (g_palette2D);
    const uint8_t *source = (g_displayPalette);
    int32_t left;
    int i, k;

    if (target == 0)
        return -1;
    steps >>= 1;
    for (i = 0; i < 0x100; i++) {
        current[3 * i] = source[3 * i];
        current[3 * i + 1] = source[3 * i + 1];
        current[3 * i + 2] = source[3 * i + 2];
        for (k = 0; k < 3; k++)
            delta[i][k] = (double)((int32_t)target[3 * i + k] - (int32_t)current[3 * i + k]) / (double)steps;
    }
    left = steps;
    while (left-- != 0) {
        for (i = 0; i < 0x100; i++) {
            for (k = 0; k < 3; k++)
                target[3 * i + k] = (uint8_t)(current[3 * i + k] +
                                              (Render_Ftol((double)(steps - left) * delta[i][k]) & 0xff));
        }
        Gdi_SetPalette(0, 0x100, target);
        Screen_PresentBitmap();
    }
    g_paletteSource->pixels = (uint8_t *)g_frameBuffer;
    return 0;
}
