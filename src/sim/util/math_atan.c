#include "../gear/obj_tree.h"
#include "../render/palette_set.h"
#include "../world/bits_of.h"
#include "../sound/gdi_set.h"
#include "../data/math.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "math_atan.h"
static const float g_mathZero = 0.0f;  /* 0.0 (was 0x1012b874) */
static const float g_mathSineSteps = 5.6888889f;  /* 1024 / 180: degrees to sine table entries (was 0x1012b884) */
static const float g_mathMinus90 = -90.0f;  /* (was 0x1012b890) */
static const float g_mathHalf = 0.5f;  /* 0.5, the rounding of a table index (was 0x1012b888) */
static const float g_mathAtanSteps = 512.0f;  /* 512: a ratio to arctangent table entries (was 0x1012b894) */
static const float g_math90 = 90.0f;  /* (was 0x1012b880) */
static const float g_math45 = 45.0f;  /* (was 0x1012b88c) */
static const float g_math360 = 360.0f;  /* (was 0x1012b878) */
static const float g_math180 = 180.0f;  /* (was 0x1012b87c) */

#define SIGN_BIT 0x80000000u

// FUNCTION: HGSIM 0x10084766
float __cdecl Math_SinTable(float a)
{
    int negative = 0;
    int32_t index;
    float value;

    if (!(W8W8_FABS((double)a) >= (double)g_mathTiny))
        return g_mathZero;
    if (Bits_OfFloat(a) & SIGN_BIT) {
        a = -a;
        negative = 1;
    }
    while ((double)a > (double)g_math360)
        a = (float)((double)a - (double)g_math360);
    if ((double)a > (double)g_math180) {
        a = (float)((double)a - (double)g_math180);
        negative ^= 1;
    }
    if (!((double)a > (double)g_math90))
        index = Render_Ftol((double)a * (double)g_mathSineSteps + (double)g_mathHalf);
    else
        index = Render_Ftol(((double)g_math180 - (double)a) * (double)g_mathSineSteps +
                            (double)g_mathHalf);
    value = g_sineTable[index];
    if (negative)
        value = -value;   /* 1.2: fld / fchs (0x1006f4d7) */
    return value;
}

// FUNCTION: HGSIM 0x1008486e
float __cdecl Math_AtanTable(float x, float y)
{
    int negativeY = 0;
    int negativeX = 0;
    int32_t index;
    float result;

    if (!(W8W8_FABS((double)x) >= (double)g_mathTiny)) {
        if (!(W8W8_FABS((double)y) >= (double)g_mathTiny))
            return g_math45;
        if (Bits_OfFloat(y) & SIGN_BIT)
            return g_math180;
        return g_mathZero;
    }
    if (!(W8W8_FABS((double)y) >= (double)g_mathTiny)) {
        if (Bits_OfFloat(x) & SIGN_BIT)
            return g_mathMinus90;
        return g_math90;
    }
    if (Bits_OfFloat(x) & SIGN_BIT) {
        x = -x;
        negativeX = 1;
    }
    if (Bits_OfFloat(y) & SIGN_BIT) {
        y = -y;
        negativeY = 1;
    }
    if (!(W8W8_FABS((double)x - (double)y) >= (double)g_mathTiny)) {
        result = Float_OfBits(0x42340000u);
    } else if (!((double)x >= (double)y)) {
        index = Render_Ftol((double)x / (double)y * (double)g_mathAtanSteps + (double)g_mathHalf);
        result = g_atanTable[index];
    } else {
        index = Render_Ftol((double)y / (double)x * (double)g_mathAtanSteps + (double)g_mathHalf);
        result = (float)((double)g_math90 - (double)g_atanTable[index]);
    }
    if (negativeY)
        result = (float)((double)g_math180 - (double)result);
    if (negativeX)
        result = -result;
    return result;
}

