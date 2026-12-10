/* The camera's data, named (were HGSIM.DLL data addresses). */
#ifndef HG_SIM_DATA_CAMERA_H
#define HG_SIM_DATA_CAMERA_H

#include <stdint.h>
#include "../util/access.h"

/* A float stored as its bits in a ramp field, read or written as a float. */
typedef float HG_MAY_ALIAS camera_f32;
#define CAMERA_F(field) (*(camera_f32 *)&(field))

/* A ramp: a value moving to its target over a time (Ramp_Start starts one, Value_MoveTimed steps it). The values
   are float bits. */
typedef struct Ramp {
    uint32_t start;             /* +0x0: the game time [0x1015dc78] it started */
    uint32_t target;            /* +0x4 */
    uint32_t value;             /* +0x8 */
    float duration;             /* +0xc */
} Ramp;

/* A ramp of an angle (Value_MoveLinearLimited): the ramp and the value it wraps at (360.0). */
typedef struct WrapRamp {
    Ramp ramp;
    uint32_t wrap;              /* +0x10 (float bits) */
} WrapRamp;

/* One key of the camera path (0x1c bytes): the position, the three angles and the key's length in ticks. */
typedef struct CameraKey {
    uint32_t x, y, z;           /* +0x0..+0x8 (float bits) */
    uint32_t angle0;            /* +0xc: the camera's +0xc */
    uint32_t angle1;            /* +0x10: the camera's +0x10 */
    uint32_t angle2;            /* +0x14: the camera's +0x14 */
    int32_t ticks;              /* +0x18 */
} CameraKey;

#define CAMERA_KEYS 10

/* The scripted camera path (Camera_PathAddKey adds keys, Camera_PathSetKey starts one, Camera_PathStep plays it), in the
   original's order (was 0x1015ed10..0x1015ee9b). */
typedef struct CameraPath {
    Ramp angle0;                /* the camera's +0xc */
    int32_t key;                /* the key being played */
    uint32_t unused24;
    Ramp z;                     /* the camera's +0x8 */
    int32_t keyTime;            /* the ticks into the key */
    uint32_t unused3c;
    Ramp angle2;                /* the camera's +0x14 */
    Ramp x;                     /* the camera's +0x0 */
    Ramp angle1;                /* the camera's +0x10 */
    CameraKey keys[CAMERA_KEYS];
    Ramp y;                     /* the camera's +0x4 */
    uint32_t playing;
} CameraPath;

/* One of the five 0x1c-byte camera records at 0x109b9b00: only cleared (Camera_SetupModes); nothing reads them. */
typedef struct CameraSlot {
    uint32_t cleared[7];
} CameraSlot;

/* The camera modes' state (the follow camera Camera_FreeStep, the free camera Camera_ModeMove, the offsets of
   Camera_ModeOrbit), in the original's order (was 0x109b9a84..0x109b9bbf). */
typedef struct CameraModes {
    uint32_t heightMax;         /* the follow camera's highest height (float bits; from [0x1015eef4]) */
    Ramp z;                     /* the camera's +0x8, behind the target */
    uint32_t unused14[4];       /* 1.2 */
    WrapRamp angle1;            /* the camera's +0x10 */
    uint32_t unusedB4[3];
    WrapRamp angle0;            /* the camera's +0xc */
    float heightMin;            /* the lowest height: -(unit +0x520) */
    uint32_t unusedD8[2];
    Ramp offsetA;               /* added to Camera_ModeOrbit's first offset (target [0x1015fd98]) */
    Ramp y;                     /* the camera's +0x4 */
    CameraSlot slots[5];
    float heightMinFlag20;      /* the lowest height with the unit's word +0x560 bit 0x20 */
    Ramp offsetB;               /* added to Camera_ModeOrbit's second offset (target [0x1015fd9c]) */
    Ramp roll;                  /* the free camera's +0x14 term (Camera_ModeMove) */
    Ramp x;                     /* the camera's +0x0 */
} CameraModes;

/* The camera's state: the scripted path, the modes' working values, and the mode, zoom and orbit settings
   (were globals of 1.2's data). */
typedef struct CameraState {
    CameraPath path;            /* the scripted camera path (1.2 0x1015ed10) */
    uint32_t keyCount;          /* the path's keys in use, 10 at most (1.2 0x1013aec4) */
    float orbit;                /* Camera_FreeStep's orbit heading in degrees, 180.0f at the start (1.2 0x1013aec8) */
    uint32_t zoom;              /* the camera's +0x18 zoom without Camera_Mode, 1.0f (float bits) (1.2 0x1013aecc) */
    uint32_t zoomAlt;           /* and with it, 1.0f (1.2 0x1013aed0) */
    uint32_t view;              /* the camera mode in use, -1 none (1.2 0x1013aed4) */
    uint32_t viewBefore;        /* the one before mode 3, -1 none (1.2 0x1013aed8) */
    uint32_t ownReset;          /* set when the own unit's record is reset (Gear_Reset); nothing reads it (1.2 0x1013aedc) */
    int32_t lockedMode;         /* Camera_SetMode's mode while [0x10179cd4] is set, -1 until then (1.2 0x1013aee0) */
    uint32_t dropRate;          /* Camera_ModeChase's fall per tick (float bits) (1.2 0x1013aee4) */
    CameraModes modes;          /* the camera modes' working values (1.2 0x109b9a84) */
} CameraState;

extern CameraState g_cameraState;

extern CameraKey g_cameraSaved;  /* the saved camera: position, angles, +0x18 (data/camera.h) (was 0x109b9a20) */
#endif
