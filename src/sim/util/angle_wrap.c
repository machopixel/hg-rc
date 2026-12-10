#include "../gfx/lzw_alloc.h"
#include "access.h"
#include "../crt/crt_c.h"
#include "../data/camera.h"
#include "../data/netconst.h"
#include "../data/records10.h"
#include "angle_wrap.h"

// FUNCTION: HGSIM 0x10047e1a
float __cdecl Angle_WrapPeriod(void *rec, float x)
{
    WrapRamp *obj = (WrapRamp *)rec;
    float half = (float)((double)CAMERA_F(obj->wrap) / (double)g_netTwoB);
    double remainder = SIM_FMOD((double)x, (double)CAMERA_F(obj->wrap));
    float result = (float)remainder;

    if (remainder > (double)half)
        result = (float)((double)result - (double)CAMERA_F(obj->wrap));
    else if (-(double)half > (double)result)
        result = (float)((double)result + (double)CAMERA_F(obj->wrap));
    CAMERA_F(obj->ramp.target) = result;
    return result;
}
