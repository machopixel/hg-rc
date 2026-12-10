/*
 * C runtime code of the DLL around 0x10100000..0x10104000: environment lookup, the heap front end (resize and zeroed
 * allocation), the fatal-error exit, the three double-to-text layouts of the formatter and two math library helpers.
 *
 * Callees (original addresses): 0x10107910 (no arguments) 0x10108430 (code) 0x10100f00 (value, buffer, digits ->
 * buffer) 0x10103ad0 (new control word, mask)
 */
#ifndef HG_SIM_UNSORTED_1010_W7R_H
#define HG_SIM_UNSORTED_1010_W7R_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

typedef int(__cdecl *W7rVoidFn)(void);
typedef uint32_t(__cdecl *W7rSmallAllocFn)(uint32_t paragraphs);
typedef void(__cdecl *W7rCodeFn)(int code);
typedef int(__cdecl *W7rExitFn)(int code);
typedef char *(__cdecl *W7rFormatFn)(const uint32_t *value, char *buf, int ndig);
typedef int(__cdecl *W7rCtrlFpFn)(uint32_t newWord, uint32_t mask);


/*
 * Runs Crt_MsgBanner when the dword 0x1017e8fc is 1 (or 0 with the dword 0x1017e900 at 1), then
 * 0x10108430(code), then the function in the dword 0x101596fc with 0xff; returns what that returns.
 */
int __cdecl Crt_AMsgExit(int code);

/* ---- crt/heap_calloc.c ---- */
/*
 * Resizes block to size bytes: NULL block -> Heap_Malloc(size); otherwise hg_realloc (standard C; size 0 frees it and
 * answers NULL). The original's small-block heap and HeapReAlloc paths are not part of the port.
 */
void *__cdecl Heap_Realloc(void *block, uint32_t size);
/*
 * Zeroed block of count * size bytes (32-bit product, rounded up to 16, 0 becomes 16): from 0x101069c0 when
 * up to the limit in dword 0x1015be5c (cleared here), else (or when that gives NULL) HeapAlloc(heap, 8, n).
 * Retries like Heap_Realloc while Sim_10106590 answers non-zero.
 */
void *__cdecl Heap_Calloc(uint32_t count, uint32_t size);

#endif
