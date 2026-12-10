#ifndef HG_SIM_UTIL_MEM_MOVE30_H
#define HG_SIM_UTIL_MEM_MOVE30_H
#include <stdint.h>
#include "../files/mem_move30.h"

/* Mem_Move(dst, src, 0x30) through Mem_MoveRet; returns dst. */
void *__cdecl Mem_Move30(const void *src, void *dst);

#endif
