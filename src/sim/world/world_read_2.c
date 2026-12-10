#include "../misc/fns_100d.h"
#include "world_read_2.h"

#define U32(p) (*(uint32_t *)(uintptr_t)(p))

// FUNCTION: HGSIM 0x100da020
void __cdecl World_ReadBlockHeader(void *block, uint32_t *out8, uint32_t *outC, uint32_t *payload)
{
    uint8_t *b = block;

    if (out8)
        *out8 = U32(b + 8);
    if (outC)
        *outC = U32(b + 0xc);
    if (payload) {
        int count = (int)((U32(b + 4) - 0x10) >> 2);
        int i;

        for (i = 0; i < count; i++)
            payload[i] = U32(b + (uint32_t)i * 4 + 0x10);
    }
}
