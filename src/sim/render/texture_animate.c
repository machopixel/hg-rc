#include "render_defs.h"
#include "../debug/model_add.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"

// FUNCTION: HGSIM 0x10006a2f
void __cdecl Texture_AnimateAll(void)
{
    uint32_t now = g_simTime;
    int i;

    for (i = 0; i < 0x200; i++) {
        TextureSlot *entry = &g_textureSlots[i];
        int32_t elapsed, count, remainder, n;
        int16_t frame;
        uint32_t period;

        if (entry->flags < 0 || entry->mode == 0 || entry->period == 0)
            continue;
        if (entry->started == 0)
            entry->started = now;
        elapsed = (int32_t)(now - entry->started);
        period = entry->period;
        count = elapsed / (int32_t)period;
        remainder = (int32_t)((uint32_t)elapsed - (uint32_t)count * period);
        frame = entry->frame;
        if (count <= 0)
            continue;
        for (n = 0; n < count; n++) {
            int32_t v, sign;

            frame = (int16_t)(frame + 1);
            v = frame;
            sign = v >> 31;
            v = ((((v ^ sign) - sign) & 0x1f) ^ sign) - sign; /* keeps the sign, the magnitude is taken modulo 32 */
            frame = (int16_t)v;
            if ((int8_t)W31_NAME(entry->group, frame)[0] == 0)
                frame = 0;
        }
        if (entry->mode == 2 && frame < entry->frame) {
            entry->mode = 0;
            frame = 0;
        }
        entry->frame = frame;
        entry->started = now - (uint32_t)remainder;
    }
}
