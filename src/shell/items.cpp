/*
 * The shell's items (items.h), ported from HGSHELL 1.2.
 * Deviations: the event that Enter and Leave send themselves carries data 0 (1.2 left a stack leftover there; no
 * binding reads it for those events), and the button's pressed flag starts at 0 (1.2 left it unset until Enter).
 */
#include "items.h"

#include "display.h"

/* ---------------------------------------------------------------- the item with bindings */

/* FUNCTION: HGSHELL 0x1000d650 */
ShellBoundItem::ShellBoundItem()
{
    m_bindingCount = 0;
    m_bindings = nullptr;
    m_rect = {0, 0, 0, 0};
    m_shown = 0;
    m_enabled = 0;
}

/* FUNCTION: HGSHELL 0x1000d6db */
ShellBoundItem::ShellBoundItem(int bindings, const ShellRect *rect)
{
    m_rect = *rect;
    m_shown = 0;
    MakeBindings(bindings);
    m_enabled = 1;
}

void ShellBoundItem::MakeBindings(int count)
{
    m_bindingCount = count;
    if (m_bindingCount == 0) {
        m_bindings = nullptr;
    } else {
        m_bindings = new ShellBinding[m_bindingCount];
        for (int i = 0; i < m_bindingCount; i++) {
            m_bindings[i].event = 0;    /* 1.2 cleared only the action */
            m_bindings[i].key = 0;
            m_bindings[i].action = nullptr;
        }
    }
}

/* FUNCTION: HGSHELL 0x1000d7c7 */
ShellBoundItem::~ShellBoundItem()
{
    if (m_bindings != nullptr) {
        for (int i = 0; i < m_bindingCount; i++) {
            if (m_bindings[i].action != nullptr)
                delete m_bindings[i].action;
        }
        delete[] m_bindings;
    }
}

/* FUNCTION: HGSHELL 0x1000d899 */
void ShellBoundItem::Enter()
{
    ShellEvent event = {0, 0};

    ShellItem::Enter();
    Event(&event);
}

/* FUNCTION: HGSHELL 0x1000d8c4 */
void ShellBoundItem::Leave()
{
    ShellEvent event = {1, 0};

    Event(&event);
    ShellItem::Leave();
}

/* FUNCTION: HGSHELL 0x1000d8ef: runs the actions whose binding matches; 1 when one ran */
int ShellBoundItem::Event(ShellEvent *event)
{
    int handled = 0;

    if (m_shown == 0)
        return 0;
    for (int i = 0; i < m_bindingCount; i++) {
        ShellBinding *b = &m_bindings[i];

        if (b->action == nullptr)
            continue;
        if (b->action->Enabled() == 0 ||
            (b->event != 0x21 &&
             (b->event != event->type ||
              ((event->type == 0x13 || event->type == 0x14) && b->key != '\0' && event->data != (int)b->key)))) {
            b->action->SetArmed(0);
        } else {
            handled = 1;
            b->action->SetArmed(1);
            b->action->Run();
        }
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x1000da35 */
void ShellBoundItem::Draw()
{
    if (m_shown != 0 && m_bindings != nullptr) {
        for (int i = 0; i < m_bindingCount; i++) {
            if (m_bindings[i].action != nullptr)
                m_bindings[i].action->Reset();
        }
    }
}

/* FUNCTION: HGSHELL 0x1000dc39: every binding has its action */
int ShellBoundItem::Ready()
{
    int ready = 1;

    for (int i = 0; ready != 0 && i < m_bindingCount; i++) {
        if (m_bindings[i].action == nullptr)
            ready = 0;
    }
    return ready;
}

/* FUNCTION: HGSHELL 0x1000dabc */
void ShellBoundItem::Disable(int binding)
{
    if (binding >= 0) {
        m_bindings[binding].action->SetEnabled(0);
        m_bindings[binding].action->SetArmed(0);
    } else {
        m_enabled = 0;
        for (int i = 0; i < m_bindingCount; i++) {
            m_bindings[i].action->SetEnabled(0);
            m_bindings[i].action->SetArmed(0);
        }
    }
}

/* FUNCTION: HGSHELL 0x1000db58 */
void ShellBoundItem::Enable(int binding)
{
    if (binding >= 0) {
        m_bindings[binding].action->SetEnabled(1);
        m_bindings[binding].action->SetArmed(1);
    } else {
        m_enabled = 1;
        for (int i = 0; i < m_bindingCount; i++) {
            m_bindings[i].action->SetEnabled(1);
            m_bindings[i].action->SetArmed(1);
        }
    }
}

/* FUNCTION: HGSHELL 0x1000dbf4 */
void ShellBoundItem::SetBinding(int index, int event, ShellAction *action, char key)
{
    m_bindings[index].event = event;
    m_bindings[index].key = key;
    m_bindings[index].action = action;
}

/* ---------------------------------------------------------------- the button */

/* FUNCTION: HGSHELL 0x1000f68f */
ShellButton::ShellButton(int bindings, const ShellRect *rect, ShellDisplay *display, int disabledPicture,
                         int normalPicture, int hoverPicture, int pressedPicture, int presentOnPress)
{
    m_bindingCount = bindings;
    m_normalPicture = normalPicture;
    m_hoverPicture = hoverPicture;
    m_disabledPicture = disabledPicture;
    m_pressedPicture = pressedPicture;
    m_presentOnPress = presentOnPress;
    m_display = display;
    m_enabled = 1;
    m_hover = 0;
    m_pressed = 0;      /* see the top */
    m_rect = *rect;
    m_visible = 1;
    m_ownRects = 0;
    m_disabledRect = m_normalRect = m_hoverRect = m_pressedRect = {0, 0, 0, 0};
    MakeBindings(bindings);
}

/* FUNCTION: HGSHELL 0x1000f7ce */
ShellButton::ShellButton(int bindings, const ShellRect *rect, ShellDisplay *display, int disabledPicture,
                         int normalPicture, int hoverPicture, int pressedPicture, const ShellRect *disabledRect,
                         const ShellRect *normalRect, const ShellRect *hoverRect, const ShellRect *pressedRect,
                         int presentOnPress)
{
    m_bindingCount = bindings;
    m_normalPicture = normalPicture;
    m_hoverPicture = hoverPicture;
    m_disabledPicture = disabledPicture;
    m_pressedPicture = pressedPicture;
    m_presentOnPress = presentOnPress;
    m_display = display;
    m_enabled = 1;
    m_hover = 0;
    m_pressed = 0;      /* see the top */
    m_rect = *rect;
    m_visible = 1;
    m_ownRects = 1;
    m_normalRect = *normalRect;
    m_hoverRect = *hoverRect;
    m_disabledRect = *disabledRect;
    m_pressedRect = *pressedRect;
    MakeBindings(bindings);
}

/* FUNCTION: HGSHELL 0x1000f9a5 */
void ShellButton::Enter()
{
    ShellBoundItem::Enter();
    m_hover = 0;
    m_pressed = 0;
}

/* FUNCTION: HGSHELL 0x1000f9d2 */
void ShellButton::Resume()
{
    m_hover = 0;
    m_pressed = 0;
    ShellItem::Resume();
}

/* FUNCTION: HGSHELL 0x1000f9ff */
void ShellButton::Suspend()
{
    m_hover = 0;
    m_pressed = 0;
}

/* FUNCTION: HGSHELL 0x1000fa24: the pointer coming over, leaving, pressing and releasing changes the picture; then
 * the bindings, while enabled */
int ShellButton::Event(ShellEvent *event)
{
    int handled = 0;

    if (m_shown != 0 && m_visible != 0) {
        switch (event->type) {
        case 5:
            m_hover = 1;
            Draw();
            break;
        case 7:
            m_hover = 0;
            Draw();
            break;
        case 8:
            m_pressed = 1;
            Draw();
            if (m_presentOnPress != 0)
                m_display->Present();
            break;
        case 9:
            m_pressed = 0;
            Draw();
            break;
        }
        if (m_enabled != 0)
            handled = ShellBoundItem::Event(event);
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x1000fbeb */
void ShellButton::Draw()
{
    if (m_shown == 0 || m_visible == 0)
        return;
    if (m_enabled == 0) {
        m_display->DrawResource(m_disabledPicture, m_ownRects == 0 ? &m_rect : &m_disabledRect);
        return;
    }
    if (m_hover == 0)
        m_display->DrawResource(m_normalPicture, m_ownRects == 0 ? &m_rect : &m_normalRect);
    else if (m_pressed == 0)
        m_display->DrawResource(m_hoverPicture, m_ownRects == 0 ? &m_rect : &m_hoverRect);
    else
        m_display->DrawResource(m_pressedPicture, m_ownRects == 0 ? &m_rect : &m_pressedRect);
    if (m_bindings != nullptr) {
        for (int i = 0; i < m_bindingCount; i++) {
            if (m_bindings[i].action != nullptr)
                m_bindings[i].action->Reset();
        }
    }
}

/* FUNCTION: HGSHELL 0x1000fe05 */
int ShellButton::HitTest(int x, int y)
{
    if (m_visible == 0)
        return 0;
    return ShellItem::HitTest(x, y);
}

/* FUNCTION: HGSHELL 0x1000fd98 */
void ShellButton::Disable(int binding)
{
    ShellBoundItem::Disable(binding);
    if (binding < 0)
        Draw();
}

/* FUNCTION: HGSHELL 0x1000fdc2 */
void ShellButton::Enable(int binding)
{
    ShellBoundItem::Enable(binding);
    if (binding < 0)
        Draw();
}
