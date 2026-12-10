/*
 * The gear editor's statistics texts (HGSHELL 1.2, 0x1016c0cc .. 0x101719f8): the lines the editor view's statistics
 * slot 0x54 (0x100a7b0a) shows in its text item, for the whole gear or for the part chosen (by the part's kind,
 * 0x1005c410). 1.2 returns each through a hidden out pointer; the port returns the HgString. Every line starts with a
 * new line ("\n"), the words come from texts.h (ShellText_InitGearStats), the numbers are HgString::Number of the
 * arguments; speeds are shown times 6 with " KPH".
 */
#ifndef HG_SHELL_EDITOR_TEXTS_H
#define HG_SHELL_EDITOR_TEXTS_H

#include "hgstring.h"

/* 0x1016c0cc: the whole gear: "\n\nStrength: strength\nMax Speed: maxSpeed*6 KPH\nSensors: ..\nStealth: ..\nLoad: ..
 * \nMax Load: ..". speed (1.2's third argument) is not shown. */
HgString Shell_EditorGearText(int strength, int maxSpeed, int speed, int sensors, int stealth, int load, int maxLoad);
/* 0x1016d114: a part of kind 0: "Strength: ..\nMax Speed: maxSpeed*6 KPH\nSpeed: speed*6 KPH\nArmor: ..\nStruct: ..
 * \nStealth: ..\nLoad: ..\nMax Load: .." (no new line first) */
HgString Shell_EditorPartText0(int strength, int speed, int maxSpeed, int armor, int structure, int stealth, int load,
                               int maxLoad);
/* 0x10170721: a part of kind 1: "Speed: [+]speed*6 KPH\nArmor: ..\nStructure: ..\nStealth: ..\nLoad: .." (a "+"
 * before a speed above 0; no new line first) */
HgString Shell_EditorPartText1(int speed, int armor, int structure, int stealth, int load);
/* 0x1016eaaf: a part of kind 2: "\n\n\nStrength: ..\nArmor: ..\nStructure: ..\nLoad: ..\nMax Load: .." */
HgString Shell_EditorPartText2(int strength, int armor, int structure, int load, int maxLoad);
/* 0x1016f7f9: a part of kind 3: "\n\nSpeed: [+]speed*6 KPH\nArmor: ..\nStructure: ..\nStealth: ..\nLoad: ..
 * \nMax Load: .." (a "+" before a speed above 0) */
HgString Shell_EditorPartText3(int speed, int armor, int structure, int stealth, int load, int maxLoad);
/* 0x1016df7f: a part of kind 4: "\n\n\nArmor: ..\nStructure: ..\nSensors: ..\nStealth: ..\nLoad: .." */
HgString Shell_EditorPartText4(int armor, int structure, int sensors, int stealth, int load);
/* 0x10171388: a part of the other kinds (the weapons): "\nRange: ..\nPower: ..\nAmmo: ..\nSalvo: ..\nLoad: ..
 * \nClip: <ammo type>"; ammoType 0 .. 5 picks Standard, AT, HE, APDS, Energy, Particle (0x102588a8) */
HgString Shell_EditorWeaponText(int range, int power, int ammo, int load, int salvo, int ammoType);

/* the parts list's texts (0x100f267f: each part type's line under its name, by its kind, from a new part's word);
   the same lines as above with "Struct" for the structure and no new lines first */
/* 0x1016c7e7: kind 0 (as 0x1016d114): "Strength: ..
Max Speed: maxSpeed*6 KPH
Speed: speed*6 KPH
Armor: ..
 * 
Struct: ..
Stealth: ..
Load: ..
Max Load: .." */
HgString Shell_EditorListText0(int strength, int speed, int maxSpeed, int armor, int structure, int stealth, int load,
                               int maxLoad);
/* 0x1016ffc9: kind 1 (engines): "Speed: [+]speed*6 KPH
Armor: ..
Struct: ..
Stealth: ..
HP: ..
Load: .." */
HgString Shell_EditorListText1(int speed, int armor, int structure, int stealth, int hp, int load);
/* 0x1016e571: kind 3 (class 2): "Strength: ..
Armor: ..
Struct: ..
Load: ..
Max Load: .." */
HgString Shell_EditorListText2(int strength, int armor, int structure, int load, int maxLoad);
/* 0x1016f0a1: kind 4 (class 3): "Speed: [+]speed*6 KPH
Armor: ..
Struct: ..
Stealth: ..
Load: ..
Max Load: .." */
HgString Shell_EditorListText3(int speed, int armor, int structure, int stealth, int load, int maxLoad);
/* 0x1016da41: kind 2 (class 4): "Armor: ..
Struct: ..
Sensors: ..
Stealth: ..
Load: .." */
HgString Shell_EditorListText4(int armor, int structure, int sensors, int stealth, int load);
/* 0x10170d53: kinds 5 .. 10 (the weapons): "Range: ..
Power: ..
Ammo: ..
Salvo: ..
Load: ..
Clip: <ammo type>" */
HgString Shell_EditorListWeaponText(int range, int power, int ammo, int load, int salvo, int ammoType);

/* ---- the part popups' offered entries (editor_popups.h; the arguments are an upgrade record's fields, gear.h) ---- */
/* 0x101719f9: the body popup (0x34): "Strength: strength
Structure: structure
Load: load
Max Load: maxLoad" */
HgString Shell_EditorUpgradeText0(int load, int maxLoad, int structure, int strength);
/* 0x10171e10: the class 2 popup (0x35): the same lines */
HgString Shell_EditorUpgradeText2(int load, int maxLoad, int structure, int strength);
/* 0x10172227: the class 3 popup (0x38): "Speed: [+]speed*6 KPH
Structure: ..
Load: ..
Max Load: .." (a "+"
 * before a speed above 0; 1.2's fifth argument, the record's +0x8c, is not shown) */
HgString Shell_EditorUpgradeText3(int load, int maxLoad, int structure, int speed, int unused);
/* 0x10172732: the system popup (0x37): "Stealth: stealth
Sensors: sensors
Load: load" */
HgString Shell_EditorUpgradeText4(int load, int stealth, int sensors);

#endif
