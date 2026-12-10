#ifndef HG_SIM_UTIL_STR_PARSE_H
#define HG_SIM_UTIL_STR_PARSE_H
#include <stdint.h>
#include "../ai/ai_state.h"
#include "../libm/hg_math.h"

/*
 * Parses an octal number of at most n characters: leading spaces (class 8, Crt_IsCType or the class table
 * 0x10159450) are skipped (-1 when n runs out), digits 0..7 are taken, and what follows must be a zero byte or a
 * space (or the end of n), else -1.
 */
int __cdecl Str_ParseOctal(int n, const char *s);

#endif
