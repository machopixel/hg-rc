#include "world_grid.h"
#include "../util/access.h"
#include "../data/world.h"

// FUNCTION: HGSIM 0x10087b41
void __cdecl World_InitRings(void)
{
    /* Dword values from g_world.ringOffsets up, in address order. */
    static const int32_t values[32] = {
        0, 0, -1, 0, 0, -1, -1, -1, 0, 0, -1, 0, 0, 1, -1, 1, 0, 0, 1, 0, 0, -1, 1, -1, 0, 0, 0, 1, 1, 0, 1, 1,
    };
    int i;

    for (i = 0; i < 32; i++)
        g_world.ringOffsets[i / 8][i / 2 % 4][i % 2] = values[i];
}
