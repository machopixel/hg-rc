/*
 * The story's pilot screens (HGSHELL 1.2): the pilot and mission choice (screen 0x14, B20), the new pilot popup
 * (screen 0x13, B19), and the actions they bind: the list actions of 1.2's item library (0x100175ef ..
 * 0x1002273b) and the pilot and mission actions of the application (0x100e2504 .. 0x1010872f).
 */
#ifndef HG_SHELL_SCREENS_STORY_H
#define HG_SHELL_SCREENS_STORY_H

#include "framework.h"

class HGApp;
class ShellBoundItem;
class ShellEditText;
class ShellListBox;
class ShellPairList;
class ShellPilot;
class ShellSpin;

/* ---- list and text field actions ---- */

/* Scrolls a list one entry (0x100175ef, method table 0x101a71a0, 0x14 bytes); a list's redraw on Reset. */
class ScrollListAction : public ShellAction {
public:
    ScrollListAction(ShellListBox *list, int up);            // 0x100175ef
    void Run() override;                                     // 0x1001763e
    void Reset() override;                                   // 0x1001766a: the list redrawn while armed

private:
    ShellListBox *m_list;        // +0x0c
    int m_up;                    // +0x10
};

/* Empties a list and redraws it (0x100176ae, method table 0x101a71b0, 0x10 bytes). */
class ClearListAction : public ShellAction {
public:
    explicit ClearListAction(ShellListBox *list);            // 0x100176ae
    void Run() override;                                     // 0x100176f4

private:
    ShellListBox *m_list;        // +0x0c
};

/* Enables an item while a list has a selection, else disables it (0x10017bce, method table 0x101a71f0). */
class EnableIfSelectedAction : public ShellAction {
public:
    EnableIfSelectedAction(ShellListBox *list, ShellBoundItem *item); // 0x10017bce
    void Run() override;                                     // 0x10017c1d

private:
    ShellListBox *m_list;        // +0x0c
    ShellBoundItem *m_item;      // +0x10
};

/* Gives a pair list's numbers back to their owner (0x1001814a, method table 0x101a7250): ShellPairList::DetachData,
 * whether enabled or not, as in 1.2. */
class DetachListAction : public ShellAction {
public:
    explicit DetachListAction(ShellPairList *list);          // 0x1001814a
    void Run() override;                                     // 0x10018190

private:
    ShellPairList *m_list;       // +0x0c
};

/* Empties a text field (0x1002273b, method table 0x101a7c88). */
class ClearEditAction : public ShellAction {
public:
    explicit ClearEditAction(ShellEditText *edit);           // 0x1002273b
    void Run() override;                                     // 0x10022781

private:
    ShellEditText *m_edit;       // +0x0c
};

/* Enables an item while a text field holds more than spaces, else disables it (0x1010872f, method table
 * 0x101aeb50). */
class EnableIfTextAction : public ShellAction {
public:
    EnableIfTextAction(ShellEditText *edit, ShellBoundItem *item); // 0x1010872f
    void Run() override;                                     // 0x1010877e

private:
    ShellEditText *m_edit;       // +0x0c
    ShellBoundItem *m_item;      // +0x10
};

/* ---- pilot and mission actions ---- */

/* An application string set to the scene of the mission selected in a list (0x100e2504, method table
 * 0x101ae248, 0x18 bytes). */
class MissionSceneAction : public ShellAction {
public:
    MissionSceneAction(HGApp *app, ShellPairList *list, int index); // 0x100e2504
    void Run() override;                                     // 0x100e255c

private:
    HGApp *m_app;                // +0x0c
    ShellPairList *m_list;       // +0x10
    int m_index;                 // +0x14
};

/* Fills a list with the pilots of the game mode held in a value, the pilot chosen selected (0x100ea114, method
 * table 0x101ae368, 0x18 bytes). The list's numbers are the pilots (the application's). */
class FillPilotsAction : public ShellAction {
public:
    FillPilotsAction(HGApp *app, ShellPairList *list, int value); // 0x100ea114
    void Run() override;                                     // 0x100ea1b2

private:
    ShellPairList *m_list;       // +0x0c
    HGApp *m_app;                // +0x10
    int m_value;                 // +0x14
};

/* A new pilot named as a text field says, for the game mode held in a value, made the chosen one (0x100ea492,
 * method table 0x101ae378, 0x20 bytes). Outside the story the side spinner's number and the other spinner's entry
 * number go with it; the story's popup passes none. */
class AddPilotAction : public ShellAction {
public:
    AddPilotAction(HGApp *app, ShellEditText *edit, ShellSpin *side, ShellSpin *other, int value); // 0x100ea492
    void Run() override;                                     // 0x100ea4fc

private:
    HGApp *m_app;                // +0x0c
    ShellEditText *m_edit;       // +0x10
    ShellSpin *m_side;           // +0x14
    ShellSpin *m_other;          // +0x18
    int m_value;                 // +0x1c
};

/* The pilot of a list's selected entry made the chosen one (0x100ea5b9, method table 0x101ae388; by the entry's
 * index). */
class SelectListPilotAction : public ShellAction {
public:
    SelectListPilotAction(HGApp *app, ShellPairList *list);  // 0x100ea5b9
    void Run() override;                                     // 0x100ea608

private:
    HGApp *m_app;                // +0x0c
    ShellPairList *m_list;       // +0x10
};

/* The pilot of a list's selected entry made the chosen one (0x100eaa3f, method table 0x101ae398; none without a
 * selection). */
class SelectedPilotAction : public ShellAction {
public:
    SelectedPilotAction(HGApp *app, ShellPairList *list);    // 0x100eaa3f
    void Run() override;                                     // 0x100eaad8

private:
    HGApp *m_app;                // +0x0c
    ShellPairList *m_list;       // +0x10
};

/* The pilot of a list's selected entry taken out of the list and deleted (0x100eac56, method table 0x101ae3b8). */
class DeletePilotAction : public ShellAction {
public:
    DeletePilotAction(HGApp *app, ShellPairList *list);      // 0x100eac56
    void Run() override;                                     // 0x100eacef

private:
    ShellPairList *m_list;       // +0x0c
    HGApp *m_app;                // +0x10
};

/* Fills the mission list with the missions open to the chosen story pilot, its current one selected, when the
 * chosen pilot changed (0x100f09e8, method table 0x101ae508, 0x1c bytes). */
class FillMissionsAction : public ShellAction {
public:
    FillMissionsAction(HGApp *app, ShellPairList *pilots, ShellPairList *missions); // 0x100f09e8
    void Run() override;                                     // 0x100f0a5f
    void Forget() { m_last = nullptr; }                      // 0x100f0a4a: fill again on the next run

private:
    HGApp *m_app;                // +0x0c
    ShellPairList *m_pilots;     // +0x10
    ShellPairList *m_missions;   // +0x14
    ShellPilot *m_last;          // +0x18 the pilot the list was filled for
};

/* FillMissionsAction::Forget (0x100f0c0f, method table 0x101ae518). */
class ForgetMissionsAction : public ShellAction {
public:
    explicit ForgetMissionsAction(FillMissionsAction *fill); // 0x100f0c0f
    void Run() override;                                     // 0x100f0c55

private:
    FillMissionsAction *m_fill;  // +0x0c
};

/* The gear models of the chosen pilot's side loaded ahead of the briefing (0x100f4bf8, method table 0x101ae6d8):
 * left out with the gear models. */
class LoadModelsAction : public ShellAction {
public:
    explicit LoadModelsAction(HGApp *app);                   // 0x100f4bf8
    void Run() override;                                     // 0x100f4c3e

private:
    HGApp *m_app;                // +0x0c
};

/* The briefing of the mission held in a value read into the application's briefing record (0x100ffc4d, method
 * table 0x101ae948). */
class ReadBriefingAction : public ShellAction {
public:
    ReadBriefingAction(HGApp *app, int value);               // 0x100ffc4d
    void Run() override;                                     // 0x100ffc9c

private:
    HGApp *m_app;                // +0x0c
    int m_value;                 // +0x10
};

#endif
