#include <stdint.h>
#include "x87_less.h"
#include "../world/box_clamp.h"
#include "math_clamp_2.h"

// FUNCTION: HGSIM 0x100686ea
float __cdecl Math_ClampFloat_100686ea(float value, float lo, float hi)
{
    if (X87_LessOrUnordered((double)value, (double)lo))
        return lo;
    if (!X87_LessEqualOrUnordered((double)value, (double)hi))
        return hi;
    return value;
}
