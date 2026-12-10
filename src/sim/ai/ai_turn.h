/*
 * Small functions around 0x100c0423..0x100c0fc4 on the game objects (word +0x1aa, +0x1a8, the block at dword +0x54).
 * The floats returned in st(0) by the helpers are stored as floats by the original; the x87 compares run at the
 * 53-bit precision of the Windows control word (doubles here).
 */
#ifndef HG_SIM_UNSORTED_100C_W6G_H
#define HG_SIM_UNSORTED_100C_W6G_H


#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library function 0x100fcb70 (double in, st(0) out), and 0x100c2ae5(obj). */
#define W6G_CALL_100fcb70 hg_fabs

/* Unit_SetTargetKey(obj, word +0x1aa); f = Ai_HeadingSpeed(obj); Ai_SetTurnSpeed(obj, f); returns Ai_FireTick(obj, f). */
int __cdecl Ai_TurnAndFire(UnitPtr obj);

/*
 * Unit_SetTargetKey(obj, word +0x1aa); f = Unit_HeadingError(obj); Ai_FireTick(obj, f); Ai_HeadingSpeed(obj) (result dropped)
 * when 0x100fcb70(f) is greater than the float g_stateOne. When the float +0xd4 is greater than the float g_state5000
 * and f is not greater than g_stateOne: Unit_StopAndCrouch(obj), the dword +8 of the block +0x54 = 0 and its byte +0x26 = 1,
 * returns 0; otherwise Unit_StopAndStand(obj) and returns 1.
 */
int __cdecl Ai_TurnFireApproach(UnitPtr obj);

/*
 * Unit_SetTargetKey(obj, value); Ai_FireTick(obj, Ai_HeadingSpeed(obj)); the dword +8 of the block +0x54 = 1/64 (0x3c800000).
 * Returns the dword +0x4f4 of the object at +0x28 (read before that store).
 */
uint32_t __cdecl Ai_TurnFireStop(UnitPtr obj, int16_t value);

/*
 * Unit_SetTargetKey(obj, value); f = Ai_HeadingSpeed(obj), or Unit_HeadingError(obj) when the byte +0x59 of the block +0x54 is 0
 * and 0x100c2ae5(obj) is non-zero; Ai_FireTick(obj, f); the dword +8 of the block +0x54 = 1/64. Returns the block
 * pointer (eax of the original).
 */
void __cdecl Ai_TurnFireContact(UnitPtr obj, int16_t value);

#endif
