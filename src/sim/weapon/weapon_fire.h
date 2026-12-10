/*
 * Game functions of HGSIM.DLL around 0x100d0000..0x100dffff.
 */
#ifndef HG_SIM_UNSORTED_100D_W10_H
#define HG_SIM_UNSORTED_100D_W10_H


#include "../util/access.h"
#include <stdint.h>
#include "../routines.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Fires a shot of obj (record +0x28) with the weapon definition weapon from the weapon slot slot: unless the record's
 * +0xc3d is set, counts the shot (0x101653f3 for the own unit, 0x1016540c for the own side), takes one round off the slot
 * (+0x20; the clip +0x110 / +0x108 / +0x38; empty: +0x20 = -2, +8 = -1 and 0 is returned) when the unit fires
 * here, and fills the first free of the 20 shots g_beams (0x156 bytes, +0x48 = 0) from the weapon, the slot and
 * the muzzle segment (Weapon_MuzzleRay, Segment_PointAt), with 15 trail parts by the weapon's kind +0x10 (6 / 4 / other).
 * Weapon_UpdateRange(obj) first for another unit's shot. Returns 1 (or 0 when the slot ran empty); 0 without obj. */
int __cdecl Weapon_FireShot(UnitPtr obj, const uint8_t *weapon, WSlotPtr slot);

/* Aim state of the weapon block b (unit = b[0], flags word +0x560, timer +0x4d8): clears bit 0x80 (unless the unit's
 * weapon is locked: kind 2 or own kind 3 with +0x1e8 set and bit 0x80 set); without a usable selected weapon (+0x4fc,
 * the unit's +0xf0, the definition's +0x86 bit 1) bits 0x8000 and 0x40 go off. In range (above +0x4c, within +0x50 of
 * the aim point) and on target (yaw and side within [0x1012bd30], or a definition with bits 0x20 and 1) bit 0x8000 is
 * set and the lock timer runs (0x16a, down by [0x1015dc80]; at 0 or with record bit 0x20 of +0xbcf bit 0x80 is set).
 * Else bit 0x8000 goes off and the timer runs back up to 0x16a, where bit 0x40 is cleared. */
void __cdecl Weapon_AimState(GearPtr b);

/* Launches a missile of obj with weapon from slot, as Weapon_FireShot for a shot: the own unit's launch sound (Sim_10045f3b) and
 * recoil 0x10179cec by the salvo size, the counters, the slot's round count, and the first free of the 0x200 missiles
 * g_shots (0x156 bytes) of the weapon's kind filled: guidance (Weapon_FlightTime, flags 0x40 / 0x8000), the launch
 * direction (Weapon_MuzzleSegment, Vec_Normalise) times the speed +0x3c, gravity, the trail, the aim 0x100d71b9, the node, a
 * light (Light_Set) and the sound +0x6c; the own unit's lock warning timer +0xc49. 1, or 0 when the slot ran empty;
 * 0 without obj, ammo or a free hard point. */
int __cdecl Weapon_LaunchMissile(UnitPtr obj, const uint8_t *weapon, WSlotPtr slot);
/* A weapon kind's firing routine (WeaponDef +4) by name (weapon/weapon_handle.c). */
int __cdecl Weapon_Fire(WeaponFireRt routine, UnitPtr obj, const uint8_t *weapon, WSlotPtr slot);
/* A weapon kind's per-frame routine (WeaponDef +0) by name (weapon/weapon_handle.c). */
void __cdecl Weapon_Tick(WeaponTickRt routine, UnitPtr obj, const uint8_t *weapon, WSlotPtr slot);

/* Weapon handling of the unit block u (in mode +0x4f0 == 2): the control byte +0x2d toggles 0x1015243c (message 0x21);
 * unless flag 0x4000 of +0x560 (Weapon_ToggleLink), the selected slot +0x4fc reacts to the trigger bytes of the controls
 * (+0x28 / +0x2e / +0x29..+0x2b / +0x26; flag 1 of +0x560 latches one press); then each of the 8 slots (0x128 bytes
 * at +0x84, kind record g_weaponDefs + kind * 0xd6) runs its kind's routine +0 and its state +8: 0 / 3 wait out the
 * reload +0x54, 2 fires through routine +4 while the frame time covers the interval +0x58, with sound and rounds. */
void __cdecl Weapon_Handle(GearPtr u);

#endif
