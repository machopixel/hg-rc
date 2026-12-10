/*
 * The shell's items (HGSHELL 1.2), as the screens use them: the item with event bindings that every active item
 * derives from, and the picture button.
 */
#ifndef HG_SHELL_ITEMS_H
#define HG_SHELL_ITEMS_H

#include "framework.h"

class ShellDisplay;

/* An item with event bindings (0x1000d650 / 0x1000d6db, method table 0x101a6a30): an event that matches a binding
 * runs its action while the item is enabled. */
class ShellBoundItem : public ShellItem {
public:
    ShellBoundItem();                                        // 0x1000d650
    ShellBoundItem(int bindings, const ShellRect *rect);     // 0x1000d6db
    ~ShellBoundItem() override;                              // slot 0x00 (0x1000dd60 / 0x1000d7c7)
    void Enter() override;                                   // slot 0x04, 0x1000d899
    void Leave() override;                                   // slot 0x08, 0x1000d8c4
    int Ready() override;                                    // slot 0x14, 0x1000dc39
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x1000d8ef
    void Draw() override;                                    // slot 0x20, 0x1000da35
    virtual int IsEnabled() { return m_enabled; }            // slot 0x44, 0x1000daab
    virtual void Disable(int binding);                       // slot 0x48, 0x1000dabc: -1 the item, else one binding
    virtual void Enable(int binding);                        // slot 0x4c, 0x1000db58

    void SetBinding(int index, int event, ShellAction *action, char key); // 0x1000dbf4

protected:
    void MakeBindings(int count);                            // the allocation 0x1000d6db and the button share

    int m_enabled;                                           // +0x1c
    int m_bindingCount;                                      // +0x20
    ShellBinding *m_bindings;                                // +0x24
};

/* A button drawn from four pictures: disabled, normal, under the pointer, pressed (0x1000f68f, 0x90 bytes,
 * method table 0x101a6ba0). */
class ShellButton : public ShellBoundItem {
public:
    /* 0x1000f68f */
    ShellButton(int bindings, const ShellRect *rect, ShellDisplay *display, int disabledPicture, int normalPicture,
                int hoverPicture, int pressedPicture, int presentOnPress);
    /* 0x1000f7ce: each picture drawn in its own rectangle (the tour's squad screens 2 and 9) */
    ShellButton(int bindings, const ShellRect *rect, ShellDisplay *display, int disabledPicture, int normalPicture,
                int hoverPicture, int pressedPicture, const ShellRect *disabledRect, const ShellRect *normalRect,
                const ShellRect *hoverRect, const ShellRect *pressedRect, int presentOnPress);
    void Enter() override;                                   // slot 0x04, 0x1000f9a5
    void Resume() override;                                  // slot 0x0c, 0x1000f9d2
    void Suspend() override;                                 // slot 0x10, 0x1000f9ff
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x1000fa24
    void Draw() override;                                    // slot 0x20, 0x1000fbeb
    int HitTest(int x, int y) override;                      // slot 0x38, 0x1000fe05
    void Disable(int binding) override;                      // slot 0x48, 0x1000fd98
    void Enable(int binding) override;                       // slot 0x4c, 0x1000fdc2
    void SetVisible(int visible) { m_visible = visible; }    // 0x1000fdec: hidden, the button is not drawn

protected:
    int m_disabledPicture;     // +0x28
    int m_normalPicture;       // +0x2c
    int m_hoverPicture;        // +0x30
    int m_pressedPicture;      // +0x34
    int m_ownRects;            // +0x38: draw each picture in its own rectangle below (0x1000f7ce)
    ShellRect m_disabledRect;  // +0x3c
    ShellRect m_normalRect;    // +0x4c
    ShellRect m_hoverRect;     // +0x5c
    ShellRect m_pressedRect;   // +0x6c
    ShellDisplay *m_display;   // +0x7c
    int m_pressed;             // +0x80
    int m_hover;               // +0x84
    int m_visible;             // +0x88
    int m_presentOnPress;      // +0x8c
};

#endif
