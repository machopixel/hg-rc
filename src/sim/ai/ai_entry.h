/*
 * Functions at 0x100c17b7..0x100cb8ea. Floating point is x87 in the originals at the 53-bit precision the Windows
 * loader sets: intermediates are doubles, stored results floats.
 */
#ifndef HG_SIM_UNSORTED_100C_W6H_H
#define HG_SIM_UNSORTED_100C_W6H_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library fabs (a double on the stack, the result in st(0)). */
#define W6H_FABS_C hg_fabs

/* The callback type of Ai_EntryNear: (previous result (first -1), entry, rec, other); returns the next result. */
typedef int(__cdecl *W6hEntryFn)(int, uint32_t, void *, UnitPtr);

/*
 * x = Unit_HeadingError(obj); Ai_FireTick(obj, x); when fabs(x) > 10.0f (g_stateTen) also Ai_SetTurnSpeed(obj,
 * Ai_HeadingSpeed(obj)); then Unit_StopAndCrouch(obj) and returns Ai_CheckEngage(obj).
 */
int __cdecl Ai_TurnAndStop(UnitPtr obj);
/*
 * When (dword obj[0xf0] & 0xf00) == 0x200 and 0x100c3550(obj, float obj[0x5c]) is 0: returns 1 when
 * float obj[0xe0] - 800.0f (g_state800) > float obj[0x5c] and the dword [obj[0x28] + 0x510] >= 0. Else 0.
 */
int __cdecl Ai_ShouldClimb(UnitPtr obj);
struct Segment;
/*
 * Goes through the first [0x1015dc64] entries of the pointer table 0x109e8b40, skipping the ones whose dword +4
 * equals `skip` (and null ones): with the floats rec[0x58..0x60] and the float rec[0x246] (use_own) or
 * [rec[0x28] + 0x53c] asks 0x10009fe8(..., block); the first time the float result is below float block[0x30]
 * (or unordered) stores [rec[0x48] + 0x8c] in *out and returns 1. Returns 0 otherwise.
 */
int __cdecl Unit_FindNearby(struct Segment *block, MdlPtr *out, uint32_t skip, int use_own);
/*
 * 0x100cbc6b(other[0x44] - x, other[0x48] - y, other[0x4c] - z, &a, ...); d = a - obj[0x68] brought into
 * -180..180 (360 is subtracted when d > 180, added when the float d < -180); returns 1 when d is negative, else -1.
 */
int __cdecl Unit_BearingToObj(UnitPtr obj, struct ModelObject *other, float x, float y, float z);
/*
 * -1 when rec or other is null. Asks 0x10033eb3(rec[0x58], rec[0x5c], rec[0x60], key, &list) for a list of entries;
 * when there is none, returns Entry_Nearest of those floats. Otherwise calls fn(result, entry, rec, other) for every
 * entry, result starting at -1, and returns the last result.
 */
int __cdecl Ai_EntryNear(UnitPtr rec, UnitPtr other, uint32_t key, W6hEntryFn fn);
/*
 * -1 unless bit 0x200 of the word obj[0x1aa] is set. With the table entry of its low byte as other:
 * mode 1 -> Ai_EntryNear(obj, other, key, 0x10002964), mode 2 -> the same with 0x10002513, else -1.
 */
int __cdecl Ai_EntryNearPartner(UnitPtr obj, uint32_t key, int mode);
/*
 * When (dword obj[0x118] & 0xf00) == 0x100 and 0x100cab7b(obj[4], obj[0x118] & 0xff, 0) >= 0 returns 1. Otherwise
 * sets bit 0x1000 of the dwords obj[0xf0] and obj[0x118] and returns 0.
 */
int __cdecl Nav_KeepOrDrop(UnitPtr obj);

#endif
