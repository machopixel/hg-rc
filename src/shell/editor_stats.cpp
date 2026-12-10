/*
 * The gear editor's statistics (editor_stats.h), ported from HGSHELL 1.2.
 *
 * Floats: 1.2 is x87 (precision control 53 bits, the MSVC default); the port is SSE2. Where 1.2 kept a float in a
 * register the port uses double, where it stored one to memory the port uses float: an int times a float table value
 * is exact in double, so the products and their truncations (ftol 0x1019620a: toward zero) are 1.2's. The ratio tests
 * keep x87's compare: a NaN ratio (0 / 0) counts as "not above", "equal" and "below" (fcomp sets C0 and C3).
 *
 * Deviations: a part type outside the 470, or a level / material index outside the 48 records, reads 0 (1.2 read past
 * the tables); EditorStats_Speed's amount and base start at 0 (1.2 left them unset without a class 0 part);
 * Editor_AddBasicParts adds nothing without a chosen pilot (1.2 read through the null pilot).
 */
#include <cmath>
#include <cstring>

#include "editor_items.h"
#include "editor_stats.h"
#include "editor_texts.h"
#include "framework.h"
#include "gear.h"
#include "hgapp.h"
#include "pilot.h"
#include "text.h"
#include "view3d.h"

/* ---------------------------------------------------------------- table reads */

/* a part type's field (0 outside the 470 types) */
static int32_t PartField(const int32_t *table, int type)
{
    return type >= 0 && type < SHELL_PART_TYPES ? table[type] : 0;
}

/* a level / material record's field (0 outside the 48 records) */
static int32_t Level(const int32_t *table, int index)
{
    return index >= 0 && index < SHELL_PRIORITY_LEVELS ? table[index] : 0;
}

static float LevelFactor(int index)
{
    return index >= 0 && index < SHELL_PRIORITY_LEVELS ? g_shellLevelStructureFactor[index] : 0.0f;
}

/* ftol (0x1019620a): toward zero */
static int Ftol(double value)
{
    return (int)value;
}

/* x87's fcomp outcomes (C0 below or unordered, C3 equal or unordered) */
static bool NotAbove(double value, double limit) { return !(value > limit); }   /* test ah, 0x41 set */
static bool EqualTo(double value, double limit) { return !(value < limit) && !(value > limit); } /* ah & 0x40 */
static bool Below(double value, double limit) { return !(value >= limit); }     /* test ah, 1 set */

/* 0x101c5838: 1.26 as a float; 0x101c5860: 1.0 as a float; the others are doubles */
static const float g_limitOverload = 1.26f;
static const float g_limitOne = 1.0f;

/* a part record's fields (ShellPartRec, view3d.h): +0 int16 type << 1, +0xc int16 amount, +0xe the word */
static int RecType(const ShellPartRec *rec)
{
    int16_t value;

    memcpy(&value, rec->bytes, 2);
    return value >> 1;
}

static int RecAmount(const ShellPartRec *rec)
{
    int16_t value;

    memcpy(&value, rec->bytes + 0xc, 2);
    return value;
}

static uint32_t RecWord(const ShellPartRec *rec)
{
    uint32_t value;

    memcpy(&value, rec->bytes + 0xe, 4);
    return value;
}

static const ShellPartRec *Rec(ShellList *records)
{
    return static_cast<const ShellPartRec *>(records->Get());
}

/* ---------------------------------------------------------------- the part words' fields */

/* FUNCTION: HGSHELL 0x1011b45a: a word's low half (and 0xffff) */
int Part_WordLow(uint32_t word)
{
    return (int)(word & 0xffff);
}

/* FUNCTION: HGSHELL 0x1011b467: a word's high half (sar 0x10) */
int Part_WordHigh(uint32_t word)
{
    return (int32_t)word >> 0x10;
}

/* FUNCTION: HGSHELL 0x10119ee3: the material the parts list's weights take (3) */
int Part_DefaultMaterial()
{
    return 3;
}

/* FUNCTION: HGSHELL 0x1011a574: an engine word's level (sar 0x10) */
int Part_EngineLevel(uint32_t word)
{
    return (int32_t)word >> 0x10;
}

/* FUNCTION: HGSHELL 0x1011a57f: an engine word's power (and 0xffff) */
int Part_EnginePower(uint32_t word)
{
    return (int)(word & 0xffff);
}

/* the body word's (class 0) level indexes and flag */
int BodyLevelA(uint32_t word) { return (int)(word & 0xf) + 6; }                    // 0x1011a201
int BodyLevelB(uint32_t word) { return (int)(((int32_t)word >> 4) & 0xf) + 9; }    // 0x1011a20f
int BodyLevelC(uint32_t word) { return (int)(((int32_t)word >> 8) & 0xf) + 0xb; }  // 0x1011a220
int BodyFlag(uint32_t word) { return ((int32_t)word >> 0xc) & 1; }                 // 0x1011a231

/* a class 2 word's level indexes */
int Class2LevelA(uint32_t word) { return (int)(word & 0xf) + 0xe; }                  // 0x1011a7bf
int Class2LevelB(uint32_t word) { return (int)(((int32_t)word >> 4) & 0xf) + 0xe; }  // 0x1011a7cd
int Class2LevelC(uint32_t word) { return (int)(((int32_t)word >> 8) & 0xf) + 0xe; }  // 0x1011a7de
int Class2LevelD(uint32_t word) { return (int)(((int32_t)word >> 0xc) & 0xf) + 0x16; } // 0x1011a7ef
int Class2LevelE(uint32_t word) { return (int)(((int32_t)word >> 0x10) & 0xf) + 0x13; } // 0x1011a800

/* a class 3 word's level indexes */
int Class3LevelA(uint32_t word) { return (int)(word & 0xf) + 0x18; }                  // 0x1011ab2e
int Class3LevelB(uint32_t word) { return (int)(((int32_t)word >> 4) & 0xf) + 0x18; }  // 0x1011ab3c
int Class3LevelC(uint32_t word) { return (int)(((int32_t)word >> 8) & 0xf) + 0x18; }  // 0x1011ab4d
int Class3LevelD(uint32_t word) { return (int)(((int32_t)word >> 0xc) & 0xf) + 0x1d; } // 0x1011ab5e
int Class3LevelE(uint32_t word) { return (int)(((int32_t)word >> 0x10) & 0xf) + 0x20; } // 0x1011ab6f

/* FUNCTION: HGSHELL 0x1011af7d .. 0x1011b02d: a system word's (class 4) bits 0 .. 7, 9, 10 and 11, each 0 or 1 */
int SystemBit0(uint32_t word) { return (word & 1) != 0; }          // 0x1011af7d
int SystemBit1(uint32_t word) { return (word & 2) != 0; }          // 0x1011af8e
int SystemBit2(uint32_t word) { return (word & 4) != 0; }          // 0x1011af9f
int SystemBit3(uint32_t word) { return (word & 8) != 0; }          // 0x1011afb0
int SystemBit4(uint32_t word) { return (word & 0x10) != 0; }       // 0x1011afc1
int SystemBit5(uint32_t word) { return (word & 0x20) != 0; }       // 0x1011afd2
int SystemBit6(uint32_t word) { return (word & 0x40) != 0; }       // 0x1011afe3
int SystemBit7(uint32_t word) { return (word & 0x80) != 0; }       // 0x1011aff4
int SystemBit9(uint32_t word) { return (word & 0x200) != 0; }      // 0x1011b007
int SystemBit10(uint32_t word) { return (word & 0x400) != 0; }     // 0x1011b01a
int SystemBit11(uint32_t word) { return (word & 0x800) != 0; }     // 0x1011b02d

/* ---- body parts (class 0) ---- */

/* FUNCTION: HGSHELL 0x1011a245: a body part's structure: the type's (+0x92) and its three levels' (+0xc) as a float,
 * times each level's factor (+0x10) in turn (stored as floats, the last product kept: x87 there), ftol */
static int Body_Structure(int type, uint32_t word)
{
    int sum = PartField(g_shellPartStructure, type) + Level(g_shellLevelStructure, BodyLevelA(word)) +
              Level(g_shellLevelStructure, BodyLevelB(word)) + Level(g_shellLevelStructure, BodyLevelC(word));
    float value = (float)sum;

    value = value * LevelFactor(BodyLevelA(word));
    value = value * LevelFactor(BodyLevelB(word));
    return Ftol((double)value * (double)LevelFactor(BodyLevelC(word)));
}

/* FUNCTION: HGSHELL 0x1011a30d: a body part's strength: the type's (+0x96) and its three levels' (+0x14) */
static int Body_Strength(int type, uint32_t word)
{
    return PartField(g_shellPartStrength, type) + Level(g_shellLevelStrength, BodyLevelA(word)) +
           Level(g_shellLevelStrength, BodyLevelB(word)) + Level(g_shellLevelStrength, BodyLevelC(word));
}

/* FUNCTION: HGSHELL 0x1011a3e9: a body part's top speed: the type's (+0xa2) and its three levels' (+0x1c) */
static int Body_MaxSpeed(int type, uint32_t word)
{
    return PartField(g_shellPartMaxSpeed, type) + Level(g_shellLevelMaxSpeed, BodyLevelA(word)) +
           Level(g_shellLevelMaxSpeed, BodyLevelB(word)) + Level(g_shellLevelMaxSpeed, BodyLevelC(word));
}

/* FUNCTION: HGSHELL 0x1011a449: a body part's speed: the type's (+0xa6) and its three levels' (+0x20) */
static int Body_Speed(int type, uint32_t word)
{
    return PartField(g_shellPartAmmoKind, type) + Level(g_shellLevelSpeed, BodyLevelA(word)) +
           Level(g_shellLevelSpeed, BodyLevelB(word)) + Level(g_shellLevelSpeed, BodyLevelC(word));
}

/* FUNCTION: HGSHELL 0x1011a4a9: a body part's weight: the type's (0x101ef470), its three levels' (0x101f0a78) and
 * 500 with the flag */
static int Body_Weight(int type, uint32_t word)
{
    return (BodyFlag(word) != 0 ? 500 : 0) + PartField(g_shellPartWeight, type) +
           Level(g_shellLevelWeight, BodyLevelA(word)) + Level(g_shellLevelWeight, BodyLevelB(word)) +
           Level(g_shellLevelWeight, BodyLevelC(word));
}

/* FUNCTION: HGSHELL 0x1011a50d: a body part's load: the type's (+0x8a) and its three levels' (0x101f0a7c) */
static int Body_Load(int type, uint32_t word)
{
    return PartField(g_shellPartLoad, type) + Level(g_shellLevelLoad, BodyLevelA(word)) +
           Level(g_shellLevelLoad, BodyLevelB(word)) + Level(g_shellLevelLoad, BodyLevelC(word));
}

/* ---- engines (class 1) ---- */

/* FUNCTION: HGSHELL 0x1011a58c: an engine's structure: its power, above 950 only a fifth of the rest counted (in
 * steps of 50) */
static int Engine_Structure(uint32_t word)
{
    int power = Part_EnginePower(word);

    if (power <= 0x3b6)
        return power;
    return (power - 0x3b6) / 0x32 * 10 + 0x3b6;
}

/* FUNCTION: HGSHELL 0x1011a5c9: an engine's top speed: the square root of its power (ftol) and its level's (+0x1c) */
static int Engine_MaxSpeed(uint32_t word)
{
    int root = Ftol(std::sqrt((double)Part_EnginePower(word)));

    return root + Level(g_shellLevelMaxSpeed, Part_EngineLevel(word));
}

/* FUNCTION: HGSHELL 0x1011a614: an engine's speed: the type's (+0xa6) and its level's (+0x20) */
static int Engine_Speed(int type, uint32_t word)
{
    return PartField(g_shellPartAmmoKind, type) + Level(g_shellLevelSpeed, Part_EngineLevel(word));
}

/* FUNCTION: HGSHELL 0x1011a644: an engine's strength: 0 under a power of 600, 1 under 750, 2 under 950, else 3 */
static int Engine_Strength(uint32_t word)
{
    int power = Part_EnginePower(word);

    if (power < 600)
        return 0;
    if (power < 0x2ee)
        return 1;
    if (power < 0x3b6)
        return 2;
    return 3;
}

/* FUNCTION: HGSHELL 0x1011a708: an engine's weight: the type's (0x101ef470) and its level's (0x101f0a78) */
static int Engine_Weight(int type, uint32_t word)
{
    return PartField(g_shellPartWeight, type) + Level(g_shellLevelWeight, Part_EngineLevel(word));
}

/* FUNCTION: HGSHELL 0x1011a730: an engine's load: the type's (+0x8a) and its level's (0x101f0a7c) */
static int Engine_Load(int type, uint32_t word)
{
    return PartField(g_shellPartLoad, type) + Level(g_shellLevelLoad, Part_EngineLevel(word));
}

/* ---- class 2 parts ---- */

/* FUNCTION: HGSHELL 0x1011a81b: a class 2 part's structure: the type's (+0x92) and its five levels' (+0xc) as a
 * float, times each level's factor (+0x10) in turn (x87 there, as Body_Structure), ftol */
static int Class2_Structure(int type, uint32_t word)
{
    int sum = PartField(g_shellPartStructure, type) + Level(g_shellLevelStructure, Class2LevelA(word)) +
              Level(g_shellLevelStructure, Class2LevelB(word)) + Level(g_shellLevelStructure, Class2LevelC(word)) +
              Level(g_shellLevelStructure, Class2LevelD(word)) + Level(g_shellLevelStructure, Class2LevelE(word));
    float value = (float)sum;

    value = value * LevelFactor(Class2LevelA(word));
    value = value * LevelFactor(Class2LevelB(word));
    value = value * LevelFactor(Class2LevelC(word));
    value = value * LevelFactor(Class2LevelD(word));
    return Ftol((double)value * (double)LevelFactor(Class2LevelE(word)));
}

/* FUNCTION: HGSHELL 0x1011a94f: a class 2 part's strength: the type's (+0x96) and its five levels' (+0x14) */
static int Class2_Strength(int type, uint32_t word)
{
    return PartField(g_shellPartStrength, type) + Level(g_shellLevelStrength, Class2LevelA(word)) +
           Level(g_shellLevelStrength, Class2LevelB(word)) + Level(g_shellLevelStrength, Class2LevelC(word)) +
           Level(g_shellLevelStrength, Class2LevelD(word)) + Level(g_shellLevelStrength, Class2LevelE(word));
}

/* FUNCTION: HGSHELL 0x1011a9df: a class 2 part's weight: the type's (0x101ef470) and its five levels' (0x101f0a78) */
static int Class2_Weight(int type, uint32_t word)
{
    return PartField(g_shellPartWeight, type) + Level(g_shellLevelWeight, Class2LevelA(word)) +
           Level(g_shellLevelWeight, Class2LevelB(word)) + Level(g_shellLevelWeight, Class2LevelC(word)) +
           Level(g_shellLevelWeight, Class2LevelD(word)) + Level(g_shellLevelWeight, Class2LevelE(word));
}

/* FUNCTION: HGSHELL 0x1011aa53: a class 2 part's load: the type's (+0x8a) and its five levels' (0x101f0a7c) */
static int Class2_Load(int type, uint32_t word)
{
    return PartField(g_shellPartLoad, type) + Level(g_shellLevelLoad, Class2LevelA(word)) +
           Level(g_shellLevelLoad, Class2LevelB(word)) + Level(g_shellLevelLoad, Class2LevelC(word)) +
           Level(g_shellLevelLoad, Class2LevelD(word)) + Level(g_shellLevelLoad, Class2LevelE(word));
}

/* ---- class 3 parts ---- */

/* FUNCTION: HGSHELL 0x1011ab8a: a class 3 part's structure (as Class2_Structure with the class 3 levels; x87 there) */
static int Class3_Structure(int type, uint32_t word)
{
    int sum = PartField(g_shellPartStructure, type) + Level(g_shellLevelStructure, Class3LevelA(word)) +
              Level(g_shellLevelStructure, Class3LevelB(word)) + Level(g_shellLevelStructure, Class3LevelC(word)) +
              Level(g_shellLevelStructure, Class3LevelD(word)) + Level(g_shellLevelStructure, Class3LevelE(word));
    float value = (float)sum;

    value = value * LevelFactor(Class3LevelA(word));
    value = value * LevelFactor(Class3LevelB(word));
    value = value * LevelFactor(Class3LevelC(word));
    value = value * LevelFactor(Class3LevelD(word));
    return Ftol((double)value * (double)LevelFactor(Class3LevelE(word)));
}

/* FUNCTION: HGSHELL 0x1011acbe: a class 3 part's top speed: the type's (+0xa2) and its five levels' (+0x1c) */
static int Class3_MaxSpeed(int type, uint32_t word)
{
    return PartField(g_shellPartMaxSpeed, type) + Level(g_shellLevelMaxSpeed, Class3LevelA(word)) +
           Level(g_shellLevelMaxSpeed, Class3LevelB(word)) + Level(g_shellLevelMaxSpeed, Class3LevelC(word)) +
           Level(g_shellLevelMaxSpeed, Class3LevelD(word)) + Level(g_shellLevelMaxSpeed, Class3LevelE(word));
}

/* FUNCTION: HGSHELL 0x1011ad4e: a class 3 part's speed: the type's (+0xa6) and its five levels' (+0x20) */
static int Class3_Speed(int type, uint32_t word)
{
    return PartField(g_shellPartAmmoKind, type) + Level(g_shellLevelSpeed, Class3LevelA(word)) +
           Level(g_shellLevelSpeed, Class3LevelB(word)) + Level(g_shellLevelSpeed, Class3LevelC(word)) +
           Level(g_shellLevelSpeed, Class3LevelD(word)) + Level(g_shellLevelSpeed, Class3LevelE(word));
}

/* FUNCTION: HGSHELL 0x1011adde: a class 3 part's weight: the type's (0x101ef470) and its five levels' (0x101f0a78) */
static int Class3_Weight(int type, uint32_t word)
{
    return PartField(g_shellPartWeight, type) + Level(g_shellLevelWeight, Class3LevelA(word)) +
           Level(g_shellLevelWeight, Class3LevelB(word)) + Level(g_shellLevelWeight, Class3LevelC(word)) +
           Level(g_shellLevelWeight, Class3LevelD(word)) + Level(g_shellLevelWeight, Class3LevelE(word));
}

/* FUNCTION: HGSHELL 0x1011ae52: a class 3 part's load: the type's (+0x8a) and its five levels' (0x101f0a7c) */
static int Class3_Load(int type, uint32_t word)
{
    return PartField(g_shellPartLoad, type) + Level(g_shellLevelLoad, Class3LevelA(word)) +
           Level(g_shellLevelLoad, Class3LevelB(word)) + Level(g_shellLevelLoad, Class3LevelC(word)) +
           Level(g_shellLevelLoad, Class3LevelD(word)) + Level(g_shellLevelLoad, Class3LevelE(word));
}

/* ---- systems (class 4) ---- */

/* FUNCTION: HGSHELL 0x1011b040: a system's structure: the type's (+0x92) */
static int System_Structure(int type)
{
    return PartField(g_shellPartStructure, type);
}

/* FUNCTION: HGSHELL 0x1011b054: a system's sensors: the type's (+0x9e), 1 more for bit 1, 1 for bit 2, 2 for bit 4,
 * 1 for bit 8 and 3 for bit 0x400 (the other bit reads, 0x1011afc1 .. 0x1011b007 and 0x1011b02d, are not counted) */
static int System_Sensors(int type, uint32_t word)
{
    int sensors = PartField(g_shellPartPower, type);

    if ((word & 1) != 0)
        sensors += 1;
    if ((word & 2) != 0)
        sensors += 1;
    if ((word & 4) != 0)
        sensors += 2;
    if ((word & 8) != 0)
        sensors += 1;
    if ((word & 0x400) != 0)
        sensors += 3;
    return sensors;
}

/* FUNCTION: HGSHELL 0x1011b2f6: a system's weight: the type's (0x101ef470) and each bit's (0x1011af7d .. 0x1011b02d) */
static int System_Weight(int type, uint32_t word)
{
    int weight = PartField(g_shellPartWeight, type);

    if ((word & 1) != 0)
        weight += 0x32;
    if ((word & 2) != 0)
        weight += 0x32;
    if ((word & 4) != 0)
        weight += 300;
    if ((word & 8) != 0)
        weight += 0x32;
    if ((word & 0x10) != 0)
        weight += 10;
    if ((word & 0x20) != 0)
        weight += 0x14;
    if ((word & 0x40) != 0)
        weight += 0x32;
    if ((word & 0x80) != 0)
        weight += 200;
    if ((word & 0x200) != 0)
        weight += 400;
    if ((word & 0x400) != 0)
        weight += 300;
    if ((word & 0x800) != 0)
        weight += 0x14;
    return weight;
}

/* ---- weapons ---- */

/* FUNCTION: HGSHELL 0x1011b472: a weapon's salvo by its ammunition kind (+0xa6): 0xf .. 0x12 4, 0x13 .. 0x15 3,
 * 0x16 / 0x17 6, 0x18 1, 0x19 2, 0x1a 3, else 1 */
static int Weapon_Salvo(int type)
{
    switch (PartField(g_shellPartAmmoKind, type)) {
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
        return 4;
    case 0x13:
    case 0x14:
    case 0x15:
        return 3;
    case 0x16:
    case 0x17:
        return 6;
    case 0x18:
        return 1;
    case 0x19:
        return 2;
    case 0x1a:
        return 3;
    default:
        return 1;
    }
}

/* FUNCTION: HGSHELL 0x1011b531: a weapon's weight: the type's (+0x86) */
static int Weapon_Weight(int type)
{
    return PartField(g_shellPartWeaponWeight, type);
}

/* ---- the load's effects ---- */

/* FUNCTION: HGSHELL 0x10119eed: the factor a part's structure is shown with, by weight / maxLoad: above 1.26 0.25,
 * above 1.2 0.5, above 1.15 0.6, above 1.1 0.75, else 1 (the first test on the unrounded ratio, the others on it
 * stored as a float: x87 there) */
static float Load_StructureFactor(int weight, int maxLoad)
{
    double ratio = (double)weight / (double)maxLoad;
    float stored = (float)ratio;

    if (!NotAbove(ratio, g_limitOverload))
        return 0.25f;
    if (!NotAbove(stored, 1.2))
        return 0.5f;
    if (!NotAbove(stored, 1.15))
        return 0.6f;
    if (!NotAbove(stored, 1.1))
        return 0.75f;
    return 1.0f;
}

/* FUNCTION: HGSHELL 0x10119f6d: the gear's speed moved by its load: by weight / maxLoad (as a float) above 1.26 the
 * speed becomes 1, above 1.15 5 less, above 1.1 3, above 1.05 2, above 1 1; then by amount / base (the last body
 * part's amount against its type's, the first test unrounded) equal 3 less, from 0.9 2, from 0.75 1 */
static void Load_AdjustSpeed(int *speed, int amount, int base, int weight, int maxLoad)
{
    int change = 0;
    bool overloaded = false;
    float ratio = (float)((double)weight / (double)maxLoad);
    double share;
    float shareStored;

    if (!NotAbove(ratio, g_limitOverload))
        overloaded = true;
    else if (!NotAbove(ratio, 1.2))
        change = -5;
    else if (!NotAbove(ratio, 1.15))
        change = -5;
    else if (!NotAbove(ratio, 1.1))
        change = -3;
    else if (!NotAbove(ratio, 1.05))
        change = -2;
    else if (!NotAbove(ratio, g_limitOne))
        change = -1;
    share = (double)amount / (double)base;
    shareStored = (float)share;
    if (EqualTo(share, 1.0))
        change -= 3;
    else if (!Below(shareStored, 0.9))
        change -= 2;
    else if (!Below(shareStored, 0.75))
        change -= 1;
    if (overloaded)
        *speed = 1;
    else
        *speed += change;
}

/* FUNCTION: HGSHELL 0x1011a099: the gear's top speed change by weight / maxLoad: above 1.26 -8, above 1.2 -6, above
 * 1.15 -5, above 1.1 -4, above 1.05 -3, above 1 -2, else 0 (the first test unrounded, the others on the float) */
static int Load_MaxSpeedChange(int weight, int maxLoad)
{
    double ratio = (double)weight / (double)maxLoad;
    float stored = (float)ratio;

    if (!NotAbove(ratio, g_limitOverload))
        return -8;
    if (!NotAbove(stored, 1.2))
        return -6;
    if (!NotAbove(stored, 1.15))
        return -5;
    if (!NotAbove(stored, 1.1))
        return -4;
    if (!NotAbove(stored, 1.05))
        return -3;
    if (!NotAbove(stored, g_limitOne))
        return -2;
    return 0;
}

/* ---------------------------------------------------------------- the whole gear */

/*
 * FUNCTION: HGSHELL 0x100a752f: the gear's weight: the armorMaterial's weight once, each part's weight by its class
 * (the chassis 7 and 0xf with their fixed parts' and 570 / 640 more armour), then the parts' amounts times the
 * structureMaterial's weight; 0 for an empty list
 */
int EditorStats_Weight(ShellList *records, int armorMaterial, int structureMaterial)
{
    int weight = 0;
    int amounts;

    if (records->First() == 0)
        return 0;
    weight = Level(g_shellMaterialWeight, armorMaterial);
    amounts = 0;
    do {
        const ShellPartRec *rec = Rec(records);
        int type = RecType(rec);
        uint32_t word = RecWord(rec);

        amounts += RecAmount(rec);
        switch (Gdf_PartClass(type)) {
        case 0:
            weight += Body_Weight(type, word);
            if (type == 7) {
                int a = Engine_Weight(0x17, Part_NewWord(0x17));
                int b = Class2_Weight(0x37, Part_NewWord(0x37));
                int c = Class3_Weight(0x47, Part_NewWord(0x47));
                int d = System_Weight(0x27, Part_NewWord(0x27));

                weight += a + b + c + d;
                amounts += 0x23a;
            } else if (type == 0xf) {
                int a = Engine_Weight(0x1f, Part_NewWord(0x1f));
                int b = Class2_Weight(0x3f, Part_NewWord(0x3f));
                int c = Class3_Weight(0x4f, Part_NewWord(0x4f));
                int d = System_Weight(0x2f, Part_NewWord(0x2f));

                weight += a + b + c + d;
                amounts += 0x280;
            }
            break;
        case 1:
            weight += Engine_Weight(type, word);
            break;
        case 2:
            weight += Class2_Weight(type, word);
            break;
        case 3:
            weight += Class3_Weight(type, word);
            break;
        case 4:
            weight += System_Weight(type, word);
            break;
        default:
            weight += Weapon_Weight(type);
            break;
        }
    } while (records->Next() != 0);
    return weight + amounts * Level(g_shellMaterialWeight, structureMaterial);
}

/* FUNCTION: HGSHELL 0x100a7802: the gear's load: each part's by its class 0 .. 3 (the chassis 7 and 0xf with their
 * fixed parts') */
int EditorStats_MaxLoad(ShellList *records)
{
    int load = 0;

    for (int more = records->First(); more != 0; more = records->Next()) {
        const ShellPartRec *rec = Rec(records);
        int type = RecType(rec);
        uint32_t word = RecWord(rec);

        switch (Gdf_PartClass(type)) {
        case 0:
            load += Body_Load(type, word);
            if (type == 7) {
                int a = Engine_Load(0x17, Part_NewWord(0x17));
                int b = Class2_Load(0x37, Part_NewWord(0x37));
                int c = Class3_Load(0x47, Part_NewWord(0x47));

                load += a + b + c;
            } else if (type == 0xf) {
                int a = Engine_Load(0x1f, Part_NewWord(0x1f));
                int b = Class2_Load(0x3f, Part_NewWord(0x3f));
                int c = Class3_Load(0x4f, Part_NewWord(0x4f));

                load += a + b + c;
            }
            break;
        case 1:
            load += Engine_Load(type, word);
            break;
        case 2:
            load += Class2_Load(type, word);
            break;
        case 3:
            load += Class3_Load(type, word);
            break;
        default:
            break;
        }
    }
    return load;
}

/* FUNCTION: HGSHELL 0x100a881e: the gear's strength: each part's of classes 0, 1 and 2 */
int EditorStats_Strength(ShellList *records)
{
    int strength = 0;

    for (int more = records->First(); more != 0; more = records->Next()) {
        const ShellPartRec *rec = Rec(records);
        int type = RecType(rec);
        uint32_t word = RecWord(rec);
        int partClass = Gdf_PartClass(type);

        if (partClass == 0)
            strength += Body_Strength(type, word);
        else if (partClass == 1)
            strength += Engine_Strength(word);
        else if (partClass == 2)
            strength += Class2_Strength(type, word);
    }
    return strength;
}

/* FUNCTION: HGSHELL 0x100a88e4: the gear's stealth: each part's of classes 0, 1 and 4 (the debriefing's ratings,
 * gear.h) */
int EditorStats_Stealth(ShellList *records)
{
    int stealth = 0;

    for (int more = records->First(); more != 0; more = records->Next()) {
        const ShellPartRec *rec = Rec(records);
        int type = RecType(rec);
        uint32_t word = RecWord(rec);
        int partClass = Gdf_PartClass(type);

        if (partClass == 0)
            stealth += Gdf_BodyRating(type, word, RecAmount(rec));
        else if (partClass == 1)
            stealth += Gdf_EngineRating(word);
        else if (partClass == 4)
            stealth += Gdf_SystemRating(type, word);
    }
    return stealth;
}

/* FUNCTION: HGSHELL 0x100a89b2: the gear's sensors: each system's (kind 2, +0x6c) */
int EditorStats_Sensors(ShellList *records)
{
    int sensors = 0;

    for (int more = records->First(); more != 0; more = records->Next()) {
        const ShellPartRec *rec = Rec(records);
        int type = RecType(rec);

        if (type >= 0 && type < SHELL_PART_TYPES && g_shellPartTypes[type].kind == 2)
            sensors += System_Sensors(type, RecWord(rec));
    }
    return sensors;
}

/*
 * FUNCTION: HGSHELL 0x100a73a0: the gear's speed: each part's of classes 0, 1 and 3 (the chassis 7 and 0xf with their
 * fixed engine's and class 3 part's), then moved by the load (0x10119f6d) with the last body part's amount and its
 * type's base amount (+0x8e); 0 for an empty list. The two start at 0 (see the top).
 */
int EditorStats_Speed(ShellList *records, int weight, int maxLoad)
{
    int speed = 0;
    int amount = 0;
    int base = 0;

    if (records->First() == 0)
        return 0;
    do {
        const ShellPartRec *rec = Rec(records);
        int type = RecType(rec);
        uint32_t word = RecWord(rec);
        int partClass = Gdf_PartClass(type);

        if (partClass == 0) {
            speed += Body_Speed(type, word);
            amount = RecAmount(rec);
            base = PartField(g_shellPartRatingBase, type);
            if (type == 7) {
                speed += Engine_Speed(0x17, Part_NewWord(0x17));
                speed += Class3_Speed(0x47, Part_NewWord(0x47));
            } else if (type == 0xf) {
                speed += Engine_Speed(0x1f, Part_NewWord(0x1f));
                speed += Class3_Speed(0x4f, Part_NewWord(0x4f));
            }
        } else if (partClass == 1) {
            speed += Engine_Speed(type, word);
        } else if (partClass == 3) {
            speed += Class3_Speed(type, word);
        }
    } while (records->Next() != 0);
    Load_AdjustSpeed(&speed, amount, base, weight, maxLoad);
    return speed;
}

/*
 * FUNCTION: HGSHELL 0x100a8a2f: the gear's top speed: each part's of classes 0, 1 and 3 (the chassis 7 and 0xf with
 * their fixed engine's and class 3 part's), moved by the load (0x1011a099); 0 without an engine (class 1, or the
 * chassis 7 / 0xf) or for an empty list
 */
int EditorStats_MaxSpeed(ShellList *records, int weight, int maxLoad)
{
    int speed = 0;
    bool engine = false;

    if (records->First() == 0)
        return 0;
    do {
        const ShellPartRec *rec = Rec(records);
        int type = RecType(rec);
        uint32_t word = RecWord(rec);
        int partClass = Gdf_PartClass(type);

        if (partClass == 0) {
            speed += Body_MaxSpeed(type, word);
            if (type == 7) {
                int a = Engine_MaxSpeed(Part_NewWord(0x17));
                int b = Class3_MaxSpeed(0x47, Part_NewWord(0x47));

                speed += a + b;
                engine = true;
            } else if (type == 0xf) {
                int a = Engine_MaxSpeed(Part_NewWord(0x1f));
                int b = Class3_MaxSpeed(0x4f, Part_NewWord(0x4f));

                speed += a + b;
                engine = true;
            }
        } else if (partClass == 1) {
            speed += Engine_MaxSpeed(word);
            engine = true;
        } else if (partClass == 3) {
            speed += Class3_MaxSpeed(type, word);
        }
    } while (records->Next() != 0);
    speed += Load_MaxSpeedChange(weight, maxLoad);
    if (!engine)
        speed = 0;
    return speed;
}

/* FUNCTION: HGSHELL 0x100a7b0a (no part picked, 0x100a7d91 .. 0x100a7e7d): the whole gear's statistics text */
HgString EditorStats_GearText(ShellList *records, int structureMaterial, int armorMaterial)
{
    int weight = EditorStats_Weight(records, armorMaterial, structureMaterial);
    int maxLoad = EditorStats_MaxLoad(records);
    int strength = EditorStats_Strength(records);
    int stealth = EditorStats_Stealth(records);
    int sensors = EditorStats_Sensors(records);
    int speed = EditorStats_Speed(records, weight, maxLoad);
    int maxSpeed = EditorStats_MaxSpeed(records, weight, maxLoad);

    if (maxSpeed > speed)
        maxSpeed = speed;
    return Shell_EditorGearText(strength, maxSpeed, speed, sensors, stealth, weight, maxLoad);
}

/*
 * FUNCTION: HGSHELL 0x100a7b0a (a part picked, 0x100a7ebe .. 0x100a8716): the picked part's statistics text: the
 * gear's weight and load give the structure's factor (0x10119eed); the part's weight adds its amount times the
 * structureMaterial's weight (a body part also the armorMaterial's once); its structure is scaled by the factor
 * (ftol of the int times the float: x87 there); a weapon's ammunition type is its word's low half 0x2f (the type's
 * own, +0x9e), 0x30 .. 0x32 (1 .. 3), else 0
 */
HgString EditorStats_PartText(ShellList *records, int structureMaterial, int armorMaterial, int type, uint32_t word,
                              int amount)
{
    int weight = EditorStats_Weight(records, armorMaterial, structureMaterial);
    int maxLoad = EditorStats_MaxLoad(records);
    float factor = Load_StructureFactor(weight, maxLoad);
    int materialWeight = Level(g_shellMaterialWeight, structureMaterial);

    switch (Gdf_PartClass(type)) {
    case 0: {
        int load = Body_Weight(type, word) + materialWeight * amount + Level(g_shellMaterialWeight, armorMaterial);
        int partLoad = Body_Load(type, word);
        int stealth = Gdf_BodyRating(type, word, amount);
        int structure = Ftol((double)Body_Structure(type, word) * (double)factor);
        int speed = Body_Speed(type, word);
        int maxSpeed = Body_MaxSpeed(type, word);
        int strength = Body_Strength(type, word);

        /* 1.2's order: the top speed (0x1011a3e9) in the formatter's second place, the speed (0x1011a449) in its
           third */
        return Shell_EditorPartText0(strength, maxSpeed, speed, amount, structure, stealth, load, partLoad);
    }
    case 1: {
        int load = Engine_Weight(type, word) + materialWeight * amount;
        int stealth = Gdf_EngineRating(word);
        int structure = Ftol((double)Engine_Structure(word) * (double)factor);
        int speed = Engine_MaxSpeed(word);

        return Shell_EditorPartText1(speed, amount, structure, stealth, load);
    }
    case 2: {
        int load = Class2_Weight(type, word) + materialWeight * amount;
        int partLoad = Class2_Load(type, word);
        int structure = Ftol((double)Class2_Structure(type, word) * (double)factor);
        int strength = Class2_Strength(type, word);

        return Shell_EditorPartText2(strength, amount, structure, load, partLoad);
    }
    case 3: {
        int load = Class3_Weight(type, word) + materialWeight * amount;
        int partLoad = Class3_Load(type, word);
        int rating = PartField(g_shellPartRating, type);
        int structure = Ftol((double)Class3_Structure(type, word) * (double)factor);
        int speed = Class3_MaxSpeed(type, word);

        return Shell_EditorPartText3(speed, amount, structure, rating, load, partLoad);
    }
    case 4: {
        int load = System_Weight(type, word) + materialWeight * amount;
        int stealth = Gdf_SystemRating(type, word);
        int sensors = System_Sensors(type, word);
        int structure = Ftol((double)PartField(g_shellPartStructure, type) * (double)factor);

        return Shell_EditorPartText4(amount, structure, sensors, stealth, load);
    }
    default: {
        int ammoType;
        int load;

        switch (Part_WordLow(word)) {
        case 0x2f:
            ammoType = PartField(g_shellPartPower, type);
            break;
        case 0x30:
            ammoType = 1;
            break;
        case 0x31:
            ammoType = 2;
            break;
        case 0x32:
            ammoType = 3;
            break;
        default:
            ammoType = 0;
            break;
        }
        load = Weapon_Weight(type) + materialWeight * amount;
        return Shell_EditorWeaponText(PartField(g_shellPartRating, type), PartField(g_shellPartStrength, type),
                                      PartField(g_shellPartMaxSpeed, type), load, Weapon_Salvo(type), ammoType);
    }
    }
}

/* ---------------------------------------------------------------- the parts list */

/* 0x1018c0e5: an English text through the text table */
static HgString Translated(const char *english)
{
    return HgString(Text_Lookup(g_shellText, english), g_shellLanguage);
}

/* 0x10254f90: "\n" (made at start) */
static const HgString g_textLineFeed('\n');

/*
 * FUNCTION: HGSHELL 0x100f267f: a part type added to the parts list when it is offered there (+0x64) and the priority
 * reaches its own (0x101eec48): its long name through the text table and "\n", then by its kind (+0x6c) the
 * statistics of a new part of the type (0x10119e00; its base amount, +0x8e, as the amount, a body part's weight with
 * material 3's once), then the entry on the kind's page with its model and model place
 */
void Editor_AddPartType(HGApp *app, ShellPartsList *list, int priority, int type)
{
    HgString text;
    uint32_t word;
    int base;
    int kind;

    if (PartField(g_shellPartListed, type) == 0)
        return;
    if (priority < g_shellPartPriority[type])
        return;
    text = Translated(g_shellPartLongNames[type]) + g_textLineFeed;
    word = Part_NewWord(type);
    base = g_shellPartRatingBase[type];
    kind = g_shellPartTypes[type].kind;
    switch (kind) {
    case 0: {
        int partLoad = Body_Load(type, word);
        int load = Body_Weight(type, word) + base + g_shellMaterialWeight[Part_DefaultMaterial()];
        int stealth = Gdf_BodyRating(type, word, base);
        int structure = Body_Structure(type, word);
        int speed = Body_Speed(type, word);
        int maxSpeed = Body_MaxSpeed(type, word);
        int strength = Body_Strength(type, word);

        text += Shell_EditorListText0(strength, maxSpeed, speed, base, structure, stealth, load, partLoad);
        break;
    }
    case 1: {
        int load = Engine_Weight(type, word) + base;
        int stealth = Gdf_EngineRating(word);
        int structure = Engine_Structure(word);
        int speed = Engine_MaxSpeed(word);

        text += Shell_EditorListText1(speed, base, structure, stealth, g_shellPartPower[type], load);
        break;
    }
    case 2: {
        int load = System_Weight(type, word) + base;
        int stealth = Gdf_SystemRating(type, word);
        int sensors = System_Sensors(type, word);
        int structure = System_Structure(type);

        text += Shell_EditorListText4(base, structure, sensors, stealth, load);
        break;
    }
    case 3: {
        int partLoad = Class2_Load(type, word);
        int load = Class2_Weight(type, word) + base;
        int structure = Class2_Structure(type, word);
        int strength = Class2_Strength(type, word);

        text += Shell_EditorListText2(strength, base, structure, load, partLoad);
        break;
    }
    case 4: {
        int partLoad = Class3_Load(type, word);
        int load = Class3_Weight(type, word) + base;
        int structure = Class3_Structure(type, word);
        int speed = Class3_MaxSpeed(type, word);

        text += Shell_EditorListText3(speed, base, structure, g_shellPartRating[type], load, partLoad);
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10: {
        int salvo = Weapon_Salvo(type);
        int load = Weapon_Weight(type) + base;

        text += Shell_EditorListWeaponText(g_shellPartRating[type], g_shellPartStrength[type],
                                           g_shellPartMaxSpeed[type], load, salvo, g_shellPartPower[type]);
        break;
    }
    default:
        break;
    }
    list->AddPart(&text, app->PartModel(type), kind, g_shellPartPlace[type][0], g_shellPartPlace[type][1],
                  g_shellPartPlace[type][2], type);
}

/* the basic parts of each side, in 1.2's order (0x100f4562) */
static const int g_basicParts0[36] = {
    8, 0x18, 0x28, 0x38, 0x48, 9, 0x19, 0x29, 0x39, 0x49, 10, 0x1a, 0x2a, 0x3a, 0x4a, 0xb, 0x1b, 0x2b,
    0x3b, 0x4b, 0xc, 0x1c, 0x2c, 0x3c, 0x4c, 0xd, 0x1d, 0x2d, 0x3d, 0x4d, 0xe, 0x1e, 0x2e, 0x3e, 0x4e, 0xf,
};
static const int g_basicParts1[36] = {
    0, 0x10, 0x20, 0x30, 0x40, 1, 0x11, 0x21, 0x31, 0x41, 2, 0x12, 0x22, 0x32, 0x42, 3, 0x13, 0x23,
    0x33, 0x43, 4, 0x14, 0x24, 0x34, 0x44, 5, 0x15, 0x25, 0x35, 0x45, 6, 0x16, 0x26, 0x36, 0x46, 7,
};

/* FUNCTION: HGSHELL 0x100f4562: the chosen pilot's side's basic parts (side 0 the types 8 .. 0xf with their engine,
 * class 4, class 2 and class 3 parts; side 1 the types 0 .. 7 with theirs) at the pilot's combat priority (0x1011238e
 * with 0); other sides add nothing */
void Editor_AddBasicParts(HGApp *app, ShellPartsList *list)
{
    ShellPilot *pilot = app->Pilot();
    int priority;
    int side;

    if (pilot == nullptr)    /* 1.2 read through the null pilot */
        return;
    priority = pilot->CombatPriority(0);
    side = pilot->Faction();
    if (side == 0) {
        for (int type : g_basicParts0)
            Editor_AddPartType(app, list, priority, type);
    } else if (side == 1) {
        for (int type : g_basicParts1)
            Editor_AddPartType(app, list, priority, type);
    }
}
