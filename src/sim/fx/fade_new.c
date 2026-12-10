#include "fade_new.h"
#include "../data/palettefade.h"
#include "../util/access.h"
#include "../gear/heap_alloc.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../crt/heap_alloc_3.h"

typedef void(__cdecl *DriverBlockFn)(uint32_t block);

#define PTR(v) ((void *)(uintptr_t)HG_NOT_UNIT(v))

// FUNCTION: HGSIM 0x1008c6f5
int __cdecl Fade_NewPalette(void *record, const uint8_t *from, const uint8_t *to, uint32_t first, int32_t count,
                         uint32_t steps)
{
    uint8_t *block;
    uint8_t *dst, *delta;
    int16_t *accum;
    int32_t i;

    block = Heap_AllocRaw((uint32_t)count * 12u);
    if (block == 0)
        return -1;
    PFADE(record)->colours = block;
    PFADE(record)->delta = block + 0x300;
    PFADE(record)->accum = block + 0x600;
    delta = PFADE(record)->delta;
    dst = (uint8_t *)(uintptr_t)PFADE(record)->colours;
    accum = (int16_t *)(uintptr_t)PFADE(record)->accum;
    for (i = (int32_t)(first * 3u); i < (int32_t)(first * 3u + (uint32_t)count * 3u); i++) {
        *dst++ = from[i];
        *delta++ = (uint8_t)(to[i] - from[i]);
        *accum++ = 0;
    }
    PFADE(record)->steps.u32 = steps;
    PFADE(record)->step.u32 = 0;
    PFADE(record)->first = (uint8_t)first;
    PFADE(record)->count.u32 = (uint32_t)count;
    return 1;
}

// FUNCTION: HGSIM 0x1008c803
void __cdecl Fade_StepPalette(void *record)
{
    int16_t *accum;
    const uint8_t *delta;
    uint8_t *colour;
    int32_t i;

    if (PFADE(record)->step.s32 >= PFADE(record)->steps.s32)
        return;
    accum = (int16_t *)(uintptr_t)PFADE(record)->accum;
    delta = (const uint8_t *)(uintptr_t)PFADE(record)->delta;
    colour = (uint8_t *)(uintptr_t)(PFADE(record)->colours + PFADE(record)->first);   /* + first, not first * 3: the original's */
    for (i = 0; i < (int32_t)((uint32_t)PFADE(record)->count.s32 * 3u); i++) {
        *accum = (int16_t)(*accum + (int8_t)*delta);
        *colour = (uint8_t)(*colour + (uint8_t)(*accum / PFADE(record)->steps.s32));
        *accum = (int16_t)(*accum % PFADE(record)->steps.s32);
        accum++;
        delta++;
        colour++;
    }
    Display_SetPalette2D((const uint8_t *)(uintptr_t)PFADE(record)->colours);
    PFADE(record)->step.u32 = PFADE(record)->step.u32 + 1;
    if (PFADE(record)->step.s32 >= PFADE(record)->steps.s32 && PFADE(record)->colours != 0) {
        Heap_FreeRaw(PTR(PFADE(record)->colours));
        PFADE(record)->colours = 0;
        if (PFADE(record)->delta != 0)
            PFADE(record)->delta = 0;
        if (PFADE(record)->accum != 0)
            PFADE(record)->accum = 0;
    }
}
