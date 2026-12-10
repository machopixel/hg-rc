#ifndef HG_SIM_UTIL_STR_COLLAPSE_H
#define HG_SIM_UTIL_STR_COLLAPSE_H
#include <stdint.h>
#include "../mission/panel_close.h"

/* Replaces every run of white space (C library class 8) that follows a character of s by one blank, in place. */
void __cdecl Str_CollapseSpaces(char *s);

#endif
