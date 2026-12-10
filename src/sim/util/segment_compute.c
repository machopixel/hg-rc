#include "../ai/segment_compute.h"
#include "../data/segment.h"
#include "../fx/vec_length.h"
#include "../world/bits_of.h"
#include "../data/renderconst.h"
#include "segment_compute.h"
#include "vec_length.h"
static const float g_renderZeroC = 0.0f;  /* (was 0x1012ba04) */

// FUNCTION: HGSIM 0x1009cbde
float __cdecl Segment_Length(Segment *seg)
{
    if (seg->state == 0)
        Segment_Compute(seg);
    return seg->length.f32;
}

// FUNCTION: HGSIM 0x1009cbfe
void __cdecl Segment_Compute(Segment *seg)
{
    if (seg->state == 0) {
        float length;

        seg->length.f32 = (float)Vec_Length(seg->deltaX, seg->deltaY, seg->deltaZ);
        length = seg->length.f32;
        if (length > g_renderZeroC) {
            seg->dirX.f32 = (float)((double)seg->deltaX / length);
            seg->dirY.f32 = (float)((double)seg->deltaY / length);
            seg->dirZ.f32 = (float)((double)seg->deltaZ / length);
            seg->state = 1;
        }
    }
}

// FUNCTION: HGSIM 0x1009cd36
void __cdecl Segment_PointAt(Segment *seg, float t)
{
    if (seg->state == 0)
        Segment_Compute(seg);
    if (seg->state != 0) {
        seg->endX.f32 = (float)((double)t * seg->dirX.f32 + seg->startX);
        seg->endY.f32 = (float)((double)t * seg->dirY.f32 + seg->startY);
        seg->endZ.f32 = (float)((double)t * seg->dirZ.f32 + seg->startZ);
        seg->deltaX = (float)((double)seg->endX.f32 - seg->startX);
        seg->deltaY = (float)((double)seg->endY.f32 - seg->startY);
        seg->deltaZ = (float)((double)seg->endZ.f32 - seg->startZ);
        seg->length.u32 = Bits_OfFloat(t);
    }
}
