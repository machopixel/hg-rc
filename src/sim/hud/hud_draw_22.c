#include "../net/net_send.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "hud_draw_5.h"
#include "../util/access.h"
#include "../ai/hud_draw_2.h"
#include "../ai/ai_aim.h"
#include "../ai/ai_set.h"
#include "hud_list.h"
#include "pane_draw.h"
#include "../files/crt_f.h"
#include "hud_draw_9.h"
#include "cache_load.h"
#include "ai_choose.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/labels.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../core/time_format.h"
#include "../core/time_format_2.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "hud_draw_17.h"
#include "../menu/pause_draw.h"
#include "../render/gfx_draw.h"
#include "../files/image_blit_2.h"
static const char g_textRatingLine2[8] = "%s: %i";  /* "%s: %i" (was 0x10151e20) */
static const char g_textRatingLine[8] = "%s: %i";  /* "%s: %i" (was 0x10151e18) */
static const char g_textMissionEnd3[8] = "%s%s";  /* "%s%s" (was 0x10151e10) */
static const char g_textMissionEnd4[8] = "%s%s";  /* "%s%s" (was 0x10151e08) */
static const char g_textMissionEnd2[8] = "%s%s";  /* "%s%s" (was 0x10151e00) */
static const char g_textTimeElapsed[8] = "%s%s";  /* "%s%s" (was 0x10151df8) */
static const char g_textTimeLeft[8] = "%s%s";  /* "%s%s" (was 0x10151df0) */


// FUNCTION: HGSIM 0x100d422f
void __cdecl Hud_DrawWeaponSlot(HudPtr panel)
{
    WSlotPtr slot;
    int32_t now;
    void *image;

    if (panel->shown.s16 == 0 || panel->view.s32 < 0)
        return;
    slot = WSLOT_AT((UNIT(g_playerSelf)->gearRec)->slots, (uint32_t)panel->view.s32);
    if (slot->weaponKind.s32 < 0)
        return;
    now = ((s32a)g_simTime);
    if (Cache_Load((char *)(g_hudFont.image), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0)) == 0)
        return;
    if (panel->shown.s16 != 0 && now > panel->at008.s32) {
        image = Cache_Load(g_hudShapeNames[0xe], (char *)FILE_EXT(FX_SHP), (uint32_t *)(0));
        if (image != 0) {
            W30_Shape((void *)(panel->pane), (const uint8_t *)(image), 0, 0, 0);
            Name_Release((const uint32_t *)(const void *)g_hudShapeNames[0xe], (const char *)FILE_EXT(FX_SHP));
        }
    }
    Name_Release((const uint32_t *)(g_hudFont.image), (const char *)FILE_EXT(FX_FONT));
}

typedef int(__cdecl *W23hTextFn)(uint32_t surface, int32_t x, int32_t y, void *font, const char *text, void *pal);

/* one text line through the display's text routine */
static void W23h_Text(void *surface, int32_t x, int32_t y, void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(surface), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(surface), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
}

// FUNCTION: HGSIM 0x100ce586
void __cdecl Hud_DrawSidePanel(HudPtr panel)
{
    char line[0x100];
    int32_t pos[2], height, half, i;
    void *font;
    UnitPtr unit;

    if (panel->shown.s16 == 0 || g_sidePanelMode == 0)
        return;
    font = Cache_Load((char *)(g_hudFont.image), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0));
    if (font == 0)
        return;
    height = Gfx_FontHeight((const uint8_t *)(font));
    pos[0] = panel->anchor->x;
    pos[1] = panel->anchor->y;
    pos[0] = panel->at0b4.s32;
    pos[1] = panel->at0b8.s32;
    g_hudLayout.quad[2].y = (int32_t)(panel->at0d0.u32 + g_panelSlide.offset + 0x42);
    g_hudLayout.quad[3].y = (int32_t)(panel->at0d0.u32 + g_panelSlide.offset + 0x42);
    /* 1.2 (0x100b26e6) no longer reads the player's gear block here (1.0 read it unused) */
    Image_BlitNamedTo(0, g_panelSlide.offset, g_hudShapeNames[0x5], (void *)((uint8_t *)&g_panelRects2[15]));
    if (g_panelSlide.order != 0) {
        g_panelSlide.offset = (uint32_t)(int32_t)((int32_t)g_panelSlide.offset + ((int32_t)(g_panelSlide.speed * g_frameTime) >> 16));     /* imul, sar */
        half = g_cockpit.slideLimit[g_language] / 2;
        if (((int32_t)g_panelSlide.offset) >= half)
            g_panelSlide.offset = (uint32_t)(int32_t)(g_cockpit.slideLimit[g_language] / 2);
    } else {
        g_panelSlide.offset = (uint32_t)(int32_t)((int32_t)g_panelSlide.offset - ((int32_t)(g_panelSlide.speed * g_frameTime) >> 16));
        if (((int32_t)g_panelSlide.offset) <= g_cockpit.slideLimit[g_language])
            g_panelSlide.offset = (uint32_t)(int32_t)(g_cockpit.slideLimit[g_language]);
    }
    Image_BlitNamedTo(0, 0, g_hudShapeNames[0x4], (void *)(uintptr_t)(panel->pane));
    if (g_sidePanelMode == 1) {
        Hud_DrawMissionList(panel, pos, (void *)font);
    } else {
        for (i = 0; i < g_unitCount; i++) {
            unit = PTRTAB(i);
            if (unit == 0)
                break;
            if ((unit->flags.s16 & 0x4800) != 0)
                continue;
            Crt_SPrintf(line, g_textRatingLine2, UADDR(unit, name),
                         (int)g_w34Rating[i]);
            pos[1] += height;
            g_hudFont.style[HUD_STYLE_COLOUR] = 0xc;
            W23h_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], font, line);
            g_hudFont.style[HUD_STYLE_COLOUR] = 9;
        }
    }
    Name_Release((const uint32_t *)(g_hudFont.image), (const char *)FILE_EXT(FX_FONT));
}

// FUNCTION: HGSIM 0x100cde94
void __cdecl Hud_DrawObjectivesScreen(HudPtr panel)
{
    char line[0x100];
    int32_t pos[2], height, half, i;
    MissionSide *status;
    UnitPtr unit;
    void *font;

    line[0] = 0;    /* the original draws this line unwritten for status 1 or above 4 */
    if (panel->shown.s16 == 0 || g_panelSlide.state == 0)
        return;
    status = &g_missions.sides[g_ownSide];
    font = Cache_Load((char *)(g_hudFont.image), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0));
    if (font == 0)
        return;
    height = Gfx_FontHeight((const uint8_t *)(font));
    half = height / 2;
    pos[0] = panel->anchor->x;
    pos[1] = panel->anchor->y;
    if (g_panelSlide.state == 1) {
        g_hudFont.style[HUD_STYLE_COLOUR] = 0x14;
        W23h_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], font, g_text.missionObjectives);
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
        Text_Underline(HUD_PANE(panel), (const uint8_t *)g_text.missionObjectives, pos[0], pos[1], font, 0x14);
        pos[1] += height + half;
        Hud_ListObjectives(panel, pos, (void *)font, 1);
        pos[1] += half;
        Hud_ListObjectives(panel, pos, (void *)font, 2);
        pos[1] += half;
        Hud_ListObjectives(panel, pos, (void *)font, 4);
        Hud_ListObjectives(panel, pos, (void *)font, 0);
        pos[1] += half;
        Hud_ListObjectives(panel, pos, (void *)font, 8);
        pos[0] = panel->anchor->x;
        pos[1] += height + half;
        switch (status->outcome) {
        case 0:
            if (status->timeLimit > 0)
                Crt_SPrintf(line, g_textTimeLeft, g_text.timeRemaining,
                             Time_FormatFrames((status->timeLimit + status->startTime) * 0xb5 - ((s32a)g_simTime)));
            else
                Crt_SPrintf(line, g_textTimeElapsed, g_text.elapsedTime,
                             Time_FormatFrames(((s32a)g_simTime) - status->startTime * 0xb5));
            break;
        case 2:
            Crt_SPrintf(line, g_textMissionEnd2, g_text.completedAt,
                         Time_FormatHms(status->endTime));
            break;
        case 3:
            Crt_SPrintf(line, g_textMissionEnd3, g_text.incompletedAt,
                         Time_FormatHms(status->endTime));
            break;
        case 4:
            Crt_SPrintf(line, g_textMissionEnd4, g_text.outOfTimeAt,
                         Time_FormatHms(status->endTime));
            break;
        }
        g_hudFont.style[HUD_STYLE_COLOUR] = 0x14;
        W23h_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], font, line);
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    } else {
        for (i = 0; i < g_unitCount; i++) {
            unit = PTRTAB(i);
            if (unit == 0)
                break;
            if ((unit->flags.s16 & 0x4800) != 0)
                continue;
            Crt_SPrintf(line, g_textRatingLine, UADDR(unit, name),
                         (int)g_w34Rating[i]);
            pos[1] += height;
            g_hudFont.style[HUD_STYLE_COLOUR] = 0xc;
            W23h_Text((void *)(uintptr_t)(panel->pane), pos[0], pos[1], font, line);
            g_hudFont.style[HUD_STYLE_COLOUR] = 9;
        }
    }
    Name_Release((const uint32_t *)(g_hudFont.image), (const char *)FILE_EXT(FX_FONT));
}
