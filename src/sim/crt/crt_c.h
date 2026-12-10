/*
 * C runtime code of the DLL around 0x100fd000..0x10100000 (sorting, copying, the heap front end, streams, string
 * compare, the exit sequence).
 */
#ifndef HG_SIM_UNSORTED_100F_W6I_H
#define HG_SIM_UNSORTED_100F_W6I_H

#include <stdint.h>
#include "../data/crtstream.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

typedef int(__cdecl *W6iCompareFn)(const void *, const void *);
typedef void(__cdecl *W6iVoidFn)(void);

/*
 * Sorts the elements from lo to hi (both included, width bytes each) by repeatedly finding the largest
 * one (compare(p, largest) > 0; the first of equal ones wins) and swapping it to the end (Mem_Swap).
 * Pointer comparisons are unsigned.
 */
void __cdecl Sort_SelectionSort(uint8_t *lo, uint8_t *hi, uint32_t width, W6iCompareFn compare);
/* Copies n bytes from src to dst; overlapping areas are handled like memmove. Returns dst. */
void *__cdecl Mem_Copy(void *dst, const void *src, uint32_t n);
/*
 * Walks the stream pointer table (dword 0x10ac3860, count 0x10ac4ba0, both re-read every step) and calls
 * 0x100fe240 for each stream whose flags (+0xc) have a bit of 0x83 set. mode 1: returns how many calls
 * did not return -1. mode 0: only streams with flag 2; returns -1 if a call returned -1, else 0. Other
 * modes call nothing and return 0.
 */
int __cdecl Crt_FlushAll(int mode);
/* Calls 0x10103ba0(a, b, address of the arguments after b) and returns its result. */
int __cdecl Crt_FScanF(CrtStream *a, const char *b, ...);
/*
 * Reads characters from the stream f (dword +0 = read pointer, +4 = bytes left; 0x10105a60 refills)
 * into buf until a newline (kept), the end (-1) or n - 1 characters; adds a 0. Returns buf, or NULL when
 * n <= 0 or the end comes before the first character.
 */
char *__cdecl Stream_ReadLine(char *buf, int n, CrtStream *f);
/* Returns 0x100fef50(size, dword 0x1017e968). */
void *__cdecl Heap_Malloc(uint32_t size);
/*
 * Rounds size up to 16. Up to the limit in dword 0x1015be5c it asks the small block allocator
 * 0x101069c0(size / 16); if that gives NULL or the size is larger, HeapAlloc(heap 0x10ac3714, 0, size).
 */
/*
 * Frees block (nothing for NULL): hg_free. The original's small-block heap and HeapFree path is not part of the port.
 */
void __cdecl Heap_FreeBlock(void *block);
/*
 * Case-insensitive compare of a and b: -1, 0 or 1. When dword 0x1017e950 is 0 only A-Z are folded;
 * otherwise each differing pair is folded with 0x100ff280 (a's character first). In that mode the
 * characters are put into the low byte of the previous 0x100ff280 results, and the value returned at the
 * end of the texts keeps those upper bits, like the original.
 */
int __cdecl Str_CompareNoCase(const char *a, const char *b);
/*
 * The exit sequence. If dword g_crtExitDone is 1: TerminateProcess(GetCurrentProcess, code). Sets dword g_crtExiting
 * to 1 and byte g_crtExitReturn to the low byte of returnToCaller. Unless quick: Crt_EndStdio (the original walked
 * its onexit list and pre-terminators). If returnToCaller is 0: sets dword g_crtExitDone to 1 and
 * calls ExitProcess(code).
 */
void __cdecl Proc_DoExit(uint32_t code, int quick, int returnToCaller);
void __cdecl Proc_Exit(uint32_t code);      /* Proc_DoExit(code, 0, 0) */
void __cdecl Proc_ExitQuick(uint32_t code); /* Proc_DoExit(code, 1, 0) */
/* Time_FormatTm(0x101071e0(value)), or NULL when 0x101071e0 returns NULL. */
char *__cdecl Crt_CTime(void *value);
/*
 * 0x100ffe20(value, buf, radix, negative) with negative = 1 only for radix 10 and value < 0 (the helper
 * writes the digits, with a '-' for negative). Returns buf.
 */
char *__cdecl Text_IntToRadix(int value, char *buf, int radix);

#endif
