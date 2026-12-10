/*
 * Game functions of HGSIM.DLL around 0x100c0000..0x100cffff that read uninitialised stack in the original; converted
 * with fixed start values.
 */
#ifndef HG_SIM_UNSORTED_100C_W12_H
#define HG_SIM_UNSORTED_100C_W12_H


#include "../util/access.h"
#include <stdint.h>
#include "../hud/hud_draw_6.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
/*
 * Contact test of a moving unit (record +0x28, motion block +0x54). Returns 0 when the record's +0x4d4 is 0, when
 * the block's byte +0x59 is set, or when the word +0x25e (contact side) is 0 and the block's +8 is 0; the stored
 * result (+0x24a != 0) when +0x25a > [0x1015dc78]. Without a side, +0x260 = |velocity +0x548| / 7.7 scaled by the
 * unit type (1, 9: / 3; 4: / 2; 10: * 1.1), at least 0.3. Up to four probes (Unit_ProbeSegment) look for something hit
 * (Collide_SegmentCells / Unit_FindNearby, else Unit_HeightProbe for units Unit_IsVehicleKind rejects); each hit not excluded by
 * Obj_OnSteepGround sets the side (Vec_BearingDiff / Unit_BearingToObj) and adds side * 819.2 / 4 to the steering sum; a miss
 * clears the side when |Unit_HeadingError| <= 1 on the first probe and tries the opposite side once (adding side * 409.6).
 * A non-zero sum (clamped to +-819.2) goes to block +0xc with a weight to +8; otherwise type-8 units cool +0x242.
 * Ends with Unit_SetNextTick; returns 1 when the sum is non-zero. The thing hit starts at 0 (the original reads an
 * uninitialised local when only Unit_HeightProbe reports a hit).
 */
int __cdecl Unit_ContactTest(UnitPtr unit);

#endif

/*
 * The position of a selected thing: index sel & 0xff, kind sel & 0xf00. Kind 0x200: *out = unit +0x68, the node is
 * unit +0x48 (PTRTAB). Kind 0x400: the node is SceneObj_Value2c of the dword 0x109e9ba8 + index * 0x50; without one,
 * SceneObj_GetPosition(that dword, x, out, y), *out = 0 and *x / *y grow by the offsets of part (below), done. Otherwise
 * *x / *y = the offsets of part (floats g_sideOffsets / g_sideOffsets +0x4 + part * 8: 0 when equal to [g_stateZero] or NaN,
 * scale when 1.0, else scale / it), then Mat3x4_TransformPoint(Node_WorldMatrix(node), x, &zero, y). Any other kind
 * uses node 0 (the original passes the uninitialised local). scale is a float, taken as its bits.
 */
void __cdecl Target_Position(uint32_t sel, int16_t part, float *x, float *y, uint32_t *out, uint32_t scale);

/*
 * Contact test of a moving unit (record +0x28, motion block +0x54). Returns 0 when the record's +0x4d4 is 0, when
 * the block's byte +0x59 is set, or when the word +0x25e (contact side) is 0 and the block's +8 is 0; the stored
 * result (+0x24a != 0) when +0x25a > [0x1015dc78]. Without a side, +0x260 = |velocity +0x548| / 7.7 scaled by the
 * unit type (1, 9: / 3; 4: / 2; 10: * 1.1), at least 0.3. Up to four probes (Unit_ProbeSegment) look for something hit
 * (Collide_SegmentCells / Unit_FindNearby, else Unit_HeightProbe for units Unit_IsVehicleKind rejects); each hit not excluded by
 * Obj_OnSteepGround sets the side (Vec_BearingDiff / Unit_BearingToObj) and adds side * 819.2 / 4 to the steering sum; a miss
 * clears the side when |Unit_HeadingError| <= 1 on the first probe and tries the opposite side once (adding side * 409.6).
 * A non-zero sum (clamped to +-819.2) goes to block +0xc with a weight to +8; otherwise type-8 units cool +0x242.
 * Ends with Unit_SetNextTick; returns 1 when the sum is non-zero. The thing hit starts at 0 (the original reads an
 * uninitialised local when only Unit_HeightProbe reports a hit).
 */
int __cdecl Unit_ContactTest(UnitPtr unit);

#endif
