/*
 * The shell's list, spinner and text items (HGSHELL 1.2), as the cockpit controls screens (0x41, 0x42) and their
 * message popups (0x47, 0x48) use them, the switch and the scrolling text of the combat variables (0x40) and
 * credits (0x43) screens, and the text field of the new pilot popup (0x13). The virtual methods keep 1.2's method-table order (slot offsets in the
 * comments); the slots before 0x44 are ShellItem's (framework.h).
 */
#ifndef HG_SHELL_LISTS_H
#define HG_SHELL_LISTS_H

#include "framework.h"
#include "items.h"

class ShellDisplay;

/*
 * A scrolling list of entries (0x10001c4c, method table 0x101a6550, 0xc0 bytes): a background, the area the
 * entries are drawn in, up and down arrows and an optional scroll bar with a thumb. The entries are the owner's;
 * how one is measured and drawn is the derived class's.
 */
class ShellListBox : public ShellItem {
public:
    ShellListBox();                                          // 0x10001c4c
    ~ShellListBox() override;                                // slot 0x00 (0x10002ed0)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10002704
    void Draw() override;                                    // slot 0x20, 0x10002bdb
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x10002578
    virtual void Append(void *entry);                        // slot 0x44, 0x10001e61
    virtual void Insert(void *entry, int index);             // slot 0x48, 0x10001dce
    virtual void *Remove(int index);                         // slot 0x4c, 0x10001ead
    virtual void Clear();                                    // slot 0x50, 0x100022d9
    virtual void *SetSelectedEntry(void *entry);             // slot 0x54, 0x10001fa1: the old one returned
    virtual void *EntryAt(int index);                        // slot 0x58, 0x10002019
    virtual void Scroll(int up);                             // slot 0x5c, 0x100025f1
    virtual void Select(int index);                          // slot 0x60, 0x10002162
    virtual int EntryHeight(void *entry, int selected) = 0;  // slot 0x64
    virtual void DrawEntry(void *entry, const ShellRect *rect, int selected) = 0; // slot 0x68
    virtual void StartRepeat();                              // slot 0x6c, 0x1000268d: the arrows' repeat timer
    virtual void StopRepeat();                               // slot 0x70, 0x100026cc

    int Selected() const { return m_selected; }              // 0x10002110
    int Count() const { return m_list.Count(); }

protected:
    /* 0x10001970: the pictures, the rectangles (from the list's own corner) and whether there is a scroll bar */
    void Setup(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
               int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
               const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
               const ShellRect *downRect, int hasBar);
    void HitPart(int x, int y);                              // 0x10002306
    int LastTop();                                           // 0x1000248d
    int ThumbY();                                            // 0x1000252a
    static void *EntryAtCursor(ShellList *list);

    ShellDisplay *m_display;     // +0x1c
    ShellList m_list;            // +0x20
    ShellRect m_inner;           // +0x30 where the entries are drawn
    ShellRect m_upRect;          // +0x40
    ShellRect m_downRect;        // +0x50
    ShellRect m_barRect;         // +0x60
    int m_barHeight;             // +0x70
    int m_hasBar;                // +0x74
    int m_selected;              // +0x78 -1 none
    int m_part;                  // +0x7c under the pointer: 0 none, 1 the list, 2 the entries, 3 up, 4 down, 5 bar
    int m_pressed;               // +0x80
    int m_total;                 // +0x84 the entries' heights added up
    int m_innerHeight;           // +0x88
    int m_top;                   // +0x8c the first entry shown
    int m_background;            // +0x90
    int m_backgroundHover;       // +0x94
    int m_down, m_downHover, m_downPressed;     // +0x98 .. +0xa0
    int m_thumb, m_thumbHover, m_thumbPressed;  // +0xa4 .. +0xac
    int m_up, m_upHover, m_upPressed;           // +0xb0 .. +0xb8
    int m_repeating;             // +0xbc the repeat timer runs
};

/* An entry of a ShellPairList: an item and the owner's number for it (8 bytes). */
struct ShellListPair {
    void *item;
    int *data;
};

/* A list of (item, number) pairs (0x10001000, method table 0x101a63e0). */
class ShellPairList : public ShellListBox {
public:
    ShellPairList() {}                                        // 0x10001000
    void Clear() override;                                   // slot 0x50, 0x10001325
    void *SetSelectedEntry(void *item) override;             // slot 0x54, 0x10001176: the selected pair's item
    void *EntryAt(int index) override;                       // slot 0x58, 0x100011b7: the pair's item
    virtual void AddItem(void *item, int *data);             // slot 0x74, 0x10001269
    virtual void InsertItem(void *item, int *data, int index); // slot 0x78, 0x100012a2
    virtual void *RemoveItem(int index, int **data);         // slot 0x7c, 0x100012df

    int *SelectedData();                                     // 0x100010d9
    void DetachData();                                       // 0x10001226: every pair's number pointer to null
    int *DataAt(int index);                                  // 0x10001108
};

/*
 * A list of texts shown around a selection window (0x10002f9f, method table 0x101a65c8, 0xd9 bytes): the selected
 * text is drawn in the window, the ones before it above, the ones after it below; a click above or below selects
 * the text clicked on, the arrows the one before or after. Items are HgString *.
 */
class ShellTextList : public ShellPairList {
public:
    /* 0x10002f9f */
    ShellTextList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                  int down, int downHover, int downPressed, const ShellRect *rect, const ShellRect *inner,
                  const ShellRect *upRect, const ShellRect *downRect, int font, uint8_t color,
                  const ShellRect *window);
    ~ShellTextList() override;                               // slot 0x00 (0x100039f0)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10003306
    void Draw() override;                                    // slot 0x20, 0x1000364b
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x100031c4
    void Scroll(int up) override;                            // slot 0x5c, 0x100030e6
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x100031fb
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x1000324c
    void AddItem(void *item, int *data) override;            // slot 0x74, 0x1000315a
    void InsertItem(void *item, int *data, int index) override; // slot 0x78, 0x1000318d

protected:
    ShellTextList() {}           // the column list sets the fields itself (0x1000cbaf)

    ShellRect m_window;          // +0xc0
    int m_windowHeight;          // +0xd0
    int m_font;                  // +0xd4
    uint8_t m_color;             // +0xd8
};

/*
 * A text list with three columns (0x1000cbaf, method table 0x101a69a0, 0xe5 bytes): the first column's text is
 * left-aligned, the others centred. Items are HgString *[3]. While disabled it takes no events and nothing hits it.
 */
class ShellColumnList : public ShellTextList {
public:
    /* 0x1000cbaf */
    ShellColumnList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                    int down, int downHover, int downPressed, const ShellRect *rect, const ShellRect *inner,
                    const ShellRect *upRect, const ShellRect *downRect, int font, uint8_t color,
                    const ShellRect *window, const ShellRect *column0, const ShellRect *column1,
                    const ShellRect *column2, int enabled);
    ~ShellColumnList() override;                             // slot 0x00 (0x1000d5f0 / 0x1000cdc6)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x1000d58b
    int HitTest(int x, int y) override;                      // slot 0x38, 0x1000d5b4
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x1000cfad
    void Clear() override;                                   // slot 0x50, 0x1000d4ac
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x1000d010
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x1000d192
    virtual void SetSelectedRow(HgString *text0, HgString *text1, HgString *text2); // slot 0x80, 0x1000ce31
    virtual void AddRow(HgString *text0, HgString *text1, HgString *text2, int *data); // slot 0x84, 0x1000cef1
    virtual void InsertRow(HgString *text0, HgString *text1, HgString *text2, int *data, int index); // slot 0x88, 0x1000cf4d

private:
    ShellRect *m_columns;        // +0xd9
    int m_columnCount;           // +0xdd (3)
    int m_enabled;               // +0xe1
};

/* An entry of a spinner (0x1000f310, 0x14 bytes): its text and number. */
struct ShellSpinEntry {
    HgString text;   // +0x00
    int data;        // +0x10
    int picture = -1; // +0x14: only the picture spinner's entries (0x18 bytes) have it
};

/*
 * A spinner (0x10012260 / 0x100122e5, method table 0x101a6d70, 0xb6 bytes): one text of a ring of texts shown
 * between a left and a right arrow, which step through the ring.
 */
class ShellSpin : public ShellItem {
public:
    /* 0x100122e5 */
    ShellSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover, int left,
              int leftHover, int leftPressed, int right, int rightHover, int rightPressed, const ShellRect *textRect,
              const ShellRect *leftRect, const ShellRect *rightRect, const HgString &prefix, const HgString &suffix,
              int font, uint8_t color);
    ~ShellSpin() override;                                   // slot 0x00 (0x10013090 / 0x100124f2)
    void Enter() override;                                   // slot 0x04, 0x1001256a
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10012ab6
    void Draw() override;                                    // slot 0x20, 0x10012c4d
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x1001258a
    virtual void Add(const HgString &text, int data);        // slot 0x44, 0x10012735: after the current one
    virtual void SetCurrentText(const HgString &text);       // slot 0x48, 0x10012950
    virtual void SelectData(int data);                       // slot 0x4c, 0x100127cb
    virtual const HgString *CurrentText();                   // slot 0x50, 0x1001292f
    virtual void DrawArrows();                               // slot 0x54, 0x10012f3c

    int Count() const { return m_entries.Count(); }          // 0x1001267f
    int CurrentData();                                       // 0x100128ca
    int CurrentEntryData();                                  // 0x1000efef: the current entry's number
    void Enable() { m_enabled = 1; }                         // 0x10012698
    void Disable() { m_enabled = 0; }                        // 0x100126b0
    void HideArrows() { m_arrows = 0; }                      // 0x100126c8
    void ShowArrows() { m_arrows = 1; }                      // 0x100126e0
    void RemoveCurrent();                                    // 0x100125ec
    void Clear();                                            // 0x1001271c: every entry taken out

protected:
    ShellSpin();                                             // 0x10012260
    void HitPart(int x, int y);                              // 0x1001297c
    void DrawFrame();                                        // the arrows of 0x10012c4d / 0x10012f3c
    void SetUp(const ShellRect *rect, int background, int backgroundHover, int left, int leftHover,
               int leftPressed, int right, int rightHover, int rightPressed, const ShellRect *textRect,
               const ShellRect *leftRect, const ShellRect *rightRect, const HgString &prefix,
               const HgString &suffix, int font, uint8_t color);

    ShellDisplay *m_display;     // +0x1c
    int m_background;            // +0x20
    int m_backgroundHover;       // +0x24 under the pointer, over the text
    int m_left, m_leftHover, m_leftPressed;     // +0x28 .. +0x30
    int m_right, m_rightHover, m_rightPressed;  // +0x34 .. +0x3c
    ShellRect m_textRect;        // +0x40
    ShellRect m_leftRect;        // +0x50
    ShellRect m_rightRect;       // +0x60
    int m_part;                  // +0x70 under the pointer: 0 the text, 1 left, 2 right, 3 elsewhere on it, 4 off it
    int m_pressed;               // +0x74
    int m_font;                  // +0x78
    uint8_t m_color;             // +0x7c
    uint8_t m_hidden;            // +0x7d
    HgString m_prefix;           // +0x7e
    HgString m_suffix;           // +0x8e
    ShellList m_entries;         // +0x9e ShellSpinEntry *, the cursor on the current one
    int m_enabled;               // +0xae
    int m_arrows;                // +0xb2
};

/*
 * A spinner that also shows a picture for each entry (0x1000ec4f, method table 0x101a6af8, 0xce bytes): the current
 * entry's picture is drawn in its own rectangle, its text (with the prefix and suffix) wrapped in the text rectangle.
 * The tour's unit spinner (popup 8). Two pictures of its constructor (+0xb6, +0xba) are kept and never drawn.
 */
class ShellPicSpin : public ShellSpin {
public:
    /* 0x1000ec4f */
    ShellPicSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover, int picture5,
                 int left, int leftHover, int leftPressed, int picture9, int right, int rightHover, int rightPressed,
                 const ShellRect *textRect, const ShellRect *leftRect, const ShellRect *rightRect,
                 const HgString &prefix, const HgString &suffix, int font, uint8_t color, int pictureLeft,
                 int pictureTop, int pictureRight, int pictureBottom);
    void Draw() override;                                    // slot 0x20, 0x1000f034
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x1000ef3b
    void SelectData(int data) override;                      // slot 0x4c, 0x1000ef72
    const HgString *CurrentText() override;                  // slot 0x50, 0x1000f013
    void DrawArrows() override;                              // slot 0x54, 0x1000f1c9
    virtual void AddPicture(const HgString &text, int data, int picture); // slot 0x58, 0x1000ee9c

private:
    int m_picture5;              // +0xb6
    int m_picture9;              // +0xba
    ShellRect m_pictureRect;     // +0xbe
};

/*
 * A text in a rectangle over a background picture (0x100140a7, method table 0x101a6e58, 0x4d bytes): wrapped from
 * the corner of its text rectangle, or centred.
 */
class ShellTextItem : public ShellItem {
public:
    /* 0x100140a7 */
    ShellTextItem(ShellDisplay *display, int background, const ShellRect *rect, const ShellRect *textRect, int font,
                  uint8_t color);
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100142d6: none taken
    void Draw() override;                                    // slot 0x20, 0x100142e5
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x1001437e
    void SetText(const HgString &text) { m_text = text; }    // 0x10014414
    void SetCentered(int centered) { m_centered = centered; } // 0x10014430
    /* 0x10014446: the text rectangle, from the item's corner */
    void SetTextRect(const ShellRect *rect)
    {
        m_textRect = *rect;
        m_textRect.left += m_rect.left;
        m_textRect.right += m_rect.left;
        m_textRect.top += m_rect.top;
        m_textRect.bottom += m_rect.top;
    }

protected:
    ShellTextItem() : m_font(0), m_color(0), m_background(-1), m_textRect{0, 0, 0, 0}, m_display(nullptr),
                      m_centered(0) {}  // 0x10014050 (the scrolling text sets the fields itself)

    HgString m_text;             // +0x1c
    int m_font;                  // +0x2c
    uint8_t m_color;             // +0x30
    int m_background;            // +0x31
    ShellRect m_textRect;        // +0x35
    ShellDisplay *m_display;     // +0x45
    int m_centered;              // +0x49
};

/*
 * A one-line text field (0x10013137, method table 0x101a6dc8, 0x59 bytes): typed characters go in at the cursor
 * (while the text has fewer than maxBytes bytes), Backspace / Delete / Left / Right edit and move it; with the
 * keyboard focus it is drawn over focusPicture with a "|" at the cursor, else over picture.
 */
class ShellEditText : public ShellItem {
public:
    /* 0x10013137 */
    ShellEditText(ShellDisplay *display, const ShellRect *rect, const ShellRect *textRect, int picture,
                  int focusPicture, int font, uint8_t color, const HgString &text, int maxBytes);
    int CanFocus() override { return 1; }                    // slot 0x18, 0x100132ac
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100132f0
    void Draw() override;                                    // slot 0x20, 0x10013911
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x100132bc
    void SetText(const HgString &text);                      // 0x10013bd6: the cursor to its end
    HgString *Text() { return &m_text; }                     // 0x10013c0e

private:
    HgString m_text;             // +0x1c
    ShellRect m_textRect;        // +0x2c
    ShellDisplay *m_display;     // +0x3c
    int m_maxBytes;              // +0x40
    int m_picture;               // +0x44
    int m_focusPicture;          // +0x48
    int m_font;                  // +0x4c
    uint8_t m_color;             // +0x50
    int m_cursor;                // +0x51
    int m_hover;                 // +0x55
};

/*
 * A text scrolling through its rectangle (0x10010ac0, method table 0x101a6ce0, 0x75 bytes; the credits): a text item
 * whose text starts under its text rectangle and moves by (dx, dy) at every event of its own timer, drawn clipped to
 * the text rectangle. 1.2 ran the timer with SetTimer on the shell's window; here the shell's own (winproc.cpp).
 */
class ShellScrollText : public ShellTextItem {
public:
    /* 0x10010ac0 */
    ShellScrollText(ShellDisplay *display, int background, const ShellRect *rect, const ShellRect *textRect, int font,
                    uint8_t color, const HgString &text, int timer, int period, int dx, int dy);
    void Enter() override;                                   // slot 0x04, 0x10010bd9
    void Leave() override;                                   // slot 0x08, 0x10010c49
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10010c88
    void Draw() override;                                    // slot 0x20, 0x10010cdd
    void SetScrollText(const HgString &text);                // 0x10010d4e: the text and its wrapped height

private:
    ShellRect m_scroll;          // +0x4d where the text is drawn now
    int m_height;                // +0x5d the text's wrapped height
    int m_timer;                 // +0x61 the timer's number (its events' type)
    int m_period;                // +0x65 ms
    int m_dx;                    // +0x69
    int m_dy;                    // +0x6d
    int m_running;               // +0x71 the timer runs
};

/*
 * A switch drawn from four pictures, on / on under the pointer / off / off under the pointer (0x100145f3, method
 * table 0x101a6ea0, 0x38 bytes): a click turns it over. It starts on.
 */
class ShellToggle : public ShellItem {
public:
    /* 0x100145f3 */
    ShellToggle(ShellDisplay *display, int onPicture, int onHoverPicture, int offPicture, int offHoverPicture,
                const ShellRect *rect);
    void Enter() override;                                   // slot 0x04, 0x10014690
    void Leave() override;                                   // slot 0x08, 0x100146ad
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100146c0
    void Draw() override;                                    // slot 0x20, 0x1001474d
    virtual int State() { return m_on; }                     // slot 0x44, 0x100147dd
    virtual void SetState(int on);                           // slot 0x48, 0x100147ee

protected:
    ShellDisplay *m_display;     // +0x1c
    int m_onPicture;             // +0x20
    int m_onHoverPicture;        // +0x24
    int m_offPicture;            // +0x28
    int m_offHoverPicture;       // +0x2c
    int m_on;                    // +0x30
    int m_hover;                 // +0x34
};

/*
 * An item laid over another (0x1000fe8f, method table 0x101a6bf0, 0x34 bytes): it hits where the other hits, has
 * bindings of its own and passes events, drags and drops on to the other. ownFirst runs its own bindings before
 * the other's events (else after).
 */
class ShellProxyItem : public ShellBoundItem {
public:
    ShellProxyItem(ShellItem *target, int bindings, const ShellRect *rect, int ownFirst); // 0x1000fe8f
    ~ShellProxyItem() override;                              // slot 0x00 (0x10010220 / 0x1000ff97)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x1000ffb3
    void DragOver(ShellItem *over, uint32_t *point, int type) override; // slot 0x24, 0x10010061
    void Drop(ShellItem *on, uint32_t *point) override;      // slot 0x28, 0x1001008b
    int Slot2c(int a, void *b, void *c) override;            // slot 0x2c, 0x100100b1
    void Slot30(int a, int b, int c) override;               // slot 0x30, 0x100100db
    void Slot34(void *a, int b, void *c) override;           // slot 0x34, 0x10010105
    int HitTest(int x, int y) override;                      // slot 0x38, 0x1001012f
    virtual void SetForward(int forward) { m_forward = forward; } // slot 0x50, 0x1001003a

private:
    ShellItem *m_target;         // +0x28
    int m_ownFirst;              // +0x2c
    int m_forward;               // +0x30
};

#endif
