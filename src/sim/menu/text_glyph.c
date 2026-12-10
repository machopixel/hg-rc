#include "../util/util.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/weapons.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "text_glyph.h"

// FUNCTION: HGSIM 0x100f2cec
uint32_t __cdecl Text_GlyphIndex(void *base, uint32_t value)
{
    const uint8_t *b = base;
    /* the low 16 bits of value are cut to a byte, bits 16 and up are kept */
    uint32_t hi = ((value & 0xffff0000u) | (value & 0xffu)) << 1;
    uint16_t entry = U16(g_glyphLeadTable, hi);
    uint32_t pick = 2;
    uint16_t low;
    uint32_t idx;

    if (entry == 0) {
        low = (uint8_t)value;
        pick = 1;
    } else {
        low = (uint16_t)(entry + ((value & 0xff00u) >> 8)); /* 16-bit sum */
    }
    g_glyphCodeLength = pick;
    idx = (hi & 0xffff0000u) | low;
    return U32(b + U32(b, (uint32_t)((idx << 2) + 0x10)), 0);   /* a table of offsets from the block */
}
