#include <stdint.h>
#include "../data/segment.h"
#include "../util/access.h"
#include "box_set.h"

// FUNCTION: HGSIM 0x1009cab0
void __cdecl Box_Set(Segment *box, float minX, float minY, float minZ, float maxX, float maxY, float maxZ)
{
    box->startX = minX;
    box->startY = minY;
    box->startZ = minZ;
    box->endX.f32 = maxX;
    box->endY.f32 = maxY;
    box->endZ.f32 = maxZ;
    box->deltaX = (float)((double)maxX - (double)minX);
    box->deltaY = (float)((double)maxY - (double)minY);
    box->deltaZ = (float)((double)maxZ - (double)minZ);
    box->length.u32 = 0;
    box->dirZ.u32 = 0;
    box->dirY.u32 = 0;
    box->dirX.u32 = 0;
    box->state = 0;
}
