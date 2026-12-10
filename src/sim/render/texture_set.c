#include "render_defs.h"
#include "../data/unitparts.h"
#include "../world/model_get.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/renderstate.h"

// FUNCTION: HGSIM 0x1000716a
void __cdecl Texture_SetFrame(int index, unsigned value)
{
    uint32_t v = value & 0xffff;
    TextureSlot *entry = &g_textureSlots[(int16_t)index];

    if (v >= 0x20)
        v = 0;
    if (entry->flags < 0)
        return;
    if ((int8_t)W31_NAME(entry->group, v)[0] == 0)
        return;
    entry->frame = (int16_t)v;
    entry->started = 0;
}
