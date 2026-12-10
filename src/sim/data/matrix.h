/* A 3x4 matrix (0x30 bytes, as the scene nodes, the camera and Mat3x4_* keep it): the 3x3 rotation row by row
   (m[0..8]) and the translation (m[9..11]). Read both as floats and as dwords (HgWord). */
#ifndef HG_SIM_DATA_MATRIX_H
#define HG_SIM_DATA_MATRIX_H

#include <stdint.h>
#include "../util/access.h"

typedef struct Mat34 {
    HgWord m[12];
} Mat34;

typedef char Mat34_Size[sizeof(Mat34) == 0x30 ? 1 : -1];

#define MAT34(p) ((const Mat34 *)(const void *)(p))
/* the matrix as the float array the Mat3x4_* / Quat_* functions take */
#define M34F(mat) (&(mat).m[0].f32)

#endif
