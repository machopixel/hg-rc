#include "menu_choice.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../data/menus.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../hud/pane_angle.h"
#include "../hud/gfx_draw.h"
#include "../data/pool.h"
#include "menucalls.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../gfx/gfx_draw_5.h"
#include "text_draw.h"
#include "../misc/menucalls.h"
#include "../util/rect_scale_5.h"

typedef int32_t(__cdecl *W23mGetFn)(uint32_t ctx);
typedef void(__cdecl *W23mCtxFn)(uint32_t ctx);
typedef void(__cdecl *W23mIndexFn)(uint32_t ctx, int32_t index);
typedef void(__cdecl *W23mSetupFn)(void *menu, void *item);
typedef int(__cdecl *W23mTextFn)(uint32_t surface, int32_t x, int32_t y, uint32_t font, uint32_t text, void *pal);


// FUNCTION: HGSIM 0x1007760b
void __cdecl Menu_ChoiceItem(void *panel, MenuOption *item, int32_t row, int32_t x, int32_t y, Menu *menu)
{
    int32_t delta = 0, index, state, count;
    int changing = 1, digit, selected;
    ScreenRect *surface;
    const char *text;
    void *font;

    if (panel == 0 || ((TextPanel *)panel)->font == 0 || menu == 0)
        return;
    state = menu->state.s32;
    surface = ((TextPanel *)panel)->frame;
    if (surface == 0 || item == 0 || item->list == 0)
        return;
    digit = row == g_screenKeys.last - 0x31;
    if ((item->type & 1) != 0 && item->get != 0)
        index = (int32_t)MenuOption_Get(item, item->arg);
    else
        index = (int32_t)item->cur;
    selected = row == menu->selected.s32;
    switch (state) {
    case 1:
        if (item->setup != 0)
            MenuOption_Setup(item, (void *)menu, (void *)item);
        if (item->get != 0) {
            item->cur = (uint32_t)(int32_t)MenuOption_Get(item, item->arg);
            index = (int32_t)item->cur;
        } else {
            item->cur = 0;
            index = 0;
        }
        break;
    case 2:
        if (selected) {
            switch (((u32a)g_screenKeys.last)) {
            case 0x20:
            case 0xc8:
                delta = 1;
                break;
            case 0xc9:
                delta = -1;
                break;
            default:
                if (digit)
                    delta = 1;
                break;
            }
        }
        break;
    case 4:
        if (item->index != 0)
            MenuOption_Index(item, item->arg, (uint32_t)index);
        changing = 0;
        break;
    case 5:
        if (item->ctx != 0)
            MenuOption_Ctx(item, item->arg);
        changing = 0;
        break;
    default:
        break;
    }
    count = (int32_t)((const MenuList0 *)item->list)->count;
    if (count > 0) {
        index = (index + delta + count) % count;
        text = ((const MenuList14 *)item->list)->text[index];   /* the list's text index (a MenuList of count texts) */
        font = ((TextPanel *)panel)->font;
        if (g_textMultiByte != 0)
            Gfx_DrawText16(surface, x, y, (const uint8_t *)font, (const uint8_t *)text, (const uint8_t *)(((uint8_t *)g_hudFont.style)));
        else
            Gfx_DrawText(surface, x, y, (const uint8_t *)font, (const uint8_t *)text, (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    }
    if (selected) {
        if (((delta != 0 && (int32_t)MENU_ITEMS(menu)[row].flags == 4) || (digit && (int32_t)MENU_ITEMS(menu)[row].flags == 5)) &&
            item->index != 0)
            MenuOption_Index(item, item->arg, (uint32_t)index);
        if (item->set != 0 && changing)
            MenuOption_Set(item, item->arg, (uint32_t)index);
    }
    item->cur = (uint32_t)index;
}
