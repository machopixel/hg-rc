/*
 * The gear editor's statistics texts (HGSHELL 1.2, 0x1016c0cc .. 0x10172a23); see editor_texts.h.
 * 1.2 builds each text as one chain of HgString::operator+ (0x1002554d); the port keeps the chain in the same order.
 */
#include "editor_texts.h"
#include "texts.h"

/* 0x10258a18: "\n" (made at start, 0x1016bc45) */
static const HgString g_textNewLine('\n');
/* 0x10258a58: "+" (made at start, 0x1016b94f) */
static const HgString g_textPlus('+');
/* 0x10258888: ": " (made at start with the language then (0), 0x1016c03b) */
static const HgString g_textColon(": ", 0);

/* 0x102588a8: the 6 ammunition types' names (texts.h) */
static const HgString *const g_ammoTypeNames[6] = {
    &g_textStandard, &g_textAT, &g_textHE, &g_textAPDS, &g_textEnergy, &g_textParticle,
};

/* the speed line's number of 0x10170721 / 0x1016f7f9: "+" before a speed above 0 */
static HgString SpeedNumber(int speed)
{
    HgString text;

    if (speed > 0)
        text = g_textPlus + HgString::Number(speed * 6);
    else
        text = HgString::Number(speed * 6);
    return text;
}

/* FUNCTION: HGSHELL 0x1016c0cc : the whole gear's statistics (speed, 1.2's third argument, is not shown) */
HgString Shell_EditorGearText(int strength, int maxSpeed, int speed, int sensors, int stealth, int load, int maxLoad)
{
    (void)speed;
    return g_textNewLine + g_textNewLine + g_textStrength + g_textColon + HgString::Number(strength) +
           g_textNewLine + g_textMaxSpeed + g_textColon + HgString::Number(maxSpeed * 6) + g_textKPH +
           g_textNewLine + g_textSensors + g_textColon + HgString::Number(sensors) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x1016d114 : the statistics of a part of kind 0 */
HgString Shell_EditorPartText0(int strength, int speed, int maxSpeed, int armor, int structure, int stealth, int load,
                               int maxLoad)
{
    return g_textStrength + g_textColon + HgString::Number(strength) +
           g_textNewLine + g_textMaxSpeed + g_textColon + HgString::Number(maxSpeed * 6) + g_textKPH +
           g_textNewLine + g_textSpeed + g_textColon + HgString::Number(speed * 6) + g_textKPH +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStruct + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x10170721 : the statistics of a part of kind 1 */
HgString Shell_EditorPartText1(int speed, int armor, int structure, int stealth, int load)
{
    HgString speedText = SpeedNumber(speed);

    return g_textSpeed + g_textColon + speedText + g_textKPH +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStructure + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load);
}

/* FUNCTION: HGSHELL 0x1016eaaf : the statistics of a part of kind 2 */
HgString Shell_EditorPartText2(int strength, int armor, int structure, int load, int maxLoad)
{
    return g_textNewLine + g_textNewLine + g_textNewLine + g_textStrength + g_textColon + HgString::Number(strength) +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStructure + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x1016f7f9 : the statistics of a part of kind 3 */
HgString Shell_EditorPartText3(int speed, int armor, int structure, int stealth, int load, int maxLoad)
{
    HgString speedText = SpeedNumber(speed);

    return g_textNewLine + g_textNewLine + g_textSpeed + g_textColon + speedText + g_textKPH +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStructure + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x1016df7f : the statistics of a part of kind 4 */
HgString Shell_EditorPartText4(int armor, int structure, int sensors, int stealth, int load)
{
    return g_textNewLine + g_textNewLine + g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStructure + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textSensors + g_textColon + HgString::Number(sensors) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load);
}

/* FUNCTION: HGSHELL 0x10171388 : the statistics of a part of the other kinds (the weapons); 1.2 read the ammunition
 * type's name outside its 6 names for any other ammoType, the port shows an empty name there */
HgString Shell_EditorWeaponText(int range, int power, int ammo, int load, int salvo, int ammoType)
{
    static const HgString none;
    const HgString &typeName = (ammoType >= 0 && ammoType < 6) ? *g_ammoTypeNames[ammoType] : none;

    return g_textNewLine + g_textRange + g_textColon + HgString::Number(range) +
           g_textNewLine + g_textPower + g_textColon + HgString::Number(power) +
           g_textNewLine + g_textAmmo + g_textColon + HgString::Number(ammo) +
           g_textNewLine + g_textSalvo + g_textColon + HgString::Number(salvo) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textClip + g_textColon + typeName;
}

/* FUNCTION: HGSHELL 0x1016c7e7 : a part type's statistics in the parts list, kind 0 */
HgString Shell_EditorListText0(int strength, int speed, int maxSpeed, int armor, int structure, int stealth, int load,
                               int maxLoad)
{
    return g_textStrength + g_textColon + HgString::Number(strength) +
           g_textNewLine + g_textMaxSpeed + g_textColon + HgString::Number(maxSpeed * 6) + g_textKPH +
           g_textNewLine + g_textSpeed + g_textColon + HgString::Number(speed * 6) + g_textKPH +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStruct + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x1016ffc9 : a part type's statistics in the parts list, kind 1 (the engines) */
HgString Shell_EditorListText1(int speed, int armor, int structure, int stealth, int hp, int load)
{
    HgString speedText = SpeedNumber(speed);

    return g_textSpeed + g_textColon + speedText + g_textKPH +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStruct + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textHP + g_textColon + HgString::Number(hp) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load);
}

/* FUNCTION: HGSHELL 0x1016e571 : a part type's statistics in the parts list, kind 3 (class 2) */
HgString Shell_EditorListText2(int strength, int armor, int structure, int load, int maxLoad)
{
    return g_textStrength + g_textColon + HgString::Number(strength) +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStruct + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x1016f0a1 : a part type's statistics in the parts list, kind 4 (class 3) */
HgString Shell_EditorListText3(int speed, int armor, int structure, int stealth, int load, int maxLoad)
{
    HgString speedText = SpeedNumber(speed);

    return g_textSpeed + g_textColon + speedText + g_textKPH +
           g_textNewLine + g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStruct + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x1016da41 : a part type's statistics in the parts list, kind 2 (class 4) */
HgString Shell_EditorListText4(int armor, int structure, int sensors, int stealth, int load)
{
    return g_textArmor + g_textColon + HgString::Number(armor) +
           g_textNewLine + g_textStruct + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textSensors + g_textColon + HgString::Number(sensors) +
           g_textNewLine + g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load);
}

/* FUNCTION: HGSHELL 0x10170d53 : a part type's statistics in the parts list, kinds 5 .. 10 (the weapons); an
 * ammoType outside the 6 names shows an empty name, as in Shell_EditorWeaponText (1.2 read past them) */
HgString Shell_EditorListWeaponText(int range, int power, int ammo, int load, int salvo, int ammoType)
{
    static const HgString none;
    const HgString &typeName = (ammoType >= 0 && ammoType < 6) ? *g_ammoTypeNames[ammoType] : none;

    return g_textRange + g_textColon + HgString::Number(range) +
           g_textNewLine + g_textPower + g_textColon + HgString::Number(power) +
           g_textNewLine + g_textAmmo + g_textColon + HgString::Number(ammo) +
           g_textNewLine + g_textSalvo + g_textColon + HgString::Number(salvo) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textClip + g_textColon + typeName;
}

/* ---------------------------------------------------------------- the part popups' offered entries */

/* FUNCTION: HGSHELL 0x101719f9 : an entry of the body popup (0x34) */
HgString Shell_EditorUpgradeText0(int load, int maxLoad, int structure, int strength)
{
    return g_textStrength + g_textColon + HgString::Number(strength) +
           g_textNewLine + g_textStructure + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x10171e10 : an entry of the class 2 popup (0x35): the same chain as 0x101719f9 */
HgString Shell_EditorUpgradeText2(int load, int maxLoad, int structure, int strength)
{
    return g_textStrength + g_textColon + HgString::Number(strength) +
           g_textNewLine + g_textStructure + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x10172227 : an entry of the class 3 popup (0x38); the fifth argument is not read */
HgString Shell_EditorUpgradeText3(int load, int maxLoad, int structure, int speed, int unused)
{
    (void)unused;
    return g_textSpeed + g_textColon + SpeedNumber(speed) + g_textKPH +
           g_textNewLine + g_textStructure + g_textColon + HgString::Number(structure) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load) +
           g_textNewLine + g_textMaxLoad + g_textColon + HgString::Number(maxLoad);
}

/* FUNCTION: HGSHELL 0x10172732 : an entry of the system popup (0x37) */
HgString Shell_EditorUpgradeText4(int load, int stealth, int sensors)
{
    return g_textStealth + g_textColon + HgString::Number(stealth) +
           g_textNewLine + g_textSensors + g_textColon + HgString::Number(sensors) +
           g_textNewLine + g_textLoad + g_textColon + HgString::Number(load);
}
