#include "../hud/hud_draw_7.h"
#include "../view/view.h"
#include "../world/cell_insert.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../ai/ai_state_2.h"
#include "../hud/gfx_draw_2.h"
#include "../data/views.h"
#include "../data/pool.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../gfx/gfx_shape.h"
#include "text_glyph.h"
#include "text_width.h"

/* A byte that starts a two-byte character in the text mode of 0x101668e8. */
static int W7q_LeadByte(uint32_t c)
{
    if (c < 0x81 || c == 0x85 || c == 0x86 || c == 0xeb || c == 0xec)
        return 0;
    if ((c & 0xf0) > 0x90 && (c & 0xf0) < 0xe0)
        return 0;
    return c <= 0xee || c >= 0xfa;
}

// FUNCTION: HGSIM 0x100ccb0d
int __cdecl Text_Width(const char *s, void *table)
{
    const uint8_t *p = (const uint8_t *)s;
    int total = 0;

    while ((int8_t)*p != 0) {
        if (g_textMultiByte != 0)
            total += (int)Text_GlyphIndex(table, *p);
        else
            total += (int)Gfx_GlyphWidth((const uint8_t *)(table), *p);
        if (g_textMultiByte != 0 && W7q_LeadByte(*p))
            p += 2;
        else
            p += 1;
    }
    return total;
}
