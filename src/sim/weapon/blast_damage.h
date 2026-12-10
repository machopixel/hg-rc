/*
 * Game functions of HGSIM.DLL around 0x10020000..0x1002ffff.
 */
#ifndef HG_SIM_UNSORTED_1002_W10_H
#define HG_SIM_UNSORTED_1002_W10_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Blast damage at (x, y, z): every unit (only the own one, or the own player's kind-3 one, in a network game [0x1015ecd0])
 * whose radius (record+0x53c) plus radius reaches the point (Vec_Length) takes a hit of trunc(frame time * rate) on
 * parts 2..6 and a quarter of it on part 1 (Damage_Apply with a shot record of kind 1, factor 0.1). */
void __cdecl Blast_DamageUnits(int32_t killer, float x, float y, float z, float radius, float rate);

/* One frame of the shot idx (record g_shots + idx * 0x156): the node's position (Node_GetPosition) moved by velocity
 * +0x18.. and acceleration +0x24.. over the frame time 0x1015dc80, the path as a segment (Box_Set, normalised by
 * Segment_ComputeLength beyond 3000 or Segment_Compute), the hit (forced by flag 0x8000 of +0x48 for a unit / building target, else
 * Collide_SegmentCells): a unit hit (flag 0x100) is scored, damaged (Damage_Apply) and told (Unit_SetFlagsNamed), other hits bounce or
 * stop the shot; a miss below y = 0 meets the ground (Cell_TestPoint). Ending shots go to Shot_Release; the others check the
 * kind-5 shots near them (kinds 0x3e / 0x3f), steer (Shot_AimAtTarget), keep above the ground, move the node and its light,
 * mark the camera target and draw their trail by kind. */
void __cdecl Shot_StepGrenade(int idx);

#endif
