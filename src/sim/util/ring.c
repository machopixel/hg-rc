#include "util.h"
#include "access.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x1009c929
int __cdecl Rand_Mod(int m)
{
    int remainder = (int)((s32a *)g_randomTable)[g_copyBlock.ringRandomAt] % m;

    g_copyBlock.ringRandomAt = g_copyBlock.ringRandomAt + 1;
    if (g_copyBlock.ringRandomAt == 0x7f)
        g_copyBlock.ringRandomAt = 0;
    return remainder;
}

// FUNCTION: HGSIM 0x1009c969
uint32_t __cdecl Rand_NextTable(void)
{
    uint32_t value = ((u32a *)g_noiseTable)[g_copyBlock.ringNoiseAt];

    g_copyBlock.ringNoiseAt = g_copyBlock.ringNoiseAt + 1;
    if (g_copyBlock.ringNoiseAt == 0x7f)
        g_copyBlock.ringNoiseAt = 0;
    return value;
}
