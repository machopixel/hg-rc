#include "hud_draw_14.h"
#include "../data/gameconfig.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "hud_draw_7.h"
#include "../misc/fns_1004.h"
#include "pane_draw.h"
#include "ai_choose.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "cache_load.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/menu.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../ai/group_leader_3.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "../menu/pause_draw.h"
#include "../menu/text_width.h"
static const char g_textWidestLine[44] = "MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM";  /* "MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM" (was 0x10151e38) */
static const char g_textChatTo[8] = "%s%s";  /* "%s%s" (was 0x10151e30) */
static const char g_textChatFrom[8] = "%s%s %s";  /* "%s%s %s" (was 0x10151e28) */
static const char g_hudStrEmpty[4] = " ";  /*   (was 0x10151e64) */

#define TEXT_COLOUR (g_hudFont.style[HUD_STYLE_COLOUR])
#define PANE(hud) HUD_PANE(hud)

/* Draws text at the position with the font, in the routine of the display mode. */
static void W9e_Text(HudPtr hud, const int32_t *pos, void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16(PANE(hud), pos[0], pos[1], (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    else
        Gfx_DrawText(PANE(hud), pos[0], pos[1], (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
}

/* A text in colour 0xc, leaving the colour 9. */
static void W9e_Line(HudPtr hud, const int32_t *pos, void *font, const char *text)
{
    TEXT_COLOUR = 0xc;
    W9e_Text(hud, pos, font, text);
    TEXT_COLOUR = 9;
}

// FUNCTION: HGSIM 0x100ce983
void __cdecl Hud_DrawMessageBlock(HudPtr hud)
{
    int32_t pos[2];
    char text[0x28];
    uint8_t colour = 0xc;
    const char *label = ((const char *)&g_hudLabelAt);
    void *font;
    int32_t height, half, target, who;

    if (hud->shown.s16 == 0)
        return;
    if (g_respawnState == 0 && g_chatTarget == -2)
        return;
    font = Cache_Load((char *)BYTES(g_hudFont.image), (char *)FILE_EXT(FX_FONT), 0);
    if (font == 0)
        return;
    height = Gfx_FontHeight((const uint8_t *)(font));
    half = height / 2;
    pos[0] = hud->anchor->x;
    pos[1] = hud->anchor->y;
    if (g_respawnState == 1) {
        g_screenNoiseX = 0;
        g_screenNoiseY = 0;
        if (Unit_SideOf(((s32a)g_selectedPlayer)) != 0)
            colour = 7;
        if ((UNIT(g_selectedPlayer)->flags.s16 & 6) != 0)
            label = g_text.dead;
        Crt_SPrintf(text, g_textChatFrom, g_text.tracking, UADDR(PTRTAB(g_selectedPlayer), name), label);
        TEXT_COLOUR = colour;
        W9e_Text(hud, pos, font, text);
        TEXT_COLOUR = 9;
    } else if (g_respawnState == 2) {
        g_screenNoiseX = 0;
        g_screenNoiseY = 0;
        TEXT_COLOUR = 0x1c;
        W9e_Text(hud, pos, font, g_text.pressSpacebarToRegenerateOr);
        TEXT_COLOUR = 9;
    } else if (g_respawnState == 3) {
        W9e_Line(hud, pos, font, g_text.waitingForRemotePlayers);
    }
    pos[1] += height + half;
    if (g_chatTarget == -2) {
        Name_Release((const uint32_t *)BYTES(g_hudFont.image), (const char *)FILE_EXT(FX_FONT));
        return;
    }
    target = g_chatTarget;
    if (target == -1) {
        W9e_Line(hud, pos, font, g_text.communication);
        Text_Underline(PANE(hud), (const uint8_t *)g_text.communication, pos[0], pos[1], font, 0x18);
        pos[1] += height + half;
        if (GAMECFG->teams == 0) {
            W9e_Line(hud, pos, font, g_text.enterSendToAllEsc);
        } else {
            W9e_Line(hud, pos, font, g_text.enterSendToAll);
            pos[1] += height;
            W9e_Line(hud, pos, font, g_text.ctrlFSendToFriendly);
            pos[1] += height;
            W9e_Line(hud, pos, font, g_text.ctrlESendToEnemy);
            pos[1] += height;
            W9e_Line(hud, pos, font, g_text.escToAbort);
        }
        pos[1] += height + half;
    } else if (target >= 0 && target <= 7) {
        who = target == ((s32a)g_playerSelf) ? -2 : target;
        if (who < 0)
            return;
        if (PTRTAB(who) == 0)
            return;
        if ((PTRTAB(who))->kind.s32 != 1)
            return;
        if ((UNIT(who)->flags.s16 & 0x4800) != 0)
            return;
        Crt_SPrintf(text, g_textChatTo, g_text.communication, UADDR(PTRTAB(who), name));
        W9e_Line(hud, pos, font, text);
        Text_Underline(PANE(hud), (const uint8_t *)text, pos[0], pos[1], font, 0x18);
        pos[1] += height + half;
        W9e_Line(hud, pos, font, g_text.enterToSendEscTo);
        pos[1] += height + half;
    }
    W9e_Line(hud, pos, font, (g_hudLine));
    Text_Frame(PANE(hud), (const uint8_t *)g_textWidestLine, pos[0], pos[1], font, 0x14);
    pos[0] = Text_Width((g_hudLine), font);
    Text_Underline(PANE(hud), ((const uint8_t *)g_hudStrEmpty), pos[0], pos[1], font, 0xc);
    Name_Release((const uint32_t *)BYTES(g_hudFont.image), (const char *)FILE_EXT(FX_FONT));
}
