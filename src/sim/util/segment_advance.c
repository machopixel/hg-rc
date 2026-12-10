#include "../ai/segment_advance.h"
#include "../data/segment.h"
#include "../ai/segment_compute.h"
#include "../world/bits_of.h"
#include "../data/renderconst.h"
#include "segment_advance.h"
#include "segment_compute.h"

// FUNCTION: HGSIM 0x1009cc82
void __cdecl Segment_ComputeLength(Segment *seg)
{
    double dx, dy, dz, length;

    if (seg->state == 2)
        return;
    dx = (double)seg->endX.f32 - seg->startX;
    dy = (double)seg->endY.f32 - seg->startY;
    dz = (double)seg->endZ.f32 - seg->startZ;
    length = W6G_SQRT(dx * dx + dy * dy + dz * dz);
    dx = dx / length;
    dy = dy / length;
    dz = dz / length;
    seg->dirX.f32 = (float)dx;
    seg->dirY.f32 = (float)dy;
    seg->dirZ.f32 = (float)dz;
    seg->length.f32 = (float)length;
    seg->state = 2;
}

// FUNCTION: HGSIM 0x1009ceab
void __cdecl Segment_SetEnd(Segment *seg, float x, float y, float z)
{
    uint32_t state;

    /* the original copies the three arguments as dwords */
    seg->endX.u32 = *(const u32a *)&x;
    seg->endY.u32 = *(const u32a *)&y;
    seg->endZ.u32 = *(const u32a *)&z;
    seg->deltaX = (float)((double)x - seg->startX);
    seg->deltaY = (float)((double)y - seg->startY);
    seg->deltaZ = (float)((double)z - seg->startZ);
    state = seg->state;
    seg->state = 0;
    if (state == 1) {
        Segment_Compute(seg);
    } else if (state == 2) {
        Segment_ComputeLength(seg);
    } else {
        seg->length.u32 = 0;
        seg->dirZ.u32 = 0;
        seg->dirY.u32 = 0;
        seg->dirX.u32 = 0;
    }
}
