#include "sound_window.h"

// FUNCTION: HGSIM 0x10084b57
double __cdecl Math_Hypot(float a, float b)
{
    double x = a;
    double y = b;

    return SIM_CALL_100fca04(x * x + y * y);
}
