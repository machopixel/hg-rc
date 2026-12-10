/*
 * The gear editor's items (editor_items.h), ported from HGSHELL 1.2. Deviations:
 *   - the editor's gear list returns 0 from Event where 1.2 returned an unset value (a character 8 / 9 / 10 / 13, a
 *     click that starts nothing); its constructor is the gear list's, so the pilot's priority starts at -1 (1.2 left
 *     it unset until the first fill, which sets it);
 *   - the parts list keeps the picture under the dragged model as 32-bit colours (1.2: 8-bit, size * size bytes)
 *     and draws the models through the shell's copy of the 3D library like the 3D view (view3d.cpp): the screen palette
 * is the library's palette meanwhile, and the polygons are put into the
 *     menu picture at 1.2's driver frame end (ShellEngine_RenderRefresh)
 *     inside the list (while dragging, the whole picture);
 *   - reads 1.2 made through null or past the end are skipped: a model without nodes, a page of -1 for the parts
 *     list's emptying, a dragged entry not drawn this time, a binding without action, a kept-picture rectangle
 *     outside the picture, a scroll bar's thumb with no entry to scroll to.
 */
#include <cstring>

#include "display.h"
#include "editor_items.h"
#include "engine.h"
#include "hgstring.h"
#include "model3d.h"
#include "shell.h"
#include "text.h"
#include "view3d.h"

#include "lib3d.h"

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

static int32_t Get32(const void *p)
{
    int32_t value;

    memcpy(&value, p, 4);
    return value;
}

static void Put32(void *p, int32_t value)
{
    memcpy(p, &value, 4);
}

static uint32_t Bits(float value)
{
    uint32_t bits;

    memcpy(&bits, &value, 4);
    return bits;
}

/* ---------------------------------------------------------------- the editor's gear list */

/* FUNCTION: HGSHELL 0x100a041c: the gear list's fields (its base 0x1009a060), no name typed, an empty new file */
ShellEditorGearList::ShellEditorGearList(const ShellRect *rect, HGApp *app, int background, int backgroundHover,
                                         int left, int leftHover, int leftPressed, int right, int rightHover,
                                         int rightPressed, const ShellRect *textRect, const ShellRect *leftRect,
                                         const ShellRect *rightRect, int font, uint8_t color, int all)
    : ShellGearList(rect, app, background, backgroundHover, left, leftHover, leftPressed, right, rightHover,
                    rightPressed, textRect, leftRect, rightRect, font, color, all),
      m_cursor(0), m_editing(0)
{
    m_newFile = HgString();
}

/* FUNCTION: HGSHELL 0x100a068f: the strings, then the gear list's end (0x1009a28c) */
ShellEditorGearList::~ShellEditorGearList() {}

/* FUNCTION: HGSHELL 0x100a0725: the spinner's (0x1001256a), no name typed */
void ShellEditorGearList::Enter()
{
    ShellSpin::Enter();
    m_typed = HgString();
    m_cursor = 0;
    m_editing = 0;
}

/* FUNCTION: HGSHELL 0x100a07bc */
void ShellEditorGearList::StartNew()
{
    m_typed = HgString();
    m_newFile = HgString();
    m_cursor = 0;
    m_editing = 1;
}

/* FUNCTION: HGSHELL 0x100a06f8: the gear list's (0x1009a38b); without a gear a new name is started */
void ShellEditorGearList::Fill()
{
    ShellGearList::Fill();
    if (m_entries.Count() == 0)
        StartNew();
}

/* FUNCTION: HGSHELL 0x100a0888 */
void ShellEditorGearList::SetNewFile(const HgString &file)
{
    if (m_editing != 0)
        m_newFile = file;
}

/* FUNCTION: HGSHELL 0x100a08b3: the new file while a name is typed, else the gear list's (0x1009ab04) */
HgString ShellEditorGearList::File()
{
    if (m_editing != 0)
        return HgString(m_newFile);
    return ShellGearList::File();
}

/* FUNCTION: HGSHELL 0x100a090d: the typed name while a name is typed, else the gear list's (0x1009ab6c) */
HgString ShellEditorGearList::Name()
{
    if (m_editing != 0)
        return HgString(m_typed);
    return ShellGearList::Name();
}

/*
 * FUNCTION: HGSHELL 0x100a0967: a click on an arrow goes back to the list's gears (the spinner's step, 0x10012ab6);
 * a click on the text starts a new name. A typed character (not 8, 9, 10, 13) starts one too and goes in at the
 * cursor while the name has fewer than 14 bytes. Every key is taken: Left / Right move the cursor, Backspace and
 * Delete take out the character before / at it (or start a new name); the list is drawn after each. Other events are
 * the spinner's.
 */
int ShellEditorGearList::Event(ShellEvent *event)
{
    int handled = 0;    /* 1.2: unset where nothing sets it (see the top) */

    if (event->type == 8) {
        int x = (int)((uint32_t)event->data & 0xffff);
        int y = (int)((uint32_t)event->data >> 16);

        HitPart(x, y);
        if (m_part == 1 || m_part == 2) {
            m_cursor = 0;
            m_editing = 0;
            handled = ShellSpin::Event(event);
        } else if (m_part == 0 && m_editing == 0) {
            handled = 1;
            m_cursor = 0;
            m_editing = 1;
            m_typed = HgString();
            Draw();
        }
    } else if (event->type == 0x13) {
        switch ((uint8_t)event->data) {
        case 8:     /* Backspace */
            if (m_editing == 0) {
                m_cursor = 0;
                m_typed = HgString();
                m_editing = 1;
            } else if (m_cursor > 0) {
                m_typed = m_typed.Left(m_cursor - 1) + m_typed.Right(m_typed.Length() - m_cursor);
                m_cursor--;
            }
            break;
        case 0x25:  /* Left */
            if (m_editing != 0 && m_cursor > 0)
                m_cursor--;
            break;
        case 0x27:  /* Right */
            if (m_editing != 0 && m_cursor < m_typed.Length())
                m_cursor++;
            break;
        case 0x2e:  /* Delete */
            if (m_editing == 0) {
                m_cursor = 0;
                m_typed = HgString();
                m_editing = 1;
            } else if (m_cursor < m_typed.Length()) {
                m_typed = m_typed.Left(m_cursor) + m_typed.Right(m_typed.Length() - m_cursor - 1);
            }
            break;
        default:
            break;
        }
        Draw();
        handled = 1;
    } else if (event->type == 0x14) {
        char c = (char)event->data;

        if (c != 8 && c != 10 && c != 9 && c != 13) {
            if (m_editing == 0) {
                m_cursor = 0;
                m_typed = HgString();
                m_editing = 1;
            }
            if (m_typed.Bytes() < 0xe) {
                m_typed = m_typed.Left(m_cursor) + HgString::Byte((uint8_t)c) +
                          m_typed.Right(m_typed.Length() - m_cursor);
                m_cursor++;
                Draw();
            }
            handled = 1;
        }
    } else {
        handled = ShellSpin::Event(event);
    }
    return handled;
}

/*
 * FUNCTION: HGSHELL 0x100a13bb: hidden, nothing; without a typed name the gear list's (0x1009b0ca); with one, the
 * background (its "under the pointer" picture over the text), the prefix, the typed name with "|" at the cursor and
 * the suffix centred in the text rectangle's height, and both arrows (pressed or under the pointer), enabled or not.
 */
void ShellEditorGearList::Draw()
{
    HgString text;

    if (m_hidden != 0)
        return;
    if (m_editing == 0) {
        ShellGearList::Draw();
        return;
    }
    m_display->DrawResource(m_part == 0 ? m_backgroundHover : m_background, &m_rect);
    {
        int height = m_display->FontHeight(m_font);
        int offset = (m_textRect.bottom - m_textRect.top - height) / 2;
        ShellRect place = {m_textRect.left, m_textRect.top + offset, m_textRect.right, m_textRect.bottom};

        m_display->SetTextColor(m_color);
        text = m_prefix + m_typed.Left(m_cursor) + HgString("|", g_shellLanguage) +
               m_typed.Right(m_typed.Length() - m_cursor) + m_suffix;   /* "|": 0x1021eb44 */
        m_display->DrawTextCentered(&text, &place, m_font);
        m_display->ResetTextColor();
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

/* ---------------------------------------------------------------- the number spinner */

/* FUNCTION: HGSHELL 0x1001116b: the pictures, the rectangles (moved by the item's corner), the numbers, nothing
 * under the pointer, enabled */
ShellNumberSpin::ShellNumberSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover,
                                 int down, int downHover, int downPressed, int fastDown, int fastDownHover,
                                 int fastDownPressed, int up, int upHover, int upPressed, int fastUp,
                                 int fastUpHover, int fastUpPressed, const ShellRect *textRect,
                                 const ShellRect *downRect, const ShellRect *upRect, const ShellRect *fastDownRect,
                                 const ShellRect *fastUpRect, int value, int minimum, int maximum, int step,
                                 int fastStep, const HgString &prefix, const HgString &suffix, int font,
                                 uint8_t color)
{
    m_rect = *rect;
    m_display = display;
    m_background = background;
    m_backgroundHover = backgroundHover;
    m_down = down;
    m_downHover = downHover;
    m_downPressed = downPressed;
    m_fastDown = fastDown;
    m_fastDownHover = fastDownHover;
    m_fastDownPressed = fastDownPressed;
    m_up = up;
    m_upHover = upHover;
    m_upPressed = upPressed;
    m_fastUp = fastUp;
    m_fastUpHover = fastUpHover;
    m_fastUpPressed = fastUpPressed;
    m_textRect = *textRect;
    m_downRect = *downRect;
    m_fastDownRect = *fastDownRect;
    m_upRect = *upRect;
    m_fastUpRect = *fastUpRect;
    m_value = value;
    m_minimum = minimum;
    m_maximum = maximum;
    m_step = step;
    m_fastStep = fastStep;
    m_prefix = prefix;
    m_suffix = suffix;
    m_font = font;
    m_color = color;
    m_part = 6;
    m_pressed = 0;
    m_enabled = 1;
    Offset(&m_textRect, m_rect.left, m_rect.top);
    Offset(&m_downRect, m_rect.left, m_rect.top);
    Offset(&m_fastDownRect, m_rect.left, m_rect.top);
    Offset(&m_upRect, m_rect.left, m_rect.top);
    Offset(&m_fastUpRect, m_rect.left, m_rect.top);
}

/*
 * FUNCTION: HGSHELL 0x10010f06: as 0x1001116b without the fast arrows (pictures -1). 1.2 left the fast arrows'
 * rectangles and the fast step unset: they are 0 here (the
 * rectangles are never read with the pictures -1, the step only by Page Up / Page Down, which now leave the number).
 */
ShellNumberSpin::ShellNumberSpin(const ShellRect *rect, ShellDisplay *display, int background, int backgroundHover,
                                 int down, int downHover, int downPressed, int up, int upHover, int upPressed,
                                 const ShellRect *textRect, const ShellRect *downRect, const ShellRect *upRect,
                                 int value, int minimum, int maximum, int step, const HgString &prefix,
                                 const HgString &suffix, int font, uint8_t color)
{
    m_rect = *rect;
    m_display = display;
    m_background = background;
    m_backgroundHover = backgroundHover;
    m_down = down;
    m_downHover = downHover;
    m_downPressed = downPressed;
    m_fastDown = -1;
    m_fastDownHover = -1;
    m_fastDownPressed = -1;
    m_up = up;
    m_upHover = upHover;
    m_upPressed = upPressed;
    m_fastUp = -1;
    m_fastUpHover = -1;
    m_fastUpPressed = -1;
    m_textRect = *textRect;
    m_downRect = *downRect;
    m_upRect = *upRect;
    m_fastDownRect = ShellRect{0, 0, 0, 0};     /* 1.2: unset (see above) */
    m_fastUpRect = ShellRect{0, 0, 0, 0};
    m_value = value;
    m_minimum = minimum;
    m_maximum = maximum;
    m_step = step;
    m_fastStep = 0;                             /* 1.2: unset (see above) */
    m_prefix = prefix;
    m_suffix = suffix;
    m_font = font;
    m_color = color;
    m_part = 6;
    m_pressed = 0;
    m_enabled = 1;
    Offset(&m_textRect, m_rect.left, m_rect.top);
    Offset(&m_downRect, m_rect.left, m_rect.top);
    Offset(&m_upRect, m_rect.left, m_rect.top);
}

/* FUNCTION: HGSHELL 0x1001145a */
ShellNumberSpin::~ShellNumberSpin() {}

/* FUNCTION: HGSHELL 0x100114c3 */
void ShellNumberSpin::Move(int dx, int dy)
{
    ShellItem::Move(dx, dy);
    Offset(&m_textRect, dx, dy);
    Offset(&m_downRect, dx, dy);
    Offset(&m_fastDownRect, dx, dy);
    Offset(&m_upRect, dx, dy);
    Offset(&m_fastUpRect, dx, dy);
}

/* FUNCTION: HGSHELL 0x1001173e: which part of the spinner (x, y) is on (m_part) */
void ShellNumberSpin::HitPart(int x, int y)
{
    if (!Inside(x, y, &m_rect))
        m_part = 6;
    else if (Inside(x, y, &m_downRect))
        m_part = 1;
    else if (m_fastDown != -1 && Inside(x, y, &m_fastDownRect))
        m_part = 2;
    else if (Inside(x, y, &m_upRect))
        m_part = 3;
    else if (m_fastUp != -1 && Inside(x, y, &m_fastUpRect))
        m_part = 4;
    else if (Inside(x, y, &m_textRect))
        m_part = 0;
    else
        m_part = 5;
}

/*
 * FUNCTION: HGSHELL 0x10011915: disabled, nothing. The pointer coming, moving or leaving: the part under it, drawn.
 * A click on an arrow steps the number (down to the minimum, up to the maximum) and is taken (any click is); the
 * button going up draws it unpressed. Page Up / Page Down step fast, Up / Down one step (taken).
 */
int ShellNumberSpin::Event(ShellEvent *event)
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
        Draw();
        break;
    case 8:
        HitPart(x, y);
        handled = 1;
        switch (m_part) {
        case 1:
            m_pressed = 1;
            m_value = Max(m_value - m_step, m_minimum);
            Draw();
            break;
        case 2:
            m_pressed = 1;
            m_value = Max(m_value - m_fastStep, m_minimum);
            Draw();
            break;
        case 3:
            m_pressed = 1;
            m_value = Min(m_value + m_step, m_maximum);
            Draw();
            break;
        case 4:
            m_pressed = 1;
            m_value = Min(m_value + m_fastStep, m_maximum);
            Draw();
            break;
        default:
            break;
        }
        break;
    case 9:
        m_pressed = 0;
        Draw();
        break;
    case 0x13:
        switch (event->data) {
        case 0x21:  /* Page Up */
            m_value = Min(m_value + m_fastStep, m_maximum);
            Draw();
            handled = 1;
            break;
        case 0x22:  /* Page Down */
            m_value = Max(m_value - m_fastStep, m_minimum);
            Draw();
            handled = 1;
            break;
        case 0x26:  /* Up */
            m_value = Min(m_value + m_step, m_maximum);
            Draw();
            handled = 1;
            break;
        case 0x28:  /* Down */
            m_value = Max(m_value - m_step, m_minimum);
            Draw();
            handled = 1;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return handled;
}

/*
 * FUNCTION: HGSHELL 0x10011d02: disabled, the background only. Enabled: the background (its "under the pointer"
 * picture over the text), prefix + number + suffix centred in the text rectangle's height, then the arrows, the one
 * under the pointer under the pointer or pressed. As in 1.2, the fast up arrow pressed draws its pressed picture in
 * the up arrow's rectangle (then covered by the up arrow) and its "under the pointer" one in its own.
 */
void ShellNumberSpin::Draw()
{
    HgString text;

    if (m_enabled == 0) {
        m_display->DrawResource(m_background, &m_rect);
        return;
    }
    m_display->DrawResource(m_part == 0 ? m_backgroundHover : m_background, &m_rect);
    {
        int height = m_display->FontHeight(m_font);
        int offset = (m_textRect.bottom - m_textRect.top - height) / 2;
        ShellRect place = {m_textRect.left, m_textRect.top + offset, m_textRect.right, m_textRect.bottom};

        m_display->SetTextColor(m_color);
        text = m_prefix + HgString::Number(m_value) + m_suffix;
        m_display->DrawTextCentered(&text, &place, m_font);
        m_display->ResetTextColor();
    }
    switch (m_part) {
    case 1:
        m_display->DrawResource(m_pressed != 0 ? m_downPressed : m_downHover, &m_downRect);
        if (m_fastDown != -1)
            m_display->DrawResource(m_fastDown, &m_fastDownRect);
        m_display->DrawResource(m_up, &m_upRect);
        if (m_fastUp != -1)
            m_display->DrawResource(m_fastUp, &m_fastUpRect);
        break;
    case 2:
        m_display->DrawResource(m_pressed != 0 ? m_fastDownPressed : m_fastDownHover, &m_fastDownRect);
        m_display->DrawResource(m_down, &m_downRect);
        m_display->DrawResource(m_up, &m_upRect);
        if (m_fastUp != -1)
            m_display->DrawResource(m_fastUp, &m_fastUpRect);
        break;
    case 3:
        m_display->DrawResource(m_pressed != 0 ? m_upPressed : m_upHover, &m_upRect);
        m_display->DrawResource(m_down, &m_downRect);
        if (m_fastDown != -1)
            m_display->DrawResource(m_fastDown, &m_fastDownRect);
        if (m_fastUp != -1)
            m_display->DrawResource(m_fastUp, &m_fastUpRect);
        break;
    case 4:
        if (m_pressed != 0)
            m_display->DrawResource(m_fastUpPressed, &m_upRect);    /* 1.2's rectangle (see above) */
        else
            m_display->DrawResource(m_fastUpHover, &m_fastUpRect);
        m_display->DrawResource(m_down, &m_downRect);
        if (m_fastDown != -1)
            m_display->DrawResource(m_fastDown, &m_fastDownRect);
        m_display->DrawResource(m_up, &m_upRect);
        break;
    default:
        m_display->DrawResource(m_down, &m_downRect);
        if (m_fastDown != -1)
            m_display->DrawResource(m_fastDown, &m_fastDownRect);
        m_display->DrawResource(m_up, &m_upRect);
        if (m_fastUp != -1)
            m_display->DrawResource(m_fastUp, &m_fastUpRect);
        break;
    }
}

/* ---------------------------------------------------------------- the list of wrapped texts */

/* FUNCTION: HGSHELL 0x1000c380 (the derived class sets the fields) */
ShellLineList::ShellLineList() : m_font(0), m_fontHeight(0), m_color(0), m_selectedColor(0) {}

/* FUNCTION: HGSHELL 0x1000c39f: the scrolling list's fields (0x10001970), the font and its height, the colour (for
 * the selected entry too) */
ShellLineList::ShellLineList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                             int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                             int downPressed, const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                             const ShellRect *barRect, const ShellRect *downRect, int hasBar, int font,
                             uint8_t color)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_font = font;
    m_fontHeight = m_display->FontHeight(m_font);
    m_color = color;
    m_selectedColor = color;
}

/* FUNCTION: HGSHELL 0x1000c47f: as 0x1000c39f with the selected entry's colour given */
ShellLineList::ShellLineList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                             int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                             int downPressed, const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                             const ShellRect *barRect, const ShellRect *downRect, int hasBar, int font,
                             uint8_t color, uint8_t selectedColor)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_font = font;
    m_fontHeight = m_display->FontHeight(m_font);
    m_color = color;
    m_selectedColor = selectedColor;
}

/* FUNCTION: HGSHELL 0x1000c55f: the pair list's end (0x100010bd); the entries are the owner's */
ShellLineList::~ShellLineList() {}

/* FUNCTION: HGSHELL 0x1000c62c: up, the entry before is selected; down, the one after (drawn when there is one) */
void ShellLineList::Scroll(int up)
{
    if (up != 0) {
        if (m_selected > 0) {
            Select(m_selected - 1);
            Draw();
        }
    } else if (m_selected < m_list.Count() - 1) {
        Select(m_selected + 1);
        Draw();
    }
}

/* FUNCTION: HGSHELL 0x1000c57b: the text's height wrapped in the entries' width */
int ShellLineList::EntryHeight(void *entry, int selected)
{
    (void)selected;
    return m_display->TextHeight(m_font, static_cast<HgString *>(static_cast<ShellListPair *>(entry)->item),
                                 m_inner.right - m_inner.left + 1);
}

/* FUNCTION: HGSHELL 0x1000c5bb: the text wrapped in the rectangle, in the selected colour when selected */
void ShellLineList::DrawEntry(void *entry, const ShellRect *rect, int selected)
{
    m_display->SetTextColor(selected != 0 ? m_selectedColor : m_color);
    m_display->DrawTextInRect(static_cast<HgString *>(static_cast<ShellListPair *>(entry)->item), rect, m_font);
    m_display->ResetTextColor();
}

/* ---------------------------------------------------------------- the text list of the gear's parts */

/* FUNCTION: HGSHELL 0x100cd05f: the scrolling list's fields (0x10001970), the fonts and colours */
ShellPartTextList::ShellPartTextList(ShellDisplay *display, int background, int backgroundHover, int up,
                                     int upHover, int upPressed, int thumb, int thumbHover, int thumbPressed,
                                     int down, int downHover, int downPressed, const ShellRect *rect,
                                     const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
                                     const ShellRect *downRect, int hasBar, int font, uint8_t color,
                                     uint8_t selectedColor, int selectedFont, uint8_t color0, uint8_t color1,
                                     uint8_t color2)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_font = font;
    m_fontHeight = m_display->FontHeight(m_font);
    m_color = color;
    m_selectedColor = selectedColor;
    m_selectedFont = selectedFont;
    m_colors[0] = color0;
    m_colors[1] = color1;
    m_colors[2] = color2;
}

/* FUNCTION: HGSHELL 0x100cd16f: the list of wrapped texts' end (0x1000c55f) */
ShellPartTextList::~ShellPartTextList() {}

/* FUNCTION: HGSHELL 0x100cd18b: the text's height wrapped in the entries' width, in the selected font when
 * selected */
int ShellPartTextList::EntryHeight(void *entry, int selected)
{
    return m_display->TextHeight(selected != 0 ? m_selectedFont : m_font,
                                 static_cast<HgString *>(static_cast<ShellListPair *>(entry)->item),
                                 m_inner.right - m_inner.left + 1);
}

/* FUNCTION: HGSHELL 0x100cd1fe: the text wrapped in the rectangle (the selected font when selected) in the colour of
 * its record's word's high half (0x1011b467) */
void ShellPartTextList::DrawEntry(void *entry, const ShellRect *rect, int selected)
{
    const ShellListPair *pair = static_cast<const ShellListPair *>(entry);
    int high = -1;      /* the port's: no record, the list's colour (1.2 read through null) */

    if (pair->data != nullptr)
        high = Get32(reinterpret_cast<const uint8_t *>(pair->data) + 0xe) >> 0x10;
    if (high >= 0 && high <= 2)
        m_display->SetTextColor(m_colors[high]);
    else
        m_display->SetTextColor(m_color);
    m_display->DrawTextInRect(static_cast<HgString *>(pair->item), rect, selected != 0 ? m_selectedFont : m_font);
    m_display->ResetTextColor();
}

/* ---------------------------------------------------------------- the paged list */

/* FUNCTION: HGSHELL 0x10003a80 (1.2 left the fields unset for the derived class's Setup) */
ShellPagedList::ShellPagedList()
    : m_display(nullptr), m_pages(0), m_page(0), m_lists(nullptr), m_inner{0, 0, 0, 0}, m_upRect{0, 0, 0, 0},
      m_downRect{0, 0, 0, 0}, m_barRect{0, 0, 0, 0}, m_barHeight(0), m_thumbHeight(0), m_selected(nullptr),
      m_part(0), m_pressed(0), m_total(nullptr), m_innerHeight(0), m_top(nullptr), m_background(-1),
      m_backgroundHover(-1), m_down(-1), m_downHover(-1), m_downPressed(-1), m_thumb(-1), m_thumbHover(-1),
      m_thumbPressed(-1), m_up(-1), m_upHover(-1), m_upPressed(-1), m_repeating(0)
{
}

/* FUNCTION: HGSHELL 0x10003a9f */
ShellPagedList::ShellPagedList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                               int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                               int downPressed, const ShellRect *rect, const ShellRect *inner,
                               const ShellRect *upRect, const ShellRect *barRect, const ShellRect *downRect,
                               int thumbHeight, int pages, int page)
    : ShellPagedList()
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, thumbHeight, pages, page);
}

/* FUNCTION: HGSHELL 0x10003c2a */
void ShellPagedList::Setup(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                           int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                           int downPressed, const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                           const ShellRect *barRect, const ShellRect *downRect, int thumbHeight, int pages, int page)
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
    m_thumbHeight = thumbHeight;
    m_part = 0;
    m_pressed = 0;
    m_repeating = 0;
    m_rect = *rect;
    Offset(&m_upRect, m_rect.left, m_rect.top);
    Offset(&m_downRect, m_rect.left, m_rect.top);
    if (m_thumbHeight != 0) {
        Offset(&m_barRect, m_rect.left, m_rect.top);
        m_barHeight = m_barRect.bottom - m_barRect.top + 1;
    }
    Offset(&m_inner, m_rect.left, m_rect.top);
    m_innerHeight = m_inner.bottom - m_inner.top + 1;
    m_pages = pages;
    m_page = page;
    m_lists = new ShellList[m_pages];
    m_top = new int[m_pages];
    m_total = new int[m_pages];
    m_selected = new int[m_pages];
    for (int i = 0; i < m_pages; i++) {
        m_top[i] = 0;
        m_total[i] = 0;
        m_selected[i] = -1;
    }
}

/* FUNCTION: HGSHELL 0x10003b45: the pages' numbers and lists freed (the entries are the derived class's) */
ShellPagedList::~ShellPagedList()
{
    delete[] m_top;
    delete[] m_total;
    delete[] m_selected;
    delete[] m_lists;
}

/* FUNCTION: HGSHELL 0x10005196 */
void ShellPagedList::Move(int dx, int dy)
{
    Offset(&m_upRect, dx, dy);
    Offset(&m_downRect, dx, dy);
    Offset(&m_barRect, dx, dy);
    Offset(&m_inner, dx, dy);
    ShellItem::Move(dx, dy);
}

/* FUNCTION: HGSHELL 0x100045d4: the page's nodes freed (its numbers kept, as in 1.2) */
void ShellPagedList::Clear(int page)
{
    ListOf(page)->Clear();
}

/* FUNCTION: HGSHELL 0x1000402c: after the page's last entry */
void ShellPagedList::Append(void *entry, int page)
{
    int p = PageOf(page);

    m_lists[p].Last();
    m_lists[p].InsertAfter(entry);
    m_total[p] += EntryHeight(entry, 0, p);
}

/* FUNCTION: HGSHELL 0x10004112: before the page's entry index (after the last one when there are fewer) */
void ShellPagedList::Insert(void *entry, int index, int page)
{
    int p = PageOf(page);
    int i = 0;

    m_lists[p].First();
    while (i < index && m_lists[p].Next() != 0)
        i++;
    m_lists[p].InsertBefore(entry);
    m_total[p] += EntryHeight(entry, 0, p);
    if (i < m_selected[p])
        m_selected[p]++;
}

/* FUNCTION: HGSHELL 0x10004612 */
void *ShellPagedList::EntryAt(int index, int page)
{
    ShellList *list = ListOf(page);
    int i = 0;

    if (index >= list->Count())
        return nullptr;
    list->First();
    while (i < index && list->Next() != 0)
        i++;
    return i == index ? list->Get() : nullptr;
}

/* FUNCTION: HGSHELL 0x1000473b */
int ShellPagedList::Count(int page)
{
    return ListOf(page)->Count();
}

/* FUNCTION: HGSHELL 0x10004779 */
int ShellPagedList::Selected(int page)
{
    return m_selected[PageOf(page)];
}

/* FUNCTION: HGSHELL 0x100047a9: 1.2 SetTimer(0x15, 200 ms) on the shell's window, the shell's own here */
void ShellPagedList::StartRepeat()
{
    if (m_repeating == 0) {
        Shell_SetTimer(0x15, 200);
        m_repeating = 1;
    }
}

/* FUNCTION: HGSHELL 0x100047e8 */
void ShellPagedList::StopRepeat()
{
    if (m_repeating != 0) {
        Shell_KillTimer(0x15);
        m_repeating = 0;
    }
}

/*
 * FUNCTION: HGSHELL 0x10005767: counted from the page's end up until the entries fill the area (each entry's
 * "selected" flag compared with a count that starts past the end, as in 1.2); 0 for an empty page
 */
int ShellPagedList::LastTop(int page)
{
    int p = PageOf(page);
    int height = 0;
    int i = 0;

    if (m_lists[p].Count() != 0) {
        m_lists[p].Last();
        i = m_lists[p].Count() + 1;
        do {
            height += EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
            i--;
        } while (height < m_innerHeight && m_lists[p].Prev() != 0);
    }
    return i;
}

/* FUNCTION: HGSHELL 0x10005917: the thumb's place in the bar from the first entry shown (1.2 divided by a last top
 * of 0, which a drawn thumb never has) */
int ShellPagedList::ThumbY(int page)
{
    int p = PageOf(page);
    int last = LastTop(p);

    if (last == 0)
        return m_barRect.top;
    return m_barRect.top + (((m_barHeight - m_thumbHeight) * ((m_top[p] << 8) / last)) >> 8);
}

/* FUNCTION: HGSHELL 0x100059b4: which part of the list (x, y) is on (m_part); the arrows and the bar whatever their
 * pictures */
void ShellPagedList::HitPart(int x, int y)
{
    if (!Inside(x, y, &m_rect))
        m_part = 0;
    else if (Inside(x, y, &m_upRect))
        m_part = 3;
    else if (Inside(x, y, &m_downRect))
        m_part = 4;
    else if (Inside(x, y, &m_barRect))
        m_part = 5;
    else if (Inside(x, y, &m_inner))
        m_part = 2;
    else
        m_part = 1;
}

/* FUNCTION: HGSHELL 0x100052a3: the shown page scrolled up or down by one entry when its entries overflow */
void ShellPagedList::Scroll(int up)
{
    int p = m_page;

    if (up == 0) {
        if (m_innerHeight < m_total[p] && m_top[p] < LastTop(p))
            m_top[p]++;
    } else if (m_innerHeight < m_total[p] && m_top[p] > 0) {
        m_top[p]--;
    }
}

/* FUNCTION: HGSHELL 0x1000537c: the selection set; when the page overflows, the first entry shown moved so that it
 * shows */
void ShellPagedList::Select(int index, int page)
{
    int p = PageOf(page);
    int height;

    m_selected[p] = index;
    if (m_total[p] <= m_innerHeight)
        return;
    if (m_selected[p] < m_top[p]) {
        m_top[p] = m_selected[p];
    } else if (m_selected[p] > m_top[p]) {
        do {
            int i;

            m_lists[p].First();
            for (i = 0; i < m_top[p]; i++)
                m_lists[p].Next();
            height = 0;
            while (i < m_lists[p].Count() && i <= m_selected[p] && height < m_innerHeight) {
                height += EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
                m_lists[p].Next();
                i++;
            }
            if (height > m_innerHeight)
                m_top[p]++;
        } while (height > m_innerHeight);
    }
}

/*
 * FUNCTION: HGSHELL 0x10004820: the repeat timer (0x15) on an arrow or the bar is a click there. The pointer coming,
 * moving (the pressed look dropped when it changes part) or leaving: drawn. A click on the entries selects the one
 * under it; on an arrow (while the page overflows) scrolls by one entry; on the bar by three, above or below the
 * thumb; the arrows and the bar start the repeat timer. The button going up stops it. Up / Down select the entry
 * before / after. Every pointer event is taken.
 */
int ShellPagedList::Event(ShellEvent *event)
{
    int handled = 0;
    int x = (int)((uint32_t)event->data & 0xffff);
    int y = (int)((uint32_t)event->data >> 16);
    int type = event->type;
    int p = m_page;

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
            if (m_lists[p].Count() != 0) {
                int i;
                int bottom;

                m_lists[p].First();
                for (i = 0; i < m_top[p]; i++)
                    m_lists[p].Next();
                bottom = m_inner.top + EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
                while (bottom < y && m_lists[p].AtLast() == 0) {
                    m_lists[p].Next();
                    i++;
                    bottom += EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
                }
                Select(i, -1);
                Draw();
            }
            break;
        case 3:
            if (m_innerHeight < m_total[p]) {
                if (m_top[p] > 0)
                    m_top[p]--;
                Draw();
            }
            StartRepeat();
            break;
        case 4:
            if (m_innerHeight < m_total[p]) {
                if (m_top[p] < LastTop(p))
                    m_top[p]++;
                Draw();
            }
            StartRepeat();
            break;
        case 5:
            if (m_thumbHeight != 0 && m_innerHeight < m_total[p]) {
                if (y < ThumbY(p)) {
                    m_top[p] = Max(0, m_top[p] - 3);
                    Draw();
                } else if (ThumbY(p) + m_thumbHeight < y) {
                    m_top[p] = Min(LastTop(p), m_top[p] + 3);
                    Draw();
                }
            }
            StartRepeat();
            break;
        default:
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
            if (m_selected[p] > 0) {
                Select(m_selected[p] - 1, -1);
                Draw();
            }
        } else if (event->data == 0x28) {
            handled = 1;
            if (m_selected[p] < m_lists[p].Count() - 1) {
                Select(m_selected[p] + 1, -1);
                Draw();
            }
        }
        break;
    default:
        break;
    }
    return handled;
}

/*
 * FUNCTION: HGSHELL 0x10004e2f: the background (its "under the pointer" picture with the pointer on the list); while
 * the page overflows the arrows and the thumb (pressed or under the pointer); then the entries from the first shown
 * down, each cut to the area, until the area is full.
 */
void ShellPagedList::Draw()
{
    int p = m_page;
    int32_t point[2];

    point[0] = m_rect.left;
    point[1] = m_rect.top;
    m_display->DrawResourceAt(m_part == 0 ? m_background : m_backgroundHover, point);
    if (m_innerHeight < m_total[p]) {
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
        if (m_thumbHeight != 0) {
            point[0] = m_barRect.left;
            point[1] = ThumbY(p);
            if (m_part == 5)
                m_display->DrawResourceAt(m_pressed == 0 ? m_thumbHover : m_thumbPressed, point);
            else
                m_display->DrawResourceAt(m_thumb, point);
        }
    }
    if (m_lists[p].Count() == 0)
        return;
    {
        ShellRect rect;
        int i;

        m_lists[p].First();
        for (i = 0; i < m_top[p]; i++)
            m_lists[p].Next();
        rect.left = m_inner.left;
        rect.right = m_inner.right;
        rect.top = m_inner.top;
        do {
            rect.bottom = Min(rect.top + EntryHeight(m_lists[p].Get(), i == m_selected[p], -1), m_inner.bottom + 1);
            DrawEntry(m_lists[p].Get(), &rect, i == m_selected[p], -1);
            rect.top = rect.bottom;
            i++;
            if (m_inner.bottom <= rect.bottom)
                return;
        } while (m_lists[p].Next() != 0);
    }
}

/* ---------------------------------------------------------------- the parts list */

/* 0x100b33df: "\n" (0x102512a0), made at start */
static const HgString g_textNewline('\n');

/* 0x10034e4d: the picture's rectangle (x1, y1 included) copied into buffer, row after row (the port's: 32-bit) */
void Picture_Save(ShellDisplay *display, uint32_t *buffer, const ShellRect *rect)
{
    ShellSurface *surface = display->Surface();
    int width = rect->right - rect->left + 1;
    int height = rect->bottom - rect->top + 1;

    if (display->Ready() == 0 || surface == nullptr || surface->bits == nullptr || width <= 0 || height <= 0)
        return;     /* the port's: an empty rectangle (1.2 copied a negative size) */
    for (int y = 0; y < height; y++)
        memcpy(buffer + y * width, surface->bits + (rect->top + y) * (surface->maxX + 1) + rect->left,
               (size_t)width * 4);
}

/* 0x10034efc: the buffer put back into the picture's rectangle */
void Picture_Restore(ShellDisplay *display, const uint32_t *buffer, const ShellRect *rect)
{
    ShellSurface *surface = display->Surface();
    int width = rect->right - rect->left + 1;
    int height = rect->bottom - rect->top + 1;

    if (display->Ready() == 0 || surface == nullptr || surface->bits == nullptr || width <= 0 || height <= 0)
        return;
    for (int y = 0; y < height; y++)
        memcpy(surface->bits + (rect->top + y) * (surface->maxX + 1) + rect->left, buffer + y * width,
               (size_t)width * 4);
}

/* FUNCTION: HGSHELL 0x100b2dac: the paged list's fields (0x10003c2a), the font, the columns (moved by the list's
 * corner), the picture size (the picture column's width * 3 / 2) and its buffer, the library's records, nothing
 * dragged */
ShellPartsList::ShellPartsList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                               int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                               int downPressed, const ShellRect *rect, const ShellRect *inner,
                               const ShellRect *upRect, const ShellRect *barRect, const ShellRect *downRect,
                               int thumbHeight, int pages, int page, int font, uint8_t color,
                               const ShellRect *pictureColumn, const ShellRect *textColumn, void *camera,
                               void *screenSizes, void *screenRect)
    : m_dragX(0), m_dragY(0), m_startX(0), m_startY(0), m_firstMove(0), m_savedRect{0, 0, 0, 0},
      m_draggedEntry(nullptr), m_offsetX(0), m_offsetY(0)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, thumbHeight, pages, page);
    m_font = font;
    m_fontHeight = m_display->FontHeight(m_font);
    m_color = color;
    m_textColumn.left = m_rect.left + textColumn->left;
    m_textColumn.top = m_rect.top + textColumn->top;
    m_textColumn.right = m_rect.left + textColumn->right;
    m_textColumn.bottom = m_rect.top + textColumn->bottom;
    m_pictureColumn.left = m_rect.left + pictureColumn->left;
    m_pictureColumn.top = m_rect.top + pictureColumn->top;
    m_pictureColumn.right = m_rect.left + pictureColumn->right;
    m_pictureColumn.bottom = m_rect.top + pictureColumn->bottom;
    m_pictureSize = (m_pictureColumn.right - m_pictureColumn.left + 1) * 3 / 2;
    m_camera = camera;
    m_screenRect = screenRect;
    m_screenSizes = screenSizes;
    m_drawnTop = new int[m_pages];
    for (int i = 0; i < m_pages; i++)
        m_drawnTop[i] = 0;
    m_dragging = 0;
    m_saved = new uint32_t[(size_t)m_pictureSize * m_pictureSize];
    m_wordC5 = 0;
}

/* FUNCTION: HGSHELL 0x100b3006: the buffers, every page's entries, then the paged list's end */
ShellPartsList::~ShellPartsList()
{
    delete[] m_saved;
    delete[] m_drawnTop;
    ClearAll();
}

/* FUNCTION: HGSHELL 0x100b309f */
void ShellPartsList::ClearAll()
{
    for (int i = 0; i < m_pages; i++)
        Clear(i);
}

/* FUNCTION: HGSHELL 0x100b30da: the page's entries freed (their names; the models are HGApp's) and its nodes; its
 * numbers kept, as in 1.2 */
void ShellPartsList::Clear(int page)
{
    ShellList *list = ListOf(page);     /* 1.2 took the page as it was (a page of -1 read before the lists) */

    if (list->Count() == 0)
        return;
    list->First();
    do {
        ShellPartEntry *entry = static_cast<ShellPartEntry *>(list->Swap(nullptr));

        if (entry != nullptr) {
            delete entry->name;
            delete entry;
        }
    } while (list->Next() != 0);
    list->Clear();
}

/* FUNCTION: HGSHELL 0x100b31a3 */
int ShellPartsList::EntryHeight(void *entry, int selected, int page)
{
    (void)selected;
    (void)page;
    return static_cast<ShellPartEntry *>(entry)->height;
}

/* FUNCTION: HGSHELL 0x100b327c: the entry's height is its name's (with a line more, "\n") wrapped in the text
 * column, at least the picture size */
void ShellPartsList::AddPart(const HgString *name, ShellGearModel *model, int page, uint32_t x, uint32_t y,
                             uint32_t z, int32_t type)
{
    int p = PageOf(page);
    ShellPartEntry *entry = new ShellPartEntry;
    int width = m_textColumn.right - m_textColumn.left + 1;
    HgString text;

    entry->name = new HgString(*name);
    entry->model = model;
    entry->place[0] = x;
    entry->place[1] = y;
    entry->place[2] = z;
    entry->type = type;
    text = *name + g_textNewline;
    entry->height = Max(m_display->TextHeight(m_font, &text, width), m_pictureSize);
    Append(entry, p);   /* 0x100b3493 */
}

/* FUNCTION: HGSHELL 0x100b31b6: every model of the shown page turned (the root, 0x1011d6eb) but the dragged one */
void ShellPartsList::TurnAll(float a, float b, float c)
{
    int count = Count(m_page);

    for (int i = 0; i < count; i++) {
        ShellPartEntry *entry = static_cast<ShellPartEntry *>(EntryAt(i, m_page));

        if (m_dragging != 0 && i == m_selected[m_page])
            continue;
        if (entry != nullptr && entry->model != nullptr)    /* the port's: 1.2 read through a missing model */
            entry->model->Turn(Bits(a), Bits(b), Bits(c));
    }
}

/* FUNCTION: HGSHELL 0x100b3240 */
void ShellPartsList::TurnOne(int index, float a, float b, float c)
{
    ShellPartEntry *entry = static_cast<ShellPartEntry *>(EntryAt(index, m_page));

    if (entry != nullptr && entry->model != nullptr)        /* the port's: 1.2 read through null */
        entry->model->Turn(Bits(a), Bits(b), Bits(c));
}

/*
 * FUNCTION: HGSHELL 0x100b3bc3: a click (or the repeat timer on an arrow or the bar) is the paged list's; when it
 * selected an entry under the pointer in the picture column, that entry is dragged from there (the pointer's
 * place, the model's corner from it). The button going up ends a drag (then the paged list's). Up / Down scroll the
 * shown page by one entry (taken). Everything else is the paged list's.
 */
int ShellPartsList::Event(ShellEvent *event)
{
    int handled = 0;
    int x = (int)((uint32_t)event->data & 0xffff);
    int y = (int)((uint32_t)event->data >> 16);
    int type = event->type;
    int p = m_page;

    if (type == 0x15) {
        HitPart(x, y);
        if (m_part == 3 || m_part == 4 || m_part == 5)
            type = 8;
    }
    if (type == 8) {
        int oldTop = m_top[p];

        handled = ShellPagedList::Event(event);
        p = m_page;
        if (m_part == 2 && Inside(x, y, &m_pictureColumn) && m_selected[p] != -1) {
            int i;
            int top;

            if (oldTop != m_top[p]) {
                /* the selection scrolled the page: the pointer moved up by the entries scrolled past (each
                   measured with the "selected" flag of the old first entry, as in 1.2) */
                int height = 0;
                int scrolled = oldTop;

                m_lists[p].First();
                for (i = 0; i < oldTop; i++)
                    m_lists[p].Next();
                do {
                    height += EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
                    scrolled++;
                    m_lists[p].Next();
                } while (scrolled != m_top[p] && scrolled < m_lists[p].Count());  /* the port's bound */
                y -= height;
            }
            m_dragging = 1;
            m_firstMove = 1;
            m_dragX = x;
            m_dragY = y;
            m_startX = x;
            m_startY = y;
            m_offsetX = m_pictureColumn.left - x;
            m_lists[p].First();
            for (i = 0; i < m_top[p]; i++)
                m_lists[p].Next();
            top = m_pictureColumn.top;
            for (; i < m_selected[p]; i++) {
                top += EntryHeight(m_lists[p].Get(), 0, p);
                m_lists[p].Next();
            }
            m_draggedEntry = static_cast<ShellPartEntry *>(m_lists[p].Get());
            m_offsetY = top - y + 1;
        }
    } else if (type == 9) {
        m_dragging = 0;
        handled = ShellPagedList::Event(event);
    } else if (type == 0x13) {
        if (event->data == 0x26) {
            handled = 1;
            if (m_top[p] > 0)
                m_top[p]--;
            Draw();
        } else if (event->data == 0x28) {
            handled = 1;
            if (m_top[p] < LastTop(p))
                m_top[p]++;
            Draw();
        }
    } else {
        handled = ShellPagedList::Event(event);
    }
    return handled;
}

/*
 * FUNCTION: HGSHELL 0x100b34b0: while dragging, the picture kept at the last place is put back (none at the first
 * move); the item the pointer left (type 7) is drawn again, the item under it offered the part (slot 0x2c, kind
 * 0x10000: its model, the pointer and its type); the picture under the model's new place (the picture size square
 * from the pointer, cut to the picture) kept, and the list drawn (the model at the pointer).
 */
void ShellPartsList::DragOver(ShellItem *over, uint32_t *point, int type)
{
    if (m_dragging == 0)
        return;
    if (m_firstMove == 0)
        Picture_Restore(m_display, m_saved, &m_savedRect);
    else
        m_firstMove = 0;
    if (over != nullptr && over != this) {
        if (type == 7) {
            over->Draw();
        } else {
            ShellPartQuery query;
            ShellPartAnswer answer;

            memset(&query, 0, sizeof(query));   /* 1.2 left the attach points unset (the view sets them) */
            query.model = m_draggedEntry->model;
            query.x = (int32_t)point[0];
            query.y = (int32_t)point[1];
            query.type = m_draggedEntry->type;
            over->Slot2c(0x10000, &query, &answer);
        }
    }
    m_dragX = (int)point[0];
    m_dragY = (int)point[1];
    {
        ShellSurface *surface = m_display->Surface();
        int width = surface != nullptr ? surface->maxX + 1 : 640;     /* 1.2: the display's width (+0x184) */
        int height = surface != nullptr ? surface->maxY + 1 : 480;    /* and height (+0x188) */

        m_savedRect.left = Max(0, m_dragX + m_offsetX);
        m_savedRect.top = Max(0, m_dragY + m_offsetY);
        m_savedRect.right = Min(width - 1, m_dragX + m_pictureSize - 1 + m_offsetX);
        m_savedRect.bottom = Min(height - 1, m_dragY + m_pictureSize - 1 + m_offsetY);
    }
    Picture_Save(m_display, m_saved, &m_savedRect);
    Draw();
}

/*
 * FUNCTION: HGSHELL 0x100b3673: while dragging, the drag ended and the kept picture put back; when the item under
 * the pointer takes the part there (slot 0x2c), it is given it (slot 0x34, kind 0x10000): the part type's model (a
 * twin part's first or second one, by the answer: 0x1011de26 / 0x1011de37), the tree node it hangs on, the attach
 * points found and the type.
 */
void ShellPartsList::Drop(ShellItem *on, uint32_t *point)
{
    ShellPartQuery query;
    ShellPartAnswer answer;

    if (m_dragging == 0)
        return;
    m_dragging = 0;
    Picture_Restore(m_display, m_saved, &m_savedRect);
    memset(&query, 0, sizeof(query));
    query.model = m_draggedEntry->model;
    query.x = (int32_t)point[0];
    query.y = (int32_t)point[1];
    query.type = m_draggedEntry->type;
    if (on != nullptr && on->Slot2c(0x10000, &query, &answer) != 0) {
        ShellPartSpec spec;

        if (query.model != nullptr && query.model->IsTwin() != 0)
            spec.model = answer.first != 0 ? query.model->A() : query.model->B();
        else
            spec.model = query.model;
        spec.parent = answer.parent;
        memcpy(spec.attach, query.attach, 4);
        spec.type = query.type;
        on->Slot34(point, 0x10000, &spec);
    }
}

/*
 * FUNCTION: HGSHELL 0x100b377e: the name at the entry's top in the text column, cut to the entries' area; then the
 * model through the 3D engine: the library's drawing surface record the whole picture, the camera's viewport the
 * entry's place in the picture column (window: the picture column) or, for the dragged entry, the pointer's place
 * (window: the whole picture); the camera made current, the model's root (0x1011ce6b) updated and its tree drawn.
 */
void ShellPartsList::DrawEntry(void *entryPointer, const ShellRect *rect, int selected, int page)
{
    ShellPartEntry *entry = static_cast<ShellPartEntry *>(entryPointer);

    (void)page;
    if (m_display->Ready() == 0)
        return;
    m_display->SetTextColor(m_color);
    {
        ShellRect place = {m_textColumn.left, rect->top, m_textColumn.right, rect->bottom};
        ShellRect clip = {m_textColumn.left, Max(rect->top, m_inner.top), m_textColumn.right,
                          Min(rect->bottom, m_inner.bottom)};

        m_display->DrawText(entry->name, &place.left, &clip, m_font);
    }
    m_display->ResetTextColor();
    if (entry->model == nullptr)
        return;
    {
        int32_t left = m_display->Left();
        int32_t top = m_display->Top();
        ShellSurface *image = m_display->Surface();    /* the menu surface (0x10032deb) */
        ShellView *screen = static_cast<ShellView *>(m_screenRect);
        uint8_t *camera = static_cast<uint8_t *>(m_camera);
        uint8_t *sizes = static_cast<uint8_t *>(m_screenSizes);
        const ShellSurface *record = image;
        HgNode *root;

        screen->surface = image;
        screen->x0 = left;
        screen->y0 = top;
        screen->x1 = left - 1 + g_shellWidth;
        screen->y1 = top - 1 + g_shellHeight;
        Put32(sizes + 4, record->maxX + 1);
        Put32(sizes + 8, record->maxY + 1);
        Put32(sizes + 0xc, (int32_t)(uintptr_t)record->bits);   /* the port's renderer does not read it */
        if (m_dragging == 0 || selected == 0) {
            Put32(camera + 0x2c, 0);
            Put32(camera + 0x34, rect->top - m_pictureColumn.top);
            Put32(camera + 0x30, m_pictureColumn.right - m_pictureColumn.left);
            Put32(camera + 0x38, rect->bottom - m_pictureColumn.top);
            Put32(sizes + 0x10, m_pictureColumn.left);
            Put32(sizes + 0x14, m_pictureColumn.top);
            Put32(sizes + 0x18, m_pictureColumn.right);
            Put32(sizes + 0x1c, m_pictureColumn.bottom);
        } else {
            int dx = m_dragX - (m_startX - rect->left);
            int dy = m_dragY - (m_startY - rect->top);

            Put32(camera + 0x2c, dx + left);
            Put32(camera + 0x34, dy + top);
            Put32(camera + 0x30, Min(m_pictureColumn.right, rect->right) - rect->left + left + dx);
            Put32(camera + 0x38, rect->bottom - rect->top + top + dy);
            Put32(sizes + 0x10, screen->x0);
            Put32(sizes + 0x14, screen->y0);
            Put32(sizes + 0x18, screen->x1);
            Put32(sizes + 0x1c, screen->y1);
        }
        Lib3d::Camera_Viewport(camera);     /* 0x10056736 */
        Lib3d::Camera_BuildMatrix(camera);  /* 0x1005698e */
        Lib3d::Camera_MakeCurrent(camera);  /* 0x100563c0 */
        root = entry->model->Root();
        if (root == nullptr)            /* the port's: a model without nodes */
            return;
        root->flags |= 1;
        Lib3d::Node_Update(root);       /* 0x1004abc7 */
        ShellEngine_SetPalette(m_display->Surface()->colours);     /* the port's, see the top */
        Lib3d::Scene_DeferTreeAt(root); /* 0x10047189 */
    }
}

/*
 * FUNCTION: HGSHELL 0x100b412a: when the first entry shown changed since the last drawing and the page overflows,
 * the entries slide over 10 frames (each presented) from the old place to the new; else drawn once. Each frame: the
 * background (its "under the pointer" picture with the pointer on the list), while the page overflows the arrows
 * and the thumb; the entries from the first one in sight (the frame's place: the area's top less the distance
 * between the two first entries times the frame's share, x87 there, double here, cut toward zero) down to the
 * area's bottom, those wholly above the area skipped and the dragged one drawn last at the pointer; then the
 * driver's frame end (the polygons put into the picture). The first entry shown is kept as the one drawn.
 */
void ShellPartsList::Draw()
{
    int p;
    int frames;
    int distance = 0;

    if (m_display->Ready() == 0)
        return;
    p = m_page;
    if (m_top[p] == m_drawnTop[p] || m_total[p] <= m_innerHeight) {
        frames = 1;
        distance = 0;
    } else {
        int i;

        frames = 10;
        m_lists[p].First();
        if (m_top[p] < m_drawnTop[p]) {
            for (i = 0; i < m_top[p]; i++)
                m_lists[p].Next();
            for (; i < m_drawnTop[p]; i++) {
                distance += EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
                m_lists[p].Next();
            }
        } else {
            for (i = 0; i < m_drawnTop[p]; i++)
                m_lists[p].Next();
            for (; i < m_top[p]; i++) {
                distance += EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
                m_lists[p].Next();
            }
        }
    }
    for (int frame = 1; frame <= frames; frame++) {
        int32_t point[2];

        point[0] = m_rect.left;
        point[1] = m_rect.top;
        m_display->DrawResourceAt(m_part == 0 ? m_background : m_backgroundHover, point);
        if (m_innerHeight < m_total[p]) {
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
            if (m_thumbHeight != 0) {
                point[0] = m_barRect.left;
                point[1] = ThumbY(p);
                if (m_part == 5)
                    m_display->DrawResourceAt(m_pressed == 0 ? m_thumbHover : m_thumbPressed, point);
                else
                    m_display->DrawResourceAt(m_thumb, point);
            }
        }
        if (m_lists[p].Count() == 0)
            continue;
        {
            ShellRect rect;
            ShellRect draggedRect = {0, 0, 0, 0};
            ShellPartEntry *dragged = nullptr;
            int i;
            int start;
            double share;

            m_lists[p].First();
            rect.left = m_inner.left;
            rect.right = m_inner.right;
            if (m_top[p] < m_drawnTop[p]) {
                start = m_top[p];
                share = (double)(frames - frame) / (double)frames;
            } else {
                start = m_drawnTop[p];
                share = (double)frame / (double)frames;
            }
            for (i = 0; i < start; i++)
                m_lists[p].Next();
            rect.top = (int)((double)m_inner.top - (double)distance * share);   /* 0x1019620a: _ftol */
            do {
                rect.bottom = rect.top + EntryHeight(m_lists[p].Get(), i == m_selected[p], p);
                if (rect.bottom > m_inner.top) {
                    if (m_dragging == 0 || i != m_selected[p]) {
                        DrawEntry(m_lists[p].Get(), &rect, i == m_selected[p], p);
                    } else {
                        draggedRect = rect;
                        dragged = static_cast<ShellPartEntry *>(m_lists[p].Get());
                    }
                }
                rect.top = rect.bottom;
                i++;
            } while (rect.top < m_inner.bottom && m_lists[p].Next() != 0);
            if (m_dragging != 0 && dragged != nullptr)  /* the port's: 1.2 drew an unset entry when the dragged
                                                           one was not in sight */
                DrawEntry(dragged, &draggedRect, 1, p);
            {
                ShellSurface *surface = m_display->Surface();
                ShellRect whole = {0, 0, surface != nullptr ? surface->maxX : 639,
                                   surface != nullptr ? surface->maxY : 479};

                ShellEngine_RenderRefresh(surface, m_dragging != 0 ? &whole : &m_rect);   /* [0x1027b654] */
            }
            if (frames > 1)
                m_display->Present();
        }
    }
    m_drawnTop[p] = m_top[p];
}

/* ---------------------------------------------------------------- the category button */

/* FUNCTION: HGSHELL 0x10076573 (its base 0x1000d650, the bindings made here): enabled, selected, alone in its
 * ring */
ShellCategoryButton::ShellCategoryButton(int bindings, const ShellRect *rect, ShellDisplay *display,
                                         int disabledPicture, int normalPicture, int hoverPicture,
                                         int selectedPicture)
{
    MakeBindings(bindings);
    m_normalPicture = normalPicture;
    m_hoverPicture = hoverPicture;
    m_disabledPicture = disabledPicture;
    m_selectedPicture = selectedPicture;
    m_display = display;
    m_enabled = 1;
    m_hover = 0;
    m_selected = 1;
    m_rect = *rect;
    m_next = this;
}

/* FUNCTION: HGSHELL 0x1007669f: the bound item's end (0x1000d7c7) */
ShellCategoryButton::~ShellCategoryButton() {}

/* FUNCTION: HGSHELL 0x100766bb */
void ShellCategoryButton::Enter()
{
    ShellBoundItem::Enter();
    m_hover = 0;
}

/* FUNCTION: HGSHELL 0x100766d8: the ring walked from the next one round to this one, the selected ones deselected
 * and drawn */
void ShellCategoryButton::Select()
{
    m_selected = 1;
    for (ShellCategoryButton *button = m_next; button != this && button != nullptr; button = button->m_next) {
        if (button->m_selected != 0) {
            button->m_selected = 0;
            button->Draw();
        }
    }
}

/* FUNCTION: HGSHELL 0x10076752: shown, the pointer coming / leaving draws it under the pointer / not; enabled, a
 * click selects it (drawn), and the event goes to its bindings (0x1000d8ef) */
int ShellCategoryButton::Event(ShellEvent *event)
{
    int handled = 0;

    if (m_shown == 0)
        return 0;
    if (event->type == 5) {
        m_hover = 1;
        Draw();
    } else if (event->type == 7) {
        m_hover = 0;
        Draw();
    }
    if (m_enabled != 0) {
        if (event->type == 8) {
            Select();
            Draw();
        }
        handled = ShellBoundItem::Event(event);
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x100767e3: shown: enabled, the selected, "under the pointer" or normal picture, then every
 * binding's action reset (slot 0x08); disabled, the disabled picture */
void ShellCategoryButton::Draw()
{
    if (m_shown == 0)
        return;
    if (m_enabled != 0) {
        if (m_selected != 0)
            m_display->DrawResource(m_selectedPicture, &m_rect);
        else if (m_hover != 0)
            m_display->DrawResource(m_hoverPicture, &m_rect);
        else
            m_display->DrawResource(m_normalPicture, &m_rect);
        if (m_bindings != nullptr) {
            for (int i = 0; i < m_bindingCount; i++) {
                if (m_bindings[i].action != nullptr)
                    m_bindings[i].action->Reset();
            }
        }
    } else {
        m_display->DrawResource(m_disabledPicture, &m_rect);
    }
}

/* FUNCTION: HGSHELL 0x100768e6: one binding's action disabled, or (-1) the button: disabled, deselected, every
 * action disabled, drawn */
void ShellCategoryButton::Disable(int binding)
{
    if (binding >= 0) {
        if (m_bindings[binding].action != nullptr) {      /* the port's: 1.2 read through a missing action */
            m_bindings[binding].action->SetEnabled(0);
            m_bindings[binding].action->SetArmed(0);
        }
    } else if (m_enabled != 0) {
        m_enabled = 0;
        m_selected = 0;
        for (int i = 0; i < m_bindingCount; i++) {
            if (m_bindings[i].action != nullptr) {
                m_bindings[i].action->SetEnabled(0);
                m_bindings[i].action->SetArmed(0);
            }
        }
        Draw();
    }
}

/* FUNCTION: HGSHELL 0x100769a0: one binding's action enabled, or (-1) the button: enabled, every action enabled,
 * drawn (not selected) */
void ShellCategoryButton::Enable(int binding)
{
    if (binding >= 0) {
        if (m_bindings[binding].action != nullptr) {
            m_bindings[binding].action->SetEnabled(1);
            m_bindings[binding].action->SetArmed(1);
        }
    } else if (m_enabled == 0) {
        m_enabled = 1;
        for (int i = 0; i < m_bindingCount; i++) {
            if (m_bindings[i].action != nullptr) {
                m_bindings[i].action->SetEnabled(1);
                m_bindings[i].action->SetArmed(1);
            }
        }
        Draw();
    }
}
