#include "display_restart.h"
#include "../data/collide.h"
#include "../render/render_defs_3.h"
#include "../data/consts9.h"
#include "../data/consts10.h"

// FUNCTION: HGSIM 0x10033e6f
int __cdecl Entry_CompareDist(const uint8_t *a, const uint8_t *b)
{
    float x = ((const CollidePair *)(const void *)a)->distance, y = ((const CollidePair *)(const void *)b)->distance;

    if (!(x >= y))
        return -1;
    return x > y ? 1 : 0;
}
