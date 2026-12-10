#ifndef HG_SIM_HUD_HUD_COLOUR_H
#define HG_SIM_HUD_HUD_COLOUR_H
#include <stdint.h>
#include "../fx/fx_step.h"

/*
 * Looks up the 5-dword block of `pair` (Anim_FrameRect; when it finds none and `apply` is set, the block
 * [[pair + 4] + 8], or [[pair + 4] + 4] when flip is set). With a block: saves the 5 dwords view[0] points
 * to into view[1]'s buffer, puts the block's there for the call of 0x10099c59, puts the saved ones back and,
 * with `apply` set, copies the block to 0x109e3e00 and sets [0x109e3dac] = 1. Returns 1 when Anim_FrameRect
 * found the block, else 0.
 */
struct ViewLayout;
struct AnimPair;
int32_t __cdecl Hud_ColourBlock(int32_t flip, struct ViewLayout *view, const struct AnimPair *pair, int32_t apply);

#endif
