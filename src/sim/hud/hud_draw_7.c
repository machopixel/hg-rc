#include "hud_draw_4.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "hud_draw_2.h"
#include "hud_draw_9.h"
#include "hud_draw_12.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "render_submit.h"
#include "../misc/fns_1004.h"
#include "ai_choose.h"
#include "../ai/target_node.h"
#include "hud_draw_7.h"
#include "../fx/palette_load.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "../files/crt_f.h"
#include "cache_load.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/range.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../ai/group_leader_3.h"
#include "../ai/target_check.h"
#include "../crt/crt_f_4.h"
#include "../crt/math_abs.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "../menu/text_width.h"
#include "../render/gfx_draw.h"
#include "../files/image_blit_2.h"
#include "../view/view_transform.h"
static const char g_strFmtSFmtSD[8] = "%s%s";  /* %s%s (was 0x10144fdc) */
static const char g_strFmtSFmtSC[8] = "%s%s";  /* %s%s (was 0x10144fbc) */
static const char g_strFmtSFmt30fmB[12] = "%s%3.0fm";  /* %s%3.0fm (was 0x10144ff0) */
static const char g_strFmtSFmt30fm[12] = "%s%3.0fm";  /* %s%3.0fm (was 0x10144fd0) */
static const char g_strFmtSFmt22fkB[12] = "%s%2.2fk";  /* %s%2.2fk (was 0x10144fe4) */
static const char g_strFmtSFmt22fk[12] = "%s%2.2fk";  /* %s%2.2fk (was 0x10144fc4) */
static const float g_markerTextY = 45.0f;
static const float g_markerTextX = 20.0f;
static const float g_markerRangeUnit = 100.0f;
static const float g_markerRangeLimit = 1000.0f;
static const double g_markerKilometre = 1000.0;

/* The loader, sprintf, strlen and the HUD 2D library. */
typedef void(__cdecl *W13mLineFn)(uint32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t);
typedef void(__cdecl *W13mTextFn)(uint32_t, int32_t, int32_t, uint32_t, const char *, uint32_t);

#define W13M_SURFACE (&g_screen.pane)
#define W13M_CORNER ((void *)&g_panelRects2[20])

static void W13M_Text(void *surface, int32_t x, int32_t y, const void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(surface), x, y, font, (const uint8_t *)(text), (const uint8_t *)g_hudFont.style);
    else
        Gfx_DrawText((void *)(surface), x, y, font, (const uint8_t *)(text), (const uint8_t *)g_hudFont.style);
}

static void W13M_Line(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    W30_Line(W13M_SURFACE, x1, y1, x2, y2, 0, (uint32_t)g_hudColours[0xc]);
}

/* The waypoint's name line: the language text [0x101c4ed0] alone, or followed by the entry's name. */
static void W13M_NameText(char *text, uint32_t idx, const void *fmt)
{
    const char *name = g_nav.points[idx].name;

    if (Str_Length(name) == 0)
        Crt_SPrintf(text, g_text.wayPoint2);
    else
        Crt_SPrintf(text, ((const char *)(fmt)), g_text.wayPoint2, name);
}

/* The range line: [0x1015e4c4] / 100 in metres, or in thousands above 1000 (compared before rounding to a float). */
static void W13M_RangeText(char *text, const void *fmt_k, const void *fmt_m)
{
    double q = (double)g_navAnswer.distance / (double)g_markerRangeUnit;
    float range = (float)q;

    if (q > (double)g_markerRangeLimit)
        Crt_SPrintf(text, ((const char *)(fmt_k)), g_text.range,
                     (double)range / g_markerKilometre);
    else
        Crt_SPrintf(text, ((const char *)(fmt_m)), g_text.range, (double)range);
}

/* The waypoint marker on screen: the marker, the two texts in a box and a line to the point. */
static void W13M_Boxed(uint32_t idx, float px, float py, char *name)
{
    char text[0x100];
    void *font;
    int32_t x, y, w, h, t;

    t = Render_Ftol((double)py);
    Image_BlitNamed((uint32_t)Render_Ftol((double)px), (uint32_t)t, name);
    font = Cache_Load((char *)(g_statusText), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0));
    if (font == 0)
        return;
    x = Render_Ftol((double)px + (double)g_markerTextX);
    y = Render_Ftol((double)py - (double)g_markerTextY);
    g_hudFont.style[HUD_STYLE_COLOUR] = 0x1c;
    W13M_NameText(text, idx, (const void *)g_strFmtSFmtSC);
    W13M_Text(W13M_SURFACE, x, y, (const void *)(font), text);
    w = Text_Width(text, (void *)font) + 2;
    h = Gfx_FontHeight(font);
    g_hudFont.style[HUD_STYLE_COLOUR] = 0xf;
    W13M_RangeText(text, (const void *)g_strFmtSFmt22fk, (const void *)g_strFmtSFmt30fm);
    W13M_Text(W13M_SURFACE, x, y + h, (const void *)(font), text);
    if (w < Text_Width(text, (void *)font) + 2)
        w = Text_Width(text, (void *)font) + 2;
    h = h * 2 + 2;
    x -= 2;
    y -= 2;
    W13M_Line(x, y, x + w, y);
    W13M_Line(x + w, y, x + w, y + h);
    W13M_Line(x + w, y + h, x, y + h);
    W13M_Line(x, y + h, x, y);
    t = Render_Ftol((double)py) - 10;
    W13M_Line(x, y + h, Render_Ftol((double)px), t);
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    Name_Release((const uint32_t *)g_statusText, (const char *)FILE_EXT(FX_FONT));
}

/* The waypoint off screen (or close to the aim point): the two texts in the corner. */
static void W13M_Corner(uint32_t idx)
{
    char text[0x100];
    uint8_t *font = ((uint8_t *)Cache_Load((char *)(g_hudFont.image), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0)));

    if (font == 0)
        return;
    g_hudFont.style[HUD_STYLE_COLOUR] = 0xf;
    W13M_NameText(text, idx, (const void *)g_strFmtSFmtSD);
    W13M_Text(W13M_CORNER, 0, 0, (const void *)font, text);
    W13M_RangeText(text, (const void *)g_strFmtSFmt22fkB, (const void *)g_strFmtSFmt30fmB);
    W13M_Text(W13M_CORNER, 0, 0xf, (const void *)font, text);
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    Name_Release((const uint32_t *)g_hudFont.image, (const char *)FILE_EXT(FX_FONT));
}

// FUNCTION: HGSIM 0x10063529
void __cdecl Hud_DrawMarkers(GearPtr holder)
{
    UnitPtr obj = holder->unit;
    uint32_t target = obj->navSelection.u32;
    uint32_t idx;

    if (target != 0 && (target & 0x1000) == 0) {
        char name[16]; /* the original's buffer size, as in Hud_DrawNavLabelText */
        int32_t counter = (int32_t)g_hudBlink.markerCounter;
        float px, py, pz;

        idx = target & 0xff;
        g_hudBlink.markerCounter = (uint32_t)counter + 1;
        Str_Copy(name, g_hudShapeNames[0x3f + counter % 7]);
        px = obj->at104;
        py = obj->at108;
        pz = obj->at10c;
        Target_Relative();
        if (g_nav.points[idx].state != 0) {
            if (View_TransformPoint(&px, &py, &pz) != 0 &&
                (Math_AbsInt_100fd100(Render_Ftol((double)px - (double)((int32_t)g_readout.x))) > 0x1e ||
                 Math_AbsInt_100fd100(Render_Ftol((double)py - (double)((int32_t)g_readout.y))) > 0x1e))
                W13M_Boxed(idx, px, py, name);
            else
                W13M_Corner(idx);
        }
    }
    target = obj->selection.u32;
    if (target != 0 && (target & 0x1000) == 0) {
        idx = target & 0xff;
        target &= 0xf00;
        if (target == 0x200) {
            int kind = Unit_SideOf((int)idx);

            Hud_DrawUnitMarker(PTRTAB(idx), kind);
        } else if (target == 0x400) {
            int kind = Target_SideOf((int)idx);

            Hud_MarkObject(idx, (NodePtr)Target_OfCurrent(), kind);
        }
    }
    if (target != 0x100)
        Hud_DrawNavLabelText(holder);
}
