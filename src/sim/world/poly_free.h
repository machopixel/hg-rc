#ifndef HG_SIM_WORLD_POLY_FREE_H
#define HG_SIM_WORLD_POLY_FREE_H
#include <stdint.h>
#include "../core/poly_free.h"

/* Frees the block whose pointer is the dword 0x1017d180 (Heap_Free_100285a3) and clears it; nothing when it is 0. */
void __cdecl Poly_FreeBuffers(void);

#endif
