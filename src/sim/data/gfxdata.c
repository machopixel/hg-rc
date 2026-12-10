/* The graphics library's state. */
#include "gfxdata.h"
GfxEncoder g_gfxEncoder = {0};
uint8_t g_gfxRemap[0x100] = {0};
int32_t g_gfxCorners[4][5] = {0};
