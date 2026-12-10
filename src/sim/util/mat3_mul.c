#include "../render/mat3_mul.h"
#include "../hud/render_submit.h"
#include "util_defs.h"
#include "../data/renderstate.h"
#include "mat3_mul.h"

// FUNCTION: HGSIM 0x1005fc4f
void __cdecl Mat3_MulVec(const float *m, float *a, float *b, float *c)
{
    float x = *a;
    float y = *b;
    float z = *c;

    *a = (float)((double)m[0] * (double)x + (double)m[1] * (double)y + (double)m[2] * (double)z);
    *b = (float)((double)m[3] * (double)x + (double)m[4] * (double)y + (double)m[5] * (double)z);
    *c = (float)((double)m[6] * (double)x + (double)m[7] * (double)y + (double)m[8] * (double)z);
}
