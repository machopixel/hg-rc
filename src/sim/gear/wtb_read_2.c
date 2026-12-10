#include "../world/wtb_read.h"
#include "model_set.h"
#include "../util/access.h"
#include "../world/wtb_set_2.h"
#include "wtb_read.h"
#include "../data/world.h"
#include "wtb_read_2.h"
#include "wtb_set_2.h"

// FUNCTION: HGSIM 0x100e2a31
MdlPtr __cdecl Wtb_Read(const uint8_t *a, int32_t *count, int32_t limit, const void *d)
{
    MdlPtr result = 0;

    (void)d;                    /* pushed by the original, never read (above) */
    g_wtb.status = 0;
    if (*count < limit) {
        /* the original also pushes d and the address of an unused local; 0x100e2aa3 reads only the first three
           arguments */
        if (Wtb_ReadObject((uint8_t *)a, (uint32_t *)count, &result) == 0 && result != 0)
            Model_SetMaskWord(result, g_wtb.markMask);
    }
    g_wtbKey = 0;
    return result;
}

// FUNCTION: HGSIM 0x100e3ba4
void *__cdecl Wtb_ReadInto(const uint8_t *a, int32_t *count, int32_t limit, const void *d, MdlPtr result)
{
    (void)d;                    /* pushed by the original, never read (below) */
    g_wtb.status = 0;
    if (*count < limit) {
        /* the original also pushes d and the address of an unused local; 0x100e2aa3 reads only the first three
           arguments */
        if (Wtb_ReadObject((uint8_t *)a, (uint32_t *)count, &result) == 0 && result != 0)
            Model_SetMaskWord(result, g_wtb.markMask);
    }
    g_wtbKey = 0;
    return result;
}

