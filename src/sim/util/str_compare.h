#ifndef HG_SIM_UTIL_STR_COMPARE_H
#define HG_SIM_UTIL_STR_COMPARE_H
#include <stdint.h>
#include "../files/cache_compare.h"

/* Str_Compare(*a, *b) where a and b point to string pointers (a qsort-style comparison). */
int __cdecl Str_CompareIndirect(const char *const *a, const char *const *b);

#endif
