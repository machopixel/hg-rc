/* A screen-noise effect (g_screenNoiseX / g_screenNoiseY point at one, 0 none; Screen_ShowNoisy): the area of the frame
   buffer it jitters and its chances, in percent. Nothing in the port sets either
   pointer to anything but 0; the layout comes from the reads. */
#ifndef HG_SIM_DATA_SCREENNOISE_H
#define HG_SIM_DATA_SCREENNOISE_H

#include <stdint.h>
#include "../util/access.h"

typedef struct ScreenNoise {
    uint32_t left;          /* +0x0: byte offset of the area in a row */
    int32_t top;            /* +0x4: first row (rows are 0x280 bytes) */
    int32_t width;          /* +0x8: bytes per row of the area */
    int32_t rows;           /* +0xc: also the roll offset's modulus */
    int32_t chance;         /* +0x10: of any noise this frame */
    int32_t jitter;         /* +0x14: the most a row's shift changes by */
    int32_t rollChance;     /* +0x18: of rolling the picture instead of jittering (X only) */
    int32_t holdChance;     /* +0x1c: of the roll stopping (X only) */
} ScreenNoise;

typedef char ScreenNoise_Size[sizeof(ScreenNoise) == 0x20 ? 1 : -1];


#endif
