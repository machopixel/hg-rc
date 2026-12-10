#include "vec_normalise.h"
#include "../world/bits_of.h"
#include "../gear/obj_tree.h"
#include "../crt/hg_rest.h"
#include "../weapon/damage_part.h"
#include "../data/range.h"
#include "../data/consts9.h"
#include "../data/consts10.h"
#include "../data/strings10.h"
#include "math_atan.h"
static const char g_strOutB[4] = "out";  /* out (was 0x10144e54) */
static const char g_strCProjxCodeSimRNDRMATRIXCI[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144e34) */
static const float g_mathK90 = 90.0f;  /* (was 0x1012b55c) */

// FUNCTION: HGSIM 0x100610ae
void __cdecl Quat_FromAxisAngle(float a, float b, float c, float ang, float *out)
{
    float half;
    float s;

    if (out == 0)
        Crt_Assert((g_strOutB), (g_strCProjxCodeSimRNDRMATRIXCI), 0x2a2);
    half = (float)((double)ang / (double)g_mathKTwo);
    s = (float)((double)Math_SinTable(half));
    out[3] = (float)((double)Math_SinTable((float)((double)half + (double)g_mathK90)));
    out[0] = (float)((double)s * (double)a);
    out[1] = (float)((double)s * (double)b);
    out[2] = (float)((double)s * (double)c);
}

// FUNCTION: HGSIM 0x10068c48
void __cdecl Vec_RotateXZ(float a, uint32_t bits, float c, float ang, float *p1, uint32_t *p2, float *p3)
{
    float s;
    float k;
    /* The original negates a * k (fchs) before the add; kept as a separate store so the compiler cannot turn
     * -x + y into y - x, which gives the other sign for a NaN (e.g. a = inf, k = 0). */
    volatile double negAk;

    if (p1 == 0 || p2 == 0 || p3 == 0)
        return;
    if (!(W5A_FABS((double)ang) >= (double)g_rangeTiny))
        return;
    s = (float)((double)Math_SinTable((float)((double)ang + (double)g_viewK90)));
    k = (float)((double)Math_SinTable(ang));
    *p1 = (float)((double)a * (double)s + (double)c * (double)k);
    *p2 = bits;
    negAk = -((double)a * (double)k);
    *p3 = (float)(negAk + (double)c * (double)s);
}
