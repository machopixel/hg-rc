/*
 * Functions in 0x10062386..0x1006d911 (cockpit display pieces drawn from resources, a node tree's bounding box, the
 * contact step of a moving object, and some state handlers). Floating point follows the original x87 code with the
 * game's control word (53-bit precision): every intermediate is a double and only a store to a float rounds to float.
 * Truncation to int is the runtime's _ftol (Render_Ftol, hud/render_submit.h).
 */
#ifndef HG_SIM_UNSORTED_1006_W8W_H
#define HG_SIM_UNSORTED_1006_W8W_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library fabs of the DLL (0x100fcb70), on a double; the result comes back in st(0). */
#define W8W6_FABS hg_fabs

/*
 * When [0x1017692c] is set: the 8 x 4 words at 0x10176960.. (0x200 bytes apart) get 0x100f01ea of the indices
 * 0..31 in the rotated order of the code.
 */
void __cdecl Hud_SavePalette(void);

/*
 * For the record obj (+0x84 array of 0x128-byte entries indexed by +0x4fc): when the dword +0xf0 of obj[0] has
 * 0x200 in bits 8..11 and not 0x1000, and the entry's +8 is 1, the angles 0x1000c1ea(obj[0]) are projected with
 * 0x100d2669; the screen position is not used further.
 */
void __cdecl Hud_DrawWeaponArc(GearPtr obj);

/*
 * For a non-null image: clears the
 * 0xfe01-byte image, sets its first byte to 0xf, draws into it as a 0xb2 x 0xb2 surface with 0x100e9cd1 and
 * 0x100ea9f5 (palette 0x10166910) and blits it with 0x100f0205 to (x - 0x59, y - 0x59) on dest.
 */
void __cdecl Hud_BuildRadarImage(void *dest, const void *res, uint32_t a3, int32_t x, int32_t y, uint8_t *image, uint32_t a7,
                          uint32_t a8, uint32_t a9, uint32_t a10);

/*
 * Moves a 0x38-byte ray record of the object *pobj (0x100d6f16) by 0x100d6e99 (0x1009cd36), projects its end point
 * (0x100d2669) and stores the truncated screen x, y in *outX, *outY. Returns the projection's result.
 */
int __cdecl Hud_ProjectRay(GearPtr pobj, int32_t *outX, int32_t *outY);

/*
 * When the dword +0xbcb of block +0x28 of the current record PTRTAB([0x1017b8c8]) has bit 4 and the point
 * 0x1017693c.. projects (0x100d2669): Image_BlitNamed(truncated x, truncated y, [0x109e85c0]).
 */
void __cdecl Hud_DrawTargetMark(void);

/*
 * Observation only (the damage log, src/hooks/hooks_damagelog.c; null otherwise): Gear_OnPartEvent calls the observer
 * first with its arguments and g_simDestroyShot, the shot of the hit that destroys the part, which Damage_Apply sets
 * around its call (null for every other caller). Neither changes what the game does.
 */
struct ShotRecord;
extern void(__cdecl *g_simDestroyObserver)(uint32_t killer, int32_t unitId, int32_t code, int32_t power);   /* power -1: not a hit */
extern const struct ShotRecord *g_simDestroyShot;

#endif
