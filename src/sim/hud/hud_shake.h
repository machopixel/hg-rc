#ifndef HG_SIM_HUD_HUD_SHAKE_H
#define HG_SIM_HUD_HUD_SHAKE_H
#include <stdint.h>
#include "../world/hud_shake.h"

/*
 * v = (int)((n / 15.0f) * 362.0f) for n up to 0xf (the product is computed in double and truncated like the x87
 * original), 0x16a above that; calls Palette_Fade(0x11, v, 1) and returns its result.
 */
int __cdecl Hud_ShakeSound(uint32_t n);

#endif
