/*
 * The unit state leave-handler of HGSIM.DLL at 0x100bfa33.
 */
#ifndef HG_SIM_UNSORTED_100B_W9D_H
#define HG_SIM_UNSORTED_100B_W9D_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- ai/ai_end.c ---- */
/*
 * Clean-up by the state word +0x1f8 of the unit (0..0x1b, anything else does nothing), then Ai_ClearOrder(obj):
 *  1 Nav_ClearOwn and, with bit 0x200 of the word +0x1aa, the byte +0x270 + (+0x218 / 2) of PTRTAB(low byte of
 *    +0x1aa) decremented; 4 +0x204, +0x218 = 0; 5 Unit_SetJumpjetEnabled(obj, 0), record bytes +0x21, +0x22 = 0; 7, 0xc,
 *    0xd Nav_ClearOwn; 8, 0xa record byte +0x59 = 0; 9 Unit_SetJumpjetEnabled(obj, 0); 0xb record bytes +0x1f..+0x22 = 0
 *    then Unit_SetJumpjetEnabled(obj, 0); 0xe, 0x16, 0x17 the weapon release (bit 0x100 of word +0x1a8: Nav_Remove(+4,
 *    word +0x1a8), word +0x1a8 = word +0x1aa), +0x218..+0x220 (0x16, 0x17 also +0x224) = 0 and when word +0x22c
 *    is -1 or one of [0x1017e2a8], [0x1017e2ac], [0x1017e2b0] is 1: words +0x1f8, +0x1fa = -1, dwords +0x22e,
 *    +0x23a = -1; 0x10 the entry Entry_Get(+0x23a) (when +0x23a >= 0 and found) gets Entry_Release(entry, obj),
 *    then Unit_StopAndStand; 0x11 the same after words +0x1f8/+0x1fa = -1 when word +0x22c is -1, then +0x218..+0x228
 *    and +0x204 = 0 and Unit_SetStraffe(obj, 2); 0x13 the weapon release and +0x218 = 0; 0x14 +0x204, +0x218, +0x21c
 *    = 0; 0x15 +0x218, +0x204 = 0, record dword +8 = 0, bytes +0x59, +0x56 = 0; 0x1a +0x218 = 0 and
 *    Unit_StopAndStand; 0x1b +0x218 = 0 and Unit_SetStraffe(obj, 2). The record is *(obj + 0x54).
 */
void __cdecl Ai_EndOrder(UnitPtr obj);

#endif
