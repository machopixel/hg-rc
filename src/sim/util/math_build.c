#include "math_build.h"
#include "access.h"
#include "../data/math.h"
#include "../data/view.h"
static const double g_mathSixteen = 16.0;  /* 16.0 (was 0x1012b898) */
static const double g_mathOne = 1.0;  /* 1.0 (was 0x1012b8a0) */

typedef float HG_MAY_ALIAS w5c_f32;
typedef double HG_MAY_ALIAS w5c_f64;

// FUNCTION: HGSIM 0x10084a17
int __cdecl Math_BuildFovTables(void)
{
    int i;

    for (i = 0; i < 0x320; i++) {
        double t = (double)i / g_mathSixteen;
        double u = (double)i / g_mathSixteen;
        double inv = g_mathOne / SIM_SQRT_C(t * u + g_mathOne);

        g_fovCos[i] = (float)inv;
        g_fovSin[i] = (float)(((double)i / g_mathSixteen) * inv);
    }
    return 1;
}
