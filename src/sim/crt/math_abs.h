#ifndef HG_SIM_CRT_MATH_ABS_H
#define HG_SIM_CRT_MATH_ABS_H
#include <stdint.h>
#include "../misc/math_abs.h"

/* |value|; 0x80000000 stays 0x80000000. */
int __cdecl Math_AbsInt_100fd100(int value);

/*
 * strtok: the next token of `str` (or of the string saved in [g_crtTokenNext] when
 * str is null) up to the first character of `delim`, which is overwritten with
 * 0; saves the position after it. Returns null when no token is left.
 */
char *__cdecl Str_NextToken_100fd560(char *str, const char *delim);

#endif
