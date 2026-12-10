#include "hud_list.h"
#include "../data/gameconfig.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "hud_draw_7.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/pool.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "../menu/text_width.h"

typedef int32_t(__cdecl *W9cCFontFn)(uint32_t font);
typedef int(__cdecl *W9cCTextFn)(uint32_t pane, int32_t x, int32_t y, uint32_t font, const char *text, void *pal);


#define W9CC_ENTRY(i) (&g_missions.sides[(int32_t)g_ownSide].rows[i])

static void W9cC_Text(void *pane, int32_t x, int32_t y, const void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(pane), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(pane), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
}

// FUNCTION: HGSIM 0x100ccc60
void __cdecl Hud_ListObjectives(HudPtr panel, int32_t *pos, void *font, uint32_t kind)
{
    char text[0x100];
    ScreenRect *pane = HUD_PANE(panel);
    MissionSide *table = &g_missions.sides[(int32_t)g_ownSide];
    int32_t lineHeight = Gfx_FontHeight((const uint8_t *)(font));
    int single = 0;
    int32_t i;

    /* Deviation: the last-space search of a long objective runs past its 0x20 + 1 copied
       bytes, into whatever the stack held before this call; the buffer starts zeroed instead. */
    Mem_Fill(text, 0, sizeof(text));

    if (g_netActive != 0 && GAMECFG->teams == 0) {
        int32_t inUse = 0;
        int anyOfKind2 = 0;

        for (i = 0; i < table->rowCount; i++) {
            MissionRow *e = W9CC_ENTRY(i);

            inUse += e->visible;
            if (e->visible != 0 && e->category == 2)
                anyOfKind2 = 1;
        }
        if (anyOfKind2 && inUse == 1)
            single = 1;
    }
    for (i = 0; i < table->rowCount; i++) {
        MissionRow *e = W9CC_ENTRY(i);
        const char *label;
        const char *mark;
        uint8_t colour;
        int twoLines = 0;

        if (e->visible == 0 || e->category != (kind & 0xff))
            continue;
        if (e->type == 0x8000 || e->type == 0x8001 || e->type == 0x8002)
            continue;
        if (e->category == 0)
            continue;
        pos[0] = panel->anchor->x;
        switch (kind & 0xff) {
        case 1:
            label = g_text.primary;
            break;
        case 2:
            label = (single ? g_text.primary : g_text.secondary);
            break;
        case 8:
            label = g_text.returnText;
            break;
        default:
            label = g_text.secondary2;
            break;
        }
        g_hudFont.style[HUD_STYLE_COLOUR] = 0x14;
        W9cC_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], (const void *)(font), label);
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
        pos[0] += Text_Width(g_text.secondary3, (void *)font);
        if (Str_Length(e->text) < 0x20) {
            g_hudFont.style[HUD_STYLE_COLOUR] = 0xc;
            W9cC_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], (const void *)(font), e->text);
            g_hudFont.style[HUD_STYLE_COLOUR] = 9;
        } else {
            int32_t x0 = pos[0];
            int32_t y0 = pos[1];
            int32_t cut = 0x20;

            Str_CopyN(text, e->text, (uint32_t)(cut + 1));
            if ((int8_t)e->text[1 + cut] != ' ')
                cut = (int32_t)(Str_FindLast(text, ' ') - text);
            Str_CopyN(text, e->text, (uint32_t)(cut + 1));
            text[cut + 1] = 0;
            g_hudFont.style[HUD_STYLE_COLOUR] = 0xc;
            W9cC_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], (const void *)(font), text);
            g_hudFont.style[HUD_STYLE_COLOUR] = 9;
            pos[0] = x0;
            pos[1] += lineHeight;
            Str_Copy(text, &e->text[1 + cut]);
            g_hudFont.style[HUD_STYLE_COLOUR] = 0xc;
            W9cC_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], (const void *)(font), text);
            g_hudFont.style[HUD_STYLE_COLOUR] = 9;
            pos[0] = x0;
            pos[1] = y0;
            twoLines = 1;
        }
        if (e->state == 5) {
            mark = g_text.complete;
            colour = 0x17;
        } else if (e->state == 6) {
            mark = g_text.incomplete;
            colour = 7;
        } else {
            mark = g_text.inProgress;
            colour = 0xc;
        }
        Crt_SPrintf(text, mark);
        pos[0] = (pane->right - pane->left) - Text_Width(text, (void *)font);
        g_hudFont.style[HUD_STYLE_COLOUR] = colour;
        W9cC_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], (const void *)(font), text);
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
        pos[1] += lineHeight;
        if (twoLines)
            pos[1] += lineHeight;
    }
}
