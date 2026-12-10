#ifndef HG_SIM_UTIL_ARRAY_CLEAR_2_H
#define HG_SIM_UTIL_ARRAY_CLEAR_2_H
#include <stdint.h>
#include "../ai/array_clear.h"

struct PtrArray;
/* Sets the count (+4) to 0 when list is not null and zeroes the first capacity (+0) elements. */
void __cdecl Array_Clear(struct PtrArray *list);

#endif
