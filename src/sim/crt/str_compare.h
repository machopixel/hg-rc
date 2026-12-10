#ifndef HG_SIM_CRT_STR_COMPARE_H
#define HG_SIM_CRT_STR_COMPARE_H
#include <stdint.h>
#include "../world/str_compare.h"

/* strcpy: copies the string with its terminator, returns dst. */
char *__cdecl Str_Copy(char *dst, const char *src);

/* strncpy: copies at most n bytes and pads with zeros up to n, returns dst. */
char *__cdecl Str_CopyN(char *dst, const char *src, uint32_t n);

/* strlen */
uint32_t __cdecl Str_Length(const char *s);

/* memset: every byte becomes the low byte of c, returns dst. */
void *__cdecl Mem_Fill(void *dst, int c, uint32_t n);

/* strcmp on unsigned bytes: -1, 0 or 1. */
int __cdecl Str_Compare(const char *a, const char *b);

/* memmove: the ranges may overlap, returns dst. */
void *__cdecl Mem_Move(void *dst, const void *src, uint32_t n);

/* strncmp on unsigned bytes: -1, 0 or 1; 0 when n is 0. */
int __cdecl Str_CompareN(const char *a, const char *b, uint32_t n);

#endif
