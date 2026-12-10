/*
 * Interpreted functions: the original takes a value from the C runtime's x87 sin / cos / asin / acos and keeps
 * computing with it on the x87 stack, which a C double cannot reproduce bit for bit. These versions call the
 * platform math library instead; everything around the math is exact.
 */
#ifndef HG_SIM_UTIL_W10_INTERP_H
#define HG_SIM_UTIL_W10_INTERP_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Angles in degrees of the 3x3 rotation matrix m (row-major floats): pitch = asin(m[5]) when |m[5]| <= 0.1, else
 * acos of the horizontal length Math_Hypot(m[2], m[8]) signed by m[5]; heading = Math_AtanTable(m[2], m[8]) and
 * roll = Math_AtanTable(m[3], m[4]). Straight up or down (length <= [0x1012b528]) gives heading -+90, pitch 0 and
 * roll Math_AtanTable(m[1], m[0]). */
void __cdecl Mat3_ToAngles(const float *m, float *pitch, float *heading, float *roll);

/* Aims node along (dx, dy, dz): rotation (pitch -asin(dy) in degrees, heading Math_AtanTable(dx, dz)) through
 * Node_SetRotation, position from Weapon_TargetPoint(obj, .., q), moved by a random -100..99 (Rand_Mod(200)) along the
 * normalised side and up vectors when spread is set, placed with Node_SetLocalPosition; unless flag 0x40 of weapon+8 the
 * direction scaled by the speed (node+0x8c)+0x50 * [0x1012bcf4] goes to Node_MoveLocal. */
void __cdecl Shot_AimNode(UnitPtr obj, NodePtr node, float dx, float dy, float dz, int spread, const uint8_t *weapon,
                          WSlotPtr q);

/* Quaternion slerp out = a..b at t (four floats each; asserts the three pointers): spherical with
 * sin((1 - t) w) / sin w and sin(t w) / sin w, w = acos(a . b), linear when 1 - a . b <= 1e-5; for nearly opposite
 * ones (1 + a . b <= 1e-5) out becomes the perpendicular (-a1, a0, -a3, a2) and its first three parts the blend
 * sin((1 - t) pi/2) a + sin(t pi/2) out. */
void __cdecl Quat_Slerp(const float *a, const float *b, float t, float *out);

/* Rotation matrix m (3x3 floats, then the translation tx, ty, tz at +0x24) from the angles ax, ay, az in degrees:
 * a single axis (the others below [0x1012b510]) fills an identity (0x1006018d) with that axis' cos / sin; else
 * the general product by order flags & 3 (0..2, completed by 0x1005fcdc; 3 leaves the 3x3 alone), with flag 4
 * negating the sines and transposing the result (0x1006007d). */
void __cdecl Mat3_FromAngles(float *m, float ax, float ay, float az, uint32_t tx, uint32_t ty, uint32_t tz,
                          uint32_t flags);

/* A unit following a path (the task records "key;how,turn,name" of the world files). Mode 0 makes the record
 * (HeapAlloc, 0x88 bytes, kept at Timer_SlotOf(Timer_Current())): how "loop" 0 / "repeat" 1 / else 2 (+0x18), turn
 * "rotate" (+0x14), the path called name (0x10a00040, 0x744 bytes each, [0x1015d17c] of them) at +8; mode -1 only
 * restarts it at time. With a path both restart the six interpolators (+0x1c.., Ramp_Start / Value_MoveLinearLimited), sum
 * the path's length +0x10 and find the unit +0 by the text's key (0 when there is none). Mode 1 places the unit's
 * node at the point of the path for time (loop / repeat / stop at the end): position by Value_MoveTimed, the heading
 * from the path (and Math_AtanTable of the segment when turning), the pitch less asin(rise / [0x101111d8]) in degrees
 * when turning, and the roll, each wrapped to -180..180 and smoothed by Angle_MoveTimed, then Node_Update. */
int __cdecl Task_FollowPath(int mode, char *text, int32_t time);

#endif
