#ifndef HG_SIM_MENU_SCREEN_STRETCH_H
#define HG_SIM_MENU_SCREEN_STRETCH_H
#include <stdint.h>
#include "../gear/heap_alloc.h"

/*
 * Two identical functions: StretchDIBits(dc [0x1017b3c0], 0, 0, [0x109e3d14], [0x109e3d18], x0, [0x109e3d18] - y1 - 1,
 * x1 - x0 + 1, y1 - y0 + 1, bits [0x1015e9a0], info 0x109e38c0, 1, SRCCOPY): copies the rectangle (x0,y0)-(x1,y1)
 * of the bottom-up bitmap to the top-left of the DC. The result is stored in [0x103729c4]; returns 0 when it
 * equals the height [0x109e3d18], else -1.
 */
int __cdecl Screen_Stretch(int x0, int y0, int x1, int y1);

#endif
