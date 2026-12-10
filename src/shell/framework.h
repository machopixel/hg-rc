/*
 * The shell's menu framework (HGSHELL 1.2): the application, its screens, the items on them and the actions that
 * events start. Ported from 1.2's classes as they are; each method names the original it comes from. The virtual
 * methods keep the original method-table order (slot offsets in the comments).
 */
#ifndef HG_SHELL_FRAMEWORK_H
#define HG_SHELL_FRAMEWORK_H

#include <cstdint>

#include "hgstring.h"

class ShellApp;
class ShellScreen;
class ShellDisplay;
class ShellNet;

/* An input or framework event (1.2: two words on the stack). Types seen: 0 enter, 2 resumed, 3 suspended, 4 mouse
 * moved, 5 pointer entered an item, 6 moved over an item, 7 pointer left an item, 8 left button down, 9 left button
 * up, 0xe movie finished, 0xf / 0x10 / 0x11 dragging over / within / out of an item, 0x12 dropped, 0x13 key down,
 * 0x14 character, 0x16..0x1f broadcast to every item, 0x20 timer, 0x21 every event. data: the key, or the pointer
 * (x in the low 16 bits, y in the high 16). */
struct ShellEvent {
    int type;
    int data;
};

/* --- actions: what an event bound to a screen or an item does (base 0x1001be60, method table 0x101a7ab0) --- */
class ShellAction {
public:
    ShellAction();                       // 0x1001be60
    virtual ~ShellAction();              // slot 0x00 (0x1001bf00 / 0x1001be8b)
    virtual void Run() = 0;              // slot 0x04
    virtual void Reset();                // slot 0x08 (0x1001beed: nothing)

    void SetEnabled(int enabled) { m_enabled = enabled; } // 0x1001be9f
    void SetArmed(int armed) { m_armed = armed; }   // 0x1001beb5
    int Enabled() const { return m_enabled; }       // 0x1001becb

protected:
    int m_enabled;   // +0x04
    int m_armed;     // +0x08
};

/* Sets one of the application's numbered values (0x10015f82, method table 0x101a7070). */
class SetValueAction : public ShellAction {
public:
    SetValueAction(ShellApp *app, int index, int value);
    void Run() override;                 // 0x10015fda

private:
    ShellApp *m_app;   // +0x0c
    int m_index;       // +0x10
    int m_value;       // +0x14
};

/* Goes to another screen (0x10014c29, method table 0x101a6f40). */
class GotoScreenAction : public ShellAction {
public:
    GotoScreenAction(ShellApp *app, int screen);
    void Run() override;                 // 0x10014c78

private:
    ShellApp *m_app;   // +0x0c
    int m_screen;      // +0x10
};

/* Goes to the screen held in one of the application's numbered values (0x10014cdf, method table 0x101a6f50). */
class GotoValueAction : public ShellAction {
public:
    GotoValueAction(ShellApp *app, int index);
    void Run() override;                 // 0x10014d2e

private:
    ShellApp *m_app;   // +0x0c
    int m_index;       // +0x10
};

/* Ends the multiplayer session (0x10019126, method table 0x101a7890): the session's slot 0x04. */
class EndSessionAction : public ShellAction {
public:
    explicit EndSessionAction(ShellNet *net);
    void Run() override;                 // 0x1001916c

private:
    ShellNet *m_net;   // +0x0c
};

/* a rectangle (16 bytes: left, top, right, bottom) */
struct ShellRect {
    int32_t left, top, right, bottom;
};

/* --- a list of pointers with a cursor (0x10026876, 0x10 bytes; nodes of 0xc bytes, 0x100267b0). The nodes are
 *     freed by the list; the data they point to is the owner's. --- */
struct ShellListNode {
    ShellListNode *prev;   // +0x00
    ShellListNode *next;   // +0x04
    void *data;            // +0x08
};

class ShellList {
public:
    ShellList() : m_count(0), m_cursor(nullptr), m_head(nullptr), m_tail(nullptr) {} // 0x10026876
    ~ShellList() { Clear(); }                                                     // 0x100268ab
    int Count() const { return m_count; }                                         // 0x10026e5a
    /* 0x10026dd8: the cursor to the first node; 0 when the list is empty */
    int First() { m_cursor = m_head; return m_head != nullptr; }
    /* 0x10026dfd: the cursor to the last node; 0 when the list is empty */
    int Last() { m_cursor = m_tail; return m_tail != nullptr; }
    /* 0x10026d67: the cursor to the next node; 0 (cursor kept) at the last */
    int Next()
    {
        int more = m_cursor != m_tail;

        if (more)
            m_cursor = m_cursor->next;
        return more;
    }
    /* 0x10026da0: the cursor to the node before; 0 (cursor kept) at the first */
    int Prev()
    {
        int more = m_cursor != m_head;

        if (more)
            m_cursor = m_cursor->prev;
        return more;
    }
    int AtLast() const { return m_cursor == m_tail; }                              // 0x10026e3e
    void *Get() const { return m_cursor == nullptr ? nullptr : m_cursor->data; }   // 0x10026cff
    ShellListNode *Cursor() const { return m_cursor; }                            // 0x10026900
    void SetCursor(ShellListNode *node) { m_cursor = node; }                      // 0x10026911
    void InsertAfter(void *data);      // 0x10026927: a new node after the cursor, which moves to it
    void InsertBefore(void *data);     // 0x10026a95: a new node before the cursor, which moves to it
    void *Remove();                    // 0x10026c02: the cursor's node taken out (its data returned)
    void *Swap(void *data);            // 0x10026d2d: the cursor's data replaced, the old one returned
    void Clear();                      // 0x10026e6a: every node freed

private:
    int m_count;              // +0x00
    ShellListNode *m_cursor;  // +0x04
    ShellListNode *m_head;    // +0x08
    ShellListNode *m_tail;    // +0x0c
};

/* --- an item on a screen (root class 0x1000f330, method table 0x101a6b58): shown flag, rectangle, focus. Items
 *     with event bindings derive from ShellBoundItem (items.h). --- */
class ShellItem {
public:
    ShellItem() {}                                           // 0x1000f330
    virtual ~ShellItem() {}                                  // slot 0x00 (0x1000f5e0 / 0x1000f393)
    virtual void Enter() { m_shown = 1; m_focused = 0; }     // slot 0x04, 0x1000f3a7: the screen is shown
    virtual void Leave() { m_shown = 0; }                    // slot 0x08, 0x1000f3c6
    virtual void Resume() { Draw(); }                        // slot 0x0c, 0x1000f3db: a popup over the screen closed
    virtual void Suspend() {}                                // slot 0x10, 0x1000f3f1: a popup opens over the screen
    virtual int Ready() { return 1; }                        // slot 0x14, 0x1000f501
    virtual int CanFocus() { return 0; }                     // slot 0x18, 0x1000f3fc
    virtual int Event(ShellEvent *event) = 0;                // slot 0x1c: nonzero when handled
    virtual void Draw() = 0;                                 // slot 0x20
    virtual void DragOver(ShellItem *, uint32_t *, int) {}   // slot 0x24, 0x1000f46b
    virtual void Drop(ShellItem *, uint32_t *) {}            // slot 0x28, 0x1000f478
    /* slots 0x2c / 0x34: a dragged thing over / dropped on the item (kind 0x10000: a gear part, view3d.h): the
       query and the answer (0x2c, nonzero when it can go there), the pointer and what to add (0x34) */
    virtual int Slot2c(int, void *, void *) { return 0; }    // slot 0x2c, 0x1000f485
    virtual void Slot30(int, int, int) {}                    // slot 0x30, 0x1000f494
    virtual void Slot34(void *, int, void *) {}              // slot 0x34, 0x1000f4a1
    virtual int HitTest(int x, int y);                       // slot 0x38, 0x1000f409: inside the rectangle, edges in
    virtual void Move(int dx, int dy);                       // slot 0x3c, 0x1000f447
    virtual void GetRect(ShellRect *rect) { *rect = m_rect; } // slot 0x40, 0x1000f4ae
    void SetFocused(int focused) { m_focused = focused; }    // 0x1000f4eb

protected:
    int m_shown = 0;                                         // +0x04
    ShellRect m_rect = {0, 0, 0, 0};                         // +0x08
    int m_focused = 0;                                       // +0x18
};

/* --- screens (base 0x1002f1a0, method table 0x101a7e18) --- */
class ShellScreen {
public:
    explicit ShellScreen(ShellApp *app);   // 0x1002f1a0
    virtual ~ShellScreen();                // slot 0x00
    virtual void Enter() = 0;              // slot 0x04
    virtual void Resume();                 // slot 0x08 (0x1002f24e: nothing)
    virtual void Leave() = 0;              // slot 0x0c
    virtual void Suspend();                // slot 0x10 (0x1002f243: nothing)
    virtual void Event(ShellEvent *event) = 0; // slot 0x14
    virtual void Redraw() = 0;             // slot 0x18
    virtual int Ready();                   // slot 0x1c (0x1002f233: 1)
    virtual int Kind();                    // slot 0x20 (0x1002f211: +0x08)

    int Sound() const { return m_sound; } // 0x1002f222: the sound loop the screen plays (-1 keep, -2 none)

protected:
    ShellApp *m_app;   // +0x04
    int m_kind;        // +0x08
    int m_sound;       // +0x0c sound table number
};

/* One binding of an event to an action (9 bytes in 1.2: event, key, action). */
struct ShellBinding {
    int event;
    char key;
    ShellAction *action;
};

/* The usual screen: a background picture, items and event bindings (0x100277c5, method table 0x101a7ce8). */
class ItemScreen : public ShellScreen {
public:
    ItemScreen(ShellApp *app, int background, int sound, int items, int bindings); // 0x100277c5 / 0x1002798a
    ~ItemScreen() override;                // 0x10029400 / 0x10027839
    void Enter() override;                 // 0x10027bea
    void Resume() override;                // 0x10027ab4
    void Leave() override;                 // 0x10027e23
    void Suspend() override;               // 0x10027b92
    void Event(ShellEvent *event) override; // 0x10027ff6
    void Redraw() override;                // 0x10027f1c
    int Ready() override;                  // 0x10028a4c
    virtual void SetItem(int index, ShellItem *item);                          // slot 0x24, 0x1002894b
    virtual void SetBinding(int index, int event, ShellAction *action, char key); // slot 0x28, 0x100289ab
    virtual void SetDefaultFocus(ShellItem *item);                             // slot 0x2c, 0x10028aff
    virtual ShellItem *Focused();                                              // slot 0x30, 0x10028ba3

protected:
    int ItemAt(ShellEvent *event);         // 0x10028b15

    ShellItem *m_dragged;     // +0x10 item the left button went down on
    int m_active;             // +0x14
    int m_background;         // +0x18 resource number
    int m_bindingCount;       // +0x1c
    ShellBinding *m_bindings; // +0x20
    int m_hasTimer;           // +0x24 a binding for event 0x20
    int m_itemCount;          // +0x28
    ShellItem **m_items;      // +0x2c
    ShellItem *m_hover;       // +0x30 item under the pointer
    ShellItem *m_defaultFocus; // +0x34
    ShellItem *m_focus;       // +0x38 keyboard focus
};

/* A popup: an item screen drawn in a rectangle over the screen under it, its items placed relative to the
 * rectangle's corner (0x10028f08, method table 0x101a7d48, 0x4c bytes; kind 3). */
class PopupScreen : public ItemScreen {
public:
    PopupScreen(ShellApp *app, const ShellRect *rect, int background, int sound, int items, int bindings); // 0x10028f08
    ~PopupScreen() override;               // 0x10029460 / 0x10028f9b
    void Enter() override;                 // 0x10028fb7
    void Redraw() override;                // 0x1002914b
    void SetItem(int index, ShellItem *item) override; // slot 0x24, 0x1002922c

protected:
    ShellRect m_rect;          // +0x3c
};

/* --- the application (base 0x1002979f, method table 0x101a7da8) --- */
class ShellApp {
public:
    ShellApp();                              // 0x1002979f
    virtual ~ShellApp();                     // slot 0x00 (0x10029fa0 / 0x10029942)
    virtual void Slot04();                   // slot 0x04 (0x10029a45: nothing)
    virtual void LeaveScreen();              // slot 0x08, 0x10029a50
    virtual void Launch() = 0;               // slot 0x0c
    virtual void Start();                    // slot 0x10, 0x10029c72
    virtual void Goto(int screen);           // slot 0x14, 0x10029a8a
    virtual void Push(int screen);           // slot 0x18, 0x10029b36
    virtual void Pop();                      // slot 0x1c, 0x10029bde
    virtual ShellNet *Net() = 0;             // slot 0x20

    /* 0x10029680: the second half of the constructor */
    void Setup(void *instance, int a, int b, int c, int values, int lists, int strings);

    ShellDisplay *Display() const { return m_display; }      // 0x10029c8f
    ShellScreen *Current() const { return m_current; }       // 0x10029f78
    int CurrentId() const { return m_currentId; }            // 0x10029f89
    int Popup() const { return m_popup; }                    // 0x10029c61
    void SetValue(int index, int value) { m_values[index] = value; } // 0x10029ca0
    int Value(int index) const { return m_values[index]; }  // 0x10029cbc
    int HasString(int index) const { return m_strings[index] != nullptr; } // 0x10029f59
    const HgString *String(int index) const;                 // 0x10029ee7
    void SetString(int index, const HgString &text);         // 0x10029d0a
    void ClearString(int index);                             // 0x10029e07 with no text: the string taken away

protected:
    ShellDisplay *m_display;   // +0x04
    ShellScreen **m_screens;   // +0x08 by screen number
    int m_startId;             // +0x0c
    ShellScreen *m_current;    // +0x10
    ShellScreen *m_previous;   // +0x14 under a popup
    int m_currentId;           // +0x18
    int m_previousId;          // +0x1c
    void *m_instance;          // +0x20
    int m_music;               // +0x24 track playing, -2 none
    int m_popup;               // +0x28
    int *m_values;             // +0x2c
    int *m_lists;              // +0x30
    HgString **m_strings;      // +0x34
    int m_valueCount;          // +0x38
    int m_listCount;           // +0x3c
    int m_stringCount;         // +0x40
};

#endif
