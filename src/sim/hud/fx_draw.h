/*
 * Functions at 0x100908b3..0x1009db70. The effect pool's set-up (0x100908b3), effects drawn as lines, pixels and
 * screen quads, the debris effect's start (0x10092f9d), the camera views of the cockpit (0x10099c36 .. 0x1009bba2)
 * with their compass needles, the HUD markers of units and objects (0x1009a282 .. 0x1009aac9), the random tables of
 * Rand_Mod (0x1009c860) and a node tree copy (0x1009db70).
 */
#ifndef HG_SIM_UNSORTED_1009_W8X_H
#define HG_SIM_UNSORTED_1009_W8X_H

#include <stdint.h>
#include "../view/screen_types.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* fmod and sqrt from OpenLibm (hg_fmod, hg_sqrt), in place of the DLL's C library. */
#define W8X9_CALL_100fcb30 hg_fmod
#define W8X9_CALL_100fca04 hg_sqrt

struct ViewLayout;
/* The two needles of the compass (view +0x88 gives the end point of an angle) around the pane's centre. */
void __cdecl Hud_DrawCompassNeedles(struct ViewLayout *view, float angle);
struct ViewLayout;
void __cdecl Hud_DrawNeedles(ScreenRect *pane, struct ViewLayout *view, float angle);

/*
 * A HUD marker: the point (x, y, z) projected (Render_ProjectPoint) and checked by the pane object's +0x80; when seen
 * and (b = 0 or the integer at 0x1014be6d + min(b, 4) * 0x1d is at least f / [0x1012b9c0]) the shape `name`
 * drawn there (a = 1 sets [g_radarKind1]).
 */
void __cdecl Hud_Marker(struct ViewLayout *obj, uint32_t x, uint32_t y, uint32_t z, char *name, int32_t a, int32_t b, uint32_t f);
/* The markers of all other units (team picked by Unit_SideOf) and of the objects 0x109e9ba0 (Target_SideOf). */
void __cdecl Hud_MarkUnits(struct ViewLayout *obj);
/* The marker of the player's target (+0xdc .. +0xe4, target word +0xf0) and of +0x104 .. +0x10c (+0x118). */
void __cdecl Hud_MarkTarget(struct ViewLayout *obj);
/* The markers of the entries 0x109a8640 (0x54 bytes, [0x1017e5a8] of them) that belong to [g_ownSide]. */
void __cdecl Hud_MarkNavPoints(struct ViewLayout *obj);

#endif
