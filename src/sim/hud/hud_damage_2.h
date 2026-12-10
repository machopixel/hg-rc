/*
 * Functions of HGSIM.DLL at 0x100622f0, 0x10062956 and 0x1006ca00 (cockpit display drivers and a view
 * toggle).
 */
#ifndef HG_SIM_UNSORTED_1006_W9G_H
#define HG_SIM_UNSORTED_1006_W9G_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- hud/hud_damage.c ---- */
/*
 * Draws the cockpit displays of `obj` when [0x10144fa0] is set: Hud_DamageFlicker when obj's dword +0xc4d is set,
 * Hud_DrawTargetMark with [0x10176938], 0x10064364(a1, a3) with [0x10144fac], 0x10062b7c(obj, a4, a5, a6) and (with
 * [0x10176950]) Hud_DrawWeaponArc(obj) with [0x10144fa4], 0x10063529(obj) with [0x10144fa8]. a2 is not used.
 */
void __cdecl Hud_DrawMap(GearPtr obj, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5,
                          uint32_t a6);
/*
 * Damage flicker of the current entity's display: by the dword +0xc4d of its block (+0x28) 1 / 2 / 3 sets
 * [g_hudGlitch], [g_hudGlitch +0x4] to 10, 2 / 50, 4 / 100, 10 and, when Rand_Mod(100) is below the first,
 * marks [g_hudGlitch +0x4] slots g_hudGlitch +0x1c + 0x18 * Rand_Mod(10) with 1; then Hud_GlitchTick. 0 and above 3:
 * nothing.
 */
void __cdecl Hud_DamageFlicker(void);

#endif
