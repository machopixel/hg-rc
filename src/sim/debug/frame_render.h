/*
 * Functions of HGSIM.DLL at 0x10034ec9 (the frame driver of the 3-D view).
 */
#ifndef HG_SIM_UNSORTED_1003_W9E_H
#define HG_SIM_UNSORTED_1003_W9E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Draws the sky for the camera; clears the view (view record, colour); draws a cell. */
/* The driver's polygon routine (slot 0x1014cb4c): (count, vertices, colour). */
typedef void(__cdecl *W9eDriverPolyFn)(int count, void *vertices, uint32_t colour);

#endif
