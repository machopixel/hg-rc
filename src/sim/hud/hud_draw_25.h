#ifndef HG_SIM_HUD_HUD_DRAW_25_H
#define HG_SIM_HUD_HUD_DRAW_25_H
#include <stdint.h>
#include "../weapon/fx_new.h"

/* HUD readout item: with the font obj+0x30 (key [0x1014cec4], 0x100ba7d5) draws the text [obj+0x40] at
 * (obj+0x60, obj+0x64) on [obj] (+0x1c takes +0x18 when they differ) and, in view mode 4 ([0x1015d1ac]), the own
 * unit's heading h = fmod(fmod(+0x68, 360) + 360, 360): when it differs from obj+0x4c the text [obj+0x48] becomes
 * sprintf("%s%3.1lf", [obj+0x44], h) and +0x4c = h; that text is drawn at (obj+0x68, obj+0x6c). Releases the font. */
struct ViewLayout;
void __cdecl Hud_DrawReadout(struct ViewLayout *view);

#endif
