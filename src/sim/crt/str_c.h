#ifndef HG_SIM_CRT_STR_C_H
#define HG_SIM_CRT_STR_C_H
#include <stdint.h>
#include "../menu/str_c.h"

/*
 * The statically linked C runtime string routines (the 0x7efefeff word tricks of
 * Microsoft's strcat/strncat/strcspn/strrchr) and two fixed-point divisions. The
 * string routines behave as the standard ones; strings must not overlap.
 */

/* strcat: appends src to dst; returns dst. */
char *__cdecl Str_Cat(char *dst, const char *src);

/* strncat: appends at most count characters of src to dst and always a NUL (nothing at all when count is 0); returns dst. */
char *__cdecl Str_NCat(char *dst, const char *src, unsigned count);

/* strcspn: length of the leading part of s made of characters not in set. */
unsigned __cdecl Str_CSpan(const char *s, const char *set);

/* strrchr: last occurrence of the low byte of c in s (the NUL counts); 0 if none. */
char *__cdecl Str_FindLast(const char *s, int c);

#endif
