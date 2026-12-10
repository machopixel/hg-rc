#ifndef HG_SIM_MENU_TEXT_WIDTH_H
#define HG_SIM_MENU_TEXT_WIDTH_H
#include <stdint.h>
#include "../hud/hud_draw_7.h"

/*
 * Sums 0x100eccf3(table, byte) (or Text_GlyphIndex while the dword 0x101668e8 is set) over the bytes of the string
 * s. While 0x101668e8 is set a byte that starts a two-byte character (0x81..0xff except 0x85, 0x86, 0xeb, 0xec,
 * 0xa0..0xdf and 0xef..0xf9) also skips the byte after it.
 */
int __cdecl Text_Width(const char *s, void *table);

#endif
