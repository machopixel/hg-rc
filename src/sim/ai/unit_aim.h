#ifndef HG_SIM_AI_UNIT_AIM_H
#define HG_SIM_AI_UNIT_AIM_H

#include "../util/access.h"
#include <stdint.h>
#include "../misc/debug_unit.h"

/* Runs 0x1001274b(p) when the first dword of p is 8. */
void __cdecl Unit_AimRayIf8(UnitPtr p);

/*
 * When Unit_IsVehicleKind(first dword of obj) is non-zero runs 0x10017b3e(obj, 2000.0f); then clears the bytes +0x26 and +0x28
 * of the record the dword at obj+0x54 points at and runs 0x100be0f0(obj, value). The original pushes the low word
 * of value together with the top half of that record pointer; the callee only ever reads the low word.
 */
void __cdecl Ai_StopAndAct(UnitPtr obj, int16_t value);

#endif
