/* The world's paths: World_AddPlanePacket fills a 0x744-byte record of
   g_planeRecords from a world file's path chunk, and Task_FollowPath moves an object along one with a 0x88-byte
   task state (the task's timer slot holds it). Layouts checked below. */
#ifndef HG_SIM_DATA_PATHRECORD_H
#define HG_SIM_DATA_PATHRECORD_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"
#include "camera.h"

#define PATH_POINTS 0x40

/* One key of a path: the position, the three angles (degrees) and its length in ticks. */
typedef struct PathPoint {
    float pos[3];               /* +0x0 */
    float pitch;                /* +0xc */
    float heading;              /* +0x10 */
    float roll;                 /* +0x14 */
    HgWord ticks;               /* +0x18: summed as u32 and s32 */
} PathPoint;

typedef struct PathRecord {
    char name[0x40];            /* +0x0: Task_FollowPath finds the path by it */
    int32_t count;              /* +0x40 */
    PathPoint points[PATH_POINTS]; /* +0x44 */
} PathRecord;

/* Task_FollowPath's state. */
typedef struct PathTask {
    MdlPtr *slot;               /* +0x0: the object's scene slot (SceneObj_ObjectSlot): the model held there */
    NodePtr node;               /* +0x4: the model's owner node, moved */
    const PathRecord *path;     /* +0x8: its PathRecord, 0 none */
    HgWord start;               /* +0xc: the time the path (re)started */
    HgWord length;              /* +0x10: the ticks of all its points */
    uint32_t rotate;            /* +0x14: 1 "rotate": face along the path */
    HgWord mode;                /* +0x18: 0 loop, 1 repeat, 2 once */
    Ramp x, y, z;               /* +0x1c, +0x2c, +0x3c: the position */
    WrapRamp pitch;             /* +0x4c */
    WrapRamp heading;           /* +0x60 */
    WrapRamp roll;              /* +0x74 */
} PathTask;

#define PR_AT(type, member, off) typedef char type##_##member##_At[offsetof(type, member) == (off) ? 1 : -1]
PR_AT(PathPoint, ticks, 0x18);
typedef char PathPoint_Size[sizeof(PathPoint) == 0x1c ? 1 : -1];
PR_AT(PathRecord, count, 0x40);
PR_AT(PathRecord, points, 0x44);
typedef char PathRecord_Size[sizeof(PathRecord) == 0x744 ? 1 : -1];
#if UINTPTR_MAX == 0xffffffffu   /* past the three pointers: the 32-bit offsets */
PR_AT(PathTask, mode, 0x18);
PR_AT(PathTask, x, 0x1c);
PR_AT(PathTask, pitch, 0x4c);
PR_AT(PathTask, heading, 0x60);
PR_AT(PathTask, roll, 0x74);
typedef char PathTask_Size[sizeof(PathTask) == 0x88 ? 1 : -1];
#endif
#undef PR_AT

#define PATH_AT(i) (&g_planeRecords[(i)])

#endif
