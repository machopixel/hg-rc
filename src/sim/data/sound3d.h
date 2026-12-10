/* The 3D sound parameter records: 1.2 builds them in the
 * layout of DirectSound's DS3DLISTENER / DS3DBUFFER (0x40 bytes, the size first) and passes their address to the
 * listener's and buffer's SetAllParameters (Sound_Reset3d 0x1002d75c / 0x1002d76d, SndSdl_100397e7 0x1002d900,
 * SndSdl_10039931 0x1002d9e0). The SDL3 port has no counterpart for those calls, so the port only writes them. */
#ifndef HG_SIM_DATA_SOUND3D_H
#define HG_SIM_DATA_SOUND3D_H

#include <stddef.h>
#include <stdint.h>

typedef struct Listener3d {
    uint32_t size;              /* +0x0: 0x40 */
    float position[3];          /* +0x4: the camera */
    float velocity[3];          /* +0x10: the player gear's at548..at550 */
    float front[3];             /* +0x1c: (sin(rot0), 0, sin(rot0 + a quarter turn)) */
    float top[3];               /* +0x28: (0, 1, 0) */
    float distanceFactor;       /* +0x34: 0.01 */
    float rolloffFactor;        /* +0x38: 1.0 */
    float dopplerFactor;        /* +0x3c: 1.0 */
} Listener3d;

typedef struct Buffer3d {
    uint32_t size;              /* +0x0: 0x40 */
    float position[3];          /* +0x4: the unit's position */
    float velocity[3];          /* +0x10: its gear's at548..at550 */
    uint32_t insideConeAngle;   /* +0x1c: 360 */
    uint32_t outsideConeAngle;  /* +0x20: 360 */
    float coneOrientation[3];   /* +0x24: (0, 0, 1) */
    int32_t coneOutsideVolume;  /* +0x30: 0 */
    float minDistance;          /* +0x34: 2500.0 */
    float maxDistance;          /* +0x38: 30000.0 */
    uint32_t mode;              /* +0x3c: 0 */
} Buffer3d;

typedef char Listener3d_Size[sizeof(Listener3d) == 0x40 ? 1 : -1];
typedef char Listener3d_front_At[offsetof(Listener3d, front) == 0x1c ? 1 : -1];
typedef char Listener3d_distanceFactor_At[offsetof(Listener3d, distanceFactor) == 0x34 ? 1 : -1];
typedef char Buffer3d_Size[sizeof(Buffer3d) == 0x40 ? 1 : -1];
typedef char Buffer3d_insideConeAngle_At[offsetof(Buffer3d, insideConeAngle) == 0x1c ? 1 : -1];
typedef char Buffer3d_minDistance_At[offsetof(Buffer3d, minDistance) == 0x34 ? 1 : -1];

#endif
