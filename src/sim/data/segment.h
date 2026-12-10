/* A line segment record (0x38 bytes; Segment_*: start, end, delta, unit direction, length and state). Every field
   sits at the offset the code read it at (checked below) with the type it was read with; an offset read two ways
   is an HgWord union (util/access.h). Layout unchanged. */
#ifndef HG_SIM_DATA_SEGMENT_H
#define HG_SIM_DATA_SEGMENT_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

#pragma pack(push, 1)
typedef struct HG_MAY_ALIAS Segment {
    float    startX; /* +0x0: start point x */
    float    startY; /* +0x4: start point y */
    float    startZ; /* +0x8: start point z */
    HgWord   endX; /* +0xc: end point x */
    HgWord   endY; /* +0x10: end point y */
    HgWord   endZ; /* +0x14: end point z */
    float    deltaX; /* +0x18: end minus start, x */
    float    deltaY; /* +0x1c: end minus start, y */
    float    deltaZ; /* +0x20: end minus start, z */
    HgWord   dirX; /* +0x24: unit direction x */
    HgWord   dirY; /* +0x28: unit direction y */
    HgWord   dirZ; /* +0x2c: unit direction z */
    HgWord   length; /* +0x30: its length */
    uint32_t state; /* +0x34: 0 to compute, 1 computed (Segment_Compute), 2 length only (Segment_ComputeLength) */
} Segment;
#pragma pack(pop)

typedef char Segment_startX_At[offsetof(Segment, startX) == 0x0 ? 1 : -1];
typedef char Segment_startY_At[offsetof(Segment, startY) == 0x4 ? 1 : -1];
typedef char Segment_startZ_At[offsetof(Segment, startZ) == 0x8 ? 1 : -1];
typedef char Segment_endX_At[offsetof(Segment, endX) == 0xc ? 1 : -1];
typedef char Segment_endY_At[offsetof(Segment, endY) == 0x10 ? 1 : -1];
typedef char Segment_endZ_At[offsetof(Segment, endZ) == 0x14 ? 1 : -1];
typedef char Segment_deltaX_At[offsetof(Segment, deltaX) == 0x18 ? 1 : -1];
typedef char Segment_deltaY_At[offsetof(Segment, deltaY) == 0x1c ? 1 : -1];
typedef char Segment_deltaZ_At[offsetof(Segment, deltaZ) == 0x20 ? 1 : -1];
typedef char Segment_dirX_At[offsetof(Segment, dirX) == 0x24 ? 1 : -1];
typedef char Segment_dirY_At[offsetof(Segment, dirY) == 0x28 ? 1 : -1];
typedef char Segment_dirZ_At[offsetof(Segment, dirZ) == 0x2c ? 1 : -1];
typedef char Segment_length_At[offsetof(Segment, length) == 0x30 ? 1 : -1];
typedef char Segment_state_At[offsetof(Segment, state) == 0x34 ? 1 : -1];


#endif
