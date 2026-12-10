/*
 * Game functions of HGSIM.DLL around 0x10060000..0x1006ffff.
 */
#ifndef HG_SIM_UNSORTED_1006_W13_H
#define HG_SIM_UNSORTED_1006_W13_H
#include "../util/access.h"
#include "../files/hud_draw.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * HUD markers of the player's object (first dword of holder). Its waypoint +0x118 (kind 0x100, not flagged 0x1000,
 * index & 0xff with a live entry at 0x109a8640 + index * 0x54): the next of the seven marker names (0x109e857c,
 * counter [0x10176954] % 7) and Target_Relative; the point +0x104..+0x10c projected with View_TransformPoint. On screen and
 * more than 30 pixels from [0x1017e580] / [0x1017e584]: the marker (Image_BlitNamed) and, with the font
 * [0x109b98c0], the waypoint name and its range ([0x1015e4c4] / 100: "%3.0fm", above 1000 "%2.2fk" in thousands)
 * beside it in a box with a line to the point. Otherwise the two texts go to the corner (surface 0x109e87f0, rows 0
 * and 15) in the font [0x109b9900]. Then the target +0xf0 (not flagged 0x1000): units (0x200) Hud_DrawUnitMarker and
 * things (0x400) Hud_MarkObject. Hud_DrawNavLabelText(holder) unless the target kind is 0x100.
 */
void __cdecl Hud_DrawMarkers(GearPtr holder);

/*
 * HUD damage display of the player's unit (record PTRTAB([0x1017b8c8]) +0x28): the frame shape (0x100ba7d5 of
 * [0x109e8498], [0x1014cec0]) drawn at 0x109e8674 (0x100f0205) and released
 * (Name_Release); then for the 7 parts of the table g_hudSegments (segment index - 1, shape slot): while the last
 * segment's divisor (+0x38) is non-zero, level = 15 - trunc((+8 * k + +0 * k) * k2 / divisor) (k, k2 at
 * 0x1012bae0 / 0x1012bae4), clamped to 0..15 (14 instead of 15 when +8 > [0x1012bae8]); style 8 / 5 / 7 / 4 for
 * level 15 / 0 / below 8 / else; the part's shape is drawn in that style's colour table when [0x1017692c] is set.
 * The divisor starts at 1 (the original tests an uninitialised local on the first pass).
 */
void __cdecl Hud_DrawDamage(void);

#endif
