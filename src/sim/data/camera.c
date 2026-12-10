/* The camera's data (see camera.h). */
#include "camera.h"
   /* 0x109b9a84..0x109b9bbf, all zero in the DLL's stored data */    /* 0x1015ed10..0x1015ee9b, all zero in the DLL's stored data */

typedef char CameraKeySize[sizeof(CameraKey) == 0x1c ? 1 : -1];        /* the layouts above */
typedef char CameraPathSize[sizeof(CameraPath) == 0x18c ? 1 : -1];
typedef char CameraModesSize[sizeof(CameraModes) == 0x144 ? 1 : -1];

/* The camera's state (camera.h): 1.2's starting values; the path and the modes start at zero. */
CameraState g_cameraState = {
    .keyCount = 10,
    .orbit = 180.0f,
    .zoom = 0x3f800000u,
    .zoomAlt = 0x3f800000u,
    .view = 0xffffffffu,
    .viewBefore = 0xffffffffu,
    .ownReset = 1,
    .lockedMode = -1,
    .dropRate = 0x3e727bb3u,
};
