/*
 * Functions in 0x1001150d..0x1001ee7c. Floating point follows the original x87 code with the game's control word
 * (53-bit precision): every intermediate is a double, and only a store to a float rounds to float (see
 * world/bits_of.h for the FCOM idioms). Floats that the original only moves as dwords are passed as raw bits
 * (uint32_t).
 */
#ifndef HG_SIM_UNSORTED_1001_W7L_H
#define HG_SIM_UNSORTED_1001_W7L_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* sprintf of the DLL's C library (0x100fc780); fabs from OpenLibm (hg_fabs, in place of 0x100fcb70). */
#define W7L_FABS_1001 hg_fabs
/* The routines 0x1001ee7c calls through a pointer (jump stubs of 0x1000e93e, 0x1001fe29 and 0x1009ebeb). */
#define W7L_FN_100029eb 0x100029ebu
#define W7L_FN_10001dfc 0x10001dfcu
#define W7L_FN_10003102 0x10003102u
/*
 * Resets an object: 0x1001457f(obj); words +0x1a8, +0x1aa and dword +0x1ae = 0; word +0x1a6 = 0xc when its
 * dword +0x14 is 2, or 3 with +0xc equal to [0x1017b8c8], else 0; Unit_SetActionSet(obj, slot, -1, 0) for slots
 * 0..2; the dword at the pointer +0x170 = 0; +0x198, +0x1a0 (words), +0x1be, +0x1c6 = 0; the three dwords
 * from +0x20c = -1; +0x208 and +0x218..+0x228 = 0; then Nav_Release(obj) and Unit_RebuildActions(obj).
 */
void __cdecl Unit_ResetAi(UnitPtr obj);

/*
 * Chooses a record index from the selector `sel` and `key` (see the code for the cases 0x2100, 0x2101,
 * 0x2200..0x2202, 0x4200, 0x4201 that search PTRTAB with Unit_SameSide/Unit_SideOf/Group_Leader); a found
 * index without bits 8..11 gets those of `sel`. -1 when nothing fits. Only the low 16 bits of eax are a
 * result (every caller reads ax).
 */
int16_t __cdecl Unit_SelectTarget(UnitPtr obj, int16_t sel, int16_t key);

/*
 * 0x1000 when 0x10033eb3(the point obj+0x58..0x60, 30000.0, &found) fails or finds nothing; else the word
 * obj+0x1aa when its state word +0x1a6 is 2 or 3 and it has bit 0x200; else the word +0xf0 of `a` when that
 * dword is not -1, has bit 0x200 and Unit_SideOf(its low byte) is set; else (index | 0x200) of the record
 * with Unit_SideOf set that gives the smallest float obj+0xd8 after Unit_SetTargetKey(obj, index | 0x200), with
 * the 0x28 bytes at obj+0xd4 saved and put back around the search. Only ax is a result (the caller reads ax).
 */
int16_t __cdecl Ai_PickNearEntry(UnitPtr a, UnitPtr obj);

/*
 * For obj with dword +0 == 1: every 0x20 ticks (0x40 while |the float +8 of obj+0x54| < f[0x10111120]) of
 * [0x1015dc78] (next time in obj+0x200) adds +-5.0 to the float +4 of obj+0x54 (sign by obj+0x218) and flips
 * obj+0x218 when its absolute value is above f[0x10111140].
 */
void __cdecl Unit_AnimTick(UnitPtr obj);

#endif
