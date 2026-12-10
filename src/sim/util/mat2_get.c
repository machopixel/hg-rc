#include "../hud/mat2_get.h"
#include "../ai/ai_defs.h"
#include "mat2_get.h"

// FUNCTION: HGSIM 0x10068e55
float __cdecl Mat2_Get(const float *p, int row, int column)
{
    if (p)
        return FL32(p, (uint32_t)(column + row * 2) * 4u);
    return 0.0f;
}
