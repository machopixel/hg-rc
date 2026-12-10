/*
 * The shell's menu framework (framework.h), ported from HGSHELL 1.2.
 */
#include "framework.h"

#include <new>

#include "display.h"
#include "shellnet.h"

/* ---------------------------------------------------------------- actions */

/* FUNCTION: HGSHELL 0x1001be60 */
ShellAction::ShellAction()
{
    m_enabled = 1;
    m_armed = 1;
}

/* FUNCTION: HGSHELL 0x1001be8b */
ShellAction::~ShellAction() {}

/* FUNCTION: HGSHELL 0x1001beed */
void ShellAction::Reset() {}

/* FUNCTION: HGSHELL 0x1000f409 (with 0x10002f00): the point inside the rectangle, its edges included */
int ShellItem::HitTest(int x, int y)
{
    if (x < m_rect.left || m_rect.right < x || y < m_rect.top || m_rect.bottom < y)
        return 0;
    return 1;
}

/* FUNCTION: HGSHELL 0x1000f447 (with 0x10002f40) */
void ShellItem::Move(int dx, int dy)
{
    m_rect.left += dx;
    m_rect.right += dx;
    m_rect.top += dy;
    m_rect.bottom += dy;
}

/* FUNCTION: HGSHELL 0x10015f82 */
SetValueAction::SetValueAction(ShellApp *app, int index, int value) : m_app(app), m_index(index), m_value(value) {}

/* FUNCTION: HGSHELL 0x10015fda */
void SetValueAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_value);
}

/* FUNCTION: HGSHELL 0x10014c29 */
GotoScreenAction::GotoScreenAction(ShellApp *app, int screen) : m_app(app), m_screen(screen) {}

/* FUNCTION: HGSHELL 0x10014c78 */
void GotoScreenAction::Run()
{
    if (m_enabled != 0) {
        m_app->Display()->Present();
        m_app->Goto(m_screen);
    }
}

/* FUNCTION: HGSHELL 0x10014cdf */
GotoValueAction::GotoValueAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x10014d2e: the picture is shown first, enabled or not */
void GotoValueAction::Run()
{
    m_app->Display()->Present();
    if (m_enabled != 0)
        m_app->Goto(m_app->Value(m_index));
}

/* FUNCTION: HGSHELL 0x10019126 */
EndSessionAction::EndSessionAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x1001916c */
void EndSessionAction::Run()
{
    if (m_enabled != 0)
        m_net->Destroy();
}

/* ---------------------------------------------------------------- the list */

/* FUNCTION: HGSHELL 0x10026927: a new node after the cursor (the first node of an empty list, or the new last one),
 * the cursor moved to it */
void ShellList::InsertAfter(void *data)
{
    ShellListNode *node = new ShellListNode;

    node->data = data;
    if (m_cursor == nullptr) {
        node->prev = nullptr;
        node->next = nullptr;
        m_cursor = m_tail = m_head = node;
    } else {
        node->prev = m_cursor;      /* 0x100267b0 links the node between its two neighbours */
        node->next = m_cursor == m_tail ? nullptr : m_cursor->next;
        if (node->prev != nullptr)
            node->prev->next = node;
        if (node->next != nullptr)
            node->next->prev = node;
        if (m_cursor == m_tail)
            m_tail = node;
        m_cursor = node;
    }
    m_count++;
}

/* FUNCTION: HGSHELL 0x10026a95: a new node before the cursor (the first node of an empty list, or the new first
 * one), the cursor moved to it */
void ShellList::InsertBefore(void *data)
{
    ShellListNode *node = new ShellListNode;

    node->data = data;
    if (m_cursor == nullptr) {
        node->prev = nullptr;
        node->next = nullptr;
        m_cursor = m_tail = m_head = node;
    } else {
        node->prev = m_cursor == m_head ? nullptr : m_cursor->prev;
        node->next = m_cursor;
        if (node->prev != nullptr)
            node->prev->next = node;
        if (node->next != nullptr)
            node->next->prev = node;
        if (m_cursor == m_head)
            m_head = node;
        m_cursor = node;
    }
    m_count++;
}

/* FUNCTION: HGSHELL 0x10026c02: the cursor's node unlinked and freed, its data returned (0 for no cursor); the
 * cursor goes to the node after a first node, else to the node before */
void *ShellList::Remove()
{
    ShellListNode *node = m_cursor;
    void *data;

    if (node == nullptr)
        return nullptr;
    data = node->data;
    node->data = nullptr;
    if (node == m_head) {
        if (node == m_tail) {
            m_tail = m_head = m_cursor = nullptr;
        } else {
            m_cursor = node->next;
            m_head = m_cursor;
        }
    } else {
        m_cursor = node->prev;
        if (node == m_tail)
            m_tail = m_cursor;
    }
    /* 0x1002682c */
    if (node->next != nullptr)
        node->next->prev = node->prev;
    if (node->prev != nullptr)
        node->prev->next = node->next;
    delete node;
    m_count--;
    return data;
}

/* FUNCTION: HGSHELL 0x10026d2d */
void *ShellList::Swap(void *data)
{
    void *old = nullptr;

    if (m_cursor != nullptr) {
        old = m_cursor->data;
        m_cursor->data = data;
    }
    return old;
}

/* FUNCTION: HGSHELL 0x10026e6a */
void ShellList::Clear()
{
    m_cursor = m_head;
    while (m_cursor != nullptr) {
        ShellListNode *node = m_cursor;

        m_cursor = m_cursor->next;
        delete node;
    }
    m_count = 0;
    m_tail = nullptr;
    m_head = nullptr;
    m_cursor = nullptr;
}

/* ---------------------------------------------------------------- screens */

/* FUNCTION: HGSHELL 0x1002f1a0 */
ShellScreen::ShellScreen(ShellApp *app)
{
    (void)app; /* the original clears +0x04; each screen's constructor stores the application after */
    m_app = nullptr;
    m_kind = 0;
    m_sound = 0;
}

/* FUNCTION: HGSHELL 0x1002f1ec */
ShellScreen::~ShellScreen() {}

/* FUNCTION: HGSHELL 0x1002f24e */
void ShellScreen::Resume() {}

/* FUNCTION: HGSHELL 0x1002f243 */
void ShellScreen::Suspend() {}

/* FUNCTION: HGSHELL 0x1002f233 */
int ShellScreen::Ready() { return 1; }

/* FUNCTION: HGSHELL 0x1002f211 */
int ShellScreen::Kind() { return m_kind; }

/* FUNCTION: HGSHELL 0x100277c5 (with 0x1002798a) */
ItemScreen::ItemScreen(ShellApp *app, int background, int sound, int items, int bindings) : ShellScreen(app)
{
    int i;

    m_background = background;
    m_sound = sound;
    m_itemCount = items;
    m_bindingCount = bindings;
    m_hover = nullptr;
    m_defaultFocus = nullptr;
    m_hasTimer = 0;
    m_active = 0;
    m_app = app;
    m_dragged = nullptr;
    if (m_itemCount == 0) {
        m_items = nullptr;
    } else {
        m_items = static_cast<ShellItem **>(operator new(m_itemCount * sizeof(ShellItem *)));
        for (i = 0; i < m_itemCount; i++)
            m_items[i] = nullptr;
    }
    if (m_bindingCount == 0) {
        m_bindings = nullptr;
    } else {
        m_bindings = static_cast<ShellBinding *>(operator new(m_bindingCount * sizeof(ShellBinding)));
        for (i = 0; i < m_bindingCount; i++)
            m_bindings[i].action = nullptr;
    }
    /* 0x100277c5 after 0x1002798a */
    m_kind = 0;
    m_focus = nullptr;
}

/* FUNCTION: HGSHELL 0x10027839 */
ItemScreen::~ItemScreen()
{
    int i;

    if (m_items != nullptr) {
        for (i = 0; i < m_itemCount; i++)
            if (m_items[i] != nullptr)
                delete m_items[i];
        operator delete(m_items);
    }
    if (m_bindings != nullptr) {
        for (i = 0; i < m_bindingCount; i++)
            if (m_bindings[i].action != nullptr)
                delete m_bindings[i].action;
        operator delete(m_bindings);
    }
}

/* FUNCTION: HGSHELL 0x10027bea */
void ItemScreen::Enter()
{
    ShellDisplay *display = m_app->Display();
    ShellNet *net = m_app->Net();
    int i;

    m_active = 1;
    display->DrawBackground(m_background);
    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Enter();
    for (i = 0; i < m_bindingCount; i++) {
        if (m_bindings[i].action != nullptr && (m_bindings[i].event == 0 || m_bindings[i].event == 0x21)) {
            m_bindings[i].action->SetArmed(1);
            m_bindings[i].action->Run();
            net->Pump();
        }
    }
    m_focus = m_defaultFocus;
    if (m_focus == nullptr) {
        for (i = 0; i < m_itemCount; i++)
            if (m_items[i]->CanFocus() != 0)
                break;
        if (i < m_itemCount)
            m_focus = m_items[i];
    }
    if (m_focus != nullptr)
        m_focus->SetFocused(1);
    for (i = 0; i < m_itemCount; i++) {
        if (m_items[i] != nullptr) {
            m_items[i]->Draw();
            net->Pump();
        }
    }
    display->Present();
    m_dragged = nullptr;
    m_hover = nullptr;
    Shell_FlushClicks();
}

/* FUNCTION: HGSHELL 0x10027ab4 */
void ItemScreen::Resume()
{
    ShellEvent event;
    int i;

    m_app->Display()->DrawBackground(m_background);
    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Resume();
    for (i = 0; i < m_bindingCount; i++)
        if (m_bindings[i].action != nullptr)
            m_bindings[i].action->Reset();
    event.type = 2;
    event.data = 0;     /* 1.2 left it unset (the first screen to come back from a popup is 0x41) */
    Event(&event);
}

/* FUNCTION: HGSHELL 0x10027e23 */
void ItemScreen::Leave()
{
    int i;

    m_app->Display()->StopSound();
    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Leave();
    for (i = 0; i < m_bindingCount; i++)
        if (m_bindings[i].action != nullptr && (m_bindings[i].event == 1 || m_bindings[i].event == 0x21))
            m_bindings[i].action->Run();
    m_hover = nullptr;
    m_active = 0;
}

/* FUNCTION: HGSHELL 0x10027b92 */
void ItemScreen::Suspend()
{
    int i;

    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Suspend();
}

/* FUNCTION: HGSHELL 0x10027f1c */
void ItemScreen::Redraw()
{
    int i;

    m_app->Display()->DrawBackground(m_background);
    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Draw();
    for (i = 0; i < m_bindingCount; i++)
        if (m_bindings[i].action != nullptr)
            m_bindings[i].action->Reset();
    m_app->Display()->Present();
}

/* FUNCTION: HGSHELL 0x10028a4c */
int ItemScreen::Ready()
{
    int ready = 1;
    int i;

    for (i = 0; ready != 0 && i < m_itemCount; i++) {
        if (m_items[i] == nullptr)
            ready = 0;
        else
            ready = m_items[i]->Ready();
    }
    for (i = 0; ready != 0 && i < m_bindingCount; i++)
        if (m_bindings[i].action == nullptr)
            ready = 0;
    return ready;
}

/* FUNCTION: HGSHELL 0x1002894b */
void ItemScreen::SetItem(int index, ShellItem *item)
{
    if (m_items[index] != nullptr)
        delete m_items[index];
    m_items[index] = item;
}

/* FUNCTION: HGSHELL 0x100289ab */
void ItemScreen::SetBinding(int index, int event, ShellAction *action, char key)
{
    if (m_bindings[index].action != nullptr)
        delete m_bindings[index].action;
    m_bindings[index].event = event;
    m_bindings[index].key = key;
    m_bindings[index].action = action;
    if (event == 0x20)
        m_hasTimer = 1;
}

/* FUNCTION: HGSHELL 0x10028aff */
void ItemScreen::SetDefaultFocus(ShellItem *item) { m_defaultFocus = item; }

/* ---------------------------------------------------------------- popups */

/* FUNCTION: HGSHELL 0x10028f08 */
PopupScreen::PopupScreen(ShellApp *app, const ShellRect *rect, int background, int sound, int items, int bindings)
    : ItemScreen(app, background, sound, items, bindings)
{
    m_rect = *rect;
    m_kind = 3;
}

/* FUNCTION: HGSHELL 0x10028f9b */
PopupScreen::~PopupScreen() {}

/* FUNCTION: HGSHELL 0x10028fb7: as an item screen's, but the background is drawn in the rectangle over the
 * picture already shown, the bound actions run without arming and without the session's pump, the focus is only
 * the default one, and no clicks are dropped */
void PopupScreen::Enter()
{
    ShellDisplay *display = m_app->Display();
    int i;

    m_active = 1;
    display->DrawResource(m_background, &m_rect);
    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Enter();
    for (i = 0; i < m_bindingCount; i++) {
        if (m_bindings[i].action != nullptr && (m_bindings[i].event == 0 || m_bindings[i].event == 0x21))
            m_bindings[i].action->Run();
    }
    m_focus = m_defaultFocus;
    if (m_focus != nullptr)
        m_focus->SetFocused(1);
    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Draw();
    m_app->Display()->Present();
    m_dragged = nullptr;
    m_hover = nullptr;
}

/* FUNCTION: HGSHELL 0x1002914b */
void PopupScreen::Redraw()
{
    int i;

    m_app->Display()->DrawResource(m_background, &m_rect);
    for (i = 0; i < m_itemCount; i++)
        if (m_items[i] != nullptr)
            m_items[i]->Draw();
    for (i = 0; i < m_bindingCount; i++)
        if (m_bindings[i].action != nullptr)
            m_bindings[i].action->Reset();
    m_app->Display()->Present();
}

/* FUNCTION: HGSHELL 0x1002922c: the item is moved by the rectangle's corner */
void PopupScreen::SetItem(int index, ShellItem *item)
{
    if (m_items[index] != nullptr)
        delete m_items[index];
    m_items[index] = item;
    item->Move(m_rect.left, m_rect.top);
}

/* FUNCTION: HGSHELL 0x10028ba3 */
ShellItem *ItemScreen::Focused()
{
    if (m_hover == nullptr)
        return m_focus;
    return m_hover;
}

/* FUNCTION: HGSHELL 0x10028b15: the item under the event's pointer, or -1 */
int ItemScreen::ItemAt(ShellEvent *event)
{
    int x = (int)((uint32_t)event->data & 0xffff);   /* both halves unsigned */
    int y = (int)((uint32_t)event->data >> 16);
    int i;

    for (i = 0; i < m_itemCount; i++)
        if (m_items[i]->HitTest(x, y) != 0)
            break;
    if (i == m_itemCount)
        i = -1;
    return i;
}

/*
 * FUNCTION: HGSHELL 0x10027ff6
 * The screen's event handling: the timer, Tab between focusable items, keys to the item under the pointer, the
 * pointer entering / leaving / dragging over items, then the screen's own bindings and the focused item.
 */
void ItemScreen::Event(ShellEvent *event)
{
    ShellItem *leftDrag = nullptr;   /* an item the drag just left */
    int handled = 0;
    ShellEvent notice;
    uint32_t pos[2];
    int i;
    int j;
    int hit;

    /* 1.2 left the notices' data unset (a stack leftover); they carry the event's */
    notice.data = event->data;
    if (event->type == 0x20) {
        if (m_hasTimer != 0) {
            for (i = 0; i < m_bindingCount; i++)
                if (m_bindings[i].event == 0x20)
                    m_bindings[i].action->Run();
            m_app->Display()->Present();
        }
        return;
    }

    if (event->type == 0x13 || event->type == 0x14) {
        if (event->data == 9 && event->type == 0x14) {
            /* Tab: the next item that takes the focus */
            if (m_focus == nullptr) {
                for (j = 0; j < m_itemCount && m_items[j]->CanFocus() == 0; j++)
                    ;
                if (j < m_itemCount) {
                    m_focus = m_items[j];
                    m_focus->SetFocused(1);
                    m_focus->Draw();
                }
            } else {
                for (i = 0; m_items[i] != m_focus; i++)
                    ;
                j = i;
                do {
                    j++;
                    if (m_itemCount <= j)
                        break;
                } while (m_items[j]->CanFocus() == 0);
                if (j == m_itemCount)
                    for (j = 0; j < i && m_items[j]->CanFocus() == 0; j++)
                        ;
                if (i != j) {
                    m_focus->SetFocused(0);
                    m_focus->Draw();
                    m_focus = m_items[j];
                    m_focus->SetFocused(1);
                    m_focus->Draw();
                }
            }
            handled = 1;
        } else if (m_hover != nullptr && (m_focus == nullptr || m_hover->CanFocus() == 0)) {
            handled = m_hover->Event(event);
        }
    } else if (event->type < 0x16 || 0x1f < event->type) {
        if (event->type == 0xe) {
            m_app->Display()->StopMovie();
        } else {
            hit = ItemAt(event);
            if (m_hover == nullptr) {
                if (hit != -1) {
                    m_hover = m_items[hit];
                    if (m_dragged == nullptr || m_dragged == m_hover) {
                        notice.type = 5;
                        m_hover->Event(&notice);
                        if (event->type != 4)
                            handled = m_hover->Event(event);
                    } else {
                        notice.type = 0xf;
                        m_hover->Event(&notice);
                    }
                }
            } else if (hit == -1) {
                if (m_dragged == nullptr) {
                    notice.type = 7;
                    handled = m_hover->Event(&notice);
                    m_hover = nullptr;
                } else {
                    notice.type = 0x11;
                    m_hover->Event(&notice);
                    leftDrag = m_hover;
                    m_hover = nullptr;
                }
            } else if (m_hover == m_items[hit]) {
                if (m_dragged == nullptr) {
                    if (event->type == 4)
                        event->type = 6;
                    handled = m_hover->Event(event);
                } else if (event->type == 4) {
                    event->type = 0x10;
                    m_hover->Event(event);
                } else if (event->type == 9) {
                    handled = m_hover->Event(event);
                }
            } else {
                if (m_dragged == nullptr || m_hover == m_dragged) {
                    notice.type = 7;
                } else {
                    notice.type = 0x11;
                    leftDrag = m_hover;
                }
                m_hover->Event(&notice);
                m_hover = m_items[hit];
                if (m_dragged == nullptr || m_hover == m_dragged)
                    notice.type = 5;
                else
                    notice.type = 0xf;
                m_hover->Event(&notice);
                if (m_dragged == nullptr && event->type != 4)
                    handled = m_hover->Event(event);
            }

            if (event->type == 8) {
                m_dragged = m_hover;
                if (m_hover != nullptr && m_hover != m_focus && m_hover->CanFocus() != 0) {
                    if (m_focus != nullptr) {
                        m_focus->SetFocused(0);
                        m_focus->Draw();
                    }
                    m_focus = m_hover;
                    m_focus->SetFocused(1);
                    m_focus->Draw();
                }
            } else if (m_dragged != nullptr) {
                pos[0] = (uint32_t)event->data & 0xffff;
                pos[1] = (uint32_t)event->data >> 16;
                if (event->type == 9) {
                    m_dragged->Drop(m_hover, pos);
                    m_dragged = nullptr;
                    notice.type = 0x12;
                    if (m_hover != nullptr)
                        m_hover->Event(&notice);
                } else if (event->type == 7 || event->type == 5 || event->type == 4 || event->type == 6 ||
                           event->type == 0xf || event->type == 0x11 || event->type == 0x10) {
                    if (leftDrag != nullptr)
                        m_dragged->DragOver(leftDrag, pos, 7);
                    m_dragged->DragOver(m_hover, pos, event->type);
                }
            }
        }
    } else {
        /* 0x16..0x1f: offered to every item */
        for (i = 0; i < m_itemCount; i++)
            if (m_items[i] != nullptr)
                handled = (handled != 0 || m_items[i]->Event(event) != 0) ? 1 : 0;
    }

    if (m_active != 0 && m_app->Current() == this) {
        if (handled == 0) {
            for (i = 0; i < m_bindingCount; i++) {
                ShellBinding *b = &m_bindings[i];

                if (b->action == nullptr)
                    continue;
                if (b->action->Enabled() == 0 || b->event != event->type ||
                    ((event->type == 0x13 || event->type == 0x14) && event->data != (int)b->key && b->key != '\0')) {
                    b->action->SetArmed(0);
                } else {
                    b->action->SetArmed(1);
                    b->action->Run();
                    handled = 1;
                }
            }
        }
        if ((event->type == 0x13 || event->type == 0x14) && handled == 0 && m_focus != nullptr)
            m_focus->Event(event);
        for (i = 0; i < m_bindingCount; i++) {
            if (m_bindings[i].action != nullptr && m_bindings[i].event == 0x21) {
                m_bindings[i].action->SetArmed(1);
                m_bindings[i].action->Run();
            }
        }
    }
    m_app->Display()->Present();
}

/* ---------------------------------------------------------------- the application */

/* FUNCTION: HGSHELL 0x1002979f */
ShellApp::ShellApp()
{
    m_display = nullptr;
    m_screens = nullptr;
    m_startId = 0;
    m_current = nullptr;
    m_currentId = -1;
    m_instance = nullptr;
    m_values = nullptr;
    m_lists = nullptr;
    m_strings = nullptr;
    m_valueCount = 0;
    m_listCount = 0;
    m_stringCount = 0;
    /* not set by the original constructor; set by Setup or before their first use */
    m_previous = nullptr;
    m_previousId = -1;
    m_music = -2;
    m_popup = 0;
}

/* FUNCTION: HGSHELL 0x10029942 */
ShellApp::~ShellApp()
{
    int i;

    if (m_display != nullptr)
        delete m_display;
    if (m_values != nullptr)
        operator delete(m_values);
    if (m_lists != nullptr)
        operator delete(m_lists);
    if (m_strings != nullptr) {
        for (i = 0; i < m_stringCount; i++)
            if (m_strings[i] != nullptr)
                delete m_strings[i];
        operator delete(m_strings);
    }
}

/* FUNCTION: HGSHELL 0x10029680 */
void ShellApp::Setup(void *instance, int a, int b, int c, int values, int lists, int strings)
{
    int i;

    (void)a;
    (void)b;
    (void)c;
    m_instance = instance;
    m_startId = 0;
    m_current = nullptr;
    m_currentId = -1;
    m_valueCount = values;
    m_listCount = lists;
    m_stringCount = strings;
    m_values = nullptr;
    m_lists = nullptr;
    m_strings = nullptr;
    m_screens = nullptr;
    m_music = -2;
    m_popup = 0;
    if (m_valueCount != 0)
        m_values = static_cast<int *>(operator new(m_valueCount * sizeof(int)));
    if (m_listCount != 0)
        m_lists = static_cast<int *>(operator new(m_listCount * sizeof(int)));
    if (m_stringCount != 0) {
        m_strings = static_cast<HgString **>(operator new(m_stringCount * sizeof(HgString *)));
        for (i = 0; i < m_stringCount; i++)
            m_strings[i] = nullptr;
    }
}

/* FUNCTION: HGSHELL 0x10029a45 */
void ShellApp::Slot04() {}

/* FUNCTION: HGSHELL 0x10029a50 */
void ShellApp::LeaveScreen()
{
    if (m_current != nullptr)
        m_current->Leave();
    m_display->StopLoop();
    m_current = nullptr;
}

/* FUNCTION: HGSHELL 0x10029c72 */
void ShellApp::Start() { Goto(m_startId); }

/* FUNCTION: HGSHELL 0x10029a8a */
void ShellApp::Goto(int screen)
{
    int sound;

    if (m_current != nullptr)
        m_current->Leave();
    m_current = m_screens[screen];
    m_currentId = screen;
    sound = m_current->Sound();
    if (sound != m_music && sound != -1) {
        m_display->StopLoop();
        m_music = sound;
        if (m_music != -2)
            m_display->PlayLoop(m_music);
    }
    if (m_current != nullptr)
        m_current->Enter();
}

/* FUNCTION: HGSHELL 0x10029b36 */
void ShellApp::Push(int screen)
{
    ShellNet *net = Net();
    ShellEvent event;

    event.type = 3;
    m_current->Event(&event);
    m_current->Suspend();
    if (net != nullptr)
        net->SetDrawNow(0);
    m_previous = m_current;
    m_previousId = m_currentId;
    m_popup = 1;
    m_current = m_screens[screen];
    m_currentId = screen;
    m_current->Enter();
}

/* FUNCTION: HGSHELL 0x10029bde */
void ShellApp::Pop()
{
    ShellNet *net = Net();

    m_current->Leave();
    m_current = m_previous;
    m_currentId = m_previousId;
    m_previous = nullptr;
    m_previousId = -1;
    m_popup = 0;
    if (net != nullptr)
        net->SetDrawNow(1);
    m_current->Resume();
}

/* FUNCTION: HGSHELL 0x10029ee7: the string, or an empty one */
const HgString *ShellApp::String(int index) const
{
    static HgString empty; /* 1.2 0x102474f8 */

    if (m_strings[index] == nullptr)
        return &empty;
    return m_strings[index];
}

/* 0x10029d0a: a copy of text (an empty text clears the string) */
void ShellApp::SetString(int index, const HgString &text)
{
    if (m_strings[index] == nullptr) {
        if (text.length != 0)
            m_strings[index] = new HgString(text);
    } else if (text.length == 0) {
        delete m_strings[index];
        m_strings[index] = nullptr;
    } else {
        *m_strings[index] = text;
    }
}

/* FUNCTION: HGSHELL 0x10029e07 (its text argument null, as every caller passes it): the string freed and gone */
void ShellApp::ClearString(int index)
{
    delete m_strings[index];
    m_strings[index] = nullptr;
}
