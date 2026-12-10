#include <stdint.h>
#include "x87_less.h"
#include "math_inside.h"

// FUNCTION: HGSIM 0x1000b01f
int __cdecl Math_InsideBox2D(float a, float b, float c, float d)
{
    return X87_LessOrUnordered(-(double)b, (double)a) && X87_LessOrUnordered((double)a, (double)b) &&
           X87_LessOrUnordered(-(double)d, (double)c) && X87_LessOrUnordered((double)c, (double)d);
}
