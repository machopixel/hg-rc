#include "menu_cycle.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../data/menus.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "str_c.h"
#include "../hud/ai_choose.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "menucalls.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "../misc/menucalls.h"
#include "../render/gfx_draw.h"

typedef uint32_t(__cdecl *W10_7Fn1)(uint32_t arg);
typedef void(__cdecl *W10_7Fn2)(uint32_t a, uint32_t b);
typedef const char *(__cdecl *W10_7TextFn)(uint8_t *menu, uint8_t *item, int32_t row, uint32_t x, uint32_t y,
                                           uint8_t *state);
typedef void(__cdecl *W10_7DrawFn)(uint32_t target, uint32_t x, uint32_t y, uint32_t font, const char *text,
                                   void *colours);


// FUNCTION: HGSIM 0x10077272
void __cdecl Menu_CycleItem(uint8_t *menu, MenuOption *item, int32_t row, uint32_t x, uint32_t y, Menu *state)
{
    char text[0x80];      /* the original's 0x80-byte buffer at ebp-0xa4 */
    int keep = 1;
    int hot, selected;
    ScreenRect *target;
    const MenuList14 *list;
    int32_t cur, count;
    const char *more;

    if (menu == 0 || ((TextPanel *)(void *)menu)->font == 0 || state == 0)
        return;
    target = ((TextPanel *)(void *)menu)->frame;
    if (target == 0 || item == 0 || item->list == 0)
        return;
    hot = (uint32_t)row == ((u32a)g_screenKeys.last) - 0x31u;
    if ((item->type & 1) != 0 && item->get != 0)
        cur = (int32_t)MenuOption_Get(item, item->arg);
    else
        cur = (int32_t)item->cur;
    selected = (uint32_t)row == state->selected.u32;
    switch (state->state.u32) {
    case 1:
        if (item->setup != 0)
            MenuOption_Setup(item, (void *)state, (void *)item);
        if (item->get != 0) {
            item->cur = MenuOption_Get(item, item->arg);
            cur = (int32_t)item->cur;
        } else {
            item->cur = 0;
            cur = 0;
        }
        break;
    case 2:
        if (item->setup != 0)
            MenuOption_Setup(item, (void *)state, (void *)item);
        break;
    case 4:
        if (item->index != 0)
            MenuOption_Index(item, item->arg, (uint32_t)cur);
        if (item->setup != 0)
            MenuOption_Setup(item, (void *)state, (void *)item);
        keep = 0;
        break;
    case 5:
        if (item->ctx != 0)
            MenuOption_Ctx(item, item->arg);
        keep = 0;
        break;
    default:
        break;
    }
    if ((int32_t)((const MenuList0 *)item->list)->count > 0) {
        count = (int32_t)((const MenuList0 *)item->list)->count;
        cur = (int32_t)((uint32_t)cur + (uint32_t)count) % count;
        list = (const MenuList14 *)item->list;
        Str_CopyN(text, list->text[cur], 0x7f);   /* any list (14 the largest): the texts follow count */
        text[0x7f] = 0;
        if (((const MenuList0 *)item->list)->routine != 0) {
            more = MenuList_Text(item->list, menu, item, row, x, y, state);
            if (more != 0) {
                Str_NCat(text, more, 0x7f - Str_Length(text));
                text[0x7f] = 0;
            }
        }
        if (g_textMultiByte != 0)
            Gfx_DrawText16(target, x, y, (const uint8_t *)(((TextPanel *)(void *)menu)->font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
        else
            Gfx_DrawText(target, x, y, (const uint8_t *)(((TextPanel *)(void *)menu)->font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
    }
    if (selected) {
        if (hot && MENU_ITEMS(state)[row].flags == 5 && item->index != 0)
            MenuOption_Index(item, item->arg, (uint32_t)cur);
        if (item->set != 0 && keep)
            MenuOption_Set(item, item->arg, (uint32_t)cur);
    }
    item->cur = (uint32_t)cur;
}


typedef uint32_t(__cdecl *W10_7LoadFn)(const char *name, uint32_t ext, void *out);
typedef uint32_t(__cdecl *W10_7SizeFn)(uint32_t shape, uint32_t zero);
typedef int32_t(__cdecl *W10_7HeightFn)(uint32_t font);
typedef void(__cdecl *W10_7BlitFn)(uint32_t target, uint32_t shape, int32_t zero, int32_t x, int32_t y);

/* The shape is drawn by 0x100f0205 (the renderer side of the original's [0x1017b940] test). */
static void W10_7Blit(void *target, const void *shape, int32_t x, int32_t y)
{
    W30_Shape(target, (const uint8_t *)(shape), 0, x, y);
}

// FUNCTION: HGSIM 0x10076de0
void __cdecl Menu_DrawItem(uint8_t *menu, MenuOption *item, int32_t row, int32_t x, int32_t y, Menu *state)
{
    int32_t delta = 0, cur, fill, w;
    int keep = 1;
    int hot, selected;
    ScreenRect *target;
    void *font;
    const uint8_t *bar, *knob;
    const MenuSlider *names;
    int64_t p;

    if (menu == 0 || ((TextPanel *)(void *)menu)->font == 0 || state == 0)
        return;
    font = ((TextPanel *)(void *)menu)->font;
    target = ((TextPanel *)(void *)menu)->frame;
    if (target == 0 || item == 0 || item->list == 0)
        return;
    names = (const MenuSlider *)item->list;
    hot = (uint32_t)row == ((u32a)g_screenKeys.last) - 0x31u;
    if ((item->type & 1) != 0 && item->get != 0)
        cur = (int32_t)MenuOption_Get(item, item->arg);
    else
        cur = (int32_t)item->cur;
    selected = (uint32_t)row == state->selected.u32;
    switch (state->state.u32) {
    case 1:
        if (item->setup != 0)
            MenuOption_Setup(item, (void *)state, (void *)item);
        if (item->get != 0) {
            item->cur = MenuOption_Get(item, item->arg);
            cur = (int32_t)item->cur;
        } else {
            item->cur = 0;
            cur = 0;
        }
        break;
    case 2:
        if (selected) {
            switch (((u32a)g_screenKeys.last)) {
            case 0x20:
            case 0xc8:
                delta = 0x199a;
                break;
            case 0xc9:
                delta = -0x199a;
                break;
            default:
                if (hot)
                    delta = 0x199a;
                break;
            }
        }
        break;
    case 4:
        if (item->index != 0)
            MenuOption_Index(item, item->arg, (uint32_t)cur);
        if (item->setup != 0)
            MenuOption_Setup(item, (void *)state, (void *)item);
        keep = 0;
        break;
    case 5:
        if (item->ctx != 0)
            MenuOption_Ctx(item, item->arg);
        keep = 0;
        break;
    default:
        break;
    }
    if (g_renderOptions.lightLevel != 0) {
        names->barOther[7] = 0x47;
        names->knobOther[7] = 0x47;
        names->bar[7] = 0x47;
        names->knob[7] = 0x47;
    }
    if (g_language != 0) {
        bar = ((const uint8_t *)Cache_Load(names->barOther, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
        knob = ((const uint8_t *)Cache_Load(names->knobOther, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
    } else {
        bar = ((const uint8_t *)Cache_Load(names->bar, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
        knob = ((const uint8_t *)Cache_Load(names->knob, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
    }
    if (bar != 0 && knob != 0) {
        w = (int32_t)Gfx_ShapeHeader(bar, 0) >> 16;
        cur = (int32_t)((uint32_t)cur + (uint32_t)delta);
        if (cur < 0)
            cur = 0;
        if (cur > 0x10000)
            cur = 0x10000;
        /* 16.16 product, rounded by the bit shifted out last (the original's shrd / adc) */
        p = (int64_t)cur * w;
        fill = (int32_t)(uint32_t)((uint64_t)(p >> 16) + (uint64_t)((p >> 15) & 1));
        y = (int32_t)((uint32_t)y + (uint32_t)Gfx_FontHeight((const uint8_t *)(font)));
        x /= 3;
        W10_7Blit(target, bar, x, y);
        x = (int32_t)((uint32_t)x + (uint32_t)fill);
        x -= ((int32_t)Gfx_ShapeHeader(knob, 0) >> 16) / 2;
        W10_7Blit(target, knob, x, y);
        if (selected) {
            if (((delta != 0 && MENU_ITEMS(state)[row].flags == 4) ||
                 (hot && MENU_ITEMS(state)[row].flags == 5)) &&
                item->index != 0)
                MenuOption_Index(item, item->arg, (uint32_t)cur);
            if (item->set != 0 && keep)
                MenuOption_Set(item, item->arg, (uint32_t)cur);
        }
    }
    item->cur = (uint32_t)cur;
    /* release the pair loaded above. Bug fix: 1.0 0x10076de0 and 1.2
       0x100645c0 always release barOther / knobOther, so in language 0 the loaded bar / knob were never released */
    if (g_language != 0) {
        Name_Release((const uint32_t *)(const void *)names->barOther, (const char *)FILE_EXT(FX_SHP));
        Name_Release((const uint32_t *)(const void *)names->knobOther, (const char *)FILE_EXT(FX_SHP));
    } else {
        Name_Release((const uint32_t *)(const void *)names->bar, (const char *)FILE_EXT(FX_SHP));
        Name_Release((const uint32_t *)(const void *)names->knob, (const char *)FILE_EXT(FX_SHP));
    }
}