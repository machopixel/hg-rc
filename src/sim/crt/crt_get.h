/*
 * Functions of the C runtime that is linked into HGSIM.DLL (0x10101xxx..0x10106xxx): output and argument helpers of
 * the formatter, bit-level double helpers, stream (FILE) helpers and the heap set-up. Stream records are used as
 * offsets: +0 next byte, +4 bytes left, +8 buffer, +0xc flags, +0x10 file handle, +0x18 buffer size (the offsets
 * every function below reads and writes together).
 *
 * Callees (original addresses):
 *   0x10101960 (character, stream, counter pointer)   0x100fd9a0 (character, mask)
 *   0x10105a60 (stream)                                0x101095f0 (character, stream)
 *   0x100fefe0 (block)                                 0x100fef30 (size -> block)
 *   0x100fe290 (stream)                                0x10109890 (file handle -> Windows handle)
 *   0x10106660 (no arguments)
 */
#ifndef HG_SIM_UNSORTED_1010_W6J_H
#define HG_SIM_UNSORTED_1010_W6J_H

#include <stdint.h>
#include "../data/crtstream.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef int(__cdecl *W6jPutCharFn)(int ch, void *stream, int *count);
typedef int(__cdecl *W6jCharMaskFn)(int ch, int mask);
typedef int(__cdecl *W6jStreamFn)(void *stream);
typedef int(__cdecl *W6jCharStreamFn)(int ch, void *stream);
typedef void(__cdecl *W6jFreeFn)(void *block);
typedef void *(__cdecl *W6jMallocFn)(uint32_t size);
typedef uint32_t(__cdecl *W6jOsHandleFn)(uint32_t fd);
typedef int(__cdecl *W6jVoidFn)(void);
typedef int(__cdecl *W6jCallbackFn)(uint32_t value);

/* When the flags have one of 0x83 and also 8: frees the buffer, clears flags 0x408 and the pointers and count. */
void __cdecl Crt_FreeBuf(CrtStream *stream);
/*
 * For the two streams at 0x10159b68 (slot 0) and 0x10159b88 (slot 1) whose handle has flag 0x40
 * (Crt_IsATty): counts in the dword 0x1017e964 and, unless flags 0x10c are set, gives the stream the
 * 0x1000-byte buffer kept in the slot dword at 0x1017e930 (allocated on first use) and sets flags 0x1102.
 * Returns 1 when it did, else 0.
 */
int __cdecl Crt_StBuf(CrtStream *stream);
/*
 * When the stream has flag 0x1000 runs 0x100fe290 on it; with a non-zero `release` it then also clears
 * flags 0x1100, the buffer size, next-byte and buffer pointers.
 */
void __cdecl Crt_FtBuf(int release, CrtStream *stream);
/*
 * For an open file handle (flag 1 in the handle table 0x10ac3720, count 0x10ac385c): FlushFileBuffers on its
 * Windows handle; returns 0 on success. Otherwise (or when the handle is not open) stores the GetLastError code
 * in the dword g_crtDosErrno (only on a failed flush), 9 in g_crtErrno, and returns -1.
 */
int __cdecl Crt_Commit(uint32_t fd);
/* Frees every non-null block in the 64 dwords at 0x10ac3720 (the handle table) and clears them. */
void __cdecl Crt_IoTerm(void);

#endif
