#include "../data/scenenode.h"
#include "../ai/hud_draw.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "render_submit.h"
#include "../world/obj_ray.h"
#include "../misc/fns_1004.h"
#include "pane_angle.h"
#include "ai_choose.h"
#include "../ai/target_node.h"
#include "hud_draw_7.h"
#include "../fx/palette_load.h"
#include "../world/str_compare.h"
#include "../files/crt_f.h"
#include "cache_load.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "hudobj.h"
#include "../data/texts.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../ai/group_leader_3.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "../menu/text_draw.h"
#include "../menu/text_width.h"
#include "../misc/hudobj.h"
#include "../render/gfx_draw.h"
#include "../view/view_transform.h"
static const char g_readoutStrFmt3ldm[8] = "\n%3ldm";  /* \n%3ldm (was 0x10151d04) */
static const char g_readoutStrFmt22fk[8] = "\n%2.2fk";  /* \n%2.2fk (was 0x10151cfc) */
static const float g_aimKThousand = 1000.0f;  /* (was 0x1012bbf0) */
static const float g_aimK20 = 20.0f;  /* (was 0x1012bbfc) */
static const double g_aimK0Point91 = 0.91;  /* (was 0x1012bc08) */

/* The loader, sprintf, strlen and the HUD 2D library. */
typedef void(__cdecl *W12rLineFn)(uint32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t);
typedef void(__cdecl *W12rPaneTextFn)(uint8_t *pane, const char *text);

typedef union {
    float f;
    uint32_t u;
} W12rBits;

static float W12R_F(uint32_t u)
{
    W12rBits b;

    b.u = u;
    return b.f;
}

static void W12R_PaneText(HudPtr pane, const char *text)
{
    HudObj_Method114(pane, text);
}

static void W12R_Line(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    W30_Line(&g_screen.pane, x1, y1, x2, y2, 0, (uint32_t)g_hudColours[9]);
}

/* the colour of a side: 0 -> 15, 1 -> 4, 2 -> 20, else unchanged */
static int32_t W12R_SideColour(int side, int32_t colour)
{
    return side == 0 ? 0xf : side == 1 ? 4 : side == 2 ? 0x14 : colour;
}

// FUNCTION: HGSIM 0x100c7120
void __cdecl Hud_DrawTargetPane(HudPtr pane)
{
    char text[0x40];
    int32_t colour = 0xc, range, w, h = 0, t;
    int32_t rank = 0;                   /* start values: other kinds, and 0x400 without its object */
    uint32_t pos[3] = {0, 0, 0}, size = 0;
    uint32_t target, kind, idx;
    const uint8_t *font;
    GearPtr rec;
    int onscreen;

    if (pane->shown.s16 == 0)
        return;
    rec = UNIT(g_playerSelf)->gearRec;
    target = (rec->unit)->selection.u32;
    kind = target & 0xf00;
    idx = target & 0xff;
    if (kind == 0 || (target & 0x1000) != 0)
        return;
    if (g_readout.target != target)
        g_readout.until = 0;
    if (g_readout.mode == 2) {
        g_readout.until = g_simTime + 0x16a;
        W12R_PaneText(pane, (const char *)g_text.outOfRange);
    } else if (g_readout.mode != 0) {
        g_readout.until = g_simTime + 0x16a;
        if (kind == 0x100)
            W12R_PaneText(pane, (const char *)g_nav.points[idx].label);
        else if (kind == 0x200)
            W12R_PaneText(pane, (const char *)UADDR(PTRTAB(idx), name2));
        else if (kind == 0x400)
            W12R_PaneText(pane, (const char *)TGT_AT(idx)->label);
        else
            W12R_PaneText(pane, (const char *)g_readout.emptyA);
        if ((int8_t)pane->name[0] == 0)
            W12R_PaneText(pane, (const char *)g_text.contentsUnknown);
    }
    if (g_readout.until == 0 || (int32_t)g_simTime > (int32_t)g_readout.until) {
        g_readout.until = 0;
        if (kind == 0x100) {
            int16_t flags = (int16_t)g_nav.points[idx].flags;

            if ((flags & 0x20) == 0 && (flags & 0x100) != 0)
                W12R_PaneText(pane, (const char *)g_text.unknown);
            else if (Str_Length(g_nav.points[idx].name) == 0)
                W12R_PaneText(pane, (const char *)g_text.wayPoint);
            else
                W12R_PaneText(pane, (const char *)g_nav.points[idx].name);
        } else if (kind == 0x400) {
            int16_t flags = TGT_AT(idx)->flags.s16;

            if ((flags & 0x20) == 0 && (flags & 0x100) != 0) {
                if (*((int8_t *)g_readoutText) == 0)
                    Str_Copy((g_readoutText), g_text.unknown);
                W12R_PaneText(pane, (const char *)g_readoutText);
            } else {
                if (Str_Length((const char *)TGT_AT(idx)->name) == 0)
                    W12R_PaneText(pane, (const char *)g_text.installation);
                else
                    W12R_PaneText(pane, (const char *)TGT_AT(idx)->name);
                if (g_readout.flag != 0)
                    g_readout.flag = 0;
            }
        } else if (kind == 0x200) {
            int16_t flags = UNIT(idx)->flags.s16;

            if ((flags & 0x20) == 0 && (flags & 0x100) != 0) {
                W12R_PaneText(pane, (const char *)g_text.unknown);
            } else {
                if (Str_Length((const char *)(uintptr_t)(UADDR(PTRTAB(idx), name))) == 0)
                    W12R_PaneText(pane, (const char *)g_text.gear);
                else
                    W12R_PaneText(pane, (const char *)UADDR(PTRTAB(idx), name));
                if (g_readout.flag != 0)
                    g_readout.flag = 0;
            }
        } else {
            W12R_PaneText(pane, (const char *)g_readout.emptyB);
        }
    }
    if (kind == 0x400)
        colour = W12R_SideColour(Target_SideOf((int)idx), colour);
    else if (kind == 0x200)
        colour = W12R_SideColour(Unit_SideOf((int)idx), colour);
    else if (kind == 0x100)
        colour = ((int16_t)g_nav.points[idx].flags & 0x20) == 0 ? 0x18 : 0x1c;
    font = ((const uint8_t *)Cache_Load((char *)(g_statusText), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0)));
    if (font == 0)
        return;
    range = Render_Ftol((double)(rec->unit)->targetRange2.f32) / 100;
    if (range > 1000) {
        Crt_SPrintf(text, (g_readoutStrFmt22fk), (double)range / (double)g_aimKThousand);
    } else {
        if (range < 0)
            range = 0;
        Crt_SPrintf(text, (g_readoutStrFmt3ldm), range);
    }
    if (kind == 0x200) {
        UnitPtr u = PTRTAB(idx);

        pos[0] = u->posX.u32;
        pos[1] = u->posY.u32;
        pos[2] = u->posZ.u32;
        size = u->gearRec->radius.u32;
        rank = (int32_t)(u->gearRec->atbdf.u32 - rec->atbe3.u32);
        if (rank > 4)
            rank = 4;
    } else if (kind == 0x400) {
        NodePtr obj;

        rank = -1;
        obj = Target_OfCurrent();
        if (obj != 0) {
            W12rBits b;

            b.f = Obj_GetSphere((void *)obj->object, &pos[0], &pos[2 - 1], &pos[2]);
            size = b.u;
        }
    }
    onscreen = View_TransformPoint((float *)&pos[0], (float *)&pos[1], (float *)&pos[2]);
    g_readout.x = (uint32_t)Render_Ftol((double)W12R_F(pos[0]));
    g_readout.y = (uint32_t)Render_Ftol((double)W12R_F(pos[1]));
    if (onscreen != 0) {
        W12rBits s;
        int32_t x, y;

        s.f = (float)((double)g_camera->projScaleX.f32 * (double)W12R_F(size) / (double)W12R_F(pos[2]));
        if ((double)(int32_t)g_radarImage.size * (double)g_aimKFour > (double)s.f)
            s.f = (float)((double)(int32_t)g_radarImage.size * (double)g_aimKFour);
        size = s.u;
        g_panelRects2[12].left = (int32_t)(uint32_t)Render_Ftol((double)s.f * (double)g_aimKHalf + (double)W12R_F(pos[0]));
        g_panelRects2[12].top = (int32_t)(uint32_t)Render_Ftol(((double)W12R_F(pos[1]) - (double)s.f * (double)g_aimKHalf) -
                                                (double)(int32_t)(g_language + 1) * (double)g_aimK20);
        g_panelRects2[12].right = (int32_t)((uint32_t)g_panelRects2[12].left + 0x8cu);
        (*(u32a *)&g_panelRects2[12].bottom) = (*(u32a *)&g_panelRects2[12].top) + 0x3c;
        font = ((const uint8_t *)Cache_Load((char *)(g_statusText), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0)));
        if (rank > 0 && (*(u32a *)(((uint8_t *)g_readoutRanks + 0x4) + ((uint32_t)rank * 0x1d))) < (uint32_t)range) {
            w = Text_Width(g_text.noData, (void *)font) + 2;
            t = Text_Width(g_text.noData, (void *)font) + 2;
            if (w < t)
                w = Text_Width(g_text.noData, (void *)font) + 2;
        } else {
            w = Text_Width((const char *)(pane->name), (void *)font) + 2;
            t = Text_Width(text, (void *)font) + 2;
            if (w < t)
                w = Text_Width(text, (void *)font) + 2;
        }
        h = Gfx_FontHeight(font) << 1;
        Name_Release((const uint32_t *)g_statusText, (const char *)FILE_EXT(FX_FONT));
        x = (int32_t)(*(u32a *)&g_panelRects2[12].left);
        y = (int32_t)(*(u32a *)&g_panelRects2[12].top);
        W12R_Line(x - 2, y - 2, x + w, y - 2);
        x = (int32_t)(*(u32a *)&g_panelRects2[12].left);
        y = (int32_t)(*(u32a *)&g_panelRects2[12].top);
        W12R_Line(x + w, y - 2, x + w, y + h);
        x = (int32_t)(*(u32a *)&g_panelRects2[12].left);
        y = (int32_t)(*(u32a *)&g_panelRects2[12].top);
        W12R_Line(x + w, y + h, x - 2, y + h);
        x = (int32_t)(*(u32a *)&g_panelRects2[12].left);
        y = (int32_t)(*(u32a *)&g_panelRects2[12].top);
        W12R_Line(x - 2, y + h, x - 2, y - 2);
        x = (int32_t)(*(u32a *)&g_panelRects2[12].left);
        y = (int32_t)(*(u32a *)&g_panelRects2[12].top);
        W12R_Line(x - 2, y + h, Render_Ftol((double)W12R_F(pos[0])),
                  Render_Ftol((double)W12R_F(pos[1])) - Render_Ftol((double)s.f / (double)g_aimKFour));
    } else {
        g_panelRects2[12].left = (int32_t)(uint32_t)Render_Ftol((double)(int32_t)g_screen.width * g_aimK0Point8);
        g_panelRects2[12].top = (int32_t)(uint32_t)Render_Ftol((double)(int32_t)g_screen.height * g_aimK0Point91);
        (*(u32a *)&g_panelRects2[12].right) = g_screen.width;
        (*(u32a *)&g_panelRects2[12].bottom) = g_screen.height;
    }
    if (g_screenNoiseY != 0 && Rand_Mod(100) < 0x46) {
        Text_DrawWrapped(pane->pane, g_readout.emptyC, (void *)font);
    } else if (rank <= 0 || (*(u32a *)(((uint8_t *)g_readoutRanks + 0x4) + ((uint32_t)rank * 0x1d))) > (uint32_t)range) {
        g_hudFont.style[HUD_STYLE_COLOUR] = (uint8_t)colour;
        if (g_textMultiByte != 0)
            Gfx_DrawText16(pane->pane, 0, 0, font, (const uint8_t *)pane->name, (const uint8_t *)g_hudFont.style);
        else
            Gfx_DrawText(pane->pane, 0, 0, font, (const uint8_t *)pane->name, (const uint8_t *)g_hudFont.style);
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
        g_hudFont.style[HUD_STYLE_COLOUR] = 0xf;
        Text_DrawWrapped(pane->pane, text, (void *)font);
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    } else {
        g_hudFont.style[HUD_STYLE_COLOUR] = (uint8_t)colour;
        Gfx_DrawText(pane->pane, 0, 0, font, (const uint8_t *)(g_text.noData),
                                       (const uint8_t *)g_hudFont.style);
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    }
    Name_Release((const uint32_t *)g_statusText, (const char *)FILE_EXT(FX_FONT));
    g_readout.target = (rec->unit)->selection.u32;
}