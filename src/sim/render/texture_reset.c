#include "render_defs.h"
#include "../data/teximage.h"
#include "model_get.h"
#include "../util/access.h"
#include "../data/debug.h"
#include "../data/renderstate.h"

// FUNCTION: HGSIM 0x10007020
void __cdecl Texture_ResetAll(void)
{
    int group;
    int i;

    for (group = 0; group < 0x200; group++) {
        for (i = 0; i < 0x20; i++) {
            uint8_t *rec = W31_NAME(group, i);

            U8(rec, 0) = 0;
            U16(rec, 0x10) = 0;
            TFRAME(rec)->image = 0;
            TFRAME(rec)->kind = 0; /* 1.2 (0x10001ef7) clears its new +0x14 too */
        }
    }
    for (i = 0; i < 0x200; i++) {
        TextureSlot *rec = &g_textureSlots[i];

        rec->group = -1;
        rec->frame = 0;
        rec->period = 0;
        rec->mode = 0;
        rec->flags = -2;
        rec->started = 0xffffffffu;
    }
    g_textureTableState = 0;
    g_texGroups.group = 0;
    g_texGroups.groupRestart = 0;
    g_texGroups.known = 0;
}
