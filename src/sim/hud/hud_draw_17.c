#include "../ai/hud_draw_2.h"
#include "../data/gameconfig.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "hud_draw_7.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "hud_draw_17.h"
#include "../menu/text_width.h"

/* One text draw through the drawer the display globals select, with [0x109b992e] set around it. */
static void DrawText(uint8_t mode, void *surface, int32_t x, int32_t y, const void *font, const char *text)
{
    g_hudFont.style[HUD_STYLE_COLOUR] = mode;
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(surface), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(surface), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
}

// FUNCTION: HGSIM 0x100cd70f
void __cdecl Hud_DrawMissionList(HudPtr obj, int32_t *pos, void *font)
{
    char buf[0x100], full[0x100];
    const char *space;
    MissionSide *base = &g_missions.sides[g_ownSide];
    int32_t height = Gfx_FontHeight((const uint8_t *)(font));
    int single = 0;
    int32_t i, len, cut, rest, x0, y0;
    MissionRow *e;
    const char *label;
    int wrapped;

    if (g_netActive != 0 && GAMECFG->teams == 0) {
        int32_t active = 0;
        int kind2 = 0;

        for (i = 0; i < base->rowCount; i++) {
            e = &base->rows[i];
            active += e->visible;
            if (e->visible != 0 && e->category == 2)
                kind2 = 1;
        }
        if (kind2 && active == 1)
            single = 1;
    }
    for (i = 0; i < base->rowCount; i++) {
        e = &base->rows[i];
        if (e->visible == 0 || e->state == 5 || e->state == 6 || e->mandatory == 0)
            continue;
        /* the first active entry that is not of kind 5 or 6 and has +0x75 set is drawn, then the function
           returns */
        pos[0] = obj->at0b4.s32;
        wrapped = 0;
        switch ((uint32_t)e->category - 1u) {
        case 0:
            label = g_text.primary;
            break;
        case 1:
            label = (single ? g_text.primary : g_text.secondary);
            break;
        case 7:
            label = g_text.returnText;
            break;
        default:
            label = g_text.secondary2;
            break;
        }
        DrawText(4, (void *)(uintptr_t)(obj->pane), pos[0], pos[1], (const void *)(font), label);
        pos[0] += Text_Width(label, (void *)font);
        len = (int32_t)Str_Length(e->text);
        e->text[len] = 0;
        /* 1.2 (0x100b1c8f): the objective is copied whole into its own buffer first; it wraps only when longer
           than the width (1.0: also when equal) and always breaks at the objective's last space (1.2 tests the
           byte it has just zeroed, so the search always runs, over the whole copy) */
        Str_Copy(full, e->text);
        if (len <= g_hudLayout.textLineLimit[g_language]) {
            DrawText(0xc, (void *)(uintptr_t)(obj->pane), pos[0], pos[1], (const void *)(font), full);
        } else {
            x0 = pos[0];
            y0 = pos[1];
            cut = g_hudLayout.textLineLimit[g_language];
            space = Str_FindLast(full, ' ');
            if (space != 0)         /* deviation: 1.2 takes a cut from a NULL result (no space at all) */
                cut = (int32_t)(space - full);
            Str_CopyN(buf, full, (uint32_t)cut + 1u);
            buf[cut + 1] = 0;
            DrawText(0xc, (void *)(uintptr_t)(obj->pane), pos[0], pos[1], (const void *)(font), buf);
            pos[0] = x0;
            pos[1] += height;
            rest = (int32_t)Str_Length(full) - cut;
            if (rest > 0) {
                Str_CopyN(buf, full + cut + 1, (uint32_t)rest);
                buf[rest] = 0;
                DrawText(0xc, (void *)(uintptr_t)(obj->pane), pos[0], pos[1], (const void *)(font), buf);
            }
            pos[0] = x0;
            pos[1] = y0;
            wrapped = 1;
        }
        if (wrapped)
            pos[1] += height;
        break;      /* only the first entry that passes the filter is drawn (0x100cde69 leaves the loop) */
    }
}
