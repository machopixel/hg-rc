#ifndef HG_SIM_MENU_SCREEN_PRESENT_H
#define HG_SIM_MENU_SCREEN_PRESENT_H
#include <stdint.h>
#include "../render/palette_set.h"

/*
 * When [0x10179ca0] or [0x10179ca4] is set and [0x1017b92c] is 0 runs 0x10083801(); otherwise SetDIBitsToDevice of the
 * whole bitmap [0x1015e9a0] (size [0x109e3d14] by [0x109e3d18], info block 0x109e38c0) to the window's DC [0x1017b3c0],
 * result in [0x103729c4]. When that is 0 the last error is passed to the (empty) log function Window_AfterMessageNone with the message
 * 0x1014af9c. Returns -1 unless all [0x109e3d18] lines were drawn, else 0.
 */
int __cdecl Screen_PresentBitmap(void);

#endif
