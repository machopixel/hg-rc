#include "../world/emitter_init.h"
#include "../data/emitter.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "emitter_init.h"

#define NEG_16384 0xc6800000u
#define POS_16384 0x46800000u

// FUNCTION: HGSIM 0x100d7fc0
void __cdecl Emitter_InitAll(void)
{
    static const uint32_t pair_values[16] = {
        0xfe, 0xfd, 0xfc, 0xfb, 0xfa, 0xf9, 0xf8, 0xf7, 0xef, 0xee, 0xed, 0xec, 0xeb, 0xea, 0xe9, 0xe8,
    };
    static const uint32_t third[3] = {NEG_16384, 0, POS_16384};
    int n, i, k;

    for (k = 0; k < 16; k++) {
        g_emitters.initPairs[(uint32_t)k * 2] = pair_values[k];
        g_emitters.initPairs[(uint32_t)k * 2 + 1] = pair_values[k];
    }
    for (n = 0; n < 9; n++) {
        Emitter *block = EMITTER_AT(n);

        block->depth = 0;
        block->count = EMITTER_PARTICLES;
        block->pos[0].u32 = third[n % 3];
        block->pos[1].u32 = 0x461c4000;
        block->pos[2].u32 = third[n / 3];
        block->at0d8[3].u32 = 0x469c4000;
        block->at0d8[4].u32 = 0;
        block->at0d8[5].u32 = 0x469c4000;
        block->accum.u32 = 0;
        block->rate.u32 = 0;
        for (i = 0; i < 0x2d; i++) {
            EmitterParticle *entry = &block->particles[i];

            block->stack[i] = (uint32_t)i;
            entry->at004 = 0xFFFFFFFFu;
            entry->index = (uint32_t)i;
            entry->owner = block;
        }
        Mem_Move(block->colours, ((uint8_t *)g_emitters.initPairs), sizeof(block->colours));
    }
}
