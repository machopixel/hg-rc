#ifndef HG_SIM_GEAR_MODEL_COPY_H
#define HG_SIM_GEAR_MODEL_COPY_H
#include <stdint.h>
#include "../misc/group_for.h"

/* When neither is NULL: dword dst+0xc = dword src+8. */
struct Menu;
struct MenuOption;
void __cdecl Model_CopyTag(const struct Menu *src, struct MenuOption *dst);

#endif
