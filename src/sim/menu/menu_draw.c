#include "menu_draw.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../mission/objective_condition.h"
#include "../gear/menu_clear.h"
#include "menu_code.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../view/view.h"
#include "../hud/render_submit.h"
#include "../gear/sound_play.h"
#include "../hud/pane_draw.h"
#include "../world/str_compare.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "str_c.h"
#include "../crt/crt_c.h"
#include "../data/input.h"
#include "../data/menu.h"
#include "../data/pool.h"
#include "menucalls.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "menu_clear.h"
#include "menu_pop.h"
#include "pause_draw.h"
#include "screen_find_3.h"
#include "text_glyph.h"
#include "../misc/menucalls.h"
#include "../render/gfx_draw.h"
#include "../sound/sound_play.h"

int32_t g_w24MenuKey;

typedef int(__cdecl *W24mTextFn)(uint32_t pane, int32_t x, int32_t y, uint32_t font, const char *text, void *pal);
typedef void(__cdecl *W24mItemFn)(uint8_t *s, uint32_t arg, int32_t row, int32_t x, int32_t y, uint8_t *menu);

#define W24M_ITEM(menu, i) (&MENU_ITEMS(menu)[(i)])

/* one text line through the display's text routine */
static void W24m_Text(void *pane, int32_t x, int32_t y, const void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16(pane, x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    else
        Gfx_DrawText(pane, x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
}

static int32_t W24m_Width(void *font, uint32_t c)
{
    if (g_textMultiByte != 0)
        return (int32_t)Text_GlyphIndex((void *)font, c);
    return Gfx_GlyphWidth((const uint8_t *)((void *)font), c);
}

// FUNCTION: HGSIM 0x1007581a
void __cdecl Menu_DrawTop(uint8_t *s)
{
    char line[0x104], number[0x24];
    TextPanel *tp = (TextPanel *)(void *)s;
    Menu *menu;
    MenuItem *item;
    void *font;
    ScreenRect *pane;
    int32_t sep = 0x10, hasSep = 0, step = 0, sel, last = -1, code, digit, count, i;
    int32_t titleX = 0, titleY = 0;     /* unset in the original without a title, which no menu has */
    int32_t x, y, ix, iy, cx, cy, gap, num, height, numWidth, width, savedX, savedY;
    const char *label;

    /* the key code the original finds in its [ebp-0x128] when this call does not store one */
    code = g_w24MenuKey;
    /* The wrap's strrchr reads past its copy for a label of width + 2 or more characters, into what the earlier labels
       of this call (or, for the first one, the stack) left in the line: kept within the call, zero at its start. No
       shipped label is that long (longest 25 against widths 25 / 27). */
    Mem_Fill(line, 0, sizeof(line));
    if (s == 0)
        return;
    font = tp->font;
    if (font == 0)
        return;
    menu = (Menu *)Menu_Top(s);
    if (menu == 0)
        return;
    pane = tp->frame;
    if (pane == 0)
        return;
    sel = menu->selected.s32;
    count = menu->count.s32;
    for (i = 0; i < count; i++) {
        if ((int32_t)W24M_ITEM(menu, i)->flags == 2 || (int32_t)W24M_ITEM(menu, i)->flags == 6)
            last = i;
        if ((int32_t)W24M_ITEM(menu, i)->flags == 3) {
            sep = i;
            hasSep = 1;
        }
    }
    if (last == -1)
        hasSep = 0;
    if (menu->state.s32 == 0) {
        menu->state.u32 = 1;
    } else {
        if (menu->state.s32 == 1)
            menu->state.u32 = 2;
        if (((u32a)g_screenKeys.last) != 0) {
            code = g_screenKeys.last;
            g_w24MenuKey = code;
            if (g_screenKeys.last >= 0x30 && g_screenKeys.last <= 0x39) {
                digit = g_screenKeys.last - 0x30;
                if (digit == 0) {
                    if (last != -1) {
                        sel = last;
                        code = 0xd;
                        g_w24MenuKey = code;
                    }
                } else if (digit >= 1 && digit < menu->count.s32 - hasSep) {
                    if (digit <= sep) {
                        sel = digit - 1;
                    } else {
                        sel = digit;
                        g_screenKeys.last += 1;
                        if (g_screenKeys.last > 0x39)
                            g_screenKeys.last = (int32_t)(u32a)(0x30);
                    }
                    code = 0xd;
                    g_w24MenuKey = code;
                }
            }
            Menu_CodeMap(code, W24M_ITEM(menu, sel)->flags, &menu->state.u32, (uint32_t *)&step);
            if (step != 0)
                sel = (sel + step + menu->count.s32) % menu->count.s32;
            if (sel != menu->selected.s32 && (uint8_t)tp->name2[0] != 0)
                Sound_PlayAtPoint50B(0, 0, 0, (const char *)tp->name2, 0, 0);
        }
    }
    if (step == 0)
        step = 1;
    if ((int32_t)W24M_ITEM(menu, sel)->flags == 3) {
        sel = (sel + step + menu->count.s32) % menu->count.s32;
        if (g_screenKeys.last >= 0x30 && g_screenKeys.last <= 0x39) {
            g_screenKeys.last += 1;
            if (g_screenKeys.last > 0x39)
                g_screenKeys.last = (int32_t)(u32a)(0x30);
            Menu_CodeMap(code, W24M_ITEM(menu, sel)->flags, &menu->state.u32, (uint32_t *)&step);
            if (step == 0)
                step = 1;
        }
    }
    menu->selected.u32 = (uint32_t)sel;
    g_hudFont.style[HUD_STYLE_COLOUR] = (uint8_t)tp->style[0];
    if (menu->title != 0) {
        titleX = tp->points[0].x;
        titleY = tp->points[0].y;
        W24m_Text(pane, titleX, titleY, font, menu->title);
    }
    if ((tp->flags & 4) != 0)
        Text_UnderlineLine(pane, (uint32_t)titleX, titleY, font, 0x1c);
    else
        Text_Underline(pane, (const uint8_t *)menu->title, titleX, titleY, font, 0x1c);
    height = Gfx_FontHeight((const uint8_t *)font);
    cx = tp->points[1].x;
    cy = tp->points[1].y + height / 2;
    x = tp->points[2].x;
    y = tp->points[2].y;
    ix = tp->points[3].x;
    iy = tp->points[3].y;
    numWidth = W24m_Width(font, 0x30) * 2;
    numWidth += W24m_Width(font, 0x2e);
    num = 0;
    gap = 0;
    for (i = 0; i < menu->count.s32; i++) {
        item = W24M_ITEM(menu, i);
        g_hudFont.style[HUD_STYLE_COLOUR] = i == sel ? (uint8_t)tp->style[1] : (uint8_t)tp->style[0];
        if ((tp->flags & 8) == 0 && i == last)
            gap += ((int32_t)tp->style[2] - i - 1) * (int32_t)tp->rowPoint[1];
        y += gap;
        iy += gap;
        cy += gap;
        gap = (int32_t)tp->rowPoint[1];
        if (i == sel && tp->cursor[1] != 0) {
            W30_Shape(pane, (const uint8_t *)(uintptr_t)tp->cursor[1], 0, cx, cy);
        }
        if ((int32_t)item->flags != 3) {
            if (i == last)
                num = 0;
            else
                num++;
            Text_IntToRadix(num, number, 10);
            W24m_Text(pane, x, y, font, number);
        }
        height = Gfx_FontHeight((const uint8_t *)font);
        width = g_menuItemWidths[g_language];
        label = item->text;
        if (label != 0) {
            if (Str_Length(label) < (uint32_t)width) {
                W24m_Text(pane, x + numWidth, y, font, label);
            } else {
                savedX = x;
                savedY = y;
                Str_CopyN(line, label, (uint32_t)width + 2u);
                if (line[width + 1] != ' ')
                    width = (int32_t)(Str_FindLast(line, ' ') - line);
                Str_CopyN(line, label, (uint32_t)width + 1u);
                line[width + 1] = 0;
                W24m_Text(pane, x + numWidth, y, font, line);
                x = savedX;
                y = Render_Ftol((double)y + (double)height / g_menuRowStep);
                Str_Copy(line, label + width + 1);
                W24m_Text(pane, x + numWidth, y, font, line);
                x = savedX;
                y = savedY;
            }
        }
        if (item->draw != 0)
            MenuItem_Draw(item, s, item->option, i, ix, iy, menu);
    }
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    switch (menu->state.s32) {
    case 3:
        menu->state.u32 = 2;
        if (W24M_ITEM(menu, sel)->submenu != 0) {
            Menu_Push(s, W24M_ITEM(menu, sel)->submenu);
            if ((uint8_t)tp->name[0] != 0)
                Sound_PlayAtPoint50B(0, 0, 0, (const char *)tp->name, 0, 0);
        }
        break;
    case 4:
    case 5:
        menu->state.u32 = 0;
        menu->selected.u32 = 0;
        Menu_Pop(s);
        break;
    default:
        break;
    }
}
