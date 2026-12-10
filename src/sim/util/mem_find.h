#ifndef HG_SIM_UTIL_MEM_FIND_H
#define HG_SIM_UTIL_MEM_FIND_H
#include <stdint.h>
#include "../world/model_level.h"
#include <stddef.h>

/*
 * Looks for the dword at 0x1012df58 (as a dword at any byte offset) in the first
 * *count bytes after *cursor. When found, *cursor ends after it and the dword
 * that follows, and *count receives that following dword; otherwise *cursor has
 * moved *count bytes on and *count becomes 0.
 */
void __cdecl Mem_FindMarker(const uint8_t **cursor, int *count);

#endif
