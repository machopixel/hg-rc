/*
 * Functions of the C runtime linked into HGSIM.DLL (0x10106660..0x1010d340): the small-block heap regions, the file
 * handle table, stream push-back, command line splitting, string helpers and a few wrappers.
 */
#ifndef HG_SIM_UNSORTED_1010_W6K_H
#define HG_SIM_UNSORTED_1010_W6K_H
#include "../files/crt_str.h"
#include "../data/crtstream.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* ---- stream structures (+0 pointer, +4 count, +8 buffer, +0xc flags, +0x14 one-byte buffer,
 * +0x18 buffer size) ---- */
/* Gives the stream a 4 KB buffer from 0x100fef30 (flag 8), or its own 2-byte buffer at +0x14 (flag 4). */
void __cdecl Crt_GetBuf(CrtStream *stream);

/* ---- the handle table (64 blocks of 32 eight-byte slots, pointers at 0x10ac3720,
 * slot count in 0x10ac385c) ---- */
/* Returns the number of the first slot whose flag bit 1 is clear (its dword set to -1), adding a block from
 * 0x100fef30 when needed; -1 when none. */
int32_t __cdecl Crt_AllocOsfHnd(void);
/* Stores value in a slot whose dword is -1 (also SetStdHandle for 0..2 when 0x1017e900 is 1); 0, or -1 with 9 in
 * g_crtErrno. */
int32_t __cdecl Crt_SetOsfHnd(uint32_t fh, uint32_t value);
/* Sets a used slot back to -1 (SetStdHandle(.., 0) for 0..2 when 0x1017e900 is 1); 0, or -1 with 9 in g_crtErrno. */
int32_t __cdecl Crt_FreeOsfHnd(uint32_t fh);
/* 0x101099a0(a, b, 0x40, c). */
uint32_t __cdecl Crt_Open(const void *a, uint32_t b, uint32_t c);
/* _sopen (file name, open flags, share flag 0x10..0x40, permission) -> handle number, or -1 (C runtime replacement,
 * files: opens through Plat_FileCreate). */
int32_t __cdecl Crt_SOpen(const char *path, uint32_t oflag, uint32_t shflag, uint32_t pmode);

/* Copies s into a new block from 0x100fef30; 0 when s is 0 or there is no block. */
char *__cdecl Crt_StrDup(const char *s);
/* Compares at most n characters ignoring case (ASCII when the dword at 0x1017e950 is 0, otherwise through
 * 0x100ff280); -1, 0 or 1. */
int32_t __cdecl Crt_StrNICmp(const uint8_t *a, const uint8_t *b, uint32_t n);
/* Splits a command line into words (quotes, backslashes, two-byte characters flagged 4 in 0x1017eac1). Writes
 * the pointers to argv and the text to args when they are not 0; counts words + 1 and bytes. */
void __cdecl Crt_ParseCmdLine(const uint8_t *cmd, char **argv, uint8_t *args, int32_t *nargs, int32_t *nchars);

/* Shows a message box through user32.dll functions looked up once (0x1017e9a8..0x1017e9b0); 0 when not found. */
int32_t __cdecl Crt_MessageBox(const char *text, const char *caption, uint32_t type);
/* Code page: -2 GetOEMCP, -3 GetACP, -4 the dword at 0x1017e960 (each sets 0x1017ebdc to 1), else cp itself. */
uint32_t __cdecl Crt_GetSystemCp(uint32_t cp);
/* When 0x1017e8fc is 1 (or 0 with 0x1017e900 == 1): 0x10108430(0xfc), the callback at 0x1017ebe8, 0x10108430(0xff). */
void __cdecl Crt_MsgBanner(void);

/* strstr: the first place where `needle` occurs in `hay` (hay itself for an empty needle), or null. */
char *__cdecl Crt_StrStr(const char *hay, const char *needle);

/*
 * The character class word of c (table pointer at 0x10159450, indexed from -1 to 255) masked with `mask`.
 * Other values of c go to 0x10104fd0 with the one or two bytes of c (two when the high byte of the class word of
 * the byte (c >> 8) has bit 0x80); 0 when that fails.
 */
int __cdecl Crt_IsCType(int c, int mask);

/*
 * atol: skips bytes of class 8 (space), takes one '-' or '+', then adds decimal digits (class 4) with wrapping
 * 32-bit arithmetic. When the dword 0x1015965c is above 1 the classes come from Crt_IsCType.
 */
int32_t __cdecl Crt_AToL(const char *s);

/* atoi: Crt_AToL. */
int32_t __cdecl Crt_AToI(const char *s);

/* 0x100fd2b0(s, end, base, 0). */
int32_t __cdecl Crt_StrToL(const char *s, char **end, int base);

/* 0x100fd2b0(s, end, base, 1). */
int32_t __cdecl Crt_StrToUL(const char *s, char **end, int base);

/* 0x100fd820(name, mode, 0x40). */
CrtStream *__cdecl Crt_FOpen(const char *name, const char *mode);

/*
 * Scans the string s with 0x10103ba0 through a stream structure on the stack: buffer and position s, count
 * strlen(s), flags 0x49; the variable arguments are handed over as a pointer. Returns what 0x10103ba0 returns.
 */
int __cdecl Crt_SScanF(const char *s, const char *format, ...);

#endif
