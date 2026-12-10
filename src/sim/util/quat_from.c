#include "../gear/flashtext_start.h"
#include "quat_multiply.h"
#include "vec_normalise.h"
#include "quat_from.h"

// FUNCTION: HGSIM 0x1006123b
void __cdecl Quat_FromAxisAngles(float a, float b, float c, int order, float *out)
{
    float inner[4];
    float middle[4];
    float outer[4];
    float t[4];

    switch (order) {
    case 1:
        Quat_FromAxisAngle(1.0f, 0.0f, 0.0f, a, inner);
        Quat_FromAxisAngle(0.0f, 1.0f, 0.0f, b, middle);
        Quat_FromAxisAngle(0.0f, 0.0f, 1.0f, c, outer);
        break;
    case 0:
        Quat_FromAxisAngle(1.0f, 0.0f, 0.0f, a, middle);
        Quat_FromAxisAngle(0.0f, 1.0f, 0.0f, b, inner);
        Quat_FromAxisAngle(0.0f, 0.0f, 1.0f, c, outer);
        break;
    case 2:
        Quat_FromAxisAngle(1.0f, 0.0f, 0.0f, a, inner);
        Quat_FromAxisAngle(0.0f, 1.0f, 0.0f, b, outer);
        Quat_FromAxisAngle(0.0f, 0.0f, 1.0f, c, middle);
        break;
    default:
        out[2] = 0.0f;
        out[1] = 0.0f;
        out[0] = 0.0f;
        out[3] = 1.0f;
        return;
    }
    Quat_Multiply(middle, inner, t);
    Quat_Multiply(outer, t, out);
}
