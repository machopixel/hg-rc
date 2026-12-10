/*
 * The gear editor's part popups (editor_popups.h), ported from HGSHELL 1.2. Deviations:
 *   - the upgrade list keeps the picture under the dragged picture, and the strip above its area while an entry
 *     slides in, as 32-bit colours (1.2: 8-bit); the dragged picture's buffer is freed when the next drag starts and
 *     with the list (1.2 made a new one at each drag and never freed them), its entries with the list (1.2 left them);
 *   - the count-and-more-arguments functions (the list's AddEntry / InsertEntry, the figure's SetSlots) take an array;
 *   - the builders 0x34, 0x35 and 0x38 give the upgrade list a zero scroll-bar rectangle (1.2 passed an unset one;
 *     the list has no scroll bar, so it is copied and never read); a figure's slots start with no upgrade (1.2 left
 *     the word unset until the popup's first SetWord, which comes before any read);
 *   - reads 1.2 made through null are skipped: no chosen pilot (the upgrade lists are not filled), a dragged entry
 *     scrolled out of sight (not drawn), a click whose selection scrolled the list up (the drag's correction stops at
 *     the list's end; 1.2 looped on the list's last entry).
 */
#include <cstring>

#include "controls.h"
#include "display.h"
#include "editor_items.h"
#include "editor_popups.h"
#include "editor_stats.h"
#include "editor_texts.h"
#include "gear.h"
#include "hgapp.h"
#include "hgstring.h"
#include "items.h"
#include "lists.h"
#include "pilot.h"
#include "screens_story.h"
#include "screens_title.h"
#include "text.h"

/* 0x10002f00: (x, y) inside the rectangle, its edges included */
static int Inside(int x, int y, const ShellRect *rect)
{
    return !(x < rect->left || rect->right < x || y < rect->top || rect->bottom < y);
}

static int Min(int a, int b) { return a < b ? a : b; }   // 0x10003a50
static int Max(int a, int b) { return b < a ? a : b; }   // 0x1008f240

/* 0x1024d460: "\n" (made at start, 0x1008e318) */
static const HgString g_textEntryNewLine('\n');

/* ---------------------------------------------------------------- the upgrade list */

/* FUNCTION: HGSHELL 0x1008dc3f: the scrolling list's fields (0x10001970), the columns (moved by the list's corner),
 * the font, colour and kind, nothing dragged, the picture column's width */
ShellPictureList::ShellPictureList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                                   int upPressed, int thumb, int thumbHover, int thumbPressed, int down,
                                   int downHover, int downPressed, const ShellRect *rect, const ShellRect *inner,
                                   const ShellRect *pictureColumn, const ShellRect *textColumn,
                                   const ShellRect *upRect, const ShellRect *barRect, const ShellRect *downRect,
                                   int hasBar, int font, uint8_t color, int kind)
    : m_dragX(0), m_dragY(0), m_startX(0), m_startY(0), m_dragged(nullptr), m_dragRect{0, 0, 0, 0},
      m_dragHeight(0), m_offsetX(0), m_offsetY(0)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_pictureColumn = *pictureColumn;
    m_pictureColumn.left += m_rect.left;
    m_pictureColumn.right += m_rect.left;
    m_pictureColumn.top += m_rect.top;
    m_pictureColumn.bottom += m_rect.top;
    m_textColumn = *textColumn;
    m_textColumn.left += m_rect.left;
    m_textColumn.right += m_rect.left;
    m_textColumn.top += m_rect.top;
    m_textColumn.bottom += m_rect.top;
    m_font = font;
    m_color = color;
    m_kind = kind;
    m_drawnTop = 0;
    m_dragging = 0;
    m_saved = nullptr;
    m_firstMove = 0;
    m_pictureWidth = (m_pictureColumn.right - m_pictureColumn.left) + 1;
}

/* FUNCTION: HGSHELL 0x1008de57: the scrolling list's end (the port's: the entries and the dragged picture's buffer
 * freed, see the top) */
ShellPictureList::~ShellPictureList()
{
    Clear();
    delete[] m_saved;
}

/* FUNCTION: HGSHELL 0x1008de73 */
int ShellPictureList::EntryHeight(void *entry, int selected)
{
    (void)selected;
    return static_cast<ShellPictureEntry *>(entry)->height;
}

/*
 * FUNCTION: HGSHELL 0x1008de86: the text at the entry's top in the text column (clipped from the column's top down);
 * then, unless it is the entry being dragged, its picture in the picture column (an entry starting above the
 * entries' area keeps the picture above the column as it was), else its picture at the dragged place.
 */
void ShellPictureList::DrawEntry(void *entryPointer, const ShellRect *rect, int selected)
{
    ShellPictureEntry *entry = static_cast<ShellPictureEntry *>(entryPointer);
    ShellRect place = {m_textColumn.left, rect->top, m_textColumn.right, rect->bottom};
    ShellRect clip = {m_textColumn.left, Max(rect->top, m_textColumn.top), m_textColumn.right,
                      Max(rect->bottom, m_textColumn.top)};

    m_display->SetTextColor(m_color);
    m_display->DrawText(entry->text, &place.left, &clip, m_font);
    m_display->ResetTextColor();
    if (m_dragging == 0 || selected == 0) {
        uint32_t *kept = nullptr;
        ShellRect keptRect = {0, 0, 0, 0};
        ShellRect picture;

        if (rect->top < m_inner.top) {
            keptRect.left = rect->left;
            keptRect.right = Min(m_pictureColumn.right, rect->right);
            keptRect.top = Max(0, rect->top);
            keptRect.bottom = m_pictureColumn.top - 1;
            if (keptRect.right >= keptRect.left && keptRect.bottom >= keptRect.top) {   /* the port's */
                kept = new uint32_t[(size_t)(keptRect.right - keptRect.left + 1) *
                                    (size_t)(keptRect.bottom - keptRect.top + 1)];
                Picture_Save(m_display, kept, &keptRect);
            }
        }
        picture = {m_pictureColumn.left, rect->top, m_pictureColumn.right, rect->bottom};
        m_display->DrawResource(entry->picture, &picture);
        if (kept != nullptr) {
            Picture_Restore(m_display, kept, &keptRect);
            delete[] kept;
        }
    } else {
        m_display->DrawResource(entry->picture, &m_dragRect);
    }
}

/*
 * FUNCTION: HGSHELL 0x1008e05c: an entry at the end: its picture, its height (the picture's or the text's with a
 * line more, "\n", wrapped in the text column, the bigger), its text, the slot group, one picture per slot and the
 * upgrade
 */
void ShellPictureList::AddEntry(int picture, int data, const HgString *text, int group, int count,
                                const int32_t *pictures)
{
    ShellPictureEntry *entry = new ShellPictureEntry;
    int width = 0;
    int height = 0;
    int textWidth = (m_textColumn.right - m_textColumn.left) + 1;
    int textHeight;

    entry->picture = picture;
    m_display->ResourceSize(picture, &width, &height);
    {
        HgString lines = *text + g_textEntryNewLine;

        textHeight = m_display->TextHeight(m_font, &lines, textWidth);
    }
    entry->height = Max(height, textHeight);
    entry->text = new HgString(*text);
    entry->group = group;
    entry->pictures = new int32_t[count > 0 ? count : 1];
    entry->data = data;
    for (int i = 0; i < count; i++)
        entry->pictures[i] = pictures[i];
    Append(entry);      /* 0x10001e61 */
}

/* FUNCTION: HGSHELL 0x1008e1e8: an entry before entry index, as tall as its picture */
void ShellPictureList::InsertEntry(int index, int picture, int data, const HgString *text, int group, int count,
                                   const int32_t *pictures)
{
    ShellPictureEntry *entry = new ShellPictureEntry;
    int width = 0;
    int height = 0;

    entry->picture = picture;
    m_display->ResourceSize(picture, &width, &height);
    entry->height = height;
    entry->text = new HgString(*text);
    entry->group = group;
    entry->pictures = new int32_t[count > 0 ? count : 1];
    entry->data = data;
    for (int i = 0; i < count; i++)
        entry->pictures[i] = pictures[i];
    Insert(entry, index);   /* 0x10001dce */
}

/* FUNCTION: HGSHELL 0x1008e38b: the entry taken out (0x10001ead) and freed; 0 returned */
void *ShellPictureList::Remove(int index)
{
    ShellPictureEntry *entry = static_cast<ShellPictureEntry *>(ShellListBox::Remove(index));

    if (entry != nullptr) {
        delete entry->text;
        delete[] entry->pictures;
        delete entry;
    }
    return nullptr;
}

/* FUNCTION: HGSHELL 0x1008e444: every entry freed (its text, pictures), then the scrolling list's emptying */
void ShellPictureList::Clear()
{
    int more = m_list.First();

    while (more != 0) {
        ShellPictureEntry *entry = static_cast<ShellPictureEntry *>(m_list.Swap(nullptr));

        if (entry != nullptr) {
            delete entry->text;
            delete[] entry->pictures;
            delete entry;
        }
        more = m_list.Next();
    }
    ShellListBox::Clear();      /* 0x100022d9 */
}

/*
 * FUNCTION: HGSHELL 0x1008e4d9: while dragging, the picture kept at the last place put back (none at the first
 * move); the picture's new place from the pointer (cut to the picture); the item under the pointer offered the entry
 * (slot 0x2c, kind 0x20000: the pointer and the entry's group) and drawn; the picture under the new place kept and
 * the list drawn (the dragged picture at the pointer)
 */
void ShellPictureList::DragOver(ShellItem *over, uint32_t *point, int type)
{
    (void)type;
    if (m_dragging == 0)
        return;
    if (m_firstMove == 0)
        Picture_Restore(m_display, m_saved, &m_dragRect);
    else
        m_firstMove = 0;
    m_dragX = (int)point[0];
    m_dragY = (int)point[1];
    {
        ShellSurface *surface = m_display->Surface();
        int width = surface != nullptr ? surface->maxX + 1 : 640;     /* 1.2: the display's width (0x10034a66) */
        int height = surface != nullptr ? surface->maxY + 1 : 480;    /* and height (0x10034a7a) */

        m_dragRect.left = Max(0, m_dragX + m_offsetX);
        m_dragRect.top = Max(0, m_dragY + m_offsetY);
        m_dragRect.right = Min(width - 1, m_dragX + m_offsetX - 1 + m_pictureWidth);
        m_dragRect.bottom = Min(height - 1, m_dragY + m_offsetY - 1 + m_dragHeight);
    }
    if (over != nullptr && over != this) {
        ShellPictureQuery query;
        int32_t answer = 0;

        query.x = (int32_t)point[0];
        query.y = (int32_t)point[1];
        query.group = m_dragged->group;
        over->Slot2c(0x20000, &query, &answer);
        over->Draw();
    }
    Picture_Save(m_display, m_saved, &m_dragRect);
    Draw();
}

/*
 * FUNCTION: HGSHELL 0x1008e684: while dragging, the drag ended, the kept picture put back and the list drawn; when the
 * item under the pointer takes the entry there (slot 0x2c: the slot found), it is given it (slot 0x34, kind 0x20000:
 * the entry's picture for that slot, its group, the slot and the upgrade)
 */
void ShellPictureList::Drop(ShellItem *on, uint32_t *point)
{
    if (m_dragging == 0)
        return;
    m_dragging = 0;
    Picture_Restore(m_display, m_saved, &m_dragRect);
    Draw();
    if (on != nullptr) {
        ShellPictureQuery query;
        int32_t index = 0;

        query.x = (int32_t)point[0];
        query.y = (int32_t)point[1];
        query.group = m_dragged->group;
        if (on->Slot2c(0x20000, &query, &index) != 0) {
            ShellPictureSpec spec;

            spec.picture = m_dragged->pictures[index];
            spec.group = m_dragged->group;
            spec.index = index;
            spec.data = m_dragged->data;
            on->Slot34(point, 0x20000, &spec);
        }
    }
}

/*
 * FUNCTION: HGSHELL 0x1008e76e: a click is the scrolling list's; when it selected an entry under the pointer in the
 * picture column, that entry is dragged from there (the pointer's place, less the entries the selection scrolled
 * past, each measured with the "selected" flag of the old first entry as in 1.2; the picture's corner from it; a
 * buffer for the picture under it). Up / Down scroll (taken). Everything else is the scrolling list's.
 */
int ShellPictureList::Event(ShellEvent *event)
{
    int handled;

    if (event->type == 8) {
        int oldTop = m_top;

        handled = ShellListBox::Event(event);
        if (m_part == 2) {
            int x = (int)((uint32_t)event->data & 0xffff);
            int y = (int)((uint32_t)event->data >> 16);
            int i;

            if (Inside(x, y, &m_pictureColumn) && m_selected != -1) {
                int top;

                if (oldTop != m_top) {
                    int height = 0;
                    int scrolled = oldTop;

                    m_list.First();
                    for (i = 0; i < oldTop; i++)
                        m_list.Next();
                    do {
                        height += EntryHeight(m_list.Get(), i == m_selected);
                        scrolled++;
                        m_list.Next();
                    } while (scrolled != m_top && scrolled < m_list.Count());   /* the port's bound */
                    y -= height;
                }
                handled = 1;
                m_dragging = 1;
                m_firstMove = 1;
                m_dragX = x;
                m_dragY = y;
                m_startX = x;
                m_startY = y;
                m_offsetX = m_pictureColumn.left - x;
                m_list.First();
                for (i = 0; i < m_top; i++)
                    m_list.Next();
                top = m_pictureColumn.top;
                for (; i < m_selected; i++) {
                    top += EntryHeight(m_list.Get(), 0);
                    m_list.Next();
                }
                m_dragged = static_cast<ShellPictureEntry *>(m_list.Get());
                m_dragHeight = EntryHeight(m_list.Get(), 1);
                delete[] m_saved;       /* the port's: 1.2 kept every buffer */
                m_saved = new uint32_t[(size_t)(m_dragHeight > 0 ? m_dragHeight : 1) *
                                       (size_t)(m_pictureWidth > 0 ? m_pictureWidth : 1)];
                m_offsetY = (top - y) + 1;
                m_dragRect.left = m_dragX + m_offsetX;
                m_dragRect.top = m_dragY + m_offsetY;
                m_dragRect.right = m_dragX + m_offsetX - 1 + m_pictureWidth;
                m_dragRect.bottom = m_dragY + m_offsetY - 1 + m_dragHeight;
            }
        }
    } else if (event->type == 0x13) {
        if (event->data == 0x26) {
            handled = 1;
            Scroll(1);
        } else if (event->data == 0x28) {
            handled = 1;
            Scroll(0);
        } else {
            handled = ShellListBox::Event(event);
        }
    } else {
        handled = ShellListBox::Event(event);
    }
    return handled;
}

/*
 * FUNCTION: HGSHELL 0x1008eb0b: when the first entry shown changed since the last drawing and the entries overflow,
 * they slide over 7 frames (each presented) from the old place to the new; else drawn once. Each frame: the
 * background (its "under the pointer" picture with the pointer on the list), while the entries overflow the arrows
 * and the thumb; the entries from the first one in sight (the frame's place: the area's top less the distance
 * between the two first entries times the frame's share, x87 there, double here, cut toward zero) down to the
 * area's bottom, those wholly above the area skipped and the dragged one drawn last. The first entry shown is kept as
 * the one drawn.
 */
void ShellPictureList::Draw()
{
    int frames;
    int distance = 0;
    int i;

    if (m_top == m_drawnTop || m_total <= m_innerHeight) {
        frames = 1;
    } else {
        frames = 7;
        m_list.First();
        if (m_top < m_drawnTop) {
            for (i = 0; i < m_top; i++)
                m_list.Next();
            for (; i < m_drawnTop; i++) {
                distance += EntryHeight(m_list.Get(), i == m_selected);
                m_list.Next();
            }
        } else {
            for (i = 0; i < m_drawnTop; i++)
                m_list.Next();
            for (; i < m_top; i++) {
                distance += EntryHeight(m_list.Get(), i == m_selected);
                m_list.Next();
            }
        }
    }
    for (int frame = 1; frame <= frames; frame++) {
        int32_t point[2];

        point[0] = m_rect.left;
        point[1] = m_rect.top;
        m_display->DrawResourceAt(m_part == 0 ? m_background : m_backgroundHover, point);
        if (m_innerHeight < m_total) {
            point[0] = m_upRect.left;
            point[1] = m_upRect.top;
            if (m_part == 3)
                m_display->DrawResourceAt(m_pressed == 0 ? m_upHover : m_upPressed, point);
            else
                m_display->DrawResourceAt(m_up, point);
            point[0] = m_downRect.left;
            point[1] = m_downRect.top;
            if (m_part == 4)
                m_display->DrawResourceAt(m_pressed == 0 ? m_downHover : m_downPressed, point);
            else
                m_display->DrawResourceAt(m_down, point);
            if (m_hasBar != 0) {
                point[0] = m_barRect.left;
                point[1] = ThumbY();
                if (m_part == 5)
                    m_display->DrawResourceAt(m_pressed == 0 ? m_thumbHover : m_thumbPressed, point);
                else
                    m_display->DrawResourceAt(m_thumb, point);
            }
        }
        if (m_list.Count() != 0) {
            ShellRect rect;
            ShellRect draggedRect = {0, 0, 0, 0};
            ShellPictureEntry *dragged = nullptr;
            int start;
            double share;
            int bottom;

            m_list.First();
            rect.left = m_inner.left;
            rect.right = m_inner.right;
            if (m_top < m_drawnTop) {
                start = m_top;
                share = (double)(frames - frame) / (double)frames;
            } else {
                start = m_drawnTop;
                share = (double)frame / (double)frames;
            }
            for (i = 0; i < start; i++)
                m_list.Next();
            rect.top = (int)((double)m_inner.top - (double)distance * share);   /* 0x1019620a: _ftol */
            do {
                bottom = Min(m_inner.bottom, rect.top + EntryHeight(m_list.Get(), i == m_selected));
                if (m_inner.top < bottom) {
                    rect.bottom = bottom;
                    if (m_dragging == 0 || i != m_selected) {
                        DrawEntry(m_list.Get(), &rect, i == m_selected);
                    } else {
                        draggedRect = rect;
                        dragged = static_cast<ShellPictureEntry *>(m_list.Get());
                    }
                }
                rect.top = bottom;
                i++;
            } while (bottom < m_inner.bottom && m_list.Next() != 0);
            if (m_dragging != 0 && dragged != nullptr)      /* the port's: not drawn when out of sight */
                DrawEntry(dragged, &draggedRect, 1);
            if (frames > 1)
                m_display->Present();
        }
    }
    m_drawnTop = m_top;
}

/* FUNCTION: HGSHELL 0x1008f175: the picture the entry of group and data shows in slot index (-1: none) */
int ShellPictureList::PictureFor(int group, int index, int data)
{
    int more = m_list.First();

    while (more != 0) {
        ShellPictureEntry *entry = static_cast<ShellPictureEntry *>(m_list.Get());

        if (entry->group == group && entry->data == data)
            return entry->pictures[index];
        more = m_list.Next();
    }
    return -1;
}

/* ---------------------------------------------------------------- the figure */

/* FUNCTION: HGSHELL 0x1008cd90 (the fields are 0x100a68af's) */
ShellSlotFigure::ShellSlotFigure() : m_display(nullptr), m_list(nullptr), m_background(-1), m_kind(0)
{
    for (int i = 0; i < 0x17; i++) {
        m_groups[i].count = 0;
        m_groups[i].slots = nullptr;
    }
}

/* FUNCTION: HGSHELL 0x1008ce4b: each group's slots freed */
ShellSlotFigure::~ShellSlotFigure()
{
    for (int i = 0; i < 0x17; i++)
        delete[] m_groups[i].slots;
}

/* FUNCTION: HGSHELL 0x1008ced6: the group's count slots, each a rectangle moved by the figure's corner, no picture
 * (the port's: no upgrade either, see the top) */
void ShellSlotFigure::SetSlots(int group, int count, const ShellRect *const *rects)
{
    m_groups[group].count = count;
    m_groups[group].slots = new ShellFigureSlot[count];
    for (int i = 0; i < count; i++) {
        ShellFigureSlot *slot = &m_groups[group].slots[i];

        slot->rect.left = rects[i]->left + m_rect.left;
        slot->rect.right = rects[i]->right + m_rect.left;
        slot->rect.top = rects[i]->top + m_rect.top;
        slot->rect.bottom = rects[i]->bottom + m_rect.top;
        slot->picture = -1;
        slot->data = -1;
    }
}

/* FUNCTION: HGSHELL 0x1008cfef: the background, then every slot's picture (each drawn over the whole figure) */
void ShellSlotFigure::Draw()
{
    m_display->DrawResource(m_background, &m_rect);
    for (int i = 0; i < 0x17; i++) {
        if (m_groups[i].slots == nullptr)
            continue;
        for (int j = 0; j < m_groups[i].count; j++) {
            if (m_groups[i].slots[j].picture != -1)
                m_display->DrawResource(m_groups[i].slots[j].picture, &m_rect);
        }
    }
}

/* FUNCTION: HGSHELL 0x1008d09d: kind 0x20000: the first slot of the query's group under the pointer (its number in
 * *answer), 1 when there is one */
int ShellSlotFigure::Slot2c(int kind, void *queryPointer, void *answer)
{
    const ShellPictureQuery *query = static_cast<const ShellPictureQuery *>(queryPointer);

    if (kind != 0x20000)
        return 0;
    for (int i = 0; i < m_groups[query->group].count; i++) {
        if (Inside(query->x, query->y, &m_groups[query->group].slots[i].rect)) {
            *static_cast<int32_t *>(answer) = i;
            return 1;
        }
    }
    return 0;
}

/* FUNCTION: HGSHELL 0x1008d160: kind 0x20000: the slot takes the dropped entry's picture and upgrade; drawn */
void ShellSlotFigure::Slot34(void *point, int kind, void *specPointer)
{
    const ShellPictureSpec *spec = static_cast<const ShellPictureSpec *>(specPointer);
    ShellFigureSlot *slot;

    (void)point;
    if (kind != 0x20000)
        return;
    slot = &m_groups[spec->group].slots[spec->index];
    slot->picture = spec->picture;
    slot->data = spec->data;
    Draw();
}

/* FUNCTION: HGSHELL 0x1008da06: the part's word from the slots' upgrades by the figure's kind: 0 the body word
 * (skeleton group 3, electronics 1, hydraulics 2, jump jets 4), 2 the class 2 word (actuators 5, hydraulics 6,
 * supports 7), 3 the class 3 word (actuators 8, supports 10, hydraulics 9), 4 the system word (a bit per filled slot
 * of groups 0xb .. 0x16 but 0xf); else 0 */
uint32_t ShellSlotFigure::Word()
{
    switch (m_kind) {
    case 0:
        return Part_BodyWord(Slot(3)[0].data, Slot(1)[0].data, Slot(2)[0].data, Slot(4)[0].data == 0x33);
    case 2:
        return Part_ClassWord2(Slot(5)[0].data, Slot(5)[1].data, Slot(5)[2].data, Slot(6)[0].data, Slot(7)[0].data);
    case 3:
        return Part_ClassWord3(Slot(8)[0].data, Slot(8)[1].data, Slot(8)[2].data, Slot(10)[0].data,
                               Slot(9)[0].data);
    case 4:
        return Part_SystemWord(Slot(0xb)[0].data != -1, Slot(0xc)[0].data != -1, Slot(0xe)[0].data != -1,
                               Slot(0xd)[0].data != -1, Slot(0x10)[0].data != -1, Slot(0x12)[0].data != -1,
                               Slot(0x11)[0].data != -1, Slot(0x15)[0].data != -1, Slot(0x14)[0].data != -1,
                               Slot(0x13)[0].data != -1, Slot(0x16)[0].data != -1);
    default:
        return 0;
    }
}

/* FUNCTION: HGSHELL 0x1008d1bb: the word's upgrades into the slots (Word's groups), each with the picture the upgrade
 * list's entry of that group and upgrade gives it (0x1008f175); an absent jump jets or system: no upgrade, no
 * picture */
void ShellSlotFigure::SetWord(uint32_t word)
{
    struct Bit {
        int (*read)(uint32_t);
        int group;
        int level;
    };
    static const Bit bits[11] = {
        {SystemBit0, 0xb, 0x22}, {SystemBit1, 0xc, 0x23}, {SystemBit2, 0xe, 0x24}, {SystemBit3, 0xd, 0x25},
        {SystemBit4, 0x10, 0x26}, {SystemBit5, 0x12, 0x27}, {SystemBit6, 0x11, 0x28}, {SystemBit7, 0x15, 0x29},
        {SystemBit9, 0x14, 0x2a}, {SystemBit10, 0x13, 0x2b}, {SystemBit11, 0x16, 0x2c},
    };
    ShellFigureSlot *slot;

    switch (m_kind) {
    case 0:
        slot = &Slot(3)[0];
        slot->data = BodyLevelA(word);
        slot->picture = m_list->PictureFor(3, 0, slot->data);
        slot = &Slot(1)[0];
        slot->data = BodyLevelB(word);
        slot->picture = m_list->PictureFor(1, 0, slot->data);
        slot = &Slot(2)[0];
        slot->data = BodyLevelC(word);
        slot->picture = m_list->PictureFor(2, 0, slot->data);
        slot = &Slot(4)[0];
        if (BodyFlag(word) == 0) {
            slot->data = -1;
            slot->picture = -1;
        } else {
            slot->data = 0x33;
            slot->picture = m_list->PictureFor(4, 0, 0x33);
        }
        break;
    case 2:
        slot = &Slot(5)[0];
        slot->data = Class2LevelA(word);
        slot->picture = m_list->PictureFor(5, 0, slot->data);
        slot = &Slot(5)[1];
        slot->data = Class2LevelB(word);
        slot->picture = m_list->PictureFor(5, 1, slot->data);
        slot = &Slot(5)[2];
        slot->data = Class2LevelC(word);
        slot->picture = m_list->PictureFor(5, 2, slot->data);
        slot = &Slot(6)[0];
        slot->data = Class2LevelD(word);
        slot->picture = m_list->PictureFor(6, 0, slot->data);
        slot = &Slot(7)[0];
        slot->data = Class2LevelE(word);
        slot->picture = m_list->PictureFor(7, 0, slot->data);
        break;
    case 3:
        slot = &Slot(8)[0];
        slot->data = Class3LevelA(word);
        slot->picture = m_list->PictureFor(8, 0, slot->data);
        slot = &Slot(8)[1];
        slot->data = Class3LevelB(word);
        slot->picture = m_list->PictureFor(8, 1, slot->data);
        slot = &Slot(8)[2];
        slot->data = Class3LevelC(word);
        slot->picture = m_list->PictureFor(8, 2, slot->data);
        slot = &Slot(9)[0];
        slot->data = Class3LevelE(word);
        slot->picture = m_list->PictureFor(9, 0, slot->data);
        slot = &Slot(10)[0];
        slot->data = Class3LevelD(word);
        slot->picture = m_list->PictureFor(10, 0, slot->data);
        break;
    case 4:
        for (const Bit &bit : bits) {
            slot = &Slot(bit.group)[0];
            if (bit.read(word) == 0) {
                slot->data = -1;
                slot->picture = -1;
            } else {
                slot->data = bit.level;
                slot->picture = m_list->PictureFor(bit.group, 0, bit.level);
            }
        }
        break;
    default:
        break;
    }
}

/* FUNCTION: HGSHELL 0x100a68af */
ShellPartFigure::ShellPartFigure(ShellDisplay *display, ShellPictureList *list, const ShellRect *rect,
                                 int background, int kind, ShellButton *ok, ShellButton *cancel)
    : m_ok(ok), m_cancel(cancel)
{
    m_rect = *rect;
    m_display = display;
    m_list = list;
    m_background = background;
    m_kind = kind;
}

/* FUNCTION: HGSHELL 0x100a6963: the figure's end (0x1008ce4b) */
ShellPartFigure::~ShellPartFigure() {}

/* FUNCTION: HGSHELL 0x100a697f: the figure (0x1008cfef), then OK and Cancel over it */
void ShellPartFigure::Draw()
{
    ShellSlotFigure::Draw();
    m_ok->Draw();
    m_cancel->Draw();
}

/* FUNCTION: HGSHELL 0x100a69c0: not hit where OK or Cancel is, else as any item (0x1000f409) */
int ShellPartFigure::HitTest(int x, int y)
{
    if (m_ok->HitTest(x, y) == 0 && m_cancel->HitTest(x, y) == 0)
        return ShellItem::HitTest(x, y);
    return 0;
}

/* ---------------------------------------------------------------- the actions */

/* An upgrade the list may offer: its record (gear.h), its picture in the list, its slot group and the picture for
 * each slot. */
struct UpgradeOffer {
    int level;
    int picture;
    int group;
    int count;
    int32_t pictures[3];
};

/* the text an offered upgrade's entry shows below its name, by popup */
typedef HgString (*UpgradeText)(const ShellUpgrade *upgrade);

static HgString BodyText(const ShellUpgrade *u)
{
    return Shell_EditorUpgradeText0(u->weight, u->maxLoad, u->structure, u->strength);     /* 0x101719f9 */
}

static HgString SystemText(const ShellUpgrade *u)
{
    return Shell_EditorUpgradeText4(u->weight, u->stealth, u->sensors);                    /* 0x10172732 */
}

static HgString Class2Text(const ShellUpgrade *u)
{
    return Shell_EditorUpgradeText2(u->weight, u->maxLoad, u->structure, u->strength);     /* 0x10171e10 */
}

static HgString Class3Text(const ShellUpgrade *u)
{
    return Shell_EditorUpgradeText3(u->weight, u->maxLoad, u->structure, u->maxSpeed, u->speed); /* 0x10172227 */
}

/* 0x10254f90: "\n" (made at start) */
static const HgString g_textUpgradeNewLine('\n');

/*
 * The fills' common steps (1.2 repeats them for each upgrade, in the order of the offers): the list emptied, then each
 * upgrade the records offer (+0x64) at the chosen pilot's combat priority (0x1011238e with 0; at least the upgrade's,
 * 0x101ef3a0) added: its long name through the text table (0x1018c0e5), "\n" and its numbers, its picture, slot group
 * and slot pictures. Nothing without a chosen pilot (1.2 read through null).
 */
static void FillUpgrades(HGApp *app, ShellPictureList *list, const UpgradeOffer *offers, int count, UpgradeText text)
{
    ShellPilot *pilot = app->Pilot();
    int priority;

    if (pilot == nullptr)
        return;
    priority = pilot->CombatPriority(0);
    list->Clear();
    for (int i = 0; i < count; i++) {
        const ShellUpgrade *upgrade = &g_shellUpgrades[offers[i].level];
        HgString entry;

        if (upgrade->offered == 0 || priority < upgrade->priority)
            continue;
        entry = HgString(Text_Lookup(g_shellText, upgrade->longName), g_shellLanguage) + g_textUpgradeNewLine +
                text(upgrade);
        list->AddEntry(offers[i].picture, offers[i].level, &entry, offers[i].group, offers[i].count,
                       offers[i].pictures);
    }
}

/* FUNCTION: HGSHELL 0x100f4da0 */
FillBodyUpgradesAction::FillBodyUpgradesAction(HGApp *app, ShellPictureList *list) : m_app(app), m_list(list) {}

/* FUNCTION: HGSHELL 0x100f4def: the body popup's offers (B52UNDER's pictures 0x45d .. 0x46c) */
void FillBodyUpgradesAction::Run()
{
    static const UpgradeOffer offers[8] = {
        {0xb, 0x45d, 2, 1, {0x465}}, {0xd, 0x45e, 2, 1, {0x466}}, {0xa, 0x45f, 1, 1, {0x467}},
        {9, 0x460, 1, 1, {0x468}}, {6, 0x463, 3, 1, {0x46b}}, {7, 0x461, 3, 1, {0x469}},
        {8, 0x462, 3, 1, {0x46a}}, {0x33, 0x464, 4, 1, {0x46c}},
    };

    if (m_enabled != 0)
        FillUpgrades(m_app, m_list, offers, 8, BodyText);
}

/* FUNCTION: HGSHELL 0x100f5c11 */
FillSystemUpgradesAction::FillSystemUpgradesAction(HGApp *app, ShellPictureList *list) : m_app(app), m_list(list) {}

/* FUNCTION: HGSHELL 0x100f5c60: the system popup's offers (B55UNDER's pictures 0x4c3 .. 0x4d9) */
void FillSystemUpgradesAction::Run()
{
    static const UpgradeOffer offers[11] = {
        {0x22, 0x4c3, 0xb, 1, {0x4cf}}, {0x23, 0x4c4, 0xc, 1, {0x4d0}}, {0x24, 0x4cd, 0xe, 1, {0x4d9}},
        {0x25, 0x4cb, 0xd, 1, {0x4d7}}, {0x26, 0x4c5, 0x10, 1, {0x4d1}}, {0x27, 0x4c9, 0x12, 1, {0x4d5}},
        {0x28, 0x4c6, 0x11, 1, {0x4d2}}, {0x29, 0x4ca, 0x15, 1, {0x4d6}}, {0x2a, 0x4c8, 0x14, 1, {0x4d4}},
        {0x2b, 0x4c7, 0x13, 1, {0x4d3}}, {0x2c, 0x4cc, 0x16, 1, {0x4d8}},
    };

    if (m_enabled != 0)
        FillUpgrades(m_app, m_list, offers, 11, SystemText);
}

/* FUNCTION: HGSHELL 0x100f6ee8 */
FillClass2UpgradesAction::FillClass2UpgradesAction(HGApp *app, ShellPictureList *list) : m_app(app), m_list(list) {}

/* FUNCTION: HGSHELL 0x100f6f37: the class 2 popup's offers (B53UNDER's pictures 0x489 .. 0x4a6) */
void FillClass2UpgradesAction::Run()
{
    static const UpgradeOffer offers[10] = {
        {0xe, 0x489, 5, 3, {0x493, 0x498, 0x49d}}, {0xf, 0x48a, 5, 3, {0x494, 0x499, 0x49e}},
        {0x10, 0x48b, 5, 3, {0x495, 0x49a, 0x49f}}, {0x11, 0x48c, 5, 3, {0x496, 0x49b, 0x4a0}},
        {0x12, 0x48d, 5, 3, {0x497, 0x49c, 0x4a1}}, {0x13, 0x490, 7, 1, {0x4a4}}, {0x14, 0x491, 7, 1, {0x4a5}},
        {0x15, 0x492, 7, 1, {0x4a6}}, {0x16, 0x48e, 6, 1, {0x4a2}}, {0x17, 0x48f, 6, 1, {0x4a3}},
    };

    if (m_enabled != 0)
        FillUpgrades(m_app, m_list, offers, 10, Class2Text);
}

/* FUNCTION: HGSHELL 0x100f80ef */
FillClass3UpgradesAction::FillClass3UpgradesAction(HGApp *app, ShellPictureList *list) : m_app(app), m_list(list) {}

/* FUNCTION: HGSHELL 0x100f813e: the class 3 popup's offers (B56UNDER's pictures 0x4f7 .. 0x512) */
void FillClass3UpgradesAction::Run()
{
    static const UpgradeOffer offers[9] = {
        {0x18, 0x4f7, 8, 3, {0x50a, 0x505, 0x500}}, {0x19, 0x4f8, 8, 3, {0x50b, 0x506, 0x501}},
        {0x1a, 0x4f9, 8, 3, {0x50c, 0x507, 0x502}}, {0x1b, 0x4fa, 8, 3, {0x50d, 0x508, 0x503}},
        {0x1c, 0x4fb, 8, 3, {0x50e, 0x509, 0x504}}, {0x1d, 0x4fe, 0xa, 1, {0x511}}, {0x1e, 0x4ff, 0xa, 1, {0x512}},
        {0x20, 0x4fc, 9, 1, {0x50f}}, {0x21, 0x4fd, 9, 1, {0x510}},
    };

    if (m_enabled != 0)
        FillUpgrades(m_app, m_list, offers, 9, Class3Text);
}

/* FUNCTION: HGSHELL 0x100f91d4 */
FigureWordValueAction::FigureWordValueAction(HGApp *app, ShellSlotFigure *figure, int value)
    : m_app(app), m_figure(figure), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100f922c */
void FigureWordValueAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_value, (int)m_figure->Word());
}

/* FUNCTION: HGSHELL 0x100f927d */
SetFigureWordAction::SetFigureWordAction(HGApp *app, ShellSlotFigure *figure, int value)
    : m_app(app), m_figure(figure), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100f92d5 (not drawn) */
void SetFigureWordAction::Run()
{
    if (m_enabled != 0)
        m_figure->SetWord((uint32_t)m_app->Value(m_value));
}

/* an entry of the list of what a part has: the record's short name and its level index */
static void AddHas(ShellLineList *list, const char *name, int level)
{
    list->AddItem(new HgString(name, g_shellLanguage), new int(level));
}

/* the word each show action last listed (0x102553b0 body, 0x102553b4 system, 0x102553b8 class 2, 0x102553bc
   class 3) */
static uint32_t g_shownBodyWord;
static uint32_t g_shownSystemWord;
static uint32_t g_shownClass2Word;
static uint32_t g_shownClass3Word;

/* FUNCTION: HGSHELL 0x100f9326 */
ShowBodyUpgradesAction::ShowBodyUpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force)
    : m_figure(figure), m_list(list), m_force(force)
{
}

/* FUNCTION: HGSHELL 0x100f937e: the skeleton, electronics and hydraulics, and the jump jets when it has them */
void ShowBodyUpgradesAction::Run()
{
    uint32_t word;
    int level;

    if (m_enabled == 0)
        return;
    word = m_figure->Word();
    if (m_force == 0 && word == g_shownBodyWord)
        return;
    g_shownBodyWord = word;
    m_list->Clear();
    level = BodyLevelA(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = BodyLevelB(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = BodyLevelC(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    if (BodyFlag(word) != 0)
        AddHas(m_list, "Jump Jets", 0x33);
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100f96c7 */
ShowSystemUpgradesAction::ShowSystemUpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force)
    : m_figure(figure), m_list(list), m_force(force)
{
}

/* FUNCTION: HGSHELL 0x100f971f: each system the word has, in its bits' order */
void ShowSystemUpgradesAction::Run()
{
    uint32_t word;

    if (m_enabled == 0)
        return;
    word = m_figure->Word();
    if (m_force == 0 && word == g_shownSystemWord)
        return;
    g_shownSystemWord = word;
    m_list->Clear();
    if (SystemBit0(word) != 0)
        AddHas(m_list, "Infrared", 0x22);
    if (SystemBit1(word) != 0)
        AddHas(m_list, "Low-light", 0x23);
    if (SystemBit2(word) != 0)
        AddHas(m_list, "Adv. Radar", 0x24);
    if (SystemBit3(word) != 0)
        AddHas(m_list, "Seismic Sensor", 0x25);
    if (SystemBit4(word) != 0)
        AddHas(m_list, "Autopilot", 0x26);
    if (SystemBit5(word) != 0)
        AddHas(m_list, "Fire-Control", 0x27);
    if (SystemBit6(word) != 0)
        AddHas(m_list, "Backup Sensors", 0x28);
    if (SystemBit7(word) != 0)
        AddHas(m_list, "Satellite", 0x29);
    if (SystemBit9(word) != 0)
        AddHas(m_list, "Stealth", 0x2a);
    if (SystemBit10(word) != 0)
        AddHas(m_list, "Adv. Sensors", 0x2b);
    if (SystemBit11(word) != 0)
        AddHas(m_list, "Medical", 0x2c);
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100fa086 */
ShowClass2UpgradesAction::ShowClass2UpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force)
    : m_figure(figure), m_list(list), m_force(force)
{
}

/* FUNCTION: HGSHELL 0x100fa0de: the three actuators, the hydraulics and the supports */
void ShowClass2UpgradesAction::Run()
{
    uint32_t word;
    int level;

    if (m_enabled == 0)
        return;
    word = m_figure->Word();
    if (m_force == 0 && word == g_shownClass2Word)
        return;
    g_shownClass2Word = word;
    m_list->Clear();
    level = Class2LevelA(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class2LevelB(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class2LevelC(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class2LevelD(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class2LevelE(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100fa4fb */
ShowClass3UpgradesAction::ShowClass3UpgradesAction(ShellSlotFigure *figure, ShellLineList *list, int force)
    : m_figure(figure), m_list(list), m_force(force)
{
}

/* FUNCTION: HGSHELL 0x100fa553: the three actuators, the supports and the hydraulics */
void ShowClass3UpgradesAction::Run()
{
    uint32_t word;
    int level;

    if (m_enabled == 0)
        return;
    word = m_figure->Word();
    if (m_force == 0 && word == g_shownClass3Word)
        return;
    g_shownClass3Word = word;
    m_list->Clear();
    level = Class3LevelA(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class3LevelB(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class3LevelC(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class3LevelD(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    level = Class3LevelE(word);
    AddHas(m_list, g_shellUpgrades[level].name, level);
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100fa970 */
RemoveBodyUpgradeAction::RemoveBodyUpgradeAction(ShellSlotFigure *figure, ShellLineList *list)
    : m_figure(figure), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fa9bf: by the chosen upgrade: a skeleton back to Carbon (6), electronics to Exposed (10),
 * hydraulics to Standard (0xb), jump jets taken off; the word set and the figure drawn */
void RemoveBodyUpgradeAction::Run()
{
    uint32_t word;

    if (m_enabled == 0 || m_list->Selected() == -1)
        return;
    word = m_figure->Word();
    switch (*m_list->SelectedData()) {
    case 6:
    case 7:
    case 8:
        word = Part_BodyWord(6, BodyLevelB(word), BodyLevelC(word), BodyFlag(word));
        break;
    case 9:
    case 10:
        word = Part_BodyWord(BodyLevelA(word), 10, BodyLevelC(word), BodyFlag(word));
        break;
    case 0xb:
    case 0xc:
    case 0xd:
        word = Part_BodyWord(BodyLevelA(word), BodyLevelB(word), 0xb, BodyFlag(word));
        break;
    case 0x33:
        word = Part_BodyWord(BodyLevelA(word), BodyLevelB(word), BodyLevelC(word), 0);
        break;
    default:
        break;
    }
    m_figure->SetWord(word);
    m_figure->Draw();
}

/* FUNCTION: HGSHELL 0x100fab90 */
RemoveSystemUpgradeAction::RemoveSystemUpgradeAction(ShellSlotFigure *figure, ShellLineList *list)
    : m_figure(figure), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fabdf: the chosen system's bit cleared; the word set and the figure drawn */
void RemoveSystemUpgradeAction::Run()
{
    uint32_t word;
    int bits[11];

    if (m_enabled == 0 || m_list->Selected() == -1)
        return;
    word = m_figure->Word();
    {
        int level = *m_list->SelectedData();

        bits[0] = SystemBit0(word);
        bits[1] = SystemBit1(word);
        bits[2] = SystemBit2(word);
        bits[3] = SystemBit3(word);
        bits[4] = SystemBit4(word);
        bits[5] = SystemBit5(word);
        bits[6] = SystemBit6(word);
        bits[7] = SystemBit7(word);
        bits[8] = SystemBit9(word);
        bits[9] = SystemBit10(word);
        bits[10] = SystemBit11(word);
        if (level >= 0x22 && level <= 0x2c) {
            bits[level - 0x22] = 0;
            word = Part_SystemWord(bits[0], bits[1], bits[2], bits[3], bits[4], bits[5], bits[6], bits[7], bits[8],
                                   bits[9], bits[10]);
        }
    }
    m_figure->SetWord(word);
    m_figure->Draw();
}

/* FUNCTION: HGSHELL 0x100fafd1 */
RemoveClass3UpgradeAction::RemoveClass3UpgradeAction(ShellSlotFigure *figure, ShellLineList *list)
    : m_figure(figure), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fb020: the chosen actuator (by its place in the list: the first three) back to Light
 * (0x18), the supports to Light (0x1d), the hydraulics to Standard (0x20); the word set and the figure drawn */
void RemoveClass3UpgradeAction::Run()
{
    uint32_t word;
    int selected = m_enabled != 0 ? m_list->Selected() : -1;

    if (selected == -1)
        return;
    word = m_figure->Word();
    switch (*m_list->SelectedData()) {
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
        if (selected == 0)
            word = Part_ClassWord3(0x18, Class3LevelB(word), Class3LevelC(word), Class3LevelD(word),
                                   Class3LevelE(word));
        else if (selected == 1)
            word = Part_ClassWord3(Class3LevelA(word), 0x18, Class3LevelC(word), Class3LevelD(word),
                                   Class3LevelE(word));
        else if (selected == 2)
            word = Part_ClassWord3(Class3LevelA(word), Class3LevelB(word), 0x18, Class3LevelD(word),
                                   Class3LevelE(word));
        break;
    case 0x1d:
    case 0x1e:
    case 0x1f:
        word = Part_ClassWord3(Class3LevelA(word), Class3LevelB(word), Class3LevelC(word), 0x1d,
                               Class3LevelE(word));
        break;
    case 0x20:
    case 0x21:
        word = Part_ClassWord3(Class3LevelA(word), Class3LevelB(word), Class3LevelC(word), Class3LevelD(word),
                               0x20);
        break;
    default:
        break;
    }
    m_figure->SetWord(word);
    m_figure->Draw();
}

/* FUNCTION: HGSHELL 0x100fb268 */
RemoveClass2UpgradeAction::RemoveClass2UpgradeAction(ShellSlotFigure *figure, ShellLineList *list)
    : m_figure(figure), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fb2b7: the chosen actuator (by its place in the list: the first three) back to Light (0xe),
 * the supports to Light (0x13), the hydraulics to Standard (0x16); the word set and the figure drawn */
void RemoveClass2UpgradeAction::Run()
{
    uint32_t word;
    int selected = m_enabled != 0 ? m_list->Selected() : -1;

    if (selected == -1)
        return;
    word = m_figure->Word();
    switch (*m_list->SelectedData()) {
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
        if (selected == 0)
            word = Part_ClassWord2(0xe, Class2LevelB(word), Class2LevelC(word), Class2LevelD(word),
                                   Class2LevelE(word));
        else if (selected == 1)
            word = Part_ClassWord2(Class2LevelA(word), 0xe, Class2LevelC(word), Class2LevelD(word),
                                   Class2LevelE(word));
        else if (selected == 2)
            word = Part_ClassWord2(Class2LevelA(word), Class2LevelB(word), 0xe, Class2LevelD(word),
                                   Class2LevelE(word));
        break;
    case 0x13:
    case 0x14:
    case 0x15:
        word = Part_ClassWord2(Class2LevelA(word), Class2LevelB(word), Class2LevelC(word), Class2LevelD(word),
                               0x13);
        break;
    case 0x16:
    case 0x17:
        word = Part_ClassWord2(Class2LevelA(word), Class2LevelB(word), Class2LevelC(word), 0x16,
                               Class2LevelE(word));
        break;
    default:
        break;
    }
    m_figure->SetWord(word);
    m_figure->Draw();
}

/* ---------------------------------------------------------------- the popups */

/* A part popup's items and bindings, as each of the four builders makes them (1.2 repeats the code): the upgrade
 * list (item 0), the list of what the part has (1), the figure (3) under its proxy (2: a drop shows what the part
 * has), OK (4: the figure's word to value 6, close), Cancel (5: close), the remove button (6: the chosen upgrade
 * taken off, what the part has shown); the screen's bindings: Up / Down scroll the upgrade list, and on entering the
 * list is filled, the figure set from value 6 and what the part has shown. */
struct PartPopupSpec {
    int background;              /* its background (the B5xUNDER resource) */
    int list;                    /* the upgrade list's first picture (background; +1 .. +3 up, +4 .. +6 down) */
    int inner;                   /* its rectangles' resources: entries, picture column, text column */
    int has;                     /* the list of what the part has (its background; +1 its entries' rectangle) */
    int ok;                      /* OK's first picture (+1 .. +3; its rectangle +1), then Cancel's and remove's */
    int cancel;
    int remove;
    int figure;                  /* the figure's background (+1 its rectangle) */
    int listKind;                /* the upgrade list's kind (+0xe9, not read) */
    int figureKind;
};

/* the four builders' common code; the slots and the actions are each builder's */
static ItemScreen *BuildPartPopup(HGApp *app, ShellDisplay *display, const PartPopupSpec *spec,
                                  ShellPictureList **listOut, ShellLineList **hasOut, ShellPartFigure **figureOut,
                                  ShellProxyItem **proxyOut, ShellButton **okOut, ShellButton **cancelOut,
                                  ShellButton **removeOut)
{
    ItemScreen *screen = new ItemScreen(app, spec->background, -1, 7, 5);
    ShellRect none = {0, 0, 0, 0};      /* 0x10003a20 (see the top for 0x34, 0x35 and 0x38) */
    ShellRect rect, inner, pictures, texts, up, down;
    ShellPictureList *list;
    ShellLineList *has;
    ShellButton *ok;
    ShellButton *cancel;
    ShellPartFigure *figure;

    rect = Shell_PictureRect(spec->list);
    inner = Shell_PictureRect(spec->inner);
    pictures = Shell_PictureRect(spec->inner + 1);
    texts = Shell_PictureRect(spec->inner + 2);
    up = Shell_PictureRect(spec->list + 1);
    down = Shell_PictureRect(spec->list + 4);
    list = new ShellPictureList(display, spec->list, spec->list, spec->list + 1, spec->list + 2, spec->list + 3, -1,
                                -1, -1, spec->list + 4, spec->list + 5, spec->list + 6, &rect, &inner, &pictures,
                                &texts, &up, &none, &down, 0, 9, 0xfe, spec->listKind);
    screen->SetItem(0, list);

    rect = Shell_PictureRect(spec->has);
    inner = Shell_PictureRect(spec->has + 1);
    has = new ShellLineList(display, spec->has, spec->has, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner, &none,
                            &none, &none, 0, 9, 0xfe, 7);
    screen->SetItem(1, has);

    rect = Shell_PictureRect(spec->ok + 1);
    ok = new ShellButton(2, &rect, display, spec->ok, spec->ok + 1, spec->ok + 2, spec->ok + 3, 1);
    rect = Shell_PictureRect(spec->cancel + 1);
    cancel = new ShellButton(1, &rect, display, spec->cancel, spec->cancel + 1, spec->cancel + 2, spec->cancel + 3,
                             1);
    rect = Shell_PictureRect(spec->figure + 1);
    figure = new ShellPartFigure(display, list, &rect, spec->figure, spec->figureKind, ok, cancel);

    *listOut = list;
    *hasOut = has;
    *figureOut = figure;
    *proxyOut = new ShellProxyItem(figure, 1, &rect, 0);
    *okOut = ok;
    *cancelOut = cancel;
    rect = Shell_PictureRect(spec->remove + 1);
    *removeOut = new ShellButton(2, &rect, display, spec->remove, spec->remove + 1, spec->remove + 2,
                                 spec->remove + 3, 1);
    return screen;
}

/* the items set and the bindings made in 1.2's order, with the builder's three actions */
static void FinishPartPopup(HGApp *app, ItemScreen *screen, ShellPictureList *list, ShellPartFigure *figure,
                            ShellProxyItem *proxy, ShellButton *ok, ShellButton *cancel, ShellButton *remove,
                            ShellAction *shownOnDrop, ShellAction *removeAction, ShellAction *shownOnRemove,
                            ShellAction *fill, ShellAction *shownOnEnter)
{
    proxy->SetBinding(0, 0x12, shownOnDrop, 0);
    screen->SetItem(2, proxy);
    screen->SetItem(3, figure);
    ok->SetBinding(0, 8, new FigureWordValueAction(app, figure, 6), 0);
    ok->SetBinding(1, 8, new PopScreenAction(app), 0);
    screen->SetItem(4, ok);
    cancel->SetBinding(0, 8, new PopScreenAction(app), 0);
    screen->SetItem(5, cancel);
    remove->SetBinding(0, 8, removeAction, 0);
    remove->SetBinding(1, 8, shownOnRemove, 0);
    screen->SetItem(6, remove);
    screen->SetBinding(0, 0x13, new ScrollListAction(list, 1), 0x26);
    screen->SetBinding(1, 0x13, new ScrollListAction(list, 0), 0x28);
    screen->SetBinding(2, 0, fill, 0);
    screen->SetBinding(3, 0, new SetFigureWordAction(app, figure, 6), 0);
    screen->SetBinding(4, 0, shownOnEnter, 0);
}

/*
 * FUNCTION: HGSHELL 0x1015ef8b: popup 0x34, a body part (B52UNDER res 0x441, no sound loop change: -1, 7 items, 5
 * bindings): the upgrade list 0x450 (entries 0x457, pictures 0x458, texts 0x459), what the part has 0x44e, OK 0x442,
 * Cancel 0x446, remove 0x44a, the figure 0x45a (kind 0) with one slot (0x45c) in groups 3, 1, 2 and 4.
 */
void HGApp::BuildBodyPopup()
{
    static const PartPopupSpec spec = {0x441, 0x450, 0x457, 0x44e, 0x442, 0x446, 0x44a, 0x45a, 0, 0};
    ShellPictureList *list;
    ShellLineList *has;
    ShellPartFigure *figure;
    ShellProxyItem *proxy;
    ShellButton *ok, *cancel, *remove;
    ItemScreen *screen = BuildPartPopup(this, m_display, &spec, &list, &has, &figure, &proxy, &ok, &cancel, &remove);
    ShellRect slot = Shell_PictureRect(0x45c);
    const ShellRect *slots[1] = {&slot};

    m_screens[0x34] = screen;
    figure->SetSlots(3, 1, slots);
    figure->SetSlots(1, 1, slots);
    figure->SetSlots(2, 1, slots);
    figure->SetSlots(4, 1, slots);
    FinishPartPopup(this, screen, list, figure, proxy, ok, cancel, remove, new ShowBodyUpgradesAction(figure, has, 0),
                    new RemoveBodyUpgradeAction(figure, has), new ShowBodyUpgradesAction(figure, has, 0),
                    new FillBodyUpgradesAction(this, list), new ShowBodyUpgradesAction(figure, has, 1));
}

/*
 * FUNCTION: HGSHELL 0x1015f97f: popup 0x37, a system (B55UNDER res 0x4a7, -1, 7 items, 5 bindings): the upgrade list
 * 0x4b6 (0x4bd, 0x4be, 0x4bf), what the part has 0x4b4, OK 0x4a8, Cancel 0x4ac, remove 0x4b0, the figure 0x4c0
 * (kind 4) with one slot (0x4c2) in groups 0xb .. 0xe and 0x10 .. 0x16.
 */
void HGApp::BuildSystemPopup()
{
    static const PartPopupSpec spec = {0x4a7, 0x4b6, 0x4bd, 0x4b4, 0x4a8, 0x4ac, 0x4b0, 0x4c0, 2, 4};
    static const int groups[11] = {0xb, 0xc, 0xd, 0xe, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16};
    ShellPictureList *list;
    ShellLineList *has;
    ShellPartFigure *figure;
    ShellProxyItem *proxy;
    ShellButton *ok, *cancel, *remove;
    ItemScreen *screen = BuildPartPopup(this, m_display, &spec, &list, &has, &figure, &proxy, &ok, &cancel, &remove);
    ShellRect slot = Shell_PictureRect(0x4c2);
    const ShellRect *slots[1] = {&slot};

    m_screens[0x37] = screen;
    for (int group : groups)
        figure->SetSlots(group, 1, slots);
    FinishPartPopup(this, screen, list, figure, proxy, ok, cancel, remove,
                    new ShowSystemUpgradesAction(figure, has, 0), new RemoveSystemUpgradeAction(figure, has),
                    new ShowSystemUpgradesAction(figure, has, 0), new FillSystemUpgradesAction(this, list),
                    new ShowSystemUpgradesAction(figure, has, 1));
}

/*
 * FUNCTION: HGSHELL 0x1016041a: popup 0x35, a class 2 part (B53UNDER res 0x46d, -1, 7 items, 5 bindings): the
 * upgrade list 0x47c (0x483, 0x484, 0x485), what the part has 0x47a, OK 0x46e, Cancel 0x472, remove 0x476, the
 * figure 0x486 (kind 2) with three slots in group 5 and one in groups 6 and 7 (rectangles in the figure).
 */
void HGApp::BuildClass2Popup()
{
    static const PartPopupSpec spec = {0x46d, 0x47c, 0x483, 0x47a, 0x46e, 0x472, 0x476, 0x486, 4, 2};
    ShellPictureList *list;
    ShellLineList *has;
    ShellPartFigure *figure;
    ShellProxyItem *proxy;
    ShellButton *ok, *cancel, *remove;
    ItemScreen *screen = BuildPartPopup(this, m_display, &spec, &list, &has, &figure, &proxy, &ok, &cancel, &remove);
    ShellRect whole = {0x41, 0x38, 0xb4, 0x13b};
    ShellRect first = {0x48, 0x38, 0xb4, 0x88};
    ShellRect second = {0x41, 0x89, 0xb4, 0xd5};
    ShellRect third = {0x41, 0xd6, 0xa9, 0x13b};
    const ShellRect *three[3] = {&first, &second, &third};
    const ShellRect *one[1] = {&whole};

    m_screens[0x35] = screen;
    figure->SetSlots(5, 3, three);
    figure->SetSlots(6, 1, one);
    figure->SetSlots(7, 1, one);
    FinishPartPopup(this, screen, list, figure, proxy, ok, cancel, remove,
                    new ShowClass2UpgradesAction(figure, has, 0), new RemoveClass2UpgradeAction(figure, has),
                    new ShowClass2UpgradesAction(figure, has, 0), new FillClass2UpgradesAction(this, list),
                    new ShowClass2UpgradesAction(figure, has, 1));
}

/*
 * FUNCTION: HGSHELL 0x10160ee4: popup 0x38, a class 3 part (B56UNDER res 0x4db, -1, 7 items, 5 bindings): the
 * upgrade list 0x4ea (0x4f1, 0x4f2, 0x4f3), what the part has 0x4e8, OK 0x4dc, Cancel 0x4e0, remove 0x4e4, the
 * figure 0x4f4 (kind 3) with three slots in group 8 and one in groups 9 and 10 (rectangles in the figure).
 */
void HGApp::BuildClass3Popup()
{
    static const PartPopupSpec spec = {0x4db, 0x4ea, 0x4f1, 0x4e8, 0x4dc, 0x4e0, 0x4e4, 0x4f4, 3, 3};
    ShellPictureList *list;
    ShellLineList *has;
    ShellPartFigure *figure;
    ShellProxyItem *proxy;
    ShellButton *ok, *cancel, *remove;
    ItemScreen *screen = BuildPartPopup(this, m_display, &spec, &list, &has, &figure, &proxy, &ok, &cancel, &remove);
    ShellRect whole = {0x15, 0x2d, 0xe2, 0x137};
    ShellRect first = {0x30, 0x52, 0xd2, 0x9f};
    ShellRect second = {0x30, 0xa0, 0xde, 0xe7};
    ShellRect third = {0x1c, 0xe8, 0xae, 0x129};
    const ShellRect *three[3] = {&first, &second, &third};
    const ShellRect *one[1] = {&whole};

    m_screens[0x38] = screen;
    figure->SetSlots(8, 3, three);
    figure->SetSlots(9, 1, one);
    figure->SetSlots(10, 1, one);
    FinishPartPopup(this, screen, list, figure, proxy, ok, cancel, remove,
                    new ShowClass3UpgradesAction(figure, has, 0), new RemoveClass3UpgradeAction(figure, has),
                    new ShowClass3UpgradesAction(figure, has, 0), new FillClass3UpgradesAction(this, list),
                    new ShowClass3UpgradesAction(figure, has, 1));
}
