#ifndef HG_SIM_GEAR_WTB_READ_2_H
#define HG_SIM_GEAR_WTB_READ_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../world/wtb_read.h"


/*
 * [0x1017e838] = 0; when *count < limit (signed) runs 0x100e2aa3(a, count, &result, d, &unused) and, when that returns 0 and
 * result is not NULL, Model_SetMaskWord(result, [0x1017e850]); then [0x1017e858] = 0. Returns result (NULL when not run).
 */
MdlPtr __cdecl Wtb_Read(const uint8_t *a, int32_t *count, int32_t limit, const void *d);

/* The same with the result variable being the fifth argument itself (its incoming value is passed on to 0x100e2aa3); returns it. */
struct ModelObject;
void *__cdecl Wtb_ReadInto(const uint8_t *a, int32_t *count, int32_t limit, const void *d, struct ModelObject *result);

#endif
