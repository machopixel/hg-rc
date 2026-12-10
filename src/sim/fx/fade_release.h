/*
 * 0x10083xxx..0x1008cxxx: the device context and pixel buffer of the display window, drawing the buffer, and
 * releasing a record of the display driver.
 */
#ifndef HG_SIM_UNSORTED_1008_W4W_H
#define HG_SIM_UNSORTED_1008_W4W_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Releases the window drawing state: dword 0x1017b7d8 = 0; when the DC in dword 0x1017b3c0 is set, selects the old object
 * (dword 0x103729dc) back, deletes the bitmap in 0x1017b3c4 (when set), frees the pixel buffer 0x1015e9a0 (when set) and
 * releases the DC for the window 0x1017b8f0. Clears the dwords 0x1017b3c0, 0x1017b3c4, 0x1017b7c8, 0x1017b7cc,
 * 0x1017b7d0, 0x1015e9a0, the dword the pointer 0x1015e698 points to, and 0x1017b7d4. Returns 0.
 */
int __cdecl Gdi_ReleaseBitmap(void);

#endif
