#ifndef HG_SIM_FILES_RES_FREE_H
#define HG_SIM_FILES_RES_FREE_H
#include <stdint.h>
#include "../world/obj_floor.h"

struct ResStream;
/*
 * With p non-NULL: when the first dword of p is 0 HeapFree(game heap [0x1017b8f8], 1, dword at p+0x17),
 * otherwise 0x100b9203(p + 6, [0x1014cefc]).
 */
void __cdecl Res_FreeData(struct ResStream *p);

#endif
