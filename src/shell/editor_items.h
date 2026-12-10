/*
 * The items of the gear editor (HGSHELL 1.2, screen 7, builder 0x1013fa9f): the editor's gear list with a name
 * field (0x100a041c), the number spinners (0x1001116b), the text list of the gear's parts (0x100cd05f, on the list
 * of wrapped texts 0x1000c380), the parts list (0x100b2dac, on the paged list 0x10003a80: the part types of a
 * category, their models drawn through the 3D engine and dragged onto the editor's 3D view) and the category buttons
 * (0x10076573, a ring of which one is selected). The virtual methods keep 1.2's method-table order (slot offsets in
 * the comments); the slots before 0x44 are ShellItem's (framework.h).
 */
#ifndef HG_SHELL_EDITOR_ITEMS_H
#define HG_SHELL_EDITOR_ITEMS_H

#include <cstdint>

#include "framework.h"
#include "items.h"
#include "lists.h"
#include "screens_squad.h"

class HGApp;
class HgString;
class ShellDisplay;
class ShellGearModel;

/* 0x10034e4d / 0x10034efc: the picture's rectangle (x1, y1 included) copied into buffer row after row, and back (the
   port's buffers: 32-bit, width * height colours) */
void Picture_Save(ShellDisplay *display, uint32_t *buffer, const ShellRect *rect);
void Picture_Restore(ShellDisplay *display, const uint32_t *buffer, const ShellRect *rect);

/*
 * The editor's gear list (0x100a041c, method table 0x101aa470, 0xea bytes): a gear list (screens_squad.h) of all the
 * gears of the pilot's side whose text can also be typed into: a click on the text (or a typed character, Backspace
 * or Delete) starts a new gear's name, edited at a cursor ("|") with Left / Right / Backspace / Delete, up to 14
 * bytes; an arrow goes back to the list's gears. While a name is typed, File and Name give the new gear's file (set
 * by SetNewFile) and the typed name. An empty list starts a new name at once.
 */
class ShellEditorGearList : public ShellGearList {
public:
    /* 0x100a041c (its base 0x1009a060: the gear list's own fields; the same as ShellGearList's constructor) */
    ShellEditorGearList(const ShellRect *rect, HGApp *app, int background, int backgroundHover, int left,
                        int leftHover, int leftPressed, int right, int rightHover, int rightPressed,
                        const ShellRect *textRect, const ShellRect *leftRect, const ShellRect *rightRect, int font,
                        uint8_t color, int all);
    ~ShellEditorGearList() override;                         // slot 0x00 (0x100a6860 / 0x100a068f)
    void Enter() override;                                   // slot 0x04, 0x100a0725
    int CanFocus() override { return 1; }                    // slot 0x18, 0x100a07ac
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100a0967
    void Draw() override;                                    // slot 0x20, 0x100a13bb
    HgString File() override;                                // slot 0x58, 0x100a08b3
    HgString Name() override;                                // slot 0x5c, 0x100a090d
    void Fill() override;                                    // slot 0x60, 0x100a06f8
    virtual void SetNewFile(const HgString &file);           // slot 0x64, 0x100a0888: only while a name is typed

    void StartNew();                                         // 0x100a07bc: an empty name and file, typing
    int Editing() const { return m_editing; }                // (+0xe6; 1.2 read the field)

private:
    HgString m_typed;            // +0xc2: the name typed
    HgString m_newFile;          // +0xd2: the new gear's file
    int m_cursor;                // +0xe2: the cursor, in characters
    int m_editing;               // +0xe6: a name is typed (File / Name give the new gear's)
};

/*
 * A number spinner (0x1001116b, method table 0x101a6d28, 0xed bytes): a number between a minimum and a maximum
 * shown (with a prefix and a suffix) centred in its text rectangle, with a down and an up arrow (one step) and an
 * optional fast down and fast up arrow (a picture of -1: none) of a bigger step; Page Up / Page Down step fast, Up /
 * Down one step. While disabled it shows its background only and takes no events. The editor makes two (no prefix,
 * suffixes " mm" and " hp": 0x1023d424 / 0x1023d428).
 */
class ShellNumberSpin : public ShellItem {
public:
    /* 0x1001116b */
    ShellNumberSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover, int down,
                    int downHover, int downPressed, int fastDown, int fastDownHover, int fastDownPressed, int up,
                    int upHover, int upPressed, int fastUp, int fastUpHover, int fastUpPressed,
                    const ShellRect *textRect, const ShellRect *downRect, const ShellRect *upRect,
                    const ShellRect *fastDownRect, const ShellRect *fastUpRect, int value, int minimum, int maximum,
                    int step, int fastStep, const HgString &prefix, const HgString &suffix, int font,
                    uint8_t color);
    /* 0x10010f06 (screen 0x31's count): no fast arrows (their pictures -1, their rectangles and the fast step 0:
       1.2 left them unset, see editor_items.cpp) */
    ShellNumberSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover, int down,
                    int downHover, int downPressed, int up, int upHover, int upPressed, const ShellRect *textRect,
                    const ShellRect *downRect, const ShellRect *upRect, int value, int minimum, int maximum,
                    int step, const HgString &prefix, const HgString &suffix, int font, uint8_t color);
    ~ShellNumberSpin() override;                             // slot 0x00 (0x10012230 / 0x1001145a)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10011915
    void Draw() override;                                    // slot 0x20, 0x10011d02
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x100114c3

    void SetPrefix(const HgString &prefix) { m_prefix = prefix; }   // 0x10011559
    void SetSuffix(const HgString &suffix) { m_suffix = suffix; }   // 0x100115b9
    void SetMinimum(int minimum) { m_minimum = minimum; }   // 0x100115d8
    void SetMaximum(int maximum) { m_maximum = maximum; }   // 0x10011632
    void SetStep(int step) { m_step = step; }               // 0x1001164b
    int Minimum() const { return m_minimum; }               // 0x100116a5
    int Maximum() const { return m_maximum; }               // 0x100116b9
    int Step() const { return m_step; }                     // 0x100116cd
    void SetValue(int value) { m_value = value; }           // 0x100116e1 (not drawn)
    int Value() const { return m_value; }                   // 0x100116fa
    void Enable() { m_enabled = 1; }                        // 0x1001170e (not drawn)
    void Disable() { m_enabled = 0; }                       // 0x10011726 (not drawn)

private:
    void HitPart(int x, int y);                              // 0x1001173e

    ShellDisplay *m_display;     // +0x1c
    int m_background;            // +0x20
    int m_backgroundHover;       // +0x24: under the pointer, over the text
    int m_down, m_downHover, m_downPressed;             // +0x28 .. +0x30
    int m_fastDown, m_fastDownHover, m_fastDownPressed; // +0x34 .. +0x3c (-1: no fast down arrow)
    int m_up, m_upHover, m_upPressed;                   // +0x40 .. +0x48
    int m_fastUp, m_fastUpHover, m_fastUpPressed;       // +0x4c .. +0x54 (-1: no fast up arrow)
    ShellRect m_textRect;        // +0x58
    ShellRect m_downRect;        // +0x68
    ShellRect m_upRect;          // +0x78
    ShellRect m_fastDownRect;    // +0x88
    ShellRect m_fastUpRect;      // +0x98
    int m_part;                  // +0xa8 under the pointer: 0 the text, 1 down, 2 fast down, 3 up, 4 fast up,
                                 //       5 elsewhere on it, 6 off it
    int m_pressed;               // +0xac
    int m_font;                  // +0xb0
    uint8_t m_color;             // +0xb4
    int m_value;                 // +0xb5
    int m_minimum;               // +0xb9
    int m_maximum;               // +0xbd
    int m_step;                  // +0xc1
    int m_fastStep;              // +0xc5
    HgString m_prefix;           // +0xc9
    HgString m_suffix;           // +0xd9
    int m_enabled;               // +0xe9
};

/*
 * A list of wrapped texts (0x1000c380 / 0x1000c39f, method table 0x101a68a8, 0xca bytes): a pair list (lists.h)
 * whose items are HgString *, each drawn wrapped in the entry's rectangle in its colour (the selected one in its
 * own colour); the arrows select the entry before or after (slot 0x5c), not scroll.
 */
class ShellLineList : public ShellPairList {
public:
    /* 0x1000c39f */
    ShellLineList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                  int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                  const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
                  const ShellRect *downRect, int hasBar, int font, uint8_t color);
    /* 0x1000c47f: the same with the selected entry's own colour (the part popups' list of what a part has) */
    ShellLineList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                  int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                  const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
                  const ShellRect *downRect, int hasBar, int font, uint8_t color, uint8_t selectedColor);
    ~ShellLineList() override;                               // slot 0x00 (0x1000c770 / 0x1000c55f)
    void Scroll(int up) override;                            // slot 0x5c, 0x1000c62c
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x1000c57b
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x1000c5bb

protected:
    ShellLineList();                                         // 0x1000c380

    int m_font;                  // +0xc0
    int m_fontHeight;            // +0xc4
    uint8_t m_color;             // +0xc8
    uint8_t m_selectedColor;     // +0xc9
};

/*
 * The text list of the gear's parts (0x100cd05f, method table 0x101aaae8, 0xd1 bytes): a list of wrapped texts
 * whose entries are (HgString *, a part's record): the selected entry in its own font, every entry in the colour its
 * record's word (the 32-bit word at the record's +0x0e, ShellPartRec, view3d.h) gives by its high half (0, 1, 2:
 * colour0 .. colour2; else the list's colour).
 */
class ShellPartTextList : public ShellLineList {
public:
    /* 0x100cd05f */
    ShellPartTextList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                      int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                      int downPressed, const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                      const ShellRect *barRect, const ShellRect *downRect, int hasBar, int font, uint8_t color,
                      uint8_t selectedColor, int selectedFont, uint8_t color0, uint8_t color1, uint8_t color2);
    ~ShellPartTextList() override;                           // slot 0x00 (0x100d24b0 / 0x100cd16f)
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x100cd18b
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x100cd1fe

private:
    int m_selectedFont;          // +0xca
    uint8_t m_colors[3];         // +0xce .. +0xd0: by the word's high half
};

/*
 * A scrolling list with pages (0x10003a80 / 0x10003a9f, method table 0x101a6648, 0xbc bytes): a scrolling list
 * (as ShellListBox, lists.h, with the same pictures and parts) holding several pages of entries, one shown at a time
 * (each page its own list, first shown entry and selection). A page of -1 is the shown one. How an entry is measured
 * and drawn is the derived class's (slots 0x48 / 0x4c).
 */
class ShellPagedList : public ShellItem {
public:
    /* 0x10003a9f (Setup 0x10003c2a) */
    ShellPagedList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                   int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                   const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
                   const ShellRect *downRect, int thumbHeight, int pages, int page);
    ~ShellPagedList() override;                              // slot 0x00 (0x10005b20 / 0x10003b45)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10004820
    void Draw() override;                                    // slot 0x20, 0x10004e2f
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x10005196
    virtual void Clear(int page);                            // slot 0x44, 0x100045d4: the page's nodes freed
    virtual int EntryHeight(void *entry, int selected, int page) = 0;                     // slot 0x48
    virtual void DrawEntry(void *entry, const ShellRect *rect, int selected, int page) = 0; // slot 0x4c
    virtual void StartRepeat();                              // slot 0x50, 0x100047a9: the arrows' repeat timer
    virtual void StopRepeat();                               // slot 0x54, 0x100047e8

    void Append(void *entry, int page);                      // 0x1000402c
    void Insert(void *entry, int index, int page);           // 0x10004112: before entry index
    void *EntryAt(int index, int page);                      // 0x10004612: null past the end
    int Count(int page);                                     // 0x1000473b
    int Selected(int page);                                  // 0x10004779: -1 none
    void Scroll(int up);                                     // 0x100052a3: the shown page by one entry
    void Select(int index, int page);                        // 0x1000537c: the selection, scrolled into sight
    void SetPage(int page) { m_page = page; }                // 0x10005751 (not drawn)
    int Page() const { return m_page; }                      // (+0x24; 1.2 read the field)

protected:
    ShellPagedList();                                        // 0x10003a80
    /* 0x10003c2a: the pictures, the rectangles (from the list's own corner), the thumb's height (0: no scroll
       bar) and the pages */
    void Setup(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
               int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
               const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
               const ShellRect *downRect, int thumbHeight, int pages, int page);
    int LastTop(int page);                                   // 0x10005767: the last entry that can be the first shown
    int ThumbY(int page);                                    // 0x10005917
    void HitPart(int x, int y);                              // 0x100059b4
    int PageOf(int page) const { return page == -1 ? m_page : page; }
    ShellList *ListOf(int page) { return &m_lists[PageOf(page)]; }

    ShellDisplay *m_display;     // +0x1c
    int m_pages;                 // +0x20
    int m_page;                  // +0x24 the page shown
    ShellList *m_lists;          // +0x28 one per page
    ShellRect m_inner;           // +0x2c where the entries are drawn
    ShellRect m_upRect;          // +0x3c
    ShellRect m_downRect;        // +0x4c
    ShellRect m_barRect;         // +0x5c
    int m_barHeight;             // +0x6c
    int m_thumbHeight;           // +0x70 0: no scroll bar
    int *m_selected;             // +0x74 by page, -1 none
    int m_part;                  // +0x78 under the pointer: 0 none, 1 the list, 2 the entries, 3 up, 4 down, 5 bar
    int m_pressed;               // +0x7c
    int *m_total;                // +0x80 by page: the entries' heights added up
    int m_innerHeight;           // +0x84
    int *m_top;                  // +0x88 by page: the first entry shown
    int m_background;            // +0x8c
    int m_backgroundHover;       // +0x90
    int m_down, m_downHover, m_downPressed;     // +0x94 .. +0x9c
    int m_thumb, m_thumbHover, m_thumbPressed;  // +0xa0 .. +0xa8
    int m_up, m_upHover, m_upPressed;           // +0xac .. +0xb4
    int m_repeating;             // +0xb8 the repeat timer runs
};

/* An entry of the parts list (0x1c bytes, made by AddPart 0x100b327c). */
struct ShellPartEntry {
    HgString *name;              // +0x00: the part type's name (its own copy)
    ShellGearModel *model;       // +0x04: its model (HGApp::PartModel's; not the list's)
    uint32_t place[3];           // +0x08 .. +0x10: float words (the part type's model place, ShellPartModel x, y, z)
    int32_t type;                // +0x14: the part type
    int32_t height;              // +0x18: the entry's height
};

/*
 * The parts list (0x100b2dac, method table 0x101aa760, 0x135 bytes): a paged list with a page per part category
 * (0 .. 10, the part types' kinds) whose entries are part types: each one's model drawn through the 3D engine in
 * the picture column with its name beside it in the text column. Scrolling slides the entries over 10 frames. A
 * part picked in the picture column is dragged (its model drawn at the pointer over the screen, the picture under
 * it kept and put back) and offered to the item under the pointer (slot 0x2c with a ShellPartQuery, view3d.h), which
 * takes it when it is dropped there (slot 0x34 with a ShellPartSpec). Up / Down scroll the shown page.
 */
class ShellPartsList : public ShellPagedList {
public:
    /* 0x100b2dac: camera, screenSizes and screenRect the 3D library's (engine.h: ShellEngine_Camera(),
       ShellEngine_ScreenSizes(), ShellEngine_ScreenRect(); 1.2's [0x102045e0], 0x1025c7a0, 0x1025c7c0) */
    ShellPartsList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                   int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                   const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
                   const ShellRect *downRect, int thumbHeight, int pages, int page, int font, uint8_t color,
                   const ShellRect *pictureColumn, const ShellRect *textColumn, void *camera, void *screenSizes,
                   void *screenRect);
    ~ShellPartsList() override;                              // slot 0x00 (0x100b9970 / 0x100b3006)
    void Enter() override {}                                 // slot 0x04, 0x100b3089: nothing (not even shown)
    void Leave() override {}                                 // slot 0x08, 0x100b3094: nothing
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100b3bc3
    void Draw() override;                                    // slot 0x20, 0x100b412a
    void DragOver(ShellItem *over, uint32_t *point, int type) override; // slot 0x24, 0x100b34b0
    void Drop(ShellItem *on, uint32_t *point) override;      // slot 0x28, 0x100b3673
    void Clear(int page) override;                           // slot 0x44, 0x100b30da: the page's entries freed
    int EntryHeight(void *entry, int selected, int page) override;                     // slot 0x48, 0x100b31a3
    void DrawEntry(void *entry, const ShellRect *rect, int selected, int page) override; // slot 0x4c, 0x100b377e
    virtual void ClearAll();                                 // slot 0x58, 0x100b309f: every page's entries freed

    /* 0x100b327c: a part type added to a page (-1 the shown one): its name, model, model place (float words) and
       type */
    void AddPart(const HgString *name, ShellGearModel *model, int page, uint32_t x, uint32_t y, uint32_t z,
                 int32_t type);
    void TurnAll(float a, float b, float c);                 // 0x100b31b6: the shown page's models turned
    void TurnOne(int index, float a, float b, float c);      // 0x100b3240: one of them

private:
    int m_font;                  // +0xbc
    int m_fontHeight;            // +0xc0
    uint8_t m_color;             // +0xc4
    int m_wordC5;                // +0xc5: 0, never read
    ShellRect m_pictureColumn;   // +0xc9
    ShellRect m_textColumn;      // +0xd9
    int m_dragX;                 // +0xe9: the pointer while dragging
    int m_dragY;                 // +0xed
    int m_startX;                // +0xf1: where the drag started
    int m_startY;                // +0xf5
    int m_dragging;              // +0xf9
    int m_firstMove;             // +0xfd: no picture kept yet
    uint32_t *m_saved;           // +0x101: the picture under the dragged model (1.2: 8-bit, here 32-bit)
    ShellRect m_savedRect;       // +0x105: where it was
    ShellPartEntry *m_draggedEntry; // +0x115
    int m_offsetX;               // +0x119: the dragged model's corner from the pointer
    int m_offsetY;               // +0x11d
    void *m_camera;              // +0x121: the library's camera
    void *m_screenRect;          // +0x125: its drawing surface record
    void *m_screenSizes;         // +0x129: its screen sizes
    int m_pictureSize;           // +0x12d: the picture column's width * 3 / 2
    int *m_drawnTop;             // +0x131 by page: the first entry shown when last drawn
};

/*
 * A category button (0x10076573, method table 0x101a9c10, 0x48 bytes): a button with bindings drawn from its
 * normal, under-the-pointer, selected and disabled pictures; the buttons are linked in a ring (SetNext) of which one
 * is selected: a click selects it (and deselects the others). Drawing it resets its actions (slot 0x08).
 */
class ShellCategoryButton : public ShellBoundItem {
public:
    /* 0x10076573 */
    ShellCategoryButton(int bindings, const ShellRect *rect, ShellDisplay *display, int disabledPicture,
                        int normalPicture, int hoverPicture, int selectedPicture);
    ~ShellCategoryButton() override;                         // slot 0x00 (0x10076b20 / 0x1007669f)
    void Enter() override;                                   // slot 0x04, 0x100766bb
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10076752
    void Draw() override;                                    // slot 0x20, 0x100767e3
    void Disable(int binding) override;                      // slot 0x48, 0x100768e6
    void Enable(int binding) override;                       // slot 0x4c, 0x100769a0

    void Select();                                           // 0x100766d8: selected, the ring's others not
    int IsSelected() const { return m_selected; }            // 0x1007672b
    void SetNext(ShellCategoryButton *next) { m_next = next; } // 0x1007673c

private:
    int m_normalPicture;         // +0x28
    int m_hoverPicture;          // +0x2c
    int m_selectedPicture;       // +0x30
    int m_disabledPicture;       // +0x34
    ShellCategoryButton *m_next; // +0x38: the ring (itself at first)
    ShellDisplay *m_display;     // +0x3c
    int m_selected;              // +0x40
    int m_hover;                 // +0x44
};

#endif
