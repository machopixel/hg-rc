#include "hud_draw.h"
#include "../data/hudobject.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "hudobj_replay.h"
#include "../ai/ai_state_2.h"
#include "hud_draw_7.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../fx/vec_length.h"
#include "weapon_muzzle.h"
#include "hud_draw_8.h"
#include "ai_choose.h"
#include "render_submit.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "cache_load.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/weapons.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/hud.h"
#include "hudobj.h"
#include "../data/texts.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/strings9.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "../menu/text_width.h"
#include "../misc/hudobj.h"
#include "../render/gfx_draw.h"
#include "../util/vec_length.h"
#include "../weapon/weapon_setup.h"
static const char g_readoutStrFmt30fM[8] = "%3.0f m";  /* %3.0f m (was 0x10151d20) */
static const char g_readoutStrEmpty[4] = " ";  /*   (was 0x10151d1c) */
static const char g_hudStrFmt3d[4] = "%3d";  /* %3d (was 0x10151e70) */
static const float g_aimKZeroC = 0.0f;  /* (was 0x1012bc70) */
static const double g_aimKZero = 0.0;  /* (was 0x1012bc18) */
static const double g_aimKThreeQuarters = 0.75;  /* (was 0x1012bc80) */
static const float g_aimKMinus15 = -15.0f;  /* (was 0x1012bc24) */
static const float g_aimK6 = 6.0f;  /* (was 0x1012bc68) */
static const float g_aimK1Point38 = 1.38f;  /* (was 0x1012bc6c) */
static const float g_aimK15 = 15.0f;  /* (was 0x1012bc28) */
static const double g_aimK0Point92 = 0.92;  /* (was 0x1012bc78) */

typedef double(__cdecl *W10cSqrtFn)(double);

typedef void(__cdecl *W10cMethodFn)(void *pane, uint32_t text);
typedef void *(__cdecl *W10cLoadFn)(void *name, void *key, uint32_t zero);
typedef void(__cdecl *W10cTextFn)(uint32_t target, uint32_t x, uint32_t y, void *font, const char *text,
                                   void *colours);

typedef int32_t(__cdecl *W10cHeightFn)(void *font);
typedef void(__cdecl *W10cText2Fn)(uint32_t target, int32_t x, int32_t y, void *font, const char *text,
                                    void *colours);

static void W10c_Text(void *target, int32_t x, int32_t y, void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(target), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(target), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
}

// FUNCTION: HGSIM 0x100cf96c
void __cdecl Hud_DrawSpeed(HudPtr pane)
{
    GearPtr rec;
    char text[0x44];     /* the original's buffer at ebp-0x48 (up to the next local at ebp-4) */
    void *font;
    int32_t speed, h, y, x;
    ScreenPoint *pos;

    if (pane->shown.s16 == 0)
        return;
    rec = UNIT(g_playerSelf)->gearRec;
    /* x87 at 53-bit precision: each product rounds to double, as here */
    speed = Render_Ftol(Vec_Length(rec->at548.f32, rec->at54c.f32,
                                     rec->at550.f32) *
                        (double)g_aimK6 * (double)g_aimK1Point38);
    if (!(rec->posX.value.f32 >= g_aimKZeroC)) {
        speed = (int32_t)(0u - (uint32_t)speed);
        g_hudFont.style[HUD_STYLE_COLOUR] = 0x14;
    } else {
        g_hudFont.style[HUD_STYLE_COLOUR] = 0xc;
    }
    Hud_DrawStance(pane);
    font = Cache_Load((char *)((void *)(uintptr_t)g_hudFont.image), (char *)((void *)FILE_EXT(FX_FONT)), (uint32_t *)(0));
    if (font == 0)
        return;
    h = Gfx_FontHeight((const uint8_t *)(font));
    Crt_SPrintf(text, (g_hudStrFmt3d), speed);     /* "%3d" */
    pos = (HUD_PANEL(18))->anchor;
    W10c_Text((void *)(uintptr_t)(pane->pane), pos->x, pos->y, font, text);
    pos = (HUD_PANEL(18))->anchor;
    W10c_Text((void *)(uintptr_t)(pane->pane), pos->x, (int32_t)((uint32_t)pos->y + (uint32_t)h), font,
              g_text.kph);
    y = Render_Ftol((double)g_screen.centreY * g_aimK0Point92);
    if (rec->flags & 1) {
        if (rec->cockpitLayout.u32 == 0) {
            W10c_Text(&g_screen.pane, 1, y, font, g_text.wheelsOn);
        } else {
            g_hudFont.style[HUD_STYLE_COLOUR] = 4;
            x = Render_Ftol((double)(*(s32a *)&g_screen.width) * g_aimKThreeQuarters);
            W10c_Text(&g_screen.pane, x, y, font, g_text.wheelsOn);
        }
    }
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    Name_Release((const uint32_t *)g_hudFont.image, (const char *)FILE_EXT(FX_FONT));
}

typedef void(__cdecl *W10cLineFn)(void *surface, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t zero,
                                  uint32_t colour);

/* one line on the surface 0x109e3e00: 0x100ef727 with the colour word */
static void W10c_Line(int32_t x1, int32_t y1, int32_t x2, int32_t y2, const uint16_t *colour)
{
    W30_Line((&g_screen.pane), x1, y1, x2, y2, 0, *colour);
}

/* a chevron of three lines at (x, y), opening up (s = 1: y + 2 / y + 5) or down (s = -1) */
static void W10c_Chevron(int32_t x, int32_t y, int32_t s, const uint16_t *colour)
{
    W10c_Line(x - 5, y + 2 * s, x + 5, y + 2 * s, colour);
    W10c_Line(x + 5, y + 2 * s, x, y + 5 * s, colour);
    W10c_Line(x, y + 5 * s, x - 5, y + 2 * s, colour);
}

// FUNCTION: HGSIM 0x100c83ed
void __cdecl Hud_DrawRateArrows(float rate, int32_t x, int32_t y)
{
    double mid = g_aimKZero;

    if (!((double)rate >= mid)) {
        W10c_Chevron(x, y, 1, &g_hudColours[0xa]);
        if (g_hudBlink.chevronSecond != 0)
            W10c_Chevron(x, y, -1, &g_hudColours[4]);
    } else if ((double)rate > mid) {
        W10c_Chevron(x, y, -1, &g_hudColours[0xa]);
        if (g_hudBlink.chevronSecond != 0)
            W10c_Chevron(x, y, 1, &g_hudColours[4]);
    } else {
        W10c_Chevron(x, y, -1, &g_hudColours[4]);
        W10c_Chevron(x, y, 1, &g_hudColours[4]);
    }
    g_hudBlink.chevronSecond = (uint32_t)((int32_t)(g_hudBlink.chevronSecond + 1) % 2);
}

typedef void(__cdecl *W10cGaugeTextFn)(void *surface, int32_t x, int32_t y, void *font, const char *text,
                                       void *colours);
typedef void *(__cdecl *W10cGaugeLoadFn)(uint32_t name, uint32_t ext, uint32_t zero);

/* the weapon label box at (x, y) with its pointer line */
static void W10c_GaugeBox(int32_t x, int32_t y)
{
    W10c_Line(x, y + 10, x + 20, y + 10, &g_hudColours[0xa]);
    W10c_Line(x + 20, y + 10, x + 20, y + 12, &g_hudColours[0xa]);
    W10c_Line(x + 20, y + 12, x, y + 12, &g_hudColours[0xa]);
    W10c_Line(x, y + 12, x, y + 10, &g_hudColours[0xa]);
    W10c_Line(x + 20, y + 12, x + 32, y - 4, &g_hudColours[8]);
}

/* the text with the font [0x109b98c0] by the display mode (0x100f2f01 / 0x100f1e10 / 0x100ecea6), colours 0x109b9920 */
static void W10c_GaugeText(int32_t x, int32_t y, void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16((&g_screen.pane), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
    else
        Gfx_DrawText((&g_screen.pane), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    Name_Release((const uint32_t *)g_statusText, (const char *)FILE_EXT(FX_FONT));
}

// FUNCTION: HGSIM 0x100c8ba7
void __cdecl Hud_DrawWeaponGauge(UnitPtr obj, int32_t x, int32_t y, const uint8_t *weapon)
{
    char text[0x50];          /* the original's 0x50-byte buffer at ebp-0x50 */
    GearPtr rec = UNIT(g_playerSelf)->gearRec;
    uint32_t sel = obj->selection.u32, mode; WSlotPtr slot;
    float range, off;
    void *font;
    int32_t w;
    double d;

    if (sel == 0 || (sel & 0x1000) != 0)
        return;
    mode = sel & 0xf00;
    if (!((mode == 0x200 || mode == 0x400) && (uint8_t)WDEF(weapon)->sound2[0] != 0))
        return;
    slot = WSLOT_AT(rec->slots, rec->selectedSlot.u32);
    if (slot->at020.s32 == -2)
        return;
    if ((WDEF(weapon)->flags86.u & 0x40) != 0) {
        /* guided weapon: range to the target, the closing rate arrows and the range text */
        range = (float)Weapon_SetupAim(obj, (int)mode, (int)(sel & 0xff));
        font = Cache_Load((char *)(g_statusText), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0));
        d = (double)range - (double)obj->targetRange2.f32 / g_aimKHundred;
        off = (float)d;
        if (d > (double)g_aimKMinus15 && !(off >= g_aimK15)) {
            Hud_DrawRateArrows(0.0f, x - 10, y);
            g_hudFont.style[HUD_STYLE_COLOUR] = 7;
        } else {
            Hud_DrawRateArrows(off, x - 10, y);
            g_hudFont.style[HUD_STYLE_COLOUR] = 0xf;
        }
        W10c_GaugeBox(x, y);
        if (!((double)range * g_aimKHundred >= (double)WDEF(weapon)->range.f)) {
            if (range > g_aimKZeroB)
                Crt_SPrintf(text, (g_readoutStrFmt30fM), (double)range);
            else
                Crt_SPrintf(text, (g_readoutStrEmpty));
        } else {
            Crt_SPrintf(text, g_text.outOfRange);
        }
        x -= 5;
        W10c_GaugeText(x, y, font, text);
        return;
    }
    if ((WDEF(weapon)->flags86.u & 1) != 0) {
        /* locking weapon: the lock state text of the own unit's record */
        if ((rec->stateFlags & 0x80) != 0)
            Crt_SPrintf(text, g_text.locked);
        else if ((rec->stateFlags & 0x40) != 0)
            Crt_SPrintf(text, g_text.locking);
        else
            return;
        W10c_GaugeBox(x, y);
        font = Cache_Load((char *)(g_statusText), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0));
        g_hudFont.style[HUD_STYLE_COLOUR] = 7;
        x -= 10;
        W10c_GaugeText(x, y, font, text);
        return;
    }
    /* out of range: the warning text every third frame */
    range = obj->targetRange2.f32;
    if (!(range > WDEF(weapon)->range.f))
        return;
    if (g_hudBlink.rangeWarnFrame == 1) {
        font = Cache_Load((char *)(g_statusText), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0));
        g_hudFont.style[HUD_STYLE_COLOUR] = 7;
        Crt_SPrintf(text, g_text.outOfRange);
        w = Text_Width(text, font);
        x += 0x3c;
        y -= 0x1e;
        W10c_Line(x + 20, y - 10, x + w + 20, y - 10, &g_hudColours[0xa]);
        W10c_Line(x, y, x + 20, y - 10, &g_hudColours[0xa]);
        W10c_GaugeText(x + 20, y - 20, font, text);
    }
    g_hudBlink.rangeWarnFrame = (uint32_t)((int32_t)(g_hudBlink.rangeWarnFrame + 1) % 3);
}
