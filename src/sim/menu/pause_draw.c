#include "../hud/pane_draw.h"
#include "../view/screen_types.h"
#include "../core/game_pause.h"
#include "../hud/camera_pop.h"
#include "../core/game_resume.h"
#include "../hud/pane_fit.h"
#include "../ai/fns.h"
#include "../gear/sound_play.h"
#include "../misc/debug_unit.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "../hud/input_poll.h"
#include "../world/keyboard_flush.h"
#include "../hud/screen_state.h"
#include "../gear/obj_tree.h"
#include "../hud/pane_angle.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../world/cache_dump.h"
#include "../data/keys.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/pool.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/fxdata.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../files/cache_dump.h"
#include "../files/cache_load.h"
#include "../gfx/gfx_shape.h"
#include "../input/input_poll.h"
#include "pause_draw.h"
#include "screen_state.h"
#include "text_glyph.h"
#include "../render/gfx_draw.h"
#include "../sound/sound_play.h"
#include "../sound/sound_random.h"
#include "../sound/sound_tick.h"
#include "../util/vec_length_2.h"

/* The display driver's routine +0x18 (the driver table [0x1015e68c]). */

/* (value << 16) / divisor as the original's cdq / shld / idiv gives it (the quotient fits in 32 bits). */
static int32_t W8x_DivShift16(int32_t value, int32_t divisor)
{
    uint32_t a = value < 0 ? 0u - (uint32_t)value : (uint32_t)value;
    uint32_t d = divisor < 0 ? 0u - (uint32_t)divisor : (uint32_t)divisor;
    uint64_t num = (uint64_t)a << 16, rem = 0, q = 0;
    int bit;

    for (bit = 47; bit >= 0; bit--) {
        rem = (rem << 1) | ((num >> bit) & 1);
        if (rem >= d) {
            rem -= d;
            q |= (uint64_t)1 << bit;
        }
    }
    return ((value < 0) != (divisor < 0)) ? (int32_t)(0u - (uint32_t)q) : (int32_t)(uint32_t)q;
}

/* The pane colour: through the word table 0x101659e0 (the high-colour mode, the only one). */
static int W8x_Line(ScreenRect *pane, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t colour)
{
    return W30_Line(pane, x0, y0, x1, y1, 0, g_hudColours[colour]);
}

static int W8x_Shape(ScreenRect *pane, void *shape, uint32_t number, uint32_t x, uint32_t y)
{
    return W30_Shape(pane, (const uint8_t *)(shape), number, x, y);
}

/* Fits g_shapePane to the screen 0x109e3e20 the first time (g_shapePaneUnfitted) and draws the shape at (0, 0). */
static int W8x_ShowShape(void *shape, int checkShape)
{
    if (g_shapePaneUnfitted != 0 && (!checkShape || shape != 0)) {
        g_shapePane.image = &g_screen.rect;
        View_ScaleRect(((void *)&g_screen.rect), SCREEN_RECT_OF(g_shapePane), SCREEN_RECT_OF(g_shapePane));
        Rect_ScaleByEntry(&g_shapePane, &g_shapePane, shape, 0);
        g_shapePaneUnfitted = 0;
    }
    return W8x_Shape(&g_shapePane, shape, 0, 0, 0);
}

// FUNCTION: HGSIM 0x1008b6a0
int __cdecl Pause_DrawShape(void)
{
    void *shape = Cache_Load(g_hudShapeNames[0x51], (char *)((void *)FILE_EXT(FX_SHP)), (uint32_t *)(0));

    if (shape == 0)
        return 0;
    return W8x_ShowShape(shape, 1);
}

// FUNCTION: HGSIM 0x1008d65d
int __cdecl Text_UnderlineLine(ScreenRect *pane, uint32_t unused, int32_t y, void *font, uint32_t colour)
{
    uint32_t line = (uint32_t)y + (uint32_t)Gfx_FontHeight((const uint8_t *)(font));
    uint32_t width = (uint32_t)pane->right - (uint32_t)pane->left + 1;

    (void)unused;
    return W8x_Line(pane, 0, line, width - 1, line, colour);
}

/* The summed character widths of a text (two-byte characters stepped over as one in the [0x101668e8] mode). */
static int32_t W8x_TextWidth(const uint8_t *text, void *font)
{
    int32_t width = 0;

    while (*text != 0) {
        uint32_t c = *text;
        int two = 0;

        if (g_textMultiByte != 0)
            width += (int32_t)Text_GlyphIndex(font, c);
        else
            width += Gfx_GlyphWidth((const uint8_t *)(font), c);
        if (g_textMultiByte != 0) {
            c = *text;
            if (c < 0x81 || c == 0x85 || c == 0x86 || c == 0xeb || c == 0xec)
                two = 0;
            else if ((c & 0xf0) > 0x90 && (c & 0xf0) < 0xe0)
                two = 0;
            else
                two = c <= 0xee || c >= 0xfa;
        }
        text += two ? 2 : 1;
    }
    return width;
}

// FUNCTION: HGSIM 0x1008d6f7
int __cdecl Text_Underline(ScreenRect *pane, const uint8_t *text, int32_t x, int32_t y, void *font, uint32_t colour)
{
    uint32_t line = (uint32_t)y + (uint32_t)Gfx_FontHeight((const uint8_t *)(font));
    int32_t width = W8x_TextWidth(text, font);

    return W8x_Line(pane, (uint32_t)x, line, (uint32_t)x + (uint32_t)width - 1, line, colour);
}

// FUNCTION: HGSIM 0x1008d8c0
int __cdecl Text_Frame(ScreenRect *pane, const uint8_t *text, int32_t x, int32_t y, void *font, uint32_t colour)
{
    int32_t height = Gfx_FontHeight((const uint8_t *)(font));
    int32_t width = W8x_TextWidth(text, font);
    uint32_t x0 = (uint32_t)x, y0 = (uint32_t)y - 1;
    uint32_t x1 = (uint32_t)x + (uint32_t)width, y1 = (uint32_t)y + (uint32_t)height + 1;

    W8x_Line(pane, x0, y0, x1, y0, colour);
    W8x_Line(pane, x0, y1, x1, y1, colour);
    W8x_Line(pane, x0, y0, x0, y1, colour);
    return W8x_Line(pane, x1, y0, x1, y1, colour);
}

// FUNCTION: HGSIM 0x1008de0a
ScreenRect *__cdecl Text_Measure(const char *text, void *font, ScreenRect *out)
{
    int32_t widest = 0, total, line = 0, height;
    const char *p;

    if (out == 0 || text == 0 || font == 0)
        return 0;
    p = text;
    height = Gfx_FontHeight((const uint8_t *)(font));
    total = height;
    for (;;) {
        signed char c = (signed char)*p++;

        if (c == 0)
            break;
        if (c == '\n') {
            if (line > widest)
                widest = line;
            line = 0;
            total = (int32_t)((uint32_t)total + (uint32_t)height);
        } else if (g_textMultiByte != 0) {
            line = (int32_t)((uint32_t)line + Text_GlyphIndex(font, (uint32_t)(int32_t)c));
        } else {
            line = (int32_t)((uint32_t)line + (uint32_t)Gfx_GlyphWidth((const uint8_t *)(font), (uint32_t)(int32_t)c));
        }
    }
    if (line > widest)
        widest = line;
    out->top = 0;
    out->left = 0;
    out->right = W8x_DivShift16(widest, (int32_t)(0x10000u - (uint32_t)g_fxPanePoint[0]));
    out->bottom = W8x_DivShift16(total, (int32_t)(0x10000u - (uint32_t)g_fxPanePoint[1]));
    return out;
}
