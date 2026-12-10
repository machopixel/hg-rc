#include <stdint.h>
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "access.h"
#include "x87_less.h"
#include "../data/states.h"
#include "../data/weapons.h"
#include "math_clamp.h"

// FUNCTION: HGSIM 0x100c351c
float __cdecl Math_ClampSymmetric_100c351c(float x, float limit)
{
    if (x > limit)
        x = limit;
    else if (-limit > x)
        x = -limit;
    return x;
}
