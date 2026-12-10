/*
 * The gear editor's part popups (HGSHELL 1.2): screens 0x34 (builder 0x1015ef8b, B52UNDER: a body part), 0x35
 * (0x1016041a, B53UNDER: a class 2 part), 0x37 (0x1015f97f, B55UNDER: a system) and 0x38 (0x10160ee4, B56UNDER: a
 * class 3 part). The editor's part button (0x1a8, screens_editor.cpp) sets value 4 to 1 and value 6 to the picked
 * part's word, then pushes the popup of the picked part's kind (0x100f1d0a: kind 0 -> 0x34, 3 -> 0x35, 2 -> 0x37,
 * 4 -> 0x38). A popup shows the part's figure with the word's upgrades in their slots (the figure: 0x100a68af on
 * 0x1008cd90), a list of the upgrades the pilot's combat priority offers (0x1008dc3f; each dragged from its picture
 * onto a slot of the figure, which takes it) and a list of what the part has (0x1000c47f; the chosen one taken off
 * with the third button). OK puts the figure's word back in value 6 and closes the popup (the editor then sets the
 * picked part's word from value 6, its screen binding 0x12); Cancel closes it.
 *
 * The figure's kind (its +0x28: 0 body, 2 class 2, 3 class 3, 4 system) chooses the word's layout (gear.h's makers,
 * editor_stats.h's readers). Its slot groups (+0x2c, 0x17 of them) hold one record per slot: a rectangle (moved by
 * the figure's corner), the picture drawn there (-1 none) and the upgrade (a level index of gear.h's records).
 */
#ifndef HG_SHELL_EDITOR_POPUPS_H
#define HG_SHELL_EDITOR_POPUPS_H

#include <cstdint>

#include "framework.h"
#include "lists.h"

class HGApp;
class HgString;
class ShellButton;
class ShellDisplay;
class ShellLineList;

/* An entry of the upgrade list (0x18 bytes, made by AddEntry 0x1008e05c). */
struct ShellPictureEntry {
    int32_t picture;      // +0x00: the picture resource drawn in the picture column (and dragged)
    int32_t height;       // +0x04: the entry's height (its picture's or its text's, the bigger)
    HgString *text;       // +0x08: its own copy
    int32_t *pictures;    // +0x0c: the picture each slot of its group shows it with
    int32_t group;        // +0x10: the figure's slot group it goes into
    int32_t data;         // +0x14: the upgrade (a level index)
};

/* A slot of the figure (0x18 bytes). */
struct ShellFigureSlot {
    ShellRect rect;       // +0x00: in the picture (the figure's corner added)
    int32_t picture;      // +0x10: -1 none
    int32_t data;         // +0x14: the upgrade in it (-1 none)
};

/* What a dragged entry asks of the item under the pointer (slot 0x2c, kind 0x20000) and gives it (slot 0x34). */
struct ShellPictureQuery {
    int32_t x, y;         // the pointer
    int32_t group;        // the entry's slot group
};
struct ShellPictureSpec {
    int32_t picture;      // the entry's picture for the slot found
    int32_t group;
    int32_t index;        // the slot found (slot 0x2c's answer)
    int32_t data;
};

/*
 * The upgrade list (0x1008dc3f, method table 0x101aa0c0, 0x12d bytes): a scrolling list (lists.h) whose entries are
 * a picture in the picture column with a text beside it in the text column. A click on an entry's picture drags its
 * picture (drawn at the pointer, the picture under it kept and put back) and offers it to the item under the pointer
 * (slot 0x2c, kind 0x20000), which takes it when it is dropped there (slot 0x34). Scrolling slides the entries over 7
 * frames. Up / Down scroll.
 */
class ShellPictureList : public ShellListBox {
public:
    /* 0x1008dc3f: textColumn / pictureColumn from the list's corner; kind the figure's (+0xe9, not read) */
    ShellPictureList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                     int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                     const ShellRect *rect, const ShellRect *inner, const ShellRect *pictureColumn,
                     const ShellRect *textColumn, const ShellRect *upRect, const ShellRect *barRect,
                     const ShellRect *downRect, int hasBar, int font, uint8_t color, int kind);
    ~ShellPictureList() override;                            // slot 0x00 (0x1008f210 / 0x1008de57)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x1008e76e
    void Draw() override;                                    // slot 0x20, 0x1008eb0b
    void DragOver(ShellItem *over, uint32_t *point, int type) override; // slot 0x24, 0x1008e4d9
    void Drop(ShellItem *on, uint32_t *point) override;      // slot 0x28, 0x1008e684
    void *Remove(int index) override;                        // slot 0x4c, 0x1008e38b: the entry freed, 0 returned
    void Clear() override;                                   // slot 0x50, 0x1008e444: the entries freed
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x1008de73
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x1008de86
    /* slot 0x74, 0x1008e05c (1.2: the pictures as count more arguments): an entry at the end */
    virtual void AddEntry(int picture, int data, const HgString *text, int group, int count, const int32_t *pictures);
    /* slot 0x78, 0x1008e1e8: an entry before entry index, as tall as its picture */
    virtual void InsertEntry(int index, int picture, int data, const HgString *text, int group, int count,
                             const int32_t *pictures);

    int PictureFor(int group, int index, int data);          // 0x1008f175: -1 when no entry has the group and data

private:
    int m_drawnTop;              // +0xc0: the first entry shown when last drawn
    ShellRect m_textColumn;      // +0xc4
    ShellRect m_pictureColumn;   // +0xd4
    int m_font;                  // +0xe4
    uint8_t m_color;             // +0xe8
    int m_kind;                  // +0xe9
    int m_dragX;                 // +0xed: the pointer while dragging
    int m_dragY;                 // +0xf1
    int m_startX;                // +0xf5: where the drag started
    int m_startY;                // +0xf9
    int m_dragging;              // +0xfd
    int m_firstMove;             // +0x101: no picture kept yet
    ShellPictureEntry *m_dragged; // +0x105
    uint32_t *m_saved;           // +0x109: the picture under the dragged one (1.2: 8-bit, here 32-bit)
    ShellRect m_dragRect;        // +0x10d: where it is drawn and the picture kept
    int m_dragHeight;            // +0x11d
    int m_pictureWidth;          // +0x121: the picture column's width
    int m_offsetX;               // +0x125: the dragged picture's corner from the pointer
    int m_offsetY;               // +0x129
};

/*
 * The figure with slots (0x1008cd90, method table 0x101aa078; its fields set by 0x100a68af): a background picture and
 * up to 0x17 groups of slots, each slot drawing its upgrade's picture over the background. It takes an upgrade list's
 * dragged entry (kind 0x20000) on the slot of the entry's group under the pointer. Word / SetWord turn the slots into
 * the part's word and back by the figure's kind.
 */
class ShellSlotFigure : public ShellItem {
public:
    ~ShellSlotFigure() override;                             // slot 0x00 (0x1008dbf0 / 0x1008ce4b)
    int Event(ShellEvent *) override { return 0; }           // slot 0x1c, 0x1008cfe0
    void Draw() override;                                    // slot 0x20, 0x1008cfef
    int Slot2c(int kind, void *query, void *answer) override; // slot 0x2c, 0x1008d09d
    void Slot30(int, int, int) override {}                   // slot 0x30, 0x1008d153
    void Slot34(void *point, int kind, void *spec) override; // slot 0x34, 0x1008d160

    /* 0x1008ced6 (1.2: the rectangles as count more arguments): group's slots, their rectangles moved by the
       figure's corner, no picture */
    void SetSlots(int group, int count, const ShellRect *const *rects);
    uint32_t Word();                                         // 0x1008da06: the slots' upgrades as the part's word
    void SetWord(uint32_t word);                             // 0x1008d1bb: the word's upgrades into the slots

protected:
    ShellSlotFigure();                                       // 0x1008cd90

    struct Group {
        int count;                                           // +0x2c + i * 8
        ShellFigureSlot *slots;                              // +0x30 + i * 8
    };

    ShellFigureSlot *Slot(int group) { return m_groups[group].slots; }

    ShellDisplay *m_display;     // +0x1c
    ShellPictureList *m_list;    // +0x20
    int m_background;            // +0x24
    int m_kind;                  // +0x28: 0 body, 2 class 2, 3 class 3, 4 system
    Group m_groups[0x17];        // +0x2c
};

/* The part popups' figure (0x100a68af, method table 0x101aa4d8, 0xec bytes): the figure with OK and Cancel drawn
 * over it; the pointer on either is theirs. */
class ShellPartFigure : public ShellSlotFigure {
public:
    /* 0x100a68af */
    ShellPartFigure(ShellDisplay *display, ShellPictureList *list, const ShellRect *rect, int background, int kind,
                    ShellButton *ok, ShellButton *cancel);
    ~ShellPartFigure() override;                             // slot 0x00 (0x100a6af0 / 0x100a6963)
    void Draw() override;                                    // slot 0x20, 0x100a697f
    int HitTest(int x, int y) override;                      // slot 0x38, 0x100a69c0

private:
    ShellButton *m_ok;           // +0xe4
    ShellButton *m_cancel;       // +0xe8
};

/* ---- actions (in 1.2's address order) ---- */

/* The body popup's upgrade list filled (0x100f4da0, method table 0x101ae6e8): hydraulics, electronics, skeletons and
 * jump jets the records offer at the chosen pilot's combat priority. */
class FillBodyUpgradesAction : public ShellAction {
public:
    FillBodyUpgradesAction(HGApp *app, ShellPictureList *list); // 0x100f4da0
    void Run() override;                                     // 0x100f4def

private:
    HGApp *m_app;                // +0x0c
    ShellPictureList *m_list;    // +0x10
};

/* The system popup's upgrade list filled (0x100f5c11, method table 0x101ae6f8): the eleven systems. */
class FillSystemUpgradesAction : public ShellAction {
public:
    FillSystemUpgradesAction(HGApp *app, ShellPictureList *list); // 0x100f5c11
    void Run() override;                                     // 0x100f5c60

private:
    HGApp *m_app;                // +0x0c
    ShellPictureList *m_list;    // +0x10
};

/* The class 2 popup's upgrade list filled (0x100f6ee8, method table 0x101ae708): actuators (three slots), supports
 * and hydraulics. */
class FillClass2UpgradesAction : public ShellAction {
public:
    FillClass2UpgradesAction(HGApp *app, ShellPictureList *list); // 0x100f6ee8
    void Run() override;                                     // 0x100f6f37

private:
    HGApp *m_app;                // +0x0c
    ShellPictureList *m_list;    // +0x10
};

/* The class 3 popup's upgrade list filled (0x100f80ef, method table 0x101ae718): actuators (three slots), supports
 * and hydraulics. */
class FillClass3UpgradesAction : public ShellAction {
public:
    FillClass3UpgradesAction(HGApp *app, ShellPictureList *list); // 0x100f80ef
    void Run() override;                                     // 0x100f813e

private:
    HGApp *m_app;                // +0x0c
    ShellPictureList *m_list;    // +0x10
};

/* One of the application's values set to the figure's word (0x100f91d4, method table 0x101ae728). */
class FigureWordValueAction : public ShellAction {
public:
    FigureWordValueAction(HGApp *app, ShellSlotFigure *figure, int value); // 0x100f91d4
    void Run() override;                                     // 0x100f922c

private:
    HGApp *m_app;                // +0x0c
    ShellSlotFigure *m_figure;   // +0x10
    int m_value;                 // +0x14
};

/* The figure's word set from one of the application's values (0x100f927d, method table 0x101ae738). */
class SetFigureWordAction : public ShellAction {
public:
    SetFigureWordAction(HGApp *app, ShellSlotFigure *figure, int value); // 0x100f927d
    void Run() override;                                     // 0x100f92d5

private:
    HGApp *m_app;                // +0x0c
    ShellSlotFigure *m_figure;   // +0x10
    int m_value;                 // +0x14
};

/* The list of what a body part has (its skeleton, electronics, hydraulics and jump jets) filled again when the
 * figure's word changed since the last time (or always: force) (0x100f9326, method table 0x101ae748). */
class ShowBodyUpgradesAction : public ShellAction {
public:
    ShowBodyUpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force); // 0x100f9326
    void Run() override;                                     // 0x100f937e

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
    int m_force;                 // +0x14
};

/* The same for a system: the systems it has (0x100f96c7, method table 0x101ae758). */
class ShowSystemUpgradesAction : public ShellAction {
public:
    ShowSystemUpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force); // 0x100f96c7
    void Run() override;                                     // 0x100f971f

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
    int m_force;                 // +0x14
};

/* The same for a class 2 part: its three actuators, hydraulics and supports (0x100fa086, method table 0x101ae768). */
class ShowClass2UpgradesAction : public ShellAction {
public:
    ShowClass2UpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force); // 0x100fa086
    void Run() override;                                     // 0x100fa0de

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
    int m_force;                 // +0x14
};

/* The same for a class 3 part: its three actuators, supports and hydraulics (0x100fa4fb, method table 0x101ae778). */
class ShowClass3UpgradesAction : public ShellAction {
public:
    ShowClass3UpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force); // 0x100fa4fb
    void Run() override;                                     // 0x100fa553

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
    int m_force;                 // +0x14
};

/* The upgrade chosen in the list of what a body part has put back to the basic one (or the jump jets taken off), the
 * figure drawn (0x100fa970, method table 0x101ae788). */
class RemoveBodyUpgradeAction : public ShellAction {
public:
    RemoveBodyUpgradeAction(ShellSlotFigure *figure, ShellLineList *list); // 0x100fa970
    void Run() override;                                     // 0x100fa9bf

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
};

/* The chosen system taken off (0x100fab90, method table 0x101ae798). */
class RemoveSystemUpgradeAction : public ShellAction {
public:
    RemoveSystemUpgradeAction(ShellSlotFigure *figure, ShellLineList *list); // 0x100fab90
    void Run() override;                                     // 0x100fabdf

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
};

/* The chosen class 3 upgrade put back to the basic one (0x100fafd1, method table 0x101ae7a8). */
class RemoveClass3UpgradeAction : public ShellAction {
public:
    RemoveClass3UpgradeAction(ShellSlotFigure *figure, ShellLineList *list); // 0x100fafd1
    void Run() override;                                     // 0x100fb020

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
};

/* The chosen class 2 upgrade put back to the basic one (0x100fb268, method table 0x101ae7b8). */
class RemoveClass2UpgradeAction : public ShellAction {
public:
    RemoveClass2UpgradeAction(ShellSlotFigure *figure, ShellLineList *list); // 0x100fb268
    void Run() override;                                     // 0x100fb2b7

private:
    ShellSlotFigure *m_figure;   // +0x0c
    ShellLineList *m_list;       // +0x10
};

#endif
