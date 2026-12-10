/*
 * More of the C runtime linked into HGSIM.DLL (0x10100000..0x1010d000): the low-level file handle functions (seek,
 * write, read, close, size change) on the handle table, small text helpers, local time and the time zone set-up, the
 * environment setter, abort, and two pieces of the floating-point error path.
 *
 * Handle table: 0x10ac3720 holds pointers to blocks of 32 eight-byte slots (+0 Windows handle, +4 flag byte, +5 a
 * byte read ahead), 0x10ac385c the slot count. g_crtErrno / g_crtDosErrno take the error number and the Windows error
 * code.
 */
#ifndef HG_SIM_UNSORTED_1010_W8A_H
#define HG_SIM_UNSORTED_1010_W8A_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* ---- w8A_lowio.c: handle-level file functions ---- */
/* SetFilePointer(handle of fh, offset, 0, origin); clears flag 2 of the slot. The new position, or -1 (error 9
 * for a closed or unknown fh, else the mapped Windows error). */
int32_t __cdecl Crt_LSeek(uint32_t fh, int32_t offset, uint32_t origin);
/* WriteFile of cnt bytes; handles with flag 0x80 (text) write through a 0x400-byte buffer that puts '\r'
 * before each '\n'. Returns the bytes taken from buf (the added '\r' not counted), 0 for a 0x1a first byte on
 * a flag 0x40 handle, else -1. A flag 0x20 handle seeks to its end first. */
int32_t __cdecl Crt_Write(uint32_t fh, const uint8_t *buf, uint32_t cnt);
/* ReadFile of up to cnt bytes (after the read-ahead byte of pipes and devices, flags 0x48); text handles
 * (flag 0x80) turn "\r\n" into '\n' and stop at 0x1a. Returns the bytes left in buf, 0 at end of file or a
 * broken pipe (Windows error 0x6d), else -1. */
int32_t __cdecl Crt_Read(uint32_t fh, uint8_t *buf, uint32_t cnt);
/* CloseHandle (not for 1 / 2 when both share one Windows handle), frees the slot (Crt_FreeOsfHnd). 0 or -1. */
int32_t __cdecl Crt_Close(uint32_t fh);
/* Grows the file with zero bytes (binary mode for the writes) or cuts it with SetEndOfFile; the position is
 * kept. 0 or -1. */
int32_t __cdecl Crt_ChSize(uint32_t fh, int32_t size);

/* vsprintf: 0x10100fd0 on a string stream with room 0x7fffffff, then the closing 0. */
int32_t __cdecl Crt_VSPrintf(char *buf, const char *fmt, void *args);

#endif
