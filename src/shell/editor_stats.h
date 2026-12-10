/*
 * The gear editor's statistics (HGSHELL 1.2): the numbers of the gear built in the editor view (screen 7) from its
 * part records (the view's +0x20 list of ShellPartRec, view3d.h), the text of the view's statistics slot 0x54
 * (0x100a7b0a) for the whole gear or for the picked part, the readers of the part words those numbers come from
 * (0x10119ee3 .. 0x1011b531; the makers are in gear.h), and the parts list's entries (0x100f267f, 0x100f4562).
 *
 * The two materials are the view's bytes +0x30 and +0x31 (its two material spinners, 0x100a7b0a). 1.2 multiplies the
 * +0x30 material's weight by the parts' amounts and adds the +0x31 material's weight once. In the three functions
 * below that take both, armorMaterial is the view's byte +0x31 and structureMaterial its byte +0x30.
 */
#ifndef HG_SHELL_EDITOR_STATS_H
#define HG_SHELL_EDITOR_STATS_H

#include <cstdint>

#include "hgstring.h"

class HGApp;
class ShellList;
class ShellPartsList;

/* ---- the part words' fields ---- */
int Part_WordLow(uint32_t word);        // 0x1011b45a: the low half (word & 0xffff, not sign-extended)
int Part_WordHigh(uint32_t word);       // 0x1011b467: word >> 16, signed
int Part_DefaultMaterial();             // 0x10119ee3: 3
int Part_EngineLevel(uint32_t word);    // 0x1011a574: the engine word's level (word >> 16, signed: 0x2d Normal,
                                        //             0x2e Electric)
int Part_EnginePower(uint32_t word);    // 0x1011a57f: the engine word's power (word & 0xffff)
/* the level indexes (of the 0x98-byte records, gear.h) and flags the words' fields give; the part popups read them */
int BodyLevelA(uint32_t word);          // 0x1011a201: class 0, bits 0 .. 3 + 6 (the skeleton)
int BodyLevelB(uint32_t word);          // 0x1011a20f: bits 4 .. 7 + 9 (the electronics)
int BodyLevelC(uint32_t word);          // 0x1011a220: bits 8 .. 11 + 0xb (the hydraulics)
int BodyFlag(uint32_t word);            // 0x1011a231: bit 12 (jump jets)
int Class2LevelA(uint32_t word);        // 0x1011a7bf: class 2, bits 0 .. 3 + 0xe (actuators)
int Class2LevelB(uint32_t word);        // 0x1011a7cd: bits 4 .. 7 + 0xe
int Class2LevelC(uint32_t word);        // 0x1011a7de: bits 8 .. 11 + 0xe
int Class2LevelD(uint32_t word);        // 0x1011a7ef: bits 12 .. 15 + 0x16 (hydraulics)
int Class2LevelE(uint32_t word);        // 0x1011a800: bits 16 .. 19 + 0x13 (supports)
int Class3LevelA(uint32_t word);        // 0x1011ab2e: class 3, bits 0 .. 3 + 0x18 (actuators)
int Class3LevelB(uint32_t word);        // 0x1011ab3c: bits 4 .. 7 + 0x18
int Class3LevelC(uint32_t word);        // 0x1011ab4d: bits 8 .. 11 + 0x18
int Class3LevelD(uint32_t word);        // 0x1011ab5e: bits 12 .. 15 + 0x1d (supports)
int Class3LevelE(uint32_t word);        // 0x1011ab6f: bits 16 .. 19 + 0x20 (hydraulics)
int SystemBit0(uint32_t word);          // 0x1011af7d: class 4, bit 0 (infrared)
int SystemBit1(uint32_t word);          // 0x1011af8e: bit 1 (low-light)
int SystemBit2(uint32_t word);          // 0x1011af9f: bit 2 (advanced radar)
int SystemBit3(uint32_t word);          // 0x1011afb0: bit 3 (seismic sensor)
int SystemBit4(uint32_t word);          // 0x1011afc1: bit 4 (autopilot)
int SystemBit5(uint32_t word);          // 0x1011afd2: bit 5 (backup fire-control)
int SystemBit6(uint32_t word);          // 0x1011afe3: bit 6 (backup sensors)
int SystemBit7(uint32_t word);          // 0x1011aff4: bit 7 (satellite uplink)
int SystemBit9(uint32_t word);          // 0x1011b007: bit 9 (stealth pod)
int SystemBit10(uint32_t word);         // 0x1011b01a: bit 10 (advanced sensors)
int SystemBit11(uint32_t word);         // 0x1011b02d: bit 11 (emergency medical)

/* ---- the whole gear's numbers (records: the view's ShellPartRec list; each moves the list's cursor) ---- */
/* 0x100a752f: armorMaterial = the view's byte +0x31 (1.2's first argument, added once), structureMaterial = its byte
   +0x30 (1.2's second, times the parts' amounts); 0 for an empty list */
int EditorStats_Weight(ShellList *records, int armorMaterial, int structureMaterial);
int EditorStats_MaxLoad(ShellList *records);    // 0x100a7802
int EditorStats_Strength(ShellList *records);   // 0x100a881e
int EditorStats_Stealth(ShellList *records);    // 0x100a88e4
int EditorStats_Sensors(ShellList *records);    // 0x100a89b2
int EditorStats_Speed(ShellList *records, int weight, int maxLoad);    // 0x100a73a0
int EditorStats_MaxSpeed(ShellList *records, int weight, int maxLoad); // 0x100a8a2f

/* 0x100a7b0a (no part picked): the whole gear's numbers, the top speed no more than the speed, then
   Shell_EditorGearText(strength, top speed, speed, sensors, stealth, weight, maxLoad) as 1.2 passes them;
   structureMaterial = the view's byte +0x30, armorMaterial = its byte +0x31 */
HgString EditorStats_GearText(ShellList *records, int structureMaterial, int armorMaterial);
/* 0x100a7b0a (a part picked: the node's +0x1c type, +0x22 word, +0x20 amount): the part's numbers by its class
   (0x1005c410), its structure scaled by the gear's weight against its load (0x10119eed), then the class's formatter
   (Shell_EditorPartText0 .. 4, Shell_EditorWeaponText); only the text (the backgrounds and spinners are the view's) */
HgString EditorStats_PartText(ShellList *records, int structureMaterial, int armorMaterial, int type, uint32_t word,
                              int amount);

/* ---- the parts list ---- */
/* 0x100f267f: a part type the parts list offers (+0x64) and the priority reaches (0x101eec48) added to the page of its
   kind: its name (text table) and a new part's statistics, its model and its model place */
void Editor_AddPartType(HGApp *app, ShellPartsList *list, int priority, int type);
/* 0x100f4562: the basic parts of the chosen pilot's side (0x10111766), at its combat priority (0x1011238e(0));
   nothing without a chosen pilot */
void Editor_AddBasicParts(HGApp *app, ShellPartsList *list);

#endif
