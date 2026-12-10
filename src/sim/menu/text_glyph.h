#ifndef HG_SIM_MENU_TEXT_GLYPH_H
#define HG_SIM_MENU_TEXT_GLYPH_H
#include <stdint.h>
#include "../util/util.h"

/* Reads the ushort at *0x10157590 + 2*(value & 0xff) (bits 16 and up of value
 * still take part), derives an index from it (adding value>>8 & 0xff to a
 * non-zero entry), stores 2 in dword 0x10157594 (1 when the entry is 0) and
 * returns the dword at base + (dword at base + 0x10 + 4*index). */
uint32_t __cdecl Text_GlyphIndex(void *base, uint32_t value);

#endif
