/*
 * More of the C runtime linked into HGSIM.DLL (0x10104970..0x1010d180): stream set-up and refill, the handle table
 * start-up, the small-block heap allocator, locale wrappers around the Windows string functions, environment and
 * command line set-up, the run-time error message writer and the special-operand helper of the power function.
 */
#ifndef HG_SIM_UNSORTED_1010_W7S_H
#define HG_SIM_UNSORTED_1010_W7S_H

#include <stdint.h>
#include "../data/crtstream.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* Parses the mode text ("r", "w", "a", then + b t c n S R T D), opens name with 0x101099a0 and sets up
 * the stream; returns it, or 0. */
CrtStream *__cdecl Crt_OpenFile(const char *name, const char *mode, uint32_t share, CrtStream *stream);
/* Returns the first stream of the table at [0x10ac3860] (0x10ac4ba0 entries) with none of the flags 0x83,
 * making a new 0x20-byte one in an empty slot; cleared with handle -1. 0 when none. */
CrtStream *__cdecl Crt_GetStream(void);
/* Stores the Windows error code in g_crtDosErrno and its mapped number (table 0x101599e0, ranges
 * 0x13..0x24 -> 0xd, 0xbc..0xca -> 8, else 0x16) in g_crtErrno. */
void __cdecl Crt_DosMapErr(uint32_t oserr);
/* Refills the stream buffer with 0x10105b50 and returns the next byte, or -1 (flags 0x10 / 0x20). */
int32_t __cdecl Crt_FilBuf(CrtStream *stream);
/* Builds the handle table: the first block, the handles passed in the start-up information, and the
 * three standard handles; then SetHandleCount. */
uint32_t __cdecl Crt_IoInit(void);
/* The handle stored in slot fh when its flag bit 1 is set; else -1 with 9 in g_crtErrno. */
uint32_t __cdecl Crt_GetOsfHandle(uint32_t fh);

/* ---- code pages and conversions ("C" locale only) ---- */
/* Sets the multibyte code page (Crt_GetSystemCp of cp): the lead-byte table at 0x1017eac1 from the known
 * pages at 0x1015be68 or from GetCPInfo. 0, or -1 when the page is unknown. */
int32_t __cdecl Crt_SetMbcp(uint32_t cp);
/* Crt_SetMbcp(-3). */
int32_t __cdecl Crt_InitMbcTable(void);
/* Upper case in place: ASCII a..z (the "C" locale only; the original used LCMapString with a locale set). Returns
 * s. */
char *__cdecl Crt_StrUpper(char *s);

/* Copies the texts of the environment block [0x1017e8f4] that do not start with '=' into new blocks,
 * listed in a new pointer array (g_crtEnviron); frees the block. */
void __cdecl Crt_SetEnvP(void);
/* Takes the module name into 0x1017e9b8 (pointer in g_crtProgramName), splits the command line [0x10ac4ba4]
 * (or the module name) with Crt_ParseCmdLine into one new block (g_crtArgv); returns the word count in
 * g_crtArgc. */
int32_t __cdecl Crt_SetArgv(void);
/* A copy of the environment strings (16-bit ones converted, the choice made once at 0x1017ebe4); 0 on
 * failure. */
char *__cdecl Crt_GetEnvStrings(void);
/* The C runtime start-up for the C copy of its state: _CRT_INIT's process attach (1 when it
 * succeeds) and detach, the stdio set-up 0x10105610, its end 0x101056d0 and _fcloseall 0x10109d60. */
int __cdecl Crt_StartUp(void);
void __cdecl Crt_ShutDown(void);
void __cdecl Crt_InitStdio(void);
void __cdecl Crt_EndStdio(void);
int __cdecl Crt_FCloseAll(void);
/* Writes the run-time message for code (table 0x1015bf58) to the error handle or shows it with
 * Crt_MessageBox after "Runtime Error!" and the program name. */
void __cdecl Crt_NMsgWrite(uint32_t code);

#endif
