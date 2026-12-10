/*
 * The debriefings (HGSHELL 1.2): the screens the shell starts on after a mission, chosen by hgprm.cfg's first word
 * (HGApp::Start): screen 6 (B06, story and tour) and screen 0x11 (B17, training). They read the sim's results:
 * hgmsn.cfg (the objectives file, 0x15014 bytes: count +4, outcome +0x10 (2 won), the visible objectives from +0x14,
 * 0x54 bytes each: done, category, times, mandatory, text) and HGCAR.CFG (the match statistics, 0x21c bytes, the
 * sim's g_matchStats), both read when the shell starts (HGApp::ReadSettings). Screen 6 updates the chosen pilot
 * (DebriefAction) and writes CHARINFO.HG1.
 */
#ifndef HG_SHELL_SCREENS_DEBRIEF_H
#define HG_SHELL_SCREENS_DEBRIEF_H

#include <cstdint>

#include "lists.h"

class HGApp;
class ShellButton;

/*
 * The objectives and points list (0x100b9a09, method table 0x101aa810, 0xf1 bytes): the objectives in three groups
 * (in progress, complete, incomplete), each line a dash, the objective's text and its points in three columns, then
 * the mission bonus, kill bonus, death penalty, mission total and career total. Takes no events.
 */
class ShellObjectiveList : public ShellListBox {
public:
    /* 0x100b9a09: the columns' rectangles from the list's own corner */
    ShellObjectiveList(ShellDisplay *display, int background, int backgroundHover, const ShellRect *rect,
                       const ShellRect *inner, int font, uint8_t color, const ShellRect *column0,
                       const ShellRect *column1, const ShellRect *column2);
    ~ShellObjectiveList() override;                          // slot 0x00 (0x100be770 / 0x100b9bef)
    void Enter() override;                                   // slot 0x04, 0x100b9c5a
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100b9f8f: 0
    void Draw() override;                                    // slot 0x20, 0x100b9fad
    int HitTest(int x, int y) override;                      // slot 0x38, 0x100b9f9e: 0
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x100b9d07
    void Clear() override;                                   // slot 0x50, 0x100b9f0c
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x100b9d6a
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x100b9db4
    virtual void Slot74() {}                                 // slot 0x74, 0x100b9cae: nothing
    virtual void AddObjective(int index, HgString *text, int state); // slot 0x78, 0x100b9cbb: 0 in progress, 1 incomplete, 2 complete

    void SetCareerTotal(int total) { m_careerTotal = total; }   // 0x100bae40
    void SetKills(int kills) { m_kills = kills; }               // 0x100badf5
    void SetDeaths(int deaths) { m_deaths = deaths; }           // 0x100bae0e
    void SetMissionBonus(int bonus) { m_missionBonus = bonus; } // 0x100bae27
    void SetComplete(int complete) { m_complete = complete; }   // 0x100bae59: complete objectives count 100
    void SetPaidKills(int kills) { m_paidKills = kills; }       // 0x100bae72: kills paid in an earlier run
    void SetShowPoints(int show) { m_showPoints = show; }       // 0x100bae8b
    int MissionTotal() const { return m_missionTotal; }         // 0x100bade1

private:
    int m_missionTotal;      // +0xc0
    int m_careerTotal;       // +0xc4
    int m_kills;             // +0xc8
    int m_deaths;            // +0xcc
    int m_missionBonus;      // +0xd0
    int m_complete;          // +0xd4
    int m_paidKills;         // +0xd8
    int m_showPoints;        // +0xdc
    int m_font;              // +0xe0
    int m_lineHeight;        // +0xe4
    uint8_t m_color;         // +0xe8
    ShellRect *m_columns;    // +0xe9
    int m_columnCount;       // +0xed (3)
};

/* ---- actions ---- */

/* An application value set to the chosen pilot's game mode (0x100eba05, method table 0x101ae3e8, 0x14 bytes). */
class PilotModeValueAction : public ShellAction {
public:
    PilotModeValueAction(HGApp *app, int index);             // 0x100eba05
    void Run() override;                                     // 0x100eba54

private:
    HGApp *m_app;                // +0x0c
    int m_index;                 // +0x10
};

/*
 * The debriefing proper (0x100df883, method table 0x101ae218, 0x1c bytes): the chosen pilot updated from the
 * mission's results (missions, kills, score, medals, the gear's AI skills, the tour's war figures), the messages put
 * into a string, CHARINFO.HG1 written, and the mission's points into a value.
 */
class DebriefAction : public ShellAction {
public:
    DebriefAction(HGApp *app, int stringIndex, ShellObjectiveList *list, int valueIndex); // 0x100df883
    void Run() override;                                     // 0x100df8e4

private:
    HGApp *m_app;                // +0x0c
    int m_stringIndex;           // +0x10
    ShellObjectiveList *m_list;  // +0x14
    int m_valueIndex;            // +0x18
};

/* The objectives of hgmsn.cfg put into the list, with the kills, deaths and the mission bonus held in a value
 * (0x100e356b, method table 0x101ae268, 0x1c bytes). */
class ObjectivesAction : public ShellAction {
public:
    ObjectivesAction(HGApp *app, ShellObjectiveList *list, int bonusValue, int careerTotal); // 0x100e356b
    void Run() override;                                     // 0x100e35cc

private:
    HGApp *m_app;                // +0x0c
    ShellObjectiveList *m_list;  // +0x10
    int m_bonusValue;            // +0x14
    int m_careerTotal;           // +0x18: the pilot's score shown as the career total
};

/* The units that offer the chosen pilot a post (0x100eeb02, method table 0x101ae468, 0x14 bytes): added to a
 * string, the pilot's field 8 (the units already offered) updated. */
class UnitOffersAction : public ShellAction {
public:
    UnitOffersAction(HGApp *app, int stringIndex);           // 0x100eeb02
    void Run() override;                                     // 0x100eeb51

private:
    HGApp *m_app;                // +0x0c
    int m_stringIndex;           // +0x10
};

/* The debriefing's title, its text and the statistics drawn in three rectangles on Reset (0x100e2610, method table
 * 0x101ae258, 0x55 bytes). */
class DebriefTextAction : public ShellAction {
public:
    DebriefTextAction(HGApp *app, const ShellRect *title, const ShellRect *stats, const ShellRect *text,
                      int stringIndex, int titleFont, int textFont, uint8_t color, int training); // 0x100e2610
    /* 0x100e26ce: the title put into a text item and drawn by it (the network after-action screen 0x27); the title's
       rectangle is not used */
    DebriefTextAction(HGApp *app, ShellTextItem *titleItem, const ShellRect *stats, const ShellRect *text,
                      int stringIndex, int titleFont, int textFont, uint8_t color, int training);
    void Run() override;                                     // 0x100e27aa: Reset
    void Reset() override;                                   // 0x100e27c9

private:
    HGApp *m_app;                // +0x0c
    ShellRect m_title;           // +0x10
    ShellRect m_stats;           // +0x20
    ShellRect m_text;            // +0x30
    int m_stringIndex;           // +0x40
    int m_titleFont;             // +0x44
    int m_textFont;              // +0x48
    uint8_t m_color;             // +0x4c
    ShellTextItem *m_titleItem;  // +0x4d: 0 (0x100e2610): the title drawn centred in its rectangle
    int m_training;              // +0x51
};

/* One of two buttons shown: the first for a story mission not won, else the second (0x100e232e, method table
 * 0x101ae228, 0x18 bytes). */
class DebriefButtonsAction : public ShellAction {
public:
    DebriefButtonsAction(HGApp *app, ShellButton *lost, ShellButton *next); // 0x100e232e
    void Run() override;                                     // 0x100e2386

private:
    HGApp *m_app;                // +0x0c
    ShellButton *m_lost;         // +0x10
    ShellButton *m_next;         // +0x14
};

/* The squadmates killed in the mission (hgprm.cfg +0x33e / +0x33f) made unavailable in the chosen pilot's records
 * (0x100df73d, method table 0x101ae208, 0x10 bytes). */
class DeadMatesAction : public ShellAction {
public:
    explicit DeadMatesAction(HGApp *app);                    // 0x100df73d
    void Run() override;                                     // 0x100df783

private:
    HGApp *m_app;                // +0x0c
};

/* A value set to the chosen pilot's mission (field 12); for a story pilot a string to the mission's scene too
 * (0x100f0739, method table 0x101ae4d8, 0x18 bytes). */
class PilotMissionValueAction : public ShellAction {
public:
    PilotMissionValueAction(HGApp *app, int valueIndex, int stringIndex); // 0x100f0739
    void Run() override;                                     // 0x100f0791

private:
    HGApp *m_app;                // +0x0c
    int m_valueIndex;            // +0x10
    int m_stringIndex;           // +0x14
};

/* After the debriefing: a story pilot's next mission's briefing read and its screen (without a picture, with one),
 * the tour's screen otherwise (0x100e7fe4, method table 0x101ae2c8, 0x1c bytes). */
class NextMissionAction : public ShellAction {
public:
    NextMissionAction(HGApp *app, int tourScreen, int plainScreen, int pictureScreen); // 0x100e7fe4
    void Run() override;                                     // 0x100e815b

private:
    HGApp *m_app;                // +0x0c
    int m_tourScreen;            // +0x10
    int m_plainScreen;           // +0x14
    int m_pictureScreen;         // +0x18
};

#endif
