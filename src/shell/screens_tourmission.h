/*
 * The tour's next mission (HGSHELL 1.2, screen 4, B04: the mission types the pilot may take, the territory map, the
 * war figures, Accept and Back), reached from the tour's squad screens 2 / 9 and from the debriefing 6; its Accept
 * makes a random mission (rmg.h) and goes to the squad briefing 5. The actions it binds.
 */
#ifndef HG_SHELL_SCREENS_TOURMISSION_H
#define HG_SHELL_SCREENS_TOURMISSION_H

#include <cstdint>

#include "framework.h"

class HGApp;
class ShellPairList;
class ShellPilot;

/* 0x10254d80: the mission types' names (the list's texts; made at start with the shell's language) */
extern const char *const g_shellMissionTypeNames[14];

/*
 * The mission types the chosen pilot may take, put into a list when the pilot or its unit changed (0x100fcf6c,
 * method table 0x101ae8d8, 0x1c bytes): by the pilot's war state (field 11) a fixed choice, or, for a pilot with
 * missions played (field 3) and its field 5 under 1, one type drawn with rand().
 */
class FillMissionTypesAction : public ShellAction {
public:
    FillMissionTypesAction(HGApp *app, ShellPairList *list);  // 0x100fcf6c
    void Run() override;                                     // 0x100fcfcf

private:
    void Add(int type);          // a type's name and number appended (new HgString of 0x100243ad, new int)

    HGApp *m_app;                // +0x0c
    ShellPairList *m_list;       // +0x10
    ShellPilot *m_pilot;         // +0x14: the pilot last filled for
    int m_unit;                  // +0x18: its unit (field 7) then; -1 at first
};

/*
 * A random mission made (0x100fcbc3, method table 0x101ae8c8, 0x28 bytes): the generator (rmg.h) made for the
 * chosen pilot's side, combat priority, results and territory with the kind and mission type in two values, seeded
 * with a third, writes its files and the application's briefing record; the scene file's name goes into a string,
 * the mission type's name into another, the region into a value and the pilot's field 14, the pilot's "first
 * mission" flag into its field 15.
 */
class RandomMissionAction : public ShellAction {
public:
    RandomMissionAction(HGApp *app, int seedValue, int kindValue, int typeValue, int regionValue, int sceneString,
                        int typeString);                     // 0x100fcbc3
    void Run() override;                                     // 0x100fcc3f

private:
    HGApp *m_app;                // +0x0c
    int m_seedValue;             // +0x10
    int m_kindValue;             // +0x14
    int m_typeValue;             // +0x18
    int m_regionValue;           // +0x1c
    int m_sceneString;           // +0x20
    int m_typeString;            // +0x24
};

/*
 * Runs an action when the chosen pilot's "first mission" flag (its field 5 over 0, or no missions yet, field 3) is
 * want (0x1010900f, method table 0x101aebd0, 0x18 bytes); it owns the action.
 */
class FirstMissionGateAction : public ShellAction {
public:
    FirstMissionGateAction(HGApp *app, int want, ShellAction *action); // 0x1010900f
    ~FirstMissionGateAction() override;                      // 0x1010e3f0 / 0x101090df
    void Run() override;                                     // 0x101091c0

private:
    HGApp *m_app;                // +0x0c
    ShellAction *m_action;       // +0x10
    int m_want;                  // +0x14
};

/* The text of a list's selected entry set to an application string (0x1001803b, method table 0x101a7240). */
class ListTextFromStringAction : public ShellAction {
public:
    ListTextFromStringAction(ShellApp *app, ShellPairList *list, int string); // 0x1001803b
    void Run() override;                                     // 0x10018093

private:
    ShellPairList *m_list;       // +0x0c
    int m_string;                // +0x10
    ShellApp *m_app;             // +0x14
};

/* The chosen pilot's eight war figures (its results, +0x8c), each a picture and its number in a rectangle
 * (0x100ec5b3, method table 0x101ae408, 0xb5 bytes). */
class WarFiguresAction : public ShellAction {
public:
    WarFiguresAction(HGApp *app, const int *pictures, const ShellRect *rects, int font, uint8_t color); // 0x100ec5b3
    void Run() override;                                     // 0x100ec76e

private:
    HGApp *m_app;                // +0x0c
    int m_pictures[8];           // +0x10
    ShellRect m_rects[8];        // +0x30
    int m_font;                  // +0xb0
    uint8_t m_color;             // +0xb4
};

#endif
