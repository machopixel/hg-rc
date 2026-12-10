#include <string.h>
#include "../data/shape.h"
#include "../view/screen_types.h"

#include "../hud/gfx_draw.h"
#include "../util/access.h"
#include "../../plugins/hgvk/hud_api.h"
#include "../data/renderstate.h"
#include "../gfx/gfx_draw_5.h"
#include "gfx_draw.h"

/*
 * The HUD at full resolution (docs/renderer/hud.md): the drawing
 * library's entry points below run the routine and, when the pane draws into the renderer's HUD buffer,
 * let it draw into a scratch buffer instead and hand the same drawing to the renderer (its HudApi).
 * src/hooks/hooks_hud.c supplies the interface and the scratch memory (g_w30HudApi, g_w30Scratch); without them
 * ("nohudhi") each entry point is just the routine.
 */
const HudApi *(*g_w30HudApi)(void);
uint16_t *(*g_w30Scratch)(uint32_t bytes);
uint16_t *(*g_w30Cells)(uint32_t cells);

static const HudApi *g_api;
static uint16_t *g_scratch;

typedef struct {
    GfxImage *window;  /* {buffer, row pitch in bytes - 1, height - 1} */
    int32_t originX, originY;
    HudRect clip;
} W30Pane;

/* True when the pane draws into the renderer's HUD buffer (a pane inside a diverted call does not match). */
static int W30_Match(const ScreenRect *pane, W30Pane *info)
{
    GfxImage *window;
    const void *target;
    int32_t w, h;

    g_api = g_w30HudApi != 0 ? g_w30HudApi() : 0;
    if (g_api == 0 || pane == 0 || (window = pane->image) == 0)
        return 0;
    target = g_api->Target();
    if (target == 0 || (const void *)window->pixels != target)
        return 0;
    /* the second field is the row pitch in bytes - 1; the height follows the window (1439 at 1440 lines) */
    w = window->maxX + 1;
    h = window->maxY + 1;
    if (w != HUD_CELLS_W * 2 || h < HUD_CELLS_H)
        return 0;
    g_scratch = g_w30Scratch((uint32_t)w * (uint32_t)h);
    if (g_scratch == 0)
        return 0;
    info->window = window;
    info->originX = pane->left;
    info->originY = pane->top;
    info->clip.x0 = pane->left > 0 ? pane->left : 0;
    info->clip.y0 = pane->top > 0 ? pane->top : 0;
    info->clip.x1 = pane->right < HUD_CELLS_W - 1 ? pane->right : HUD_CELLS_W - 1;
    info->clip.y1 = pane->bottom < HUD_CELLS_H - 1 ? pane->bottom : HUD_CELLS_H - 1;
    return info->clip.x1 >= info->clip.x0 && info->clip.y1 >= info->clip.y0;
}

static void W30_Divert(const W30Pane *info)
{
    info->window->pixels = (uint8_t *)g_scratch;
}

static void W30_Undivert(const W30Pane *info)
{
    info->window->pixels = (uint8_t *)g_api->Target();
}

/* a bitmap buffer for the renderer (src/hooks/hooks_hud.c's memory) */
static uint16_t *W30_Bitmap(uint32_t cells)
{
    return g_w30Cells(cells);
}

/* a shape's run-length rows decoded into RGB565 cells (0 transparent) and handed over */
static void W30_HiShape(const W30Pane *info, const uint8_t *shape, int32_t x, int32_t y)
{
    int32_t x0 = SHAPE(shape)->x0, y0 = SHAPE(shape)->y0, w = SHAPE(shape)->x1 - x0 + 1, h = SHAPE(shape)->y1 - y0 + 1;
    const uint8_t *p = SHAPE_ROWS(shape);
    uint16_t *bmp;
    int32_t row, col;

    if (w <= 0 || h <= 0 || w > 2048 || h > 2048 || (bmp = W30_Bitmap((uint32_t)(w * h))) == 0)
        return;
    memset(bmp, 0, (size_t)(w * h) * sizeof(uint16_t));
    for (row = 0; row < h; row++) {
        col = 0;
        for (;;) {
            uint32_t code = *p++, n;

            if (code == 0)
                break;
            if (code == 1) {
                col += *p++;
                continue;
            }
            n = code >> 1;
            if (code & 1) {
                for (; n > 0; n--, col++, p++)
                    if (col >= 0 && col < w)
                        bmp[row * w + col] = g_colourTable16[*p];
            } else {
                uint16_t v = g_colourTable16[*p++];

                for (; n > 0; n--, col++)
                    if (col >= 0 && col < w)
                        bmp[row * w + col] = v;
            }
        }
    }
    g_api->Bitmap(&info->clip, x + x0, y + y0, w, h, bmp);
}

/* a glyph's bytes through the lookaside (0xff transparent) and the colour table, handed over */
static void W30_HiGlyph(const W30Pane *info, int32_t x, int32_t y, const uint8_t *font, int32_t code,
                        const uint8_t *lookaside)
{
    const uint8_t *glyph = FONT_GLYPH(font, code);
    int32_t w = GLYPH(glyph)->width, h = FONT(font)->height, i;
    const uint8_t *src = GLYPH_PIXELS(glyph);
    uint16_t *bmp;

    if (w <= 0 || h <= 0 || w > 1024 || h > 1024 || (bmp = W30_Bitmap((uint32_t)(w * h))) == 0)
        return;
    for (i = 0; i < w * h; i++) {
        uint32_t k = lookaside[src[i]];

        bmp[i] = k == 0xff ? 0 : g_colourTable16[k];
    }
    g_api->Bitmap(&info->clip, x, y, w, h, bmp);
}

// FUNCTION: HGSIM 0x100ef727
int32_t __cdecl W30_Line(ScreenRect *pane, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t mode, uint32_t color)
{
    W30Pane info;
    int32_t r, bx0, by0, bx1, by1, x, y, w, h;
    uint16_t *bmp;

    if (mode != 0 || !W30_Match(pane, &info))
        return Gfx_DrawLineMode(pane, x0, y0, x1, y1, mode, color);
    /* the cells come from the routine itself on the cleared scratch, so slanted lines look as the original */
    bx0 = (x0 < x1 ? x0 : x1) + info.originX;
    bx1 = (x0 < x1 ? x1 : x0) + info.originX;
    by0 = (y0 < y1 ? y0 : y1) + info.originY;
    by1 = (y0 < y1 ? y1 : y0) + info.originY;
    if (bx0 < info.clip.x0) bx0 = info.clip.x0;
    if (by0 < info.clip.y0) by0 = info.clip.y0;
    if (bx1 > info.clip.x1) bx1 = info.clip.x1;
    if (by1 > info.clip.y1) by1 = info.clip.y1;
    w = bx1 - bx0 + 1;
    h = by1 - by0 + 1;
    if (w <= 0 || h <= 0 || (color & 0xffff) == 0) {
        W30_Divert(&info);
        r = Gfx_DrawLineMode(pane, x0, y0, x1, y1, mode, color);
        W30_Undivert(&info);
        return r;
    }
    for (y = by0; y <= by1; y++)
        memset(&g_scratch[y * HUD_CELLS_W + bx0], 0, (size_t)w * sizeof(uint16_t));
    W30_Divert(&info);
    r = Gfx_DrawLineMode(pane, x0, y0, x1, y1, mode, color);
    W30_Undivert(&info);
    if ((r == 0 || r == 1) && (bmp = W30_Bitmap((uint32_t)(w * h))) != 0) {
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++)
                bmp[y * w + x] = g_scratch[(by0 + y) * HUD_CELLS_W + bx0 + x];
        g_api->Bitmap(&info.clip, bx0, by0, w, h, bmp);
    }
    return r;
}

// FUNCTION: HGSIM 0x100f0205
int32_t __cdecl W30_Shape(ScreenRect *pane, const uint8_t *table, int32_t number, int32_t x, int32_t y)
{
    W30Pane info;
    int32_t r;

    if (!W30_Match(pane, &info))
        return Gfx_DrawShapeClipped(pane, table, number, x, y);
    W30_Divert(&info);
    r = Gfx_DrawShapeClipped(pane, table, number, x, y);
    W30_Undivert(&info);
    if (r == 0)
        W30_HiShape(&info, SHAPE_AT(table, number), x + info.originX, y + info.originY);
    return r;
}

// FUNCTION: HGSIM 0x100f0865
int32_t __cdecl W30_Wipe(ScreenRect *pane, uint32_t color)
{
    W30Pane info;
    int32_t r;

    if (!W30_Match(pane, &info))
        return Gfx_FillPaneColour(pane, color);
    W30_Divert(&info);
    r = Gfx_FillPaneColour(pane, color);
    W30_Undivert(&info);
    if (r == 0)
        g_api->Fill(&info.clip, color & 0xffff);
    return r;
}

// FUNCTION: HGSIM 0x100f1c93
int32_t __cdecl W30_Char(ScreenRect *pane, int32_t x, int32_t y, const uint8_t *font, int32_t code,
                         const uint8_t *lookaside)
{
    W30Pane info;
    int32_t r;

    if (!W30_Match(pane, &info))
        return Gfx_DrawCharClipped(pane, x, y, font, code, lookaside);
    W30_Divert(&info);
    r = Gfx_DrawCharClipped(pane, x, y, font, code, lookaside);
    W30_Undivert(&info);
    if (r >= 0)
        W30_HiGlyph(&info, x + info.originX, y + info.originY, font, code, lookaside);
    return r;
}
