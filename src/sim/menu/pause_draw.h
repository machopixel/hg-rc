#ifndef HG_SIM_MENU_PAUSE_DRAW_H
#define HG_SIM_MENU_PAUSE_DRAW_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/pane_draw.h"
#include "../libm/hg_math.h"

/*
 * The shape named by [0x109e85c4] (0x100ba7d5 with [0x1014cec0]): the first time ([g_shapePaneUnfitted] set) the
 * rectangle g_shapePane is fitted to 0x109e3e20 (View_ScaleRect, Rect_ScaleByEntry); then drawn at (0, 0) in it
 * (0x100f0205). Returns the draw routine's answer (0 without shape).
 */
int __cdecl Pause_DrawShape(void);

/* A line under one text line: (pane, 0, y + font height, pane width - 1, same y). Returns the line's answer. */
int __cdecl Text_UnderlineLine(ScreenRect *pane, uint32_t unused, int32_t y, void *font, uint32_t colour);

/*
 * Underlines `text` at (x, y + font height) over the sum of its character widths (Text_GlyphIndex when
 * [0x101668e8] is set, which also steps over two-byte characters, else 0x100eccf3). Returns the line's answer.
 */
int __cdecl Text_Underline(ScreenRect *pane, const uint8_t *text, int32_t x, int32_t y, void *font, uint32_t colour);

/* A frame around `text` at (x, y): from (x, y - 1) to (x + width, y + font height + 1). Returns the last answer. */
int __cdecl Text_Frame(ScreenRect *pane, const uint8_t *text, int32_t x, int32_t y, void *font, uint32_t colour);

/*
 * Measures a text of lines split by '\n': out +4 = +8 = 0, +0xc = (widest line << 16) / (0x10000 - [0x1014b9a8]),
 * +0x10 = (lines * font height << 16) / (0x10000 - [0x1014b9ac]). Returns out, 0 when an argument is 0.
 */
ScreenRect *__cdecl Text_Measure(const char *text, void *font, ScreenRect *out);

#endif
