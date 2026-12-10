/*
 * Small leaf functions of HGSIM.DLL (original 0x1003217c..0x1003dc18).
 */
#ifndef HG_SIM_UNSORTED_1003_H
#define HG_SIM_UNSORTED_1003_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Fills the 40-byte header at 0x109e38c0 with the layout of a Windows BITMAPINFOHEADER. */
void __cdecl Dib_InitHeader(uint32_t width, int height);

/* 1.2's network functions */
#include "../net/net_on_2.h"

#endif
