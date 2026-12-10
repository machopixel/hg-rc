#include <string.h>
#include "../data/gearblock.h"
#include "hud_draw_12.h"
#include "../data/units.h"
#include "hud_radar.h"
#include "hud_draw_9.h"
#include "render_submit.h"
#include "../gear/sound_pan.h"
#include "../misc/fns_1004.h"
#include "ai_choose.h"
#include "../ai/target_node.h"
#include "hud_draw_7.h"
#include "../fx/palette_load.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "hud_draw_2.h"
#include "cache_load.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/range.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/strings10.h"
#include "../ai/group_leader_3.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../gfx/gfx_shape.h"
#include "../menu/text_width.h"
#include "../sound/sound_pan.h"
#include "../files/image_blit_2.h"
#include "../view/view_transform.h"
static const double g_hudHalfWidth = 0.5;

// FUNCTION: HGSIM 0x10063037
void __cdecl Hud_DrawNavLabelText(GearPtr holder)
{
    UnitPtr obj = holder->unit;
    uint32_t target = obj->navSelection.u32;
    uint32_t index;
    int row;
    char text[16];
    float x, y, z;

    if (target == 0 || (target & 0x1000) != 0)
        return;
    index = target & 0xff;
    switch (target & 0xf00) {
    case 0x100: {
        int32_t counter = (int32_t)g_hudBlink.markerCounter;
        const char *str = g_hudShapeNames[0x3f + counter % 7];

        g_hudBlink.markerCounter = (uint32_t)counter + 1;
        Str_Copy(text, str);
        row = (int16_t)g_nav.points[index].flags == 0x20 ? 7 : 5;
        break;
    }
    case 0x200: {
        int kind = Unit_SideOf((int)index);

        Hud_DrawUnitMarker(PTRTAB(index), kind);
        return;
    }
    case 0x400: {
        int kind = Target_SideOf((int)index);
        NodePtr value = Target_OfCurrent();

        Hud_MarkObject(index, (NodePtr)(value), kind);
        return;
    }
    default:
        return;
    }
    x = obj->at104;
    y = obj->at108;
    z = obj->at10c;
    if (View_TransformPoint(&x, &y, &z) == 0)
        return;
    Image_BlitNamedPalette((uint32_t)Render_Ftol((double)x), (uint32_t)Render_Ftol((double)y), text,
                 (const void *)g_hudPalettes[row]);
}

// FUNCTION: HGSIM 0x10065384
void __cdecl Hud_DrawMessage(void)
{
    char *fontname = (char *)g_hudFont.image;
    uint8_t *font = ((uint8_t *)Cache_Load(fontname, (char *)FILE_EXT(FX_FONT), (uint32_t *)(0)));
    int width, height;
    int32_t x, y;
    double scale;

    if (font == 0)
        return;
    g_hudFont.style[HUD_STYLE_COLOUR] = 7;
    width = Text_Width(g_tallyText, (void *)font);
    height = Gfx_FontHeight(font);
    x = (int32_t)((uint32_t)g_screen.pane.bottom - (uint32_t)height * 3);
    scale = g_hudHalfWidth;
    y = Render_Ftol((double)g_screen.centreX - (double)width * scale);
    if (g_textMultiByte != 0)
        Gfx_DrawText16(&g_screen.pane, y, x, font, (const uint8_t *)(g_tallyText), (const uint8_t *)g_hudFont.style);
    else
        Gfx_DrawText(&g_screen.pane, y, x, font, (const uint8_t *)(g_tallyText), (const uint8_t *)g_hudFont.style);
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    Name_Release((const uint32_t *)fontname, (const char *)FILE_EXT(FX_FONT));
}

// FUNCTION: HGSIM 0x1006561a
void __cdecl Hud_BlinkMessage(void)
{
    if (g_tallyTime == 0)
        return;
    g_tallyTick = g_tallyTick + g_frameTime;
    if ((int32_t)g_tallyTick >= (int32_t)g_tallyStep) {
        g_tallyBlinks = g_tallyBlinks - 1;
        if (g_tallyBlinks != 0) {
            if (g_tallyShown != 0)
                Sound_PlayNamedSlot((g_strAFXBEEP1), 0xfffffc18u, 0, 5, 10);
            g_tallyShown = g_tallyShown ^ 1;
            g_tallyTick = 0;
        } else {
            g_tallyTime = 0;
            g_tallyBlinks = 0;
            g_tallyShown = 0;
        }
    }
    if (g_tallyShown != 0)
        Hud_DrawMessage();
}
