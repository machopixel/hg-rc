/*
 * Game functions of HGSIM.DLL around 0x10070000..0x1007ffff with a stack overflow in the original, settled by
 * the shipped data.
 */
#ifndef HG_SIM_UNSORTED_1007_W14_H
#define HG_SIM_UNSORTED_1007_W14_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Per-frame update of a gear's record rec (unit rec[0], its control block unit +0x54), unless word +0x560 has bit
 * 0x200. Running (+0x4f0 == 2): Weapon_Handle and, for the player with the block bytes +0x2c / +0x28, Weapon_SelectNextOwn;
 * a pending kill [g_debugKillSystem] / [g_debugKillKind] of the player's unit (Damage_PartHit); the AI (Unit_AiTick for sides 2
 * and owned 3, else Mono_ShowPage when [0x10a3ade8]). For a running unit the player controls (or any in single
 * player): the control requests of the block (bytes +0x31..+0x4c: Weapon_SetGroupOfSelected, Target_Step, Target_StepSelection,
 * Target_NextVisible, Target_StepCurrentAlt, Target_StepCurrentBy, Target_StepCurrentNav, Target_StepCurrent, Target_TakePending, each cleared after use),
 * Unit_ApplySelection, Weapon_AimState, the stop / go toggle +0x50c with its sounds, the throttle +0xc / +0x10 and the
 * engine rate +0x78 (with the boost and gear requests +0x50..+0x53 of the player). Then Anim_PickForUnit, the jump jets
 * (+0x510 / +0x514 / +0x518, sounds AFXHGJJT / AFXHGJJF / Sound_StopByName), the forward speed +0x38 from +0x2c and the
 * block's throttle through Math_SinTable (and the lean +0x48 for Unit_IsVehicleKind kinds), the auto-turn of the player
 * ([0x1015f1e0]: heading [0x10179cdc], turn rate +0x38, +8 / +0xc), the speed +0x28 from +0x7c (kind 5 adds the
 * bank +0x58 from Vec_Length; the MASC overheat +0x88 bit 2 with "MASC malfunction." [0x101c4648]), the steering
 * +8 limited to +0x534, the turn +0x18 (with the player's offset [0x10179cec]) and the heat +0x4e0. A unit that is
 * not running is stopped (Anim_SetupUnit, Gear_ResetWeapons for the player's). Then the state step of +0x4f0 (0 start-up
 * with Rand_Mod(0x16a) and Unit_SideOf, 1 ready, 2 / 3 the shut-down flag 0x10 of word +0x1c, 4 destroyed
 * with Gear_Explode / Gear_EjectNotify, 7 Gear_Eject when its timer +0x4d8 ran out). A unit not the player's clears
 * bit 0 of word +0x1c.
 */
void __cdecl Gear_FrameUpdate(GearPtr rec);

#endif
