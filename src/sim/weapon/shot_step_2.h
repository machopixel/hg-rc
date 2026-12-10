/*
 * The kind-0 shot update.
 */
#ifndef HG_SIM_UNSORTED_1002_W29_H
#define HG_SIM_UNSORTED_1002_W29_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * One frame of the shot idx of kind 0 (record g_shots + idx * 0x156; every projectile weapon but the thrown
 * grenades, which are kind 3, Shot_StepGrenade): the path from the last position (+0xc..) to the node's position
 * (Node_GetPosition) as a segment (Box_Set, Segment_ComputeLength); the hit (forced by flag 0x8000 of +0x48 for a unit /
 * building target, else Collide_SegmentCells). A unit hit (flag 0x100) is scored, damaged (Damage_Apply) and told
 * (Unit_SetFlagsNamed); a building gets Target_Damage; other hits mark +8. With no hit, a position below height 0 and the
 * ground (Cell_TestPoint) ends the shot at the point where its path meets the ground (Segment_StepTo). A hit or that
 * ends it through Shot_Release, as does running out of time (+0x34). Otherwise: rockets / missiles (types 0x3e /
 * 0x3f) look for type-5 shots within 500, the shot moves by velocity +0x18.. and acceleration +0x24.. (unless
 * +0x152), steers (Shot_AimAtTarget), moves its node, marks the camera target and draws its trail by type.
 * Deliberate fix: the ground impact with no hit uses the shot's own path; the original cut a segment it
 * never built.
 */
void __cdecl Shot_StepProjectile(int idx);

#endif
