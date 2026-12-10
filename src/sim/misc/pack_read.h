/*
 * Game file loading, the resource and memory cache (original source C:\projx\Code\sim\Mem\sysfile.c / syscache.c). The
 * C library calls (malloc 0x100fef30 / free 0x100fefe0 on the game heap [0x1017b8f8],
 * fseek, fread, assert 0x100ff860, ...) are the sim's own C runtime (src/sim/crt).
 */
#ifndef HG_SIM_UNSORTED_100B_W25_H
#define HG_SIM_UNSORTED_100B_W25_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif
