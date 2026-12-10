/*
 * Functions in 0x1004170e..0x10046fe5 (unit position packet, camera path and modes, data files). Floating point
 * follows the original x87 code with the game's control word (53-bit precision): every intermediate is a double and
 * only a store to a float rounds to float (see world/bits_of.h for the FCOM idioms); _ftol is Render_Ftol
 * (hud/render_submit.h). The camera is the 0x40-byte record that [0x1014cae0] points to (+0 x, +4 y, +8 z,
 * +0xc..+0x14 angles, +0x3c field of view).
 */
#ifndef HG_SIM_UNSORTED_1004_W8U_H
#define HG_SIM_UNSORTED_1004_W8U_H

#include <stdint.h>
#include "../data/matchstats.h"
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* The C library of the DLL: fclose 0x100fd760, fseek 0x100feb20, fread 0x100fe830, _close 0x101049c0,
 * _write 0x10105750, _read 0x10105b50, fabs 0x100fcb70 (double in, st(0) out). */
#define W8U_FABS_1004 hg_fabs

/* Reads the whole file (mode "r") into buffer, or into a new HeapAlloc block when buffer is 0; 0 if it does not
 * open. */
void *__cdecl File_LoadWhole(const char *name, void *buffer);

/* Opens name (_open 0x8000), reads it whole into *buffer (HeapAlloc, or Heap_AllocRaw when alloc is set); returns
 * the open handle with *size set, or -1. */
int32_t __cdecl File_ReadAll(const char *name, uint32_t *size, void **buffer, const uint32_t *alloc);

/* Writes 0x1d4 bytes of data to the file (full name by Path_InFolder); 0, or -1 when it does not open. */
int __cdecl File_SaveRecord(const char *name, const void *data);

/* *out = a zeroed 0x17-byte block, filled from the file when it reads, then reset by [0x1015ec58]; 1, or -1. */
int __cdecl Settings_Load(const char *name, uint8_t **out);

#endif
