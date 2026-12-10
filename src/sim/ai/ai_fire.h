/*
 * Game functions of HGSIM.DLL around 0x10000000..0x1000ffff.
 */
#ifndef HG_SIM_UNSORTED_1000_W10_H
#define HG_SIM_UNSORTED_1000_W10_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Sphere (centre x, y, z, radius r) against the segment seg (ai/segment_compute.h), result in st(0):
 * 3.4e38 ([g_sightHuge]) when r < 1e-7, the centre lies behind the start or the line misses the sphere;
 * 10.0 ([g_sightTen]) when the start is inside the sphere; 0.0 when the entry distance is negative; otherwise
 * the entry distance t, or 3.4e38 when t is not below the segment's length (Segment_Length). */
float __cdecl Sight_SphereSegmentDistance(float x, float y, float z, float r, void *seg);

/* Lead aim of unit at its target (unit+0xf0 for the own unit, else word +0x1aa; only a unit target, kind 0x200):
 * with the target's velocity v (its record +0x548..+0x550, nothing when all three are below 1e-7), the closing
 * speed s = |v| (signed by the direction) and the shot speed w of the current weapon (float +0x3c of its kind),
 * t = unit+0xd8 / (w - s) (2.0 when |s| equals w); when t is at least 1e-7, not above the weapon's range (int +0x5c)
 * and above [0x1015dc80]: the predicted position p = target + v * trunc(t) (written to out) and Vec_ToAngles(p - unit,
 * &angle, &b, &c, d), *heading = angle - unit+0x68 wrapped into -180..180. */
void __cdecl Ai_LeadAim(UnitPtr unit, float *heading, float *d, float *out);

/* Fire decision of unit obj for the aim angle a (the variant with the weapon checks of its record obj+0x28): when the
 * next time +0x1be has come, r = Rand_Mod(byte +0x1b6) sets it ([0x1015dc78] + 11 r); the weapon is checked
 * (Ai_WeaponBlocked, then Ai_MarkWeapons / Ai_PickWeapon or Ai_PickReadyWeapon), the aim offsets d = a - obj+0x74 (halved for
 * kinds 1 and 9) and the heading w = fmod(obj+0x64 + record+0x1c + obj+0xec (+ obj+0x1c6), 360) go to
 * Math_InsideBox2D with the limits of Ai_TargetRanges; on success with r == 0 it fires (Sight_CanSeeTarget, Weapon_SlotKindIs; bytes +0x28 /
 * +0x26 of obj+0x54) and the result is 1. obj+0x54 gets +4 / +0 from Ctl_NudgeFine / Ctl_NudgeSmall, and the record's
 * +0x4dc the next time from the entry found. */
int __cdecl Ai_FireDecisionChecked(UnitPtr obj, float a);

/* AI fire control of obj (record +0x28, controls +0x54) at the wanted heading: when its timer +0x1be has run out it is
 * set again (Rand_Mod of +0x1b6, times 11), the shot is chosen (Ai_WeaponBlocked, Ai_MarkWeapons / Ai_PickWeapon,
 * Ai_PickReadyWeapon), the lead aim taken (Ai_LeadAim) and, when Math_InsideBox2D accepts the aim, the unit turns to the
 * target (Unit_SetTargetKey) and on a 0 draw fires (Sight_CanSeeTarget / Weapon_SlotKindIs: control bytes +0x26 / +0x28). Then the
 * steering controls +4 / +0 (Ctl_NudgeFine / Ctl_NudgeSmall) and the next shot time record+0x4dc. Returns 1 when it fired. */
int __cdecl Ai_FireControl(UnitPtr obj, float heading);

#endif
