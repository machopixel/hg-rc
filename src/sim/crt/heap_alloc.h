/*
 * Small functions of HGSIM.DLL that called Windows: the game's memory heap and library loading wrappers.
 */
#ifndef HG_SIM_WIN_W4A_H
#define HG_SIM_WIN_W4A_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Frees a block of the game's heap (the handle at 0x1017b8f8). Does nothing for NULL. */
void __cdecl Heap_Free(void *block);

/* Allocates a zero-filled block of `size` bytes from the game's heap. Returns the block (or NULL). */
void *__cdecl Heap_AllocZero(unsigned int size);

#endif
