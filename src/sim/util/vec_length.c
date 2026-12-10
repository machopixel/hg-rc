#include "../fx/vec_length.h"
#include "../world/bits_of.h"
#include "../data/math.h"
#include "vec_length.h"
static const float g_mathFour = 4.0f;  /* 4.0 (was 0x1012b8a8) */

// FUNCTION: HGSIM 0x10084a94
double __cdecl Vec_Length(float x, float y, float z)
{
    float big = Float_OfBits(Bits_OfFloat(x) & 0x7fffffffu);
    float mid = Float_OfBits(Bits_OfFloat(z) & 0x7fffffffu);
    float small = Float_OfBits(Bits_OfFloat(y) & 0x7fffffffu);
    float t;

    if (!(big >= mid)) {
        t = big;
        big = mid;
        mid = t;
    }
    if (!(big >= small)) {
        t = big;
        big = small;
        small = t;
    }
    return ((double)big * g_mathFour + mid + small) / g_mathFour;
}

// FUNCTION: HGSIM 0x10084c95
void __cdecl Vec_NormaliseTable(float *x, float *y, float *z)
{
    double length = Vec_Length(*x, *y, *z);
    float stored = (float)length;

    if (length > g_mathTiny) {
        *x = (float)((double)*x / stored);
        *y = (float)((double)*y / stored);
        *z = (float)((double)*z / stored);
    }
}
