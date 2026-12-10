#include "../gear/vec_rotate.h"
#include "access.h"
#include "../gear/obj_tree.h"
#include "../data/range.h"
#include "../data/consts9.h"
#include "math_atan.h"
#include "vec_rotate.h"

typedef float HG_MAY_ALIAS w5c_f32;

// FUNCTION: HGSIM 0x10068ce0
void __cdecl Vec_RotateXY(float x, float y, uint32_t raw, float angle, float *outA, float *outB, uint32_t *outC)
{
    float c;
    float s;

    if (outA == 0 || outB == 0 || outC == 0)
        return;
    if (!(SIM_FABS_C((double)angle) >= (double)g_rangeTiny))
        return;
    c = (float)((double)Math_SinTable((float)((double)angle + (double)g_viewK90)));
    s = (float)((double)Math_SinTable(angle));
    *outA = (float)((double)x * (double)c - (double)y * (double)s);
    *outB = (float)((double)x * (double)s + (double)y * (double)c);
    *outC = raw;
}
