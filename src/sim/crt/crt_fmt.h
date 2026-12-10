/*
 * C runtime code of the DLL around 0x10100000..0x10102000 (heap check, binary search, file length, the Pentium
 * division check, text helpers of the number formatting).
 */
#ifndef HG_SIM_UNSORTED_1010_W6I_H
#define HG_SIM_UNSORTED_1010_W6I_H

#include <stdint.h>
#include "../data/crtstream.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/*
 * Binary search for key among num elements of width bytes from base, sorted for compare(key, element)
 * (C library bsearch). Returns the matching element or NULL.
 */
void *__cdecl Search_Binary(const void *key, uint8_t *base, uint32_t num, uint32_t width,
                            int(__cdecl *compare)(const void *, const void *));
/*
 * For an open handle (below dword 0x10ac385c, bit 0 of byte +4 of its 8-byte entry in the tables
 * pointed to from 0x10ac3720, 32 per table): position = 0x10105fe0(fd, 0, 1), end = 0x10105fe0(fd, 0, 2),
 * then back to the position if it differs; returns the end, or -1 if the first call gave -1. Other
 * handles: dword g_crtErrno = 9, dword g_crtDosErrno = 0, returns -1.
 */
int32_t __cdecl File_GetLength(uint32_t fd);

#endif
