/*
 * The shell's list, spinner and text items (lists.h), ported from HGSHELL 1.2.
 * Deviations: the memory 1.2 leaked is freed (a pair list's emptying freed each
 * item's memory without its destructor and kept the pairs; the spinners and lists kept their entries at their end);
 * the arrows' repeat timer and the scrolling text's timer go through the shell's own timer (winproc.cpp), not SetTimer.
 */
#include "lists.h"

#include "display.h"
#include "text.h"

/* 0x10002f00: (x, y) inside the rectangle, its edges included */
static int Inside(int x, int y, const ShellRect *rect)
{
    return !(x < rect->left || rect->right < x || y < rect->top || rect->bottom < y);
}

/* 0x10002f40 */
static void Offset(ShellRect *rect, int dx, int dy)
{
    rect->left += dx;
    rect->right += dx;
    rect->top += dy;
    rect->bottom += dy;
}

static int Min(int a, int b) { return a < b ? a : b; }   // 0x10003a50
static int Max(int a, int b) { return b < a ? a : b; }   // 0x1008f240

/* ---------------------------------------------------------------- the scrolling list */

/* FUNCTION: HGSHELL 0x10001c4c */
ShellListBox::ShellListBox()
{
    m_display = nullptr;
    m_selected = -1;
    m_inner = m_upRect = m_downRect = m_barRect = {0, 0, 0, 0};
    m_barHeight = 0;
    m_hasBar = 0;
    m_part = 0;
    m_pressed = 0;
    m_total = 0;
    m_innerHeight = 0;
    m_top = 0;
    m_background = m_backgroundHover = -1;
    m_down = m_downHover = m_downPressed = -1;
    m_thumb = m_thumbHover = m_thumbPressed = -1;
    m_up = m_upHover = m_upPressed = -1;
    m_repeating = 0;
}

/* FUNCTION: HGSHELL 0x10002ed0: the nodes go with the list (the entries are the derived class's) */
ShellListBox::~ShellListBox() {}

/* FUNCTION: HGSHELL 0x10001970 */
void ShellListBox::Setup(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                         int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                         int downPressed, const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                         const ShellRect *barRect, const ShellRect *downRect, int hasBar)
{
    m_display = display;
    m_background = background;
    m_backgroundHover = backgroundHover;
    m_down = down;
    m_downHover = downHover;
    m_downPressed = downPressed;
    m_thumb = thumb;
    m_thumbHover = thumbHover;
    m_thumbPressed = thumbPressed;
    m_up = up;
    m_upHover = upHover;
    m_upPressed = upPressed;
    m_inner = *inner;
    m_upRect = *upRect;
    m_barRect = *barRect;
    m_downRect = *downRect;
    m_hasBar = hasBar;
    m_part = 0;
    m_selected = -1;
    m_top = 0;
    m_pressed = 0;
    m_total = 0;
    m_repeating = 0;
    m_rect = *rect;
    Offset(&m_upRect, m_rect.left, m_rect.top);
    Offset(&m_downRect, m_rect.left, m_rect.top);
    if (m_hasBar != 0) {
        Offset(&m_barRect, m_rect.left, m_rect.top);
        m_barHeight = m_barRect.bottom - m_barRect.top + 1;
    }
    Offset(&m_inner, m_rect.left, m_rect.top);
    m_innerHeight = m_inner.bottom - m_inner.top + 1;
}

/* FUNCTION: HGSHELL 0x10002306: which part of the list (x, y) is on (m_part) */
void ShellListBox::HitPart(int x, int y)
{
    if (!Inside(x, y, &m_rect))
        m_part = 0;
    else if (m_up >= 0 && Inside(x, y, &m_upRect))
        m_part = 3;
    else if (m_down >= 0 && Inside(x, y, &m_downRect))
        m_part = 4;
    else if (m_hasBar != 0 && Inside(x, y, &m_barRect))
        m_part = 5;
    else if (Inside(x, y, &m_inner))
        m_part = 2;
    else
        m_part = 1;
}

/* FUNCTION: HGSHELL 0x1000248d: the last entry that can be the first shown (counted from the end up; the first
 * entry measured is never taken for the selected one, as in 1.2) */
int ShellListBox::LastTop()
{
    int height = 0;
    int i = 0;

    if (m_list.Count() != 0) {
        m_list.Last();
        i = m_list.Count() + 1;
        do {
            height += EntryHeight(m_list.Get(), i == m_selected);
            i--;
            if (m_innerHeight <= height)
                return i;
        } while (m_list.Prev() != 0);
    }
    return i;
}

/* FUNCTION: HGSHELL 0x1000252a: the thumb's top in the scroll bar */
int ShellListBox::ThumbY()
{
    int last = LastTop();

    if (last < 1)
        return 0;
    return m_barRect.top + ((m_barHeight - m_hasBar) * ((m_top << 8) / last) >> 8);
}

void *ShellListBox::EntryAtCursor(ShellList *list)
{
    return list->Get();
}

/*
 * FUNCTION: HGSHELL 0x10002704
 * The pointer over the list redraws it; a click on an entry selects it, on an arrow or the bar scrolls (and starts
 * the repeat timer, whose events 0x15 click again while the pointer is on them); Up and Down select the entry before
 * or after. 1 when handled.
 */
int ShellListBox::Event(ShellEvent *event)
{
    int handled = 0;
    int x = (int)((uint32_t)event->data & 0xffff);
    int y = (int)((uint32_t)event->data >> 16);
    int type = event->type;
    int i;
    int bottom;

    if (type == 0x15) {
        HitPart(x, y);
        if (m_part == 3 || m_part == 4 || m_part == 5)
            type = 8;
    }
    switch (type) {
    case 5:
        handled = 1;
        HitPart(x, y);
        m_pressed = 0;
        Draw();
        break;
    case 6: {
        int old = m_part;

        handled = 1;
        HitPart(x, y);
        if (old != m_part)
            m_pressed = 0;
        Draw();
        break;
    }
    case 7:
        handled = 1;
        m_part = 0;
        m_pressed = 0;
        Draw();
        break;
    case 8:
        handled = 1;
        m_pressed = 1;
        switch (m_part) {
        case 2:
            if (m_list.Count() != 0) {
                m_list.First();
                for (i = 0; i < m_top; i++)
                    m_list.Next();
                bottom = m_inner.top + EntryHeight(m_list.Get(), i == m_selected);
                while (bottom < y && m_list.AtLast() == 0) {
                    m_list.Next();
                    i++;
                    bottom += EntryHeight(m_list.Get(), i == m_selected);
                }
                Select(i);
                Draw();
            }
            break;
        case 3:
            if (m_innerHeight < m_total) {
                if (m_top > 0)
                    m_top--;
                Draw();
            }
            StartRepeat();
            break;
        case 4:
            if (m_innerHeight < m_total) {
                if (m_top < LastTop())
                    m_top++;
                Draw();
            }
            StartRepeat();
            break;
        case 5:
            if (m_hasBar != 0 && m_innerHeight < m_total) {
                if (y < ThumbY()) {
                    m_top = Max(0, m_top - 3);
                    Draw();
                } else if (ThumbY() + m_hasBar < y) {
                    m_top = Min(m_top + 3, LastTop());
                    Draw();
                }
            }
            StartRepeat();
            break;
        }
        break;
    case 9:
        StopRepeat();
        handled = 1;
        HitPart(x, y);
        m_pressed = 0;
        Draw();
        break;
    case 0x13:
        if (event->data == 0x26) {
            handled = 1;
            if (m_selected > 0) {
                Select(m_selected - 1);
                Draw();
            }
        } else if (event->data == 0x28) {
            handled = 1;
            if (m_selected < m_list.Count() - 1) {
                Select(m_selected + 1);
                Draw();
            }
        }
        break;
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x10002bdb: the background, the arrows and thumb when the entries do not fit, then the entries
 * from the first one shown down to the bottom of their area */
void ShellListBox::Draw()
{
    ShellRect rect;
    int i;

    m_display->DrawResource(m_part == 0 ? m_background : m_backgroundHover, &m_rect);
    if (m_innerHeight < m_total) {
        if (m_up > -1) {
            if (m_part == 3)
                m_display->DrawResource(m_pressed == 0 ? m_upHover : m_upPressed, &m_upRect);
            else
                m_display->DrawResource(m_up, &m_upRect);
        }
        if (m_down > -1) {
            if (m_part == 4)
                m_display->DrawResource(m_pressed == 0 ? m_downHover : m_downPressed, &m_downRect);
            else
                m_display->DrawResource(m_down, &m_downRect);
        }
        if (m_hasBar != 0) {
            int32_t point[2];

            point[0] = m_barRect.left;
            point[1] = ThumbY();
            if (m_part == 5)
                m_display->DrawResourceAt(m_pressed == 0 ? m_thumbHover : m_thumbPressed, point);
            else
                m_display->DrawResourceAt(m_thumb, point);
        }
    }
    if (m_list.Count() == 0)
        return;
    m_list.First();
    if (m_top == 0) {
        i = 0;
    } else {
        for (i = 0; i < m_top; i++)
            m_list.Next();
    }
    rect.left = m_inner.left;
    rect.right = m_inner.right;
    rect.top = m_inner.top;
    do {
        rect.bottom = Min(rect.top + EntryHeight(m_list.Get(), i == m_selected), m_inner.bottom + 1);
        DrawEntry(m_list.Get(), &rect, i == m_selected);
        rect.top = rect.bottom;
        i++;
        if (m_inner.bottom <= rect.bottom)
            return;
    } while (m_list.Next() != 0);
}

/* FUNCTION: HGSHELL 0x10002578 */
void ShellListBox::Move(int dx, int dy)
{
    Offset(&m_upRect, dx, dy);
    Offset(&m_downRect, dx, dy);
    Offset(&m_barRect, dx, dy);
    Offset(&m_inner, dx, dy);
    ShellItem::Move(dx, dy);
}

/* FUNCTION: HGSHELL 0x10001e61: at the end */
void ShellListBox::Append(void *entry)
{
    m_list.Last();
    m_list.InsertAfter(entry);
    m_total += EntryHeight(entry, 0);
}

/* FUNCTION: HGSHELL 0x10001dce: before entry index (at the end past it) */
void ShellListBox::Insert(void *entry, int index)
{
    int i;

    m_list.First();
    for (i = 0; i < index; i++) {
        if (m_list.Next() == 0)
            break;
    }
    m_list.InsertBefore(entry);
    m_total += EntryHeight(entry, 0);
    if (i < m_selected)
        m_selected++;
}

/* FUNCTION: HGSHELL 0x10001ead: entry index taken out of the list, 0 past the end */
void *ShellListBox::Remove(int index)
{
    void *entry = nullptr;
    int i;

    if (index < m_list.Count()) {
        m_list.First();
        for (i = 0; i < index; i++)
            m_list.Next();
        entry = m_list.Remove();
        m_total -= EntryHeight(entry, index == m_selected);
        if (m_top == LastTop())
            m_top--;
        if (index == m_selected && m_selected == m_list.Count())
            m_selected--;
    }
    return entry;
}

/* FUNCTION: HGSHELL 0x100022d9: the nodes freed (the first one shown is kept, as in 1.2) */
void ShellListBox::Clear()
{
    m_list.Clear();
    m_selected = -1;
    m_total = 0;
}

/* FUNCTION: HGSHELL 0x10001fa1 */
void *ShellListBox::SetSelectedEntry(void *entry)
{
    void *old = nullptr;
    int i;

    if (m_selected != -1) {
        m_list.First();
        for (i = 0; i < m_selected; i++) {
            if (m_list.Next() == 0)
                break;
        }
        if (i == m_selected)
            old = m_list.Swap(entry);
    }
    return old;
}

/* FUNCTION: HGSHELL 0x10002019 */
void *ShellListBox::EntryAt(int index)
{
    void *entry = nullptr;
    int i;

    if (index < m_list.Count()) {
        m_list.First();
        for (i = 0; i < index; i++) {
            if (m_list.Next() == 0)
                break;
        }
        if (i == index)
            entry = m_list.Get();
    }
    return entry;
}

/* FUNCTION: HGSHELL 0x100025f1: the entries shown move by one, when they do not all fit */
void ShellListBox::Scroll(int up)
{
    if (up == 0) {
        if (m_innerHeight < m_total) {
            if (m_top < LastTop())
                m_top++;
            Draw();
        }
    } else if (m_innerHeight < m_total) {
        if (m_top > 0)
            m_top--;
        Draw();
    }
}

/* FUNCTION: HGSHELL 0x10002162: the selection (-1 outside the list), scrolled into view when the entries do not
 * all fit */
void ShellListBox::Select(int index)
{
    int i;
    int height;

    if (index < 0 || m_list.Count() <= index) {
        m_selected = -1;
        return;
    }
    m_selected = index;
    if (m_total <= m_innerHeight)
        return;
    if (m_selected < m_top) {
        m_top = m_selected;
    } else if (m_top < m_selected) {
        do {
            m_list.First();
            for (i = 0; i < m_top; i++)
                m_list.Next();
            height = 0;
            while (i < m_list.Count() && i <= m_selected && height <= m_innerHeight) {
                height += EntryHeight(m_list.Get(), i == m_selected);
                m_list.Next();
                i++;
            }
            if (m_innerHeight < height)
                m_top++;
        } while (m_innerHeight < height);
    }
}

/* FUNCTION: HGSHELL 0x1000268d: 1.2's SetTimer(window, 0x15, 200): events 0x15 every 200 ms */
void ShellListBox::StartRepeat()
{
    if (m_repeating == 0) {
        Shell_SetTimer(0x15, 200);
        m_repeating = 1;
    }
}

/* FUNCTION: HGSHELL 0x100026cc */
void ShellListBox::StopRepeat()
{
    if (m_repeating != 0) {
        Shell_KillTimer(0x15);
        m_repeating = 0;
    }
}

/* ---------------------------------------------------------------- the pair list */

/* FUNCTION: HGSHELL 0x10001325: every pair's item (a text) and number freed, then the list emptied (1.2 freed the
 * item's memory without its destructor and kept the pairs: see the top) */
void ShellPairList::Clear()
{
    int more = m_list.First();

    while (more != 0) {
        ShellListPair *pair = static_cast<ShellListPair *>(m_list.Get());

        delete static_cast<HgString *>(pair->item);
        delete pair->data;
        delete pair;
        more = m_list.Next();
    }
    ShellListBox::Clear();
}

/* FUNCTION: HGSHELL 0x10001176 */
void *ShellPairList::SetSelectedEntry(void *item)
{
    ShellListPair *pair = static_cast<ShellListPair *>(ShellListBox::EntryAt(m_selected));
    void *old = nullptr;

    if (pair != nullptr) {
        old = pair->item;
        pair->item = item;
    }
    return old;
}

/* FUNCTION: HGSHELL 0x100011b7 */
void *ShellPairList::EntryAt(int index)
{
    ShellListPair *pair = static_cast<ShellListPair *>(ShellListBox::EntryAt(index));

    return pair == nullptr ? nullptr : pair->item;
}

/* FUNCTION: HGSHELL 0x10001269 */
void ShellPairList::AddItem(void *item, int *data)
{
    ShellListPair *pair = new ShellListPair;

    pair->item = item;
    pair->data = data;
    ShellListBox::Append(pair);
}

/* FUNCTION: HGSHELL 0x100012a2 */
void ShellPairList::InsertItem(void *item, int *data, int index)
{
    ShellListPair *pair = new ShellListPair;

    pair->item = item;
    pair->data = data;
    ShellListBox::Insert(pair, index);
}

/* FUNCTION: HGSHELL 0x100012df */
void *ShellPairList::RemoveItem(int index, int **data)
{
    ShellListPair *pair = static_cast<ShellListPair *>(ShellListBox::Remove(index));
    void *item;

    if (pair == nullptr)    /* 1.2 read through the null pointer; no caller passes an index past the end */
        return nullptr;
    *data = pair->data;
    item = pair->item;
    delete pair;
    return item;
}

/* FUNCTION: HGSHELL 0x100010d9 */
int *ShellPairList::SelectedData()
{
    ShellListPair *pair = static_cast<ShellListPair *>(ShellListBox::EntryAt(m_selected));

    return pair == nullptr ? nullptr : pair->data;
}

/* FUNCTION: HGSHELL 0x10001108 */
int *ShellPairList::DataAt(int index)
{
    ShellListPair *pair = static_cast<ShellListPair *>(ShellListBox::EntryAt(index));

    return pair == nullptr ? nullptr : pair->data;
}

/* FUNCTION: HGSHELL 0x10001226: the pairs keep their items; their numbers are the owner's again (so that emptying
 * the list does not free them) */
void ShellPairList::DetachData()
{
    int more = m_list.First();

    while (more != 0) {
        static_cast<ShellListPair *>(m_list.Get())->data = nullptr;
        more = m_list.Next();
    }
}

/* ---------------------------------------------------------------- the text list */

/* FUNCTION: HGSHELL 0x10002f9f */
ShellTextList::ShellTextList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                             int upPressed, int down, int downHover, int downPressed, const ShellRect *rect,
                             const ShellRect *inner, const ShellRect *upRect, const ShellRect *downRect, int font,
                             uint8_t color, const ShellRect *window)
{
    ShellRect none = {0, 0, 0, 0};

    m_font = font;
    Setup(display, background, backgroundHover, up, upHover, upPressed, -1, -1, -1, down, downHover, downPressed,
          rect, inner, upRect, &none, downRect, 0);
    m_window = *window;
    Offset(&m_window, m_rect.left, m_rect.top);
    m_windowHeight = m_window.bottom - m_window.top + 1;
    m_color = color;
}

/* FUNCTION: HGSHELL 0x100039f0 / 0x100030ca (the texts freed: see the top) */
ShellTextList::~ShellTextList()
{
    ShellPairList::Clear();
}

/*
 * FUNCTION: HGSHELL 0x10003306
 * A click (or the repeat timer on an arrow) selects: on the entries, the one clicked on above or below the
 * selection window; on an arrow, the one before or after. Everything else as a scrolling list.
 */
int ShellTextList::Event(ShellEvent *event)
{
    int x = (int)((uint32_t)event->data & 0xffff);
    int y = (int)((uint32_t)event->data >> 16);
    int type = event->type;
    int handled;
    int i;
    int edge;

    if (type == 0x15) {
        HitPart(x, y);
        if (m_part == 3 || m_part == 4)
            type = 8;
    }
    if (type != 8)
        return ShellListBox::Event(event);
    handled = 1;
    m_pressed = 1;
    if (m_part == 2) {
        if (m_list.Count() != 0) {
            m_list.First();
            for (i = 0; i < m_selected; i++)
                m_list.Next();
            if (y < m_window.top) {
                edge = m_window.top;
                while (i != 0 && y < edge && m_list.Prev() != 0) {
                    edge -= EntryHeight(m_list.Get(), 0);
                    i--;
                }
            } else if (m_window.bottom < y) {
                edge = m_window.bottom;
                while (i < m_list.Count() - 1 && edge < y && m_list.Next() != 0) {
                    edge += EntryHeight(m_list.Get(), 0);
                    i++;
                }
            }
            Select(i);
            Draw();
        }
    } else if (m_part == 3) {
        StartRepeat();
        if (m_selected > 0) {
            Select(m_selected - 1);
            Draw();
        }
    } else if (m_part == 4) {
        StartRepeat();
        if (m_selected < m_list.Count() - 1) {
            Select(m_selected + 1);
            Draw();
        }
    }
    return handled;
}

/*
 * FUNCTION: HGSHELL 0x1000364b
 * The background and arrows, the selected text in the selection window, the texts before it upwards from the
 * window's top and the texts after it downwards from its bottom, within the entries' area.
 */
void ShellTextList::Draw()
{
    ShellListNode *selectedNode;
    ShellRect rect;
    int i;

    m_display->DrawResource(m_part == 0 ? m_background : m_backgroundHover, &m_rect);
    if (m_part == 3)
        m_display->DrawResource(m_pressed == 0 ? m_upHover : m_upPressed, &m_upRect);
    else
        m_display->DrawResource(m_up, &m_upRect);
    if (m_part == 4)
        m_display->DrawResource(m_pressed == 0 ? m_downHover : m_downPressed, &m_downRect);
    else
        m_display->DrawResource(m_down, &m_downRect);
    if (m_list.Count() == 0)
        return;
    m_display->SetTextColor(m_color);
    m_list.First();
    for (i = 0; i < m_selected; i++)
        m_list.Next();
    selectedNode = m_list.Cursor();
    DrawEntry(m_list.Get(), &m_window, 1);
    rect.left = m_inner.left;
    rect.right = m_inner.right;
    if (m_selected > 0 && (m_list.Prev(), m_inner.top < m_window.top)) {
        rect.bottom = m_window.top;
        rect.top = m_window.top - EntryHeight(m_list.Get(), 0);
        for (;;) {
            int more;

            DrawEntry(m_list.Get(), &rect, 0);
            more = m_list.Prev();
            rect.bottom = rect.top;
            rect.top -= EntryHeight(m_list.Get(), 0);
            if (more == 0 || m_inner.top >= rect.bottom)
                break;
        }
    }
    if (m_selected < m_list.Count() - 1) {
        m_list.SetCursor(selectedNode);
        m_list.Next();
        if (m_window.bottom < m_inner.bottom) {
            rect.top = m_window.bottom;
            rect.bottom = Min(m_window.bottom + EntryHeight(m_list.Get(), 0), m_inner.bottom);
            for (;;) {
                int more;

                DrawEntry(m_list.Get(), &rect, 0);
                more = m_list.Next();
                rect.top = rect.bottom;
                rect.bottom = Min(rect.bottom + EntryHeight(m_list.Get(), 0), m_inner.bottom);
                if (more == 0 || rect.top >= m_inner.bottom)
                    break;
            }
        }
    }
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x100031c4 */
void ShellTextList::Move(int dx, int dy)
{
    Offset(&m_window, dx, dy);
    ShellListBox::Move(dx, dy);
}

/* FUNCTION: HGSHELL 0x100030e6: the selection moves by one */
void ShellTextList::Scroll(int up)
{
    if (up == 0) {
        if (m_selected < m_list.Count() - 1) {
            Select(m_selected + 1);
            Draw();
        }
    } else if (m_selected > 0) {
        Select(m_selected - 1);
        Draw();
    }
}

/* FUNCTION: HGSHELL 0x100031fb: the text's wrapped height, the window's height for the selected one */
int ShellTextList::EntryHeight(void *entry, int selected)
{
    if (selected == 0) {
        return m_display->TextHeight(m_font, static_cast<HgString *>(static_cast<ShellListPair *>(entry)->item),
                                     m_inner.right - m_inner.left + 1);
    }
    return m_windowHeight;
}

/* FUNCTION: HGSHELL 0x1000324c: the selected text centred in the window's height */
void ShellTextList::DrawEntry(void *entry, const ShellRect *rect, int selected)
{
    HgString *text = static_cast<HgString *>(static_cast<ShellListPair *>(entry)->item);
    ShellRect place;

    if (selected == 0) {
        place = *rect;
    } else {
        int height = EntryHeight(entry, 0);

        place.left = rect->left;
        place.top = rect->top + (m_windowHeight - height) / 2;
        place.right = rect->right;
        place.bottom = rect->bottom;
    }
    m_display->DrawText(text, &place.left, &m_inner, m_font);
}

/* FUNCTION: HGSHELL 0x1000315a: the first text added is selected */
void ShellTextList::AddItem(void *item, int *data)
{
    ShellPairList::AddItem(item, data);
    if (m_selected == -1)
        Select(0);
}

/* FUNCTION: HGSHELL 0x1000318d */
void ShellTextList::InsertItem(void *item, int *data, int index)
{
    ShellPairList::InsertItem(item, data, index);
    if (m_selected == -1)
        Select(0);
}

/* ---------------------------------------------------------------- the column list */

/* FUNCTION: HGSHELL 0x1000cbaf */
ShellColumnList::ShellColumnList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                                 int upPressed, int down, int downHover, int downPressed, const ShellRect *rect,
                                 const ShellRect *inner, const ShellRect *upRect, const ShellRect *downRect,
                                 int font, uint8_t color, const ShellRect *window, const ShellRect *column0,
                                 const ShellRect *column1, const ShellRect *column2, int enabled)
{
    ShellRect none = {0, 0, 0, 0};
    int i;

    m_font = font;
    Setup(display, background, backgroundHover, up, upHover, upPressed, -1, -1, -1, down, downHover, downPressed,
          rect, inner, upRect, &none, downRect, 0);
    m_window = *window;
    m_columnCount = 3;
    m_columns = new ShellRect[m_columnCount];
    m_columns[0] = *column0;
    m_columns[1] = *column1;
    m_columns[2] = *column2;
    Offset(&m_window, m_rect.left, m_rect.top);
    for (i = 0; i < m_columnCount; i++)
        Offset(&m_columns[i], m_rect.left, m_rect.top);
    m_windowHeight = m_window.bottom - m_window.top + 1;
    m_color = color;
    m_enabled = enabled;
}

/* FUNCTION: HGSHELL 0x1000cdc6 */
ShellColumnList::~ShellColumnList()
{
    Clear();
    delete[] m_columns;
}

/* FUNCTION: HGSHELL 0x1000d58b */
int ShellColumnList::Event(ShellEvent *event)
{
    if (m_enabled == 0)
        return 0;
    return ShellTextList::Event(event);
}

/* FUNCTION: HGSHELL 0x1000d5b4 */
int ShellColumnList::HitTest(int x, int y)
{
    if (m_enabled == 0)
        return 0;
    return ShellItem::HitTest(x, y);
}

/* FUNCTION: HGSHELL 0x1000cfad */
void ShellColumnList::Move(int dx, int dy)
{
    for (int i = 0; i < m_columnCount; i++)
        Offset(&m_columns[i], dx, dy);
    ShellTextList::Move(dx, dy);
}

/* FUNCTION: HGSHELL 0x1000d4ac: the rows freed and the nodes with them; as in 1.2 the selection and the heights'
 * total are kept (the list is filled again at once) */
void ShellColumnList::Clear()
{
    if (m_list.First() == 0)
        return;
    do {
        ShellListPair *pair = static_cast<ShellListPair *>(m_list.Swap(nullptr));
        HgString **texts = static_cast<HgString **>(pair->item);

        for (int i = 0; i < m_columnCount; i++) {
            if (texts[i] != nullptr)
                delete texts[i];
        }
        delete[] texts;
        delete pair->data;
        delete pair;
    } while (m_list.Next() != 0);
    m_list.Clear();
}

/* FUNCTION: HGSHELL 0x1000d010: the tallest column (each wrapped in its width less one), at least the window's
 * height for the selected row */
int ShellColumnList::EntryHeight(void *entry, int selected)
{
    HgString **texts = static_cast<HgString **>(static_cast<ShellListPair *>(entry)->item);
    int height = 0;

    for (int i = 0; i < m_columnCount; i++) {
        int h = m_display->TextHeight(m_font, texts[i], m_columns[i].right - m_columns[i].left);

        if (height < h)
            height = h;
    }
    if (selected != 0)
        height = Max(height, m_windowHeight);
    return height;
}

/* FUNCTION: HGSHELL 0x1000d192: the first column left-aligned, the others centred, each clipped to its column
 * within the entries' area; the selected row centred in the window's height */
void ShellColumnList::DrawEntry(void *entry, const ShellRect *rect, int selected)
{
    HgString **texts = static_cast<HgString **>(static_cast<ShellListPair *>(entry)->item);
    ShellRect place;
    ShellRect clip;
    int i;

    if (selected == 0) {
        place.left = m_columns[0].left;
        place.top = rect->top;
        place.right = m_columns[0].right;
        place.bottom = rect->bottom;
    } else {
        int height = EntryHeight(entry, 0);

        place.left = m_columns[0].left;
        place.top = rect->top + (m_windowHeight - height) / 2;
        place.right = m_columns[0].right;
        place.bottom = rect->bottom;
    }
    clip.left = place.left;
    clip.top = Max(place.top, m_inner.top);
    clip.right = place.right;
    clip.bottom = Min(place.bottom, m_inner.bottom);
    m_display->DrawText(texts[0], &place.left, &clip, m_font);
    for (i = 1; i < m_columnCount; i++) {
        int top = place.top;
        int bottom = place.bottom;

        if (selected == 0) {
            top = rect->top;
            bottom = rect->bottom;
        }
        place.left = m_columns[i].left;
        place.top = top;
        place.right = m_columns[i].right;
        place.bottom = bottom;
        clip.left = place.left;
        clip.top = Max(place.top, m_inner.top);
        clip.right = place.right;
        clip.bottom = Min(place.bottom, m_inner.bottom);
        m_display->DrawTextCenteredAt(texts[i], &place, &clip, m_font);
    }
}

/* FUNCTION: HGSHELL 0x1000ce31: the selected row's texts replaced (the old ones freed) */
void ShellColumnList::SetSelectedRow(HgString *text0, HgString *text1, HgString *text2)
{
    HgString **texts = static_cast<HgString **>(EntryAt(Selected()));

    if (texts[0] != nullptr)
        delete texts[0];
    if (texts[1] != nullptr)
        delete texts[1];
    if (texts[2] != nullptr)
        delete texts[2];
    texts[0] = text0;
    texts[1] = text1;
    texts[2] = text2;
}

/* FUNCTION: HGSHELL 0x1000cef1 */
void ShellColumnList::AddRow(HgString *text0, HgString *text1, HgString *text2, int *data)
{
    HgString **texts = new HgString *[3];

    texts[0] = text0;
    texts[1] = text1;
    texts[2] = text2;
    ShellTextList::AddItem(texts, data);
    if (m_selected == -1)
        Select(0);
}

/* FUNCTION: HGSHELL 0x1000cf4d */
void ShellColumnList::InsertRow(HgString *text0, HgString *text1, HgString *text2, int *data, int index)
{
    HgString **texts = new HgString *[3];

    texts[0] = text0;
    texts[1] = text1;
    texts[2] = text2;
    ShellTextList::InsertItem(texts, data, index);
    if (m_selected == -1)
        Select(0);
}

/* ---------------------------------------------------------------- the spinner */

/* FUNCTION: HGSHELL 0x10012260 */
ShellSpin::ShellSpin()
{
    m_display = nullptr;
    m_background = m_backgroundHover = -1;
    m_left = m_leftHover = m_leftPressed = -1;
    m_right = m_rightHover = m_rightPressed = -1;
    m_textRect = m_leftRect = m_rightRect = {0, 0, 0, 0};
    m_part = 4;
    m_pressed = 0;
    m_font = 0;
    m_color = 0;
    m_hidden = 0;
    m_enabled = 1;
    m_arrows = 1;
}

/* FUNCTION: HGSHELL 0x100122e5 */
ShellSpin::ShellSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover, int left,
                     int leftHover, int leftPressed, int right, int rightHover, int rightPressed,
                     const ShellRect *textRect, const ShellRect *leftRect, const ShellRect *rightRect,
                     const HgString &prefix, const HgString &suffix, int font, uint8_t color)
    : ShellSpin()
{
    m_display = display;
    SetUp(rect, background, backgroundHover, left, leftHover, leftPressed, right, rightHover, rightPressed,
          textRect, leftRect, rightRect, prefix, suffix, font, color);
}

/* the fields of 0x100122e5 (0x1007c69a sets the same ones) */
void ShellSpin::SetUp(const ShellRect *rect, int background, int backgroundHover, int left, int leftHover,
                      int leftPressed, int right, int rightHover, int rightPressed, const ShellRect *textRect,
                      const ShellRect *leftRect, const ShellRect *rightRect, const HgString &prefix,
                      const HgString &suffix, int font, uint8_t color)
{
    m_rect = *rect;
    m_background = background;
    m_backgroundHover = backgroundHover;
    m_left = left;
    m_leftHover = leftHover;
    m_leftPressed = leftPressed;
    m_right = right;
    m_rightHover = rightHover;
    m_rightPressed = rightPressed;
    m_textRect = *textRect;
    m_leftRect = *leftRect;
    m_rightRect = *rightRect;
    m_prefix = prefix;
    m_suffix = suffix;
    m_font = font;
    m_color = color;
    m_part = 4;
    m_pressed = 0;
    m_enabled = 1;
    m_hidden = 0;
    m_arrows = 1;
    Offset(&m_textRect, m_rect.left, m_rect.top);
    Offset(&m_leftRect, m_rect.left, m_rect.top);
    Offset(&m_rightRect, m_rect.left, m_rect.top);
}

/* FUNCTION: HGSHELL 0x100124f2 (the entries freed: see the top) */
ShellSpin::~ShellSpin()
{
    int more = m_entries.First();

    while (more != 0) {
        delete static_cast<ShellSpinEntry *>(m_entries.Get());
        more = m_entries.Next();
    }
}

/* FUNCTION: HGSHELL 0x1001256a */
void ShellSpin::Enter()
{
    ShellItem::Enter();
    m_arrows = 1;
}

/* FUNCTION: HGSHELL 0x1001297c: 4 off the item, 1 / 2 the left / right arrow, 0 the text, 3 elsewhere on it */
void ShellSpin::HitPart(int x, int y)
{
    if (!Inside(x, y, &m_rect))
        m_part = 4;
    else if (m_arrows != 0 && Inside(x, y, &m_leftRect))
        m_part = 1;
    else if (m_arrows != 0 && Inside(x, y, &m_rightRect))
        m_part = 2;
    else if (Inside(x, y, &m_textRect))
        m_part = 0;
    else
        m_part = 3;
}

/* FUNCTION: HGSHELL 0x10012ab6: the pointer redraws the arrows; a click on an arrow steps round the ring. 1 for a
 * click. */
int ShellSpin::Event(ShellEvent *event)
{
    int handled = 0;
    int x = (int)((uint32_t)event->data & 0xffff);
    int y = (int)((uint32_t)event->data >> 16);

    if (m_enabled == 0)
        return 0;
    switch (event->type) {
    case 5:
    case 6:
    case 7:
        HitPart(x, y);
        DrawArrows();
        break;
    case 8:
        HitPart(x, y);
        handled = 1;
        if (m_part == 1) {
            m_pressed = 1;
            if (m_entries.Prev() == 0)
                m_entries.Last();
            Draw();
        } else if (m_part == 2) {
            m_pressed = 1;
            if (m_entries.Next() == 0)
                m_entries.First();
            Draw();
        }
        break;
    case 9:
        m_pressed = 0;
        Draw();
        break;
    }
    return handled;
}

/* the arrows, plain while there are fewer than two texts (0x10012c4d / 0x10012f3c) */
void ShellSpin::DrawFrame()
{
    if (m_entries.Count() < 2) {
        m_display->DrawResource(m_left, &m_leftRect);
        m_display->DrawResource(m_right, &m_rightRect);
        return;
    }
    if (m_part == 1)
        m_display->DrawResource(m_pressed == 0 ? m_leftHover : m_leftPressed, &m_leftRect);
    else
        m_display->DrawResource(m_left, &m_leftRect);
    if (m_part == 2)
        m_display->DrawResource(m_pressed == 0 ? m_rightHover : m_rightPressed, &m_rightRect);
    else
        m_display->DrawResource(m_right, &m_rightRect);
}

/* FUNCTION: HGSHELL 0x10012c4d: the background (its "under the pointer" picture over the text), the current text
 * with the prefix and suffix centred in the text rectangle's height, then the arrows. Disabled: the background
 * only. */
void ShellSpin::Draw()
{
    ShellSpinEntry *entry;

    if (m_hidden != 0)
        return;
    if (m_enabled == 0) {
        m_display->DrawResource(m_background, &m_rect);
        return;
    }
    m_display->DrawResource(m_part == 0 ? m_backgroundHover : m_background, &m_rect);
    entry = static_cast<ShellSpinEntry *>(m_entries.Get());
    if (entry != nullptr) {
        int height = m_display->FontHeight(m_font);
        int offset = (m_textRect.bottom - m_textRect.top - height) / 2;
        ShellRect place = {m_textRect.left, m_textRect.top + offset, m_textRect.right, m_textRect.bottom};
        HgString text;

        m_display->SetTextColor(m_color);
        text = m_prefix + entry->text + m_suffix;
        m_display->DrawTextCentered(&text, &place, m_font);
        m_display->ResetTextColor();
    }
    if (m_arrows != 0)
        DrawFrame();
}

/* FUNCTION: HGSHELL 0x1001258a */
void ShellSpin::Move(int dx, int dy)
{
    Offset(&m_textRect, dx, dy);
    Offset(&m_leftRect, dx, dy);
    Offset(&m_rightRect, dx, dy);
    ShellItem::Move(dx, dy);
}

/* FUNCTION: HGSHELL 0x10012735 */
void ShellSpin::Add(const HgString &text, int data)
{
    ShellSpinEntry *entry = new ShellSpinEntry;

    entry->text = text;
    entry->data = data;
    m_entries.InsertAfter(entry);
}

/* FUNCTION: HGSHELL 0x10012950 */
void ShellSpin::SetCurrentText(const HgString &text)
{
    static_cast<ShellSpinEntry *>(m_entries.Get())->text = text;
}

/* FUNCTION: HGSHELL 0x100127cb: the first text with that number becomes the current one (kept when none has it) */
void ShellSpin::SelectData(int data)
{
    ShellListNode *saved = m_entries.Cursor();

    if (m_entries.First() != 0) {
        ShellSpinEntry *entry;

        do {
            entry = static_cast<ShellSpinEntry *>(m_entries.Get());
            if (entry->data == data)
                break;
        } while (m_entries.Next() != 0);
        if (entry->data != data)
            m_entries.SetCursor(saved);
    }
}

/* FUNCTION: HGSHELL 0x1001292f: the current text, null without one */
const HgString *ShellSpin::CurrentText()
{
    ShellSpinEntry *entry = static_cast<ShellSpinEntry *>(m_entries.Get());

    return entry == nullptr ? nullptr : &entry->text;
}

/* FUNCTION: HGSHELL 0x10012f3c */
void ShellSpin::DrawArrows()
{
    if (m_hidden == 0 && m_enabled != 0 && m_arrows != 0)
        DrawFrame();
}

/* FUNCTION: HGSHELL 0x100128ca */
int ShellSpin::CurrentData()
{
    return static_cast<ShellSpinEntry *>(m_entries.Get())->data;
}

/* FUNCTION: HGSHELL 0x1000efef */
int ShellSpin::CurrentEntryData()
{
    return static_cast<ShellSpinEntry *>(m_entries.Get())->data;
}

/* FUNCTION: HGSHELL 0x100125ec */
void ShellSpin::RemoveCurrent()
{
    if (m_entries.Count() > 0) {
        ShellSpinEntry *entry = static_cast<ShellSpinEntry *>(m_entries.Remove());

        if (entry != nullptr)
            delete entry;
    }
}

/* FUNCTION: HGSHELL 0x1001271c: the list of entries emptied (1.2 freed the nodes only; the entries are freed too:
 * see the top) */
void ShellSpin::Clear()
{
    int more = m_entries.First();

    while (more != 0) {
        delete static_cast<ShellSpinEntry *>(m_entries.Get());
        more = m_entries.Next();
    }
    m_entries.Clear();
}

/* ---------------------------------------------------------------- the picture spinner */

/* FUNCTION: HGSHELL 0x1000ec4f: the spinner's fields, the two kept pictures, the picture rectangle (from the item's
 * corner, as the text and arrow rectangles) */
ShellPicSpin::ShellPicSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover,
                           int picture5, int left, int leftHover, int leftPressed, int picture9, int right,
                           int rightHover, int rightPressed, const ShellRect *textRect, const ShellRect *leftRect,
                           const ShellRect *rightRect, const HgString &prefix, const HgString &suffix, int font,
                           uint8_t color, int pictureLeft, int pictureTop, int pictureRight, int pictureBottom)
{
    m_display = display;
    SetUp(rect, background, backgroundHover, left, leftHover, leftPressed, right, rightHover, rightPressed,
          textRect, leftRect, rightRect, prefix, suffix, font, color);
    m_picture5 = picture5;
    m_picture9 = picture9;
    m_pictureRect = ShellRect{pictureLeft, pictureTop, pictureRight, pictureBottom};
    Offset(&m_pictureRect, m_rect.left, m_rect.top);
}

/* FUNCTION: HGSHELL 0x1000f034: disabled, the background only; else the background (its "under the pointer" picture
 * over the text), the current entry's picture, its text with the prefix and suffix wrapped in the text rectangle,
 * then the arrows */
void ShellPicSpin::Draw()
{
    ShellSpinEntry *entry;

    if (m_enabled == 0) {
        m_display->DrawResource(m_background, &m_rect);
        return;
    }
    m_display->DrawResource(m_part == 0 ? m_backgroundHover : m_background, &m_rect);
    entry = static_cast<ShellSpinEntry *>(m_entries.Get());
    if (entry != nullptr) {
        HgString text;

        m_display->DrawResource(entry->picture, &m_pictureRect);
        m_display->SetTextColor(m_color);
        text = m_prefix + entry->text + m_suffix;
        m_display->DrawTextInRect(&text, &m_textRect, m_font);
        m_display->ResetTextColor();
    }
    DrawArrows();
}

/* FUNCTION: HGSHELL 0x1000ef3b */
void ShellPicSpin::Move(int dx, int dy)
{
    ShellSpin::Move(dx, dy);
    Offset(&m_pictureRect, dx, dy);
}

/* FUNCTION: HGSHELL 0x1000ef72: the first entry with that number becomes the current one (kept when none has it) */
void ShellPicSpin::SelectData(int data)
{
    ShellListNode *saved = m_entries.Cursor();

    if (m_entries.First() != 0) {
        ShellSpinEntry *entry;

        do {
            entry = static_cast<ShellSpinEntry *>(m_entries.Get());
            if (entry->data == data)
                break;
        } while (m_entries.Next() != 0);
        if (entry->data != data)
            m_entries.SetCursor(saved);
    }
}

/* FUNCTION: HGSHELL 0x1000f013: the current entry (its text first), null without one */
const HgString *ShellPicSpin::CurrentText()
{
    ShellSpinEntry *entry = static_cast<ShellSpinEntry *>(m_entries.Get());

    return entry == nullptr ? nullptr : &entry->text;
}

/* FUNCTION: HGSHELL 0x1000f1c9: the arrows only while there are two entries or more */
void ShellPicSpin::DrawArrows()
{
    if (m_hidden == 0 && m_enabled != 0 && m_arrows != 0 && m_entries.Count() > 1)
        ShellSpin::DrawArrows();
}

/* FUNCTION: HGSHELL 0x1000ee9c: a new entry with its picture after the current one, which moves to it */
void ShellPicSpin::AddPicture(const HgString &text, int data, int picture)
{
    ShellSpinEntry *entry = new ShellSpinEntry;

    entry->text = text;
    entry->data = data;
    entry->picture = picture;
    m_entries.InsertAfter(entry);
}

/* ---------------------------------------------------------------- the text item */

/* FUNCTION: HGSHELL 0x100140a7 */
ShellTextItem::ShellTextItem(ShellDisplay *display, int background, const ShellRect *rect, const ShellRect *textRect,
                             int font, uint8_t color)
{
    m_rect = *rect;
    m_textRect = *textRect;
    m_font = font;
    m_color = color;
    m_display = display;
    m_background = background;
    m_centered = 0;
    Offset(&m_textRect, m_rect.left, m_rect.top);
}

/* FUNCTION: HGSHELL 0x100142d6 */
int ShellTextItem::Event(ShellEvent *event)
{
    (void)event;
    return 0;
}

/* FUNCTION: HGSHELL 0x100142e5 */
void ShellTextItem::Draw()
{
    if (m_shown == 0)
        return;
    m_display->DrawResource(m_background, &m_rect);
    m_display->SetTextColor(m_color);
    if (m_centered == 0)
        m_display->DrawTextInRect(&m_text, &m_textRect, m_font);
    else
        m_display->DrawTextCentered(&m_text, &m_textRect, m_font);
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x1001437e */
void ShellTextItem::Move(int dx, int dy)
{
    ShellItem::Move(dx, dy);
    Offset(&m_textRect, dx, dy);
}

/* ---------------------------------------------------------------- the text field */

/* FUNCTION: HGSHELL 0x10013137: the text rectangle is from the item's corner; the cursor at the text's end */
ShellEditText::ShellEditText(ShellDisplay *display, const ShellRect *rect, const ShellRect *textRect, int picture,
                             int focusPicture, int font, uint8_t color, const HgString &text, int maxBytes)
{
    m_display = display;
    m_text = text;
    m_rect = *rect;
    m_textRect.left = rect->left + textRect->left;
    m_textRect.right = rect->left + textRect->right;
    m_textRect.top = rect->top + textRect->top;
    m_textRect.bottom = rect->top + textRect->bottom;
    m_picture = picture;
    m_focusPicture = focusPicture;
    m_hover = 0;
    m_font = font;
    m_color = color;
    m_maxBytes = maxBytes;
    m_cursor = m_text.Length();
}

/*
 * FUNCTION: HGSHELL 0x100132f0: pointer in / out (5 / 7) redraw; key down (0x13): Backspace (8) takes the character
 * before the cursor, Delete (0x2e) the one at it, Left / Right (0x25 / 0x27) move the cursor; a character (0x14)
 * other than Backspace, Tab, line feed and Return goes in at the cursor while the text has fewer than m_maxBytes
 * bytes. 1 for the keys and characters taken.
 */
int ShellEditText::Event(ShellEvent *event)
{
    int handled = 0;
    uint8_t key;

    switch (event->type) {
    case 5:
        m_hover = 1;
        Draw();
        break;
    case 7:
        m_hover = 0;
        Draw();
        break;
    case 0x13:
        key = (uint8_t)event->data;
        switch (key) {
        case 8:
            if (m_cursor > 0) {
                HgString right = m_text.Right(m_text.Length() - m_cursor);
                HgString left = m_text.Left(m_cursor - 1);

                m_text = left + right;
                m_cursor--;
            }
            handled = 1;
            Draw();
            break;
        case 0x25:
            if (m_cursor > 0)
                m_cursor--;
            handled = 1;
            Draw();
            break;
        case 0x27:
            if (m_cursor < m_text.Length())
                m_cursor++;
            handled = 1;
            Draw();
            break;
        case 0x2e:
            if (m_cursor < m_text.Length()) {
                HgString right = m_text.Right(m_text.Length() - m_cursor - 1);
                HgString left = m_text.Left(m_cursor);

                m_text = left + right;
            }
            handled = 1;
            Draw();
            break;
        default:
            break;
        }
        break;
    case 0x14:
        key = (uint8_t)event->data;
        if (key != 8 && key != 10 && key != 9 && key != 13 && m_text.Bytes() < m_maxBytes) {
            HgString right = m_text.Right(m_text.Length() - m_cursor);
            HgString c = HgString::Byte(key);
            HgString left = m_text.Left(m_cursor);

            m_text = (left + c) + right;
            m_cursor++;
            Draw();
            handled = 1;
        }
        break;
    default:
        break;
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x10013911 */
void ShellEditText::Draw()
{
    HgString shown;

    m_display->SetTextColor(m_color);
    if (m_focused != 0) {
        m_display->DrawResource(m_focusPicture, &m_rect);
        {
            HgString right = m_text.Right(m_text.Length() - m_cursor);
            HgString bar("|", g_shellLanguage);     /* 0x10201ca8 */
            HgString left = m_text.Left(m_cursor);

            shown = (left + bar) + right;
        }
        m_display->DrawTextInRect(&shown, &m_textRect, m_font);
    } else {
        m_display->DrawResource(m_picture, &m_rect);
        m_display->DrawTextInRect(&m_text, &m_textRect, m_font);
    }
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x100132bc */
void ShellEditText::Move(int dx, int dy)
{
    Offset(&m_textRect, dx, dy);
    ShellItem::Move(dx, dy);
}

/* FUNCTION: HGSHELL 0x10013bd6 */
void ShellEditText::SetText(const HgString &text)
{
    m_text = text;
    m_cursor = m_text.Length();
    Draw();
}

/* ---------------------------------------------------------------- the scrolling text */

/* FUNCTION: HGSHELL 0x10010ac0: the text rectangle is from the item's corner */
ShellScrollText::ShellScrollText(ShellDisplay *display, int background, const ShellRect *rect,
                                 const ShellRect *textRect, int font, uint8_t color, const HgString &text, int timer,
                                 int period, int dx, int dy)
{
    m_rect = *rect;
    m_textRect = *textRect;
    m_font = font;
    m_color = color;
    m_display = display;
    m_background = background;
    Offset(&m_textRect, m_rect.left, m_rect.top);
    m_scroll = {0, 0, 0, 0};
    m_height = 0;
    SetScrollText(text);
    m_timer = timer;
    m_period = period;
    m_dx = dx;
    m_dy = dy;
    m_running = 0;
}

/* FUNCTION: HGSHELL 0x10010bd9: the text placed just under the text rectangle, the timer started (1.2: SetTimer on
 * the shell's window) */
void ShellScrollText::Enter()
{
    ShellItem::Enter();
    m_scroll = {m_textRect.left, m_textRect.bottom, m_textRect.right, m_textRect.bottom + m_height};
    Shell_SetTimer(m_timer, (uint32_t)m_period);
    m_running = 1;
}

/* FUNCTION: HGSHELL 0x10010c49: the timer stopped (1.2: KillTimer) */
void ShellScrollText::Leave()
{
    if (m_running != 0) {
        Shell_KillTimer(m_timer);
        m_running = 0;
    }
    ShellItem::Leave();
}

/* FUNCTION: HGSHELL 0x10010c88: at the timer's event, drawn where it is, then moved; 1 for the timer's event */
int ShellScrollText::Event(ShellEvent *event)
{
    int mine = event->type == m_timer;

    if (mine) {
        Draw();
        Offset(&m_scroll, m_dx, m_dy);
    }
    return mine;
}

/* FUNCTION: HGSHELL 0x10010cdd: the background, then the text in its place, clipped to the text rectangle */
void ShellScrollText::Draw()
{
    if (m_shown == 0)
        return;
    m_display->DrawResource(m_background, &m_rect);
    m_display->SetTextColor(m_color);
    m_display->DrawTextCenteredAt(&m_text, &m_scroll, &m_textRect, m_font);
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x10010d4e: the height is measured in the item's width */
void ShellScrollText::SetScrollText(const HgString &text)
{
    m_text = text;
    m_height = m_display->TextHeight(m_font, &text, m_rect.right - m_rect.left + 1);
}

/* ---------------------------------------------------------------- the switch */

/* FUNCTION: HGSHELL 0x100145f3 */
ShellToggle::ShellToggle(ShellDisplay *display, int onPicture, int onHoverPicture, int offPicture,
                         int offHoverPicture, const ShellRect *rect)
{
    m_rect = *rect;
    m_display = display;
    m_onPicture = onPicture;
    m_onHoverPicture = onHoverPicture;
    m_offPicture = offPicture;
    m_offHoverPicture = offHoverPicture;
    m_on = 1;
    m_hover = 0;
}

/* FUNCTION: HGSHELL 0x10014690 */
void ShellToggle::Enter()
{
    ShellItem::Enter();
    m_hover = 0;
}

/* FUNCTION: HGSHELL 0x100146ad */
void ShellToggle::Leave()
{
    ShellItem::Leave();
}

/* FUNCTION: HGSHELL 0x100146c0: the pointer coming in or going out redraws it; a click turns it over (1) */
int ShellToggle::Event(ShellEvent *event)
{
    int handled = 0;

    if (event->type == 5) {
        m_hover = 1;
        Draw();
    } else if (event->type == 7) {
        m_hover = 0;
        Draw();
    } else if (event->type == 8) {
        SetState(m_on == 0);
        Draw();
        handled = 1;
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x1001474d */
void ShellToggle::Draw()
{
    if (m_on == 0)
        m_display->DrawResource(m_hover == 0 ? m_offPicture : m_offHoverPicture, &m_rect);
    else
        m_display->DrawResource(m_hover == 0 ? m_onPicture : m_onHoverPicture, &m_rect);
}

/* FUNCTION: HGSHELL 0x100147ee: set and drawn */
void ShellToggle::SetState(int on)
{
    m_on = on;
    Draw();
}

/* ---------------------------------------------------------------- the item laid over another */

/* FUNCTION: HGSHELL 0x1000fe8f */
ShellProxyItem::ShellProxyItem(ShellItem *target, int bindings, const ShellRect *rect, int ownFirst)
{
    m_rect = *rect;
    m_shown = 0;
    MakeBindings(bindings);
    m_target = target;
    m_ownFirst = ownFirst;
    m_enabled = 1;
    m_forward = 1;
}

/* FUNCTION: HGSHELL 0x1000ff97 */
ShellProxyItem::~ShellProxyItem() {}

/* FUNCTION: HGSHELL 0x1000ffb3: its own bindings and the other item's handling, in the order ownFirst gives; 1 when
 * either handled it (1.2 left the answer unset when nothing was passed on and its own bindings came second) */
int ShellProxyItem::Event(ShellEvent *event)
{
    int handled = 0;

    if (m_ownFirst != 0) {
        handled = ShellBoundItem::Event(event);
        if (m_forward != 0)
            handled |= m_target->Event(event);
    } else {
        if (m_forward != 0)
            handled = m_target->Event(event);
        handled |= ShellBoundItem::Event(event);
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x10010061 */
void ShellProxyItem::DragOver(ShellItem *over, uint32_t *point, int type)
{
    m_target->DragOver(over, point, type);
}

/* FUNCTION: HGSHELL 0x1001008b */
void ShellProxyItem::Drop(ShellItem *on, uint32_t *point)
{
    m_target->Drop(on, point);
}

/* FUNCTION: HGSHELL 0x100100b1 */
int ShellProxyItem::Slot2c(int a, void *b, void *c)
{
    return m_target->Slot2c(a, b, c);
}

/* FUNCTION: HGSHELL 0x100100db */
void ShellProxyItem::Slot30(int a, int b, int c)
{
    m_target->Slot30(a, b, c);
}

/* FUNCTION: HGSHELL 0x10010105 */
void ShellProxyItem::Slot34(void *a, int b, void *c)
{
    m_target->Slot34(a, b, c);
}

/* FUNCTION: HGSHELL 0x1001012f */
int ShellProxyItem::HitTest(int x, int y)
{
    return m_target->HitTest(x, y);
}
