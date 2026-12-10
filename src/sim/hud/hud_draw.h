/*
 * Game functions of HGSIM.DLL around 0x100c0000..0x100cffff.
 */
#ifndef HG_SIM_UNSORTED_100C_W10_H
#define HG_SIM_UNSORTED_100C_W10_H

#include "../util/access.h"
#include "../ai/ai_state_2.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* HUD speed readout: nothing when the word pane+4 is 0. speed = trunc(|own record's +0x548..+0x550| (Vec_Length)
 * * 6 * 1.38), negated (and colour byte 0x109b992e = 0x14, else 0xc) when its +0x2c is below 0; Hud_DrawStance(pane);
 * with the font: sprintf("%3d", speed) and the text [0x101c4c6c] one line lower at the position of [0x109e8928]+0xf0
 * on pane+0xec; with bit 1 of the record's word +0x562, the text [0x101c4c68] at (1, or trunc([0x109e3de8] * 0.75)
 * with colour 4 when +0x613 is set; y = trunc([0x109e3e1c] * 0.92)) on 0x109e3e00; colour 9 and the font released. */
void __cdecl Hud_DrawSpeed(HudPtr pane);

/* HUD rate arrows at (x, y): rate below [0x1012bc18] (or unordered) a chevron opening up, above it one opening down, in
 * the colour 0x101659f4, with the opposite chevron in 0x101659e8 every other frame ([0x1017e578]);
 * equal: both chevrons in the second colour. Lines through 0x100ef727. */
void __cdecl Hud_DrawRateArrows(float rate, int32_t x, int32_t y);

/* The weapon gauge of the HUD at (x, y) for obj's selected target (+0xf0: kind 2 or 4, not 0x1000) and weapon (shown when
 * +0xb2 is set and the own unit's selected slot is armed): a guided weapon (+0x86 bit 0x40) shows the target's range
 * (Weapon_SetupAim, '%3.0f m' within +0x50) and the closing rate arrows (Hud_DrawRateArrows), a locking weapon (bit 1) the lock
 * state text of the own record (+0x560 0x80 / 0x40), any other the out-of-range text every third frame (0x1017e574)
 * when obj+0xd8 is beyond +0x50. */
void __cdecl Hud_DrawWeaponGauge(UnitPtr obj, int32_t x, int32_t y, const uint8_t *weapon);

/*
 * For an object with a non-zero word +4 while [0x10151cf8] is set: stores [0x109e89d8] in +0xf8; word +6 = 1
 * alternates with HudObj_Replay by the random flag 0x1017e590, above 2 always goes to HudObj_Replay. Otherwise,
 * for the current unit's selection (block +0x28, its unit +0xf0): kind 0x100 hands the text "VTGT_NP" /
 * "VTGT_NR" and the quarter differences of the record [obj+0xec] to 0x100652e8; other kinds (not with the
 * 0x1000 flag or a 0x400 entry with bit 4) fill a view record (Camera_CopyRecord of [0x1014cae0]), save state with
 * Hud_SavePaneA, reset the dwords 0x1014cb04.. and call 0x100619a0 while [0x109e89d8] is 2, then copy the saved
 * 0x68 bytes to 0x1014cae8.
 */
void __cdecl Hud_DrawTargetView(HudPtr obj);

/*
 * For an object with a non-zero word +4 while [0x10179cc4] is set: calls its routine +0x114(obj, [0x101c4c54]),
 * loads the resource [0x109b9900] (0x100ba7d5) and hands it with the object's text +0x10 and its dwords to
 * 0x100f2f01 ([0x101668e8] set) or 0x100f1e10, then releases it.
 */
void __cdecl Hud_DrawAlarm(HudPtr obj);

#endif
