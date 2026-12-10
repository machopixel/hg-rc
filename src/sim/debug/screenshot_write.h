#ifndef HG_SIM_DEBUG_SCREENSHOT_WRITE_H
#define HG_SIM_DEBUG_SCREENSHOT_WRITE_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../misc/filerec_copy.h"

/* debug/screenshot_write.c */
int __cdecl Screenshot_WriteTga(const char *name, int32_t width, int32_t height, int32_t stride, const uint8_t *pixels);

#endif
