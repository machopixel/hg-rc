/*
 * The gear editor (HGSHELL 1.2, screen 7, builder 0x1013fa9f, B07UNDER): the editor's 3D view (0x100a6bb5, on the
 * shell's 3D view 0x100be960, view3d.h) with the gear's parts, the parts list it takes dragged parts from, the gear
 * list with its name field, the material and part spinners, and the actions of the screen. The items' classes are in
 * editor_items.h, the statistics in editor_stats.h.
 */
#ifndef HG_SHELL_SCREENS_EDITOR_H
#define HG_SHELL_SCREENS_EDITOR_H

#include <cstdint>

#include "framework.h"
#include "screens_squad.h"
#include "view3d.h"

class HGApp;
class HgString;
class ShellBoundItem;
class ShellButton;
class ShellCategoryButton;
class ShellDisplay;
class ShellEditorGearList;
class ShellKeyboard;
class ShellNumberSpin;
class ShellPartTextList;
class ShellPartsList;
class ShellSpin;
class ShellTextItem;

/*
 * The editor's 3D view (0x100a6bb5, method table 0x101aa5a8, 0x140 bytes): the 3D view (picking, dragging, dropping,
 * saving: view3d.h) with the editor's items it drives: the gear list and two buttons drawn over it, the two material
 * spinners (their numbers the view's bytes +0x30 / +0x31, the model data's first two bytes), the picked part's amount
 * spinner, the engine's power spinner, the engine level / ammunition spinner, the text list of the gear's weapons and
 * the statistics text (slot 0x54: the whole gear, or the picked part), and a message ("This is not a legal gear.",
 * "You must enter a name for your gear.") shown centred over the view, blinking with its own timer.
 */
class ShellEditorView : public ShellView3D {
public:
    /* 0x100a6bb5: camera, screenRect, options and sizes the 3D library's (engine.h); x, y, z the camera words (1.2
       passed 0, 50, 350); statsRect / partRect / weaponRect the statistics text's rectangles (whole gear or a body
       part / weapon / engine); timer and period the message's blink timer */
    ShellEditorView(HGApp *app, const ShellRect *rect, int background, void *camera, void *screenRect, void *options,
                    void *sizes, float x, float y, float z, ShellEditorGearList *gears, ShellButton *buttonA,
                    ShellButton *buttonB, ShellSpin *armorSpin, ShellNumberSpin *amountSpin, ShellSpin *alloySpin,
                    ShellNumberSpin *powerSpin, ShellSpin *kindSpin, ShellPartTextList *weapons,
                    ShellTextItem *stats, const ShellRect *statsRect, const ShellRect *weaponRect,
                    const ShellRect *engineRect, int font, uint8_t color, uint8_t blinkColor, int timer, int period);
    ~ShellEditorView() override;                             // slot 0x00 (0x100aeec0)
    void Enter() override;                                   // slot 0x04, 0x100a6ee1
    void Leave() override;                                   // slot 0x08, 0x100a6f26
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100a9033
    void Draw() override;                                    // slot 0x20, 0x100a79b2
    void Slot34(void *point, int kind, void *spec) override; // slot 0x34, 0x100a9d8a
    int HitTest(int x, int y) override;                      // slot 0x38, 0x100a8c43
    void DropPicked() override;                              // slot 0x44, 0x100a9db6
    void Load(const HgString *file) override;                // slot 0x4c, 0x100a9dd4
    void Unload() override;                                  // slot 0x50, 0x100a8bbf
    virtual void Stats();                                    // slot 0x54, 0x100a7b0a

    void ShowMessage(int shown, const HgString *text);       // 0x100a6f6b
    void ToggleBlink() { m_blink = m_blink == 0; }           // 0x100a7018
    int IsLegal();                                           // 0x100a703b
    int Speed();                                             // 0x100a7346
    void PickRecord(ShellPartRec *rec);                      // 0x100a8cee
    void ApplyMaterials();                                   // 0x100a98fe
    int PickedKind();                                        // 0x100c5d0e: -1 without a picked part
    int IsEmpty() const { return m_root == nullptr; }        // 0x100c5d80
    ShellVdf *Template() const { return m_vdf; }             // 0x100c5d99
    uint32_t PickedWord() const;                             // 0x100bf366
    void SetPickedWord(uint32_t word);                       // 0x100bf38d

private:
    void StorePicked();                                      // the first part of 0x100a8cee / 0x100a9033
    void FillAmmo();                                         // the ammunition list of 0x100a98fe / 0x100a9033

    ShellEditorGearList *m_gears;    // +0xb6
    ShellButton *m_buttonA;          // +0xae
    ShellButton *m_buttonB;          // +0xb2
    ShellNumberSpin *m_amountSpin;   // +0xba
    ShellNumberSpin *m_powerSpin;    // +0xbe
    ShellSpin *m_armorSpin;          // +0xc2: byte +0x30 (Armoplast / Durasheet / Duranium: 1, 0, 2)
    ShellSpin *m_alloySpin;          // +0xc6: byte +0x31 (Alloy / Ceramics / Composite: 3, 4, 5)
    ShellSpin *m_kindSpin;           // +0xca: the engine's level (0x2d, 0x2e) or the ammunition (0x2f .. 0x32)
    ShellTextItem *m_stats;          // +0xce
    ShellPartTextList *m_weapons;    // +0xd2
    ShellPartNode *m_lastPicked;     // +0xd6
    int m_message;                   // +0xda: the message shown
    int m_blink;                     // +0xde
    HgString m_messageText;          // +0xe2
    int m_font;                      // +0xf2
    uint8_t m_color;                 // +0xf6
    uint8_t m_blinkColor;            // +0xf7
    int m_timer;                     // +0xf8
    int m_period;                    // +0xfc
    ShellRect m_statsRect;           // +0x104
    ShellRect m_weaponRect;          // +0x114
    ShellRect m_engineRect;          // +0x124
    int m_first;                     // +0x134: the statistics not drawn since Enter
    int m_loading;                   // +0x138
    int m_leaving;                   // +0x13c
};

/* ---- actions (in 1.2's address order) ---- */

/* The armour material spinner filled for the chosen pilot (0x100f0e11, method table 0x101ae558): Alloy 3, Ceramics 4,
 * Composite 5 when its combat priority is not below 0. */
class FillAlloysAction : public ShellAction {
public:
    FillAlloysAction(HGApp *app, ShellSpin *spin);           // 0x100f0e11
    void Run() override;                                     // 0x100f0e60

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_spin;           // +0x10
};

/* The other material spinner filled (0x100f0ff4, method table 0x101ae568): Armoplast 1, Durasheet 0, and Duranium 2
 * from combat priority 0x12. */
class FillArmorsAction : public ShellAction {
public:
    FillArmorsAction(HGApp *app, ShellSpin *spin);           // 0x100f0ff4
    void Run() override;                                     // 0x100f1043

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_spin;           // +0x10
};

/* The parts list shows a page (0x100f11d7, method table 0x101ae578). */
class PartsPageAction : public ShellAction {
public:
    PartsPageAction(ShellPartsList *list, int page);         // 0x100f11d7
    void Run() override;                                     // 0x100f1226

private:
    ShellPartsList *m_list;      // +0x0c
    int m_page;                  // +0x10
};

/* The view turned while a key is held (0x100f14a3, method table 0x101ae5b8): the key's messages dropped, the view
 * turned by the three words and drawn. */
class KeyTurnAction : public ShellAction {
public:
    KeyTurnAction(ShellEditorView *view, ShellKeyboard *keyboard, int a, float b, int c, int key); // 0x100f14a3
    void Run() override;                                     // 0x100f1516

private:
    ShellEditorView *m_view;     // +0x0c
    ShellKeyboard *m_keyboard;   // +0x10
    int m_key;                   // +0x14
    int m_a;                     // +0x18
    float m_b;                   // +0x1c
    int m_c;                     // +0x20
};

/* The view's model saved as a gear file: the gear's name and the file's path in two strings (0x100f15cf, method table
 * 0x101ae5c8; slot 0x48, 0x100c04e5). */
class WriteGearAction : public ShellAction {
public:
    WriteGearAction(HGApp *app, ShellEditorView *view, int name, int path); // 0x100f15cf
    void Run() override;                                     // 0x100f1630

private:
    HGApp *m_app;                // +0x0c
    ShellEditorView *m_view;     // +0x10
    int m_name;                  // +0x14
    int m_path;                  // +0x18
};

/* The view emptied (0x100f19f0, method table 0x101ae5f8; slot 0x50). */
class UnloadViewAction : public ShellAction {
public:
    explicit UnloadViewAction(ShellEditorView *view);        // 0x100f19f0
    void Run() override;                                     // 0x100f1a36

private:
    ShellEditorView *m_view;     // +0x0c
};

/* The picked part dropped and the view drawn (0x100f1a84, method table 0x101ae608; slot 0x44). */
class DropPickedAction : public ShellAction {
public:
    explicit DropPickedAction(ShellEditorView *view);        // 0x100f1a84
    void Run() override;                                     // 0x100f1aca

private:
    ShellEditorView *m_view;     // +0x0c
};

/* A value set to the picked part's word (0x100f1b1f, method table 0x101ae618). */
class PickedWordValueAction : public ShellAction {
public:
    PickedWordValueAction(HGApp *app, ShellEditorView *view, int value); // 0x100f1b1f
    void Run() override;                                     // 0x100f1b77

private:
    ShellEditorView *m_view;     // +0x0c
    HGApp *m_app;                // +0x10
    int m_value;                 // +0x14
};

/* The picked part's word set to a value (0x100f1bc8, method table 0x101ae628). */
class SetPickedWordAction : public ShellAction {
public:
    SetPickedWordAction(HGApp *app, ShellEditorView *view, int value); // 0x100f1bc8
    void Run() override;                                     // 0x100f1c20

private:
    ShellEditorView *m_view;     // +0x0c
    HGApp *m_app;                // +0x10
    int m_value;                 // +0x14
};

/* The popup of the picked part's kind (0x100f1c85, method table 0x101ae638): one per body kind 0 .. 4 and one for the
 * weapons (-1: none). */
class PartPopupAction : public ShellAction {
public:
    PartPopupAction(HGApp *app, ShellEditorView *view, int kind0, int kind1, int kind2, int kind3, int kind4,
                    int weapon);                             // 0x100f1c85
    void Run() override;                                     // 0x100f1d0a

private:
    HGApp *m_app;                // +0x0c
    ShellEditorView *m_view;     // +0x10
    int m_popups[6];             // +0x14 .. +0x28
};

/* The part chosen in the text list of weapons picked (0x100f1ee3, method table 0x101ae648). */
class PickListedAction : public ShellAction {
public:
    PickListedAction(ShellPartTextList *list, ShellEditorView *view); // 0x100f1ee3
    void Run() override;                                     // 0x100f1f32

private:
    ShellPartTextList *m_list;   // +0x0c
    ShellEditorView *m_view;     // +0x10
};

/* The picked weapon put in a fire group (the word's high half) and the text list drawn (0x100f1fa8, method table
 * 0x101ae658). */
class FireGroupAction : public ShellAction {
public:
    FireGroupAction(ShellPartTextList *list, ShellEditorView *view, int group); // 0x100f1fa8
    void Run() override;                                     // 0x100f2000

private:
    ShellPartTextList *m_list;   // +0x0c
    ShellEditorView *m_view;     // +0x10
    int m_group;                 // +0x14
};

/* A button enabled while the gear is legal and has a name (0x100f2092, method table 0x101ae668). */
class LegalCheckAction : public ShellAction {
public:
    LegalCheckAction(ShellEditorView *view, ShellEditorGearList *gears, ShellButton *button); // 0x100f2092
    void Run() override;                                     // 0x100f20ea

private:
    ShellEditorView *m_view;     // +0x0c
    ShellEditorGearList *m_gears; // +0x10
    ShellButton *m_button;       // +0x14
};

/* The view's message: none for a legal gear with a name, else why it cannot be saved (0x100f21d6, method table
 * 0x101ae678). */
class LegalMessageAction : public ShellAction {
public:
    LegalMessageAction(ShellEditorView *view, ShellEditorGearList *gears); // 0x100f21d6
    void Run() override;                                     // 0x100f22b9

private:
    ShellEditorView *m_view;     // +0x0c
    ShellEditorGearList *m_gears; // +0x10
};

/* The view's message shown or hidden (0x100f23b8, method table 0x101ae688). */
class ShowMessageAction : public ShellAction {
public:
    ShowMessageAction(ShellEditorView *view, int shown);     // 0x100f23b8
    void Run() override;                                     // 0x100f2407

private:
    ShellEditorView *m_view;     // +0x0c
    int m_shown;                 // +0x10
};

/* The material spinners and the picked part's spinners applied to the model, then the statistics (0x100f24e6, method
 * table 0x101ae6a8). */
class ApplyAction : public ShellAction {
public:
    explicit ApplyAction(ShellEditorView *view);             // 0x100f24e6
    void Run() override;                                     // 0x100f252c

private:
    ShellEditorView *m_view;     // +0x0c
};

/* Runs an action when the gear's speed is below 5 (want 1) or not (want 0) (0x100f2585, method table 0x101ae6b8); it
 * owns the action. */
class SlowGateAction : public ShellAction {
public:
    SlowGateAction(ShellEditorView *view, int want, ShellAction *action); // 0x100f2585
    ~SlowGateAction() override;                              // 0x100f25c1
    void Run() override;                                     // 0x100f2639

private:
    ShellEditorView *m_view;     // +0x0c
    int m_want;                  // +0x10
    ShellAction *m_action;       // +0x14
};

/*
 * The parts list and the category buttons follow the view's gear (0x100f2cce, method table 0x101ae6c8, 0x4c bytes):
 * a new chosen pilot or chassis fills the parts list again (the basic parts of the pilot's side, then the chassis'
 * own) and enables the body categories for a gear, disables them for a Mammoth or a Naga; without a chassis every
 * category but the chassis' is disabled.
 */
class PartsFollowAction : public ShellAction {
public:
    PartsFollowAction(HGApp *app, ShellEditorView *view, ShellPartsList *list, ShellCategoryButton *chassis,
                      ShellCategoryButton *const others[10]); // 0x100f2cce
    void Run() override;                                     // 0x100f2d9d

private:
    HGApp *m_app;                        // +0x0c
    ShellEditorView *m_view;             // +0x10
    ShellPartsList *m_list;              // +0x14
    ShellCategoryButton *m_chassis;      // +0x18
    ShellCategoryButton *m_buttons[10];  // +0x1c .. +0x40
    ShellVdf *m_vdf;                     // +0x44: the chassis the list was filled for
    void *m_pilot;                       // +0x48: the pilot it was filled for
};

/* The gear saved as __TEMP__.GDF and put in the gear list (0x100fb545, method table 0x101ae7c8). */
class SaveTempAction : public ShellAction {
public:
    SaveTempAction(ShellEditorView *view, ShellEditorGearList *gears); // 0x100fb545
    void Run() override;                                     // 0x100fb594

private:
    ShellEditorView *m_view;     // +0x0c
    ShellEditorGearList *m_gears; // +0x10
};

/* __TEMP__.GDF deleted (0x100fb637, method table 0x101ae7d8). */
class DeleteTempAction : public ShellAction {
public:
    DeleteTempAction();                                      // 0x100fb637
    void Run() override;                                     // 0x100fb672
};

/* The file the gear is saved to: a stock gear's or __TEMP__.GDF gets a new GEARn.GDF-like name made of the gear's name
 * (8 characters with the number), a gear file of its own keeps its file (0x100fb6b8, method table 0x101ae7e8). */
class NewFileAction : public ShellAction {
public:
    NewFileAction(HGApp *app, ShellEditorGearList *gears, int name, int file); // 0x100fb6b8
    void Run() override;                                     // 0x100fb719

private:
    HGApp *m_app;                // +0x0c
    ShellEditorGearList *m_gears; // +0x10
    int m_name;                  // +0x14
    int m_file;                  // +0x18
};

/* Two strings set to the gear list's name and file (0x100fc12d, method table 0x101ae868). */
class GearStringsAction : public ShellAction {
public:
    GearStringsAction(HGApp *app, ShellEditorGearList *gears, int name, int file); // 0x100fc12d
    void Run() override;                                     // 0x100fc18e

private:
    ShellEditorGearList *m_gears; // +0x0c
    int m_name;                  // +0x10
    int m_file;                  // +0x14
    HGApp *m_app;                // +0x18
};

/* The gear list starts a new name (0x100fc27a, method table 0x101ae878). */
class NewNameAction : public ShellAction {
public:
    explicit NewNameAction(ShellEditorGearList *gears);      // 0x100fc27a
    void Run() override;                                     // 0x100fc2c0

private:
    ShellEditorGearList *m_gears; // +0x0c
};

/* Category buttons enabled (enable 1) or disabled (0) together (0x10106501, method table 0x101aea58; up to 12, the
 * last two null). */
class EnableButtonsAction : public ShellAction {
public:
    EnableButtonsAction(ShellBoundItem *const buttons[10], int enable); // 0x10106501
    void Run() override;                                     // 0x10106718

private:
    int m_enable;                // +0x0c
    ShellBoundItem *m_items[12]; // +0x10 .. +0x3c
};

/* A button enabled while a part is picked (0x1010888f, method table 0x101aeb60). */
class PickedCheckAction : public ShellAction {
public:
    PickedCheckAction(ShellEditorView *view, ShellBoundItem *button); // 0x1010888f
    void Run() override;                                     // 0x101088de

private:
    ShellEditorView *m_view;     // +0x0c
    ShellBoundItem *m_button;    // +0x10
};

/* A button enabled while a part of a gear (not a Mammoth or Naga) is picked (0x1010894f, method table 0x101aeb70). */
class PickedGearCheckAction : public ShellAction {
public:
    PickedGearCheckAction(HGApp *app, ShellEditorView *view, ShellBoundItem *button); // 0x1010894f
    void Run() override;                                     // 0x101089a7

private:
    ShellEditorView *m_view;     // +0x0c
    ShellBoundItem *m_button;    // +0x10
    HGApp *m_app;                // +0x14
};

/* A button enabled while the view holds a model (0x10108a75, method table 0x101aeb80). */
class ModelCheckAction : public ShellAction {
public:
    ModelCheckAction(ShellEditorView *view, ShellBoundItem *button); // 0x10108a75
    void Run() override;                                     // 0x10108b46

private:
    ShellEditorView *m_view;     // +0x0c
    ShellBoundItem *m_button;    // +0x10
};

/* Runs an action when the gear list is (want 1) or is not (want 0) typing a new name (0x10108ce8, method table
 * 0x101aeba0); it owns the action. */
class IfEditingAction : public ShellAction {
public:
    IfEditingAction(ShellEditorGearList *gears, ShellAction *action, int want); // 0x10108ce8
    ~IfEditingAction() override;                             // 0x10108d24
    void Run() override;                                     // 0x10108d9c

private:
    ShellEditorGearList *m_gears; // +0x0c
    ShellAction *m_action;       // +0x10
    int m_want;                  // +0x14
};

/* ---- the framework's actions the editor is the first to use (0x10016b10 .. 0x10017ec8) and the parts list's turn ---- */

/* Runs an action when two of the application's values hold two numbers (0x10016b10, method table 0x101a7160; 1.2
 * keeps a count, 2 here); it owns the action. */
class IfValuesAction : public ShellAction {
public:
    IfValuesAction(ShellApp *app, int index0, int value0, int index1, int value1, ShellAction *action); // 0x10016b10
    ~IfValuesAction() override;                              // 0x10016b71
    void Run() override;                                     // 0x10016be9

private:
    ShellApp *m_app;             // +0x0c
    int m_indexes[2];            // +0x10, +0x14
    int m_values[2];             // +0x18, +0x1c
    int m_count;                 // +0x20: 2
    ShellAction *m_action;       // +0x24
};

/* One of the application's strings taken away (0x100162af, method table 0x101a70b0; 0x10029e07 with no text). */
class ClearStringAction : public ShellAction {
public:
    ClearStringAction(ShellApp *app, int index);             // 0x100162af
    void Run() override;                                     // 0x100162fe

private:
    ShellApp *m_app;             // +0x0c
    int m_index;                 // +0x10
};

/* The parts list scrolled by one entry and drawn; reset, drawn when armed (0x10017ec8, method table 0x101a7220). */
class ScrollPartsAction : public ShellAction {
public:
    ScrollPartsAction(ShellPartsList *list, int up);         // 0x10017ec8
    void Run() override;                                     // 0x10017f17
    void Reset() override;                                   // 0x10017f4e

private:
    ShellPartsList *m_list;      // +0x0c
    int m_up;                    // +0x10
};

/* "Combat Priority " and the chosen pilot's level (C9 ..) drawn in a rectangle (0x100e8951, method table 0x101ae2f8). */
class PriorityTextAction : public ShellAction {
public:
    PriorityTextAction(HGApp *app, ShellDisplay *display, const ShellRect *rect, int font, uint8_t color); // 0x100e8951
    void Run() override;                                     // 0x100e8a17

private:
    HGApp *m_app;                // +0x0c
    ShellDisplay *m_display;     // +0x10
    ShellRect m_rect;            // +0x14
    int m_font;                  // +0x24
    uint8_t m_color;             // +0x28
};

/* The parts list's models turned by the time gone since the last run (0x1010e952, method table 0x101aec18, on the
 * periodic base 0x1010e420): the shown page's (index -1) or one entry's, by the three angles per period, then the list
 * drawn. */
class PartsTurnAction : public PeriodicAction {
public:
    PartsTurnAction(int period, ShellPartsList *list, int index, float a, float b, float c); // 0x1010e952
    void Run() override;                                     // 0x1010e9cf

private:
    float m_a;                   // +0x1c
    float m_b;                   // +0x20
    float m_c;                   // +0x24
    int m_index;                 // +0x28
    ShellPartsList *m_list;      // +0x2c
};

#endif
