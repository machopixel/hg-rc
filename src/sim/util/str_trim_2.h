#ifndef HG_SIM_UTIL_STR_TRIM_2_H
#define HG_SIM_UTIL_STR_TRIM_2_H
#include <stdint.h>
#include "../ai/hud_draw.h"
#include "../hud/hud_draw_6.h"

/*
 * Removes white space (C library class 8) from both ends of s in place: skips the leading characters (returns the
 * pointer to the first other one) and ends the string after the last other one. Returns NULL for NULL.
 */
char *__cdecl Str_TrimSpace(char *s);

#endif
