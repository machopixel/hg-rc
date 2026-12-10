/* The weapon kinds, named (was HGSIM.DLL data 0x10145508, 0x2e records of 0xd6 bytes). The fields named by their
   offset are read through weapon pointers in the shot, missile and HUD code; their meaning is not named yet. */
#ifndef HG_SIM_DATA_WEAPONS_H
#define HG_SIM_DATA_WEAPONS_H


#include <stdint.h>
#include "../routines.h"

/* A dword the code reads as bits, a signed number or a float. */
typedef union WeaponWord {
    uint32_t u;
    int32_t i;
    float f;
} WeaponWord;

#pragma pack(push, 2)
typedef struct WeaponDef {
    WeaponTickRt tick;           /* +0x00: the routine run every frame (Weapon_Tick); 0 in every kind of the data */
    WeaponFireRt fire;           /* +0x04: the firing routine (Weapon_Fire): Weapon_LaunchMissile (missiles) or Weapon_FireShot */
    WeaponWord flags;               /* +0x08: the shot's weaponFlags (+0x20: marks) */
    WeaponWord markBase;            /* +0x0c: the first of its 8 marks (flag 0x20) */
    WeaponWord kind;                /* +0x10: the shot kind */
    WeaponWord value14;             /* +0x14 */
    WeaponWord value18;             /* +0x18 */
    WeaponWord value1c;             /* +0x1c */
    WeaponWord value20;             /* +0x20 */
    WeaponWord value24;             /* +0x24: non-zero: a missile (Weapon_LaunchMissile) */
    WeaponWord value28;             /* +0x28 */
    WeaponWord ammoScale;           /* +0x2c: a mount's ammunition: ammo[] times this */
    WeaponWord ammo[2];             /* +0x30: the POF loader takes [1] for an "s" mount */
    WeaponWord gravity;             /* +0x38: the shot's fall: minus gravity times this */
    WeaponWord speed;               /* +0x3c */
    WeaponWord value40;             /* +0x40 */
    WeaponWord value44;             /* +0x44 */
    WeaponWord value48;             /* +0x48 */
    WeaponWord value4c;             /* +0x4c */
    WeaponWord range;               /* +0x50: a beam's reach (Shot_StepBeam) */
    WeaponWord value54;             /* +0x54 */
    WeaponWord value58;             /* +0x58 */
    WeaponWord life;                /* +0x5c: the shot's value34 = life less the slot's +0x10 */
    char       sound[16];           /* +0x60 */
    WeaponWord value70;             /* +0x70 */
    uint16_t   word74;              /* +0x74 */
    uint16_t   word76;              /* +0x76 */
    WeaponWord value78;             /* +0x78 */
    WeaponWord value7c;             /* +0x7c */
    WeaponWord value80;             /* +0x80 */
    uint16_t   word84;              /* +0x84 */
    WeaponWord flags86;             /* +0x86: bit 1 is tested when a weapon is chosen; bit 8: the 10% hit chance */
    char       name[8];             /* +0x8a: the text's name */
    char       model[16];           /* +0x92 */
    char       model2[16];          /* +0xa2 */
    char       sound2[16];          /* +0xb2: loaded by Sound_PreloadWeaponSounds */
    char       sound3[16];          /* +0xc2: the shot's sound (+0x86) */
    WeaponWord forceKind;           /* +0xd2: Force_Request12's kind for the own launch */
} WeaponDef;
#pragma pack(pop)

#define WEAPON_KINDS 0x2e
#define WEAPON_NONE (-1)             /* a slot's weaponKind when it holds no weapon */

/* The one way to a weapon kind's record: NULL for WEAPON_NONE and for any number outside the table. The table
   itself (g_weaponDefs, data/weapons_table.h) is only known to the weapons module. */
const WeaponDef *Weapon_Get(int32_t kind);

/* A weapon's aim curve (g_kindRecords: 10 of 0xa8 bytes, g_shotCurveCount in use):
   Ai_BuildWeaponTable fills one per weapon with flag 0x40 in flags86; Weapon_CurveLookup / Weapon_CurveValue read
   them. */
typedef struct WeaponCurve {
    int32_t kind;                   /* +0x0: the weapon kind */
    WeaponWord scale;               /* +0x4: a float, read by Weapon_CurveValue; not set by Ai_BuildWeaponTable */
    WeaponWord range[20];             /* +0x8: floats, the reach at each angle */
    WeaponWord angle[20];             /* +0x58: floats, the aim angles */
} WeaponCurve;
typedef char WeaponCurve_Size[sizeof(WeaponCurve) == 0xa8 ? 1 : -1];
#define WCURVE_AT(i) (&g_kindRecords[(i)])

/* a weapon definition held as a byte pointer (Weapon_LaunchMissile) */
#define WDEF(x) ((const WeaponDef *)(const void *)(x))

#endif
