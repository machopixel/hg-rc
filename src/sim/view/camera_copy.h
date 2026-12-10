#ifndef HG_SIM_VIEW_CAMERA_COPY_H
#define HG_SIM_VIEW_CAMERA_COPY_H
#include <stdint.h>
#include "../gfx/lzw_add.h"

/* Copies the 6 dwords at src to dst and returns 1; 0 when either is null or src+0x18 is 0. */
int __cdecl Camera_CopyKey(void *dst, const void *src);

#endif
