#include "../misc/light_depth.h"
#include "../data/segment.h"
#include "../hud/render_submit.h"
#include "../debug/fns.h"
#include "util_defs.h"
#include "../data/effects.h"
#include "../data/renderconst.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "segment_set.h"

// FUNCTION: HGSIM 0x1009cb40
void __cdecl Segment_Set(Segment *obj, float a1, float a2, float a3, float a4, float a5, float a6, float scale)
{
    obj->startX = a1;
    obj->startY = a2;
    obj->startZ = a3;
    obj->dirX.f32 = a4;
    obj->dirY.f32 = a5;
    obj->dirZ.f32 = a6;
    obj->deltaX = (float)((double)scale * (double)a4);
    obj->deltaY = (float)((double)scale * (double)a5);
    obj->deltaZ = (float)((double)scale * (double)a6);
    obj->endX.f32 = (float)((double)a1 + (double)obj->deltaX);
    obj->endY.f32 = (float)((double)a2 + (double)obj->deltaY);
    obj->endZ.f32 = (float)((double)a3 + (double)obj->deltaZ);
    obj->length.f32 = scale;
    obj->state = 1;
}
