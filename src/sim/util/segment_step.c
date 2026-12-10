#include "../weapon/cd_drive.h"
#include "../data/segment.h"
#include "../ai/segment_compute.h"
#include "access.h"
#include "../data/renderconst.h"
#include "segment_compute.h"
#include "segment_step.h"

typedef float HG_MAY_ALIAS w5c_f32;

// FUNCTION: HGSIM 0x1009cf67
void __cdecl Segment_StepTo(Segment *obj, float t)
{
    float step;

    if (!(SIM_FABS_C((double)obj->deltaY) >= (double)g_renderTinyC))
        return;
    step = (float)(((double)t - (double)obj->startY) * (double)obj->length.f32
                   / (double)obj->deltaY);
    Segment_PointAt(obj, step);
}
