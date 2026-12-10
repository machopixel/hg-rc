/*
 * Functions around 0x100b5ad7..0x100bf186.
 */
#ifndef HG_SIM_UNSORTED_100B_W6G_H
#define HG_SIM_UNSORTED_100B_W6G_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* exit (0x100ff3b0): Proc_Exit (crt/proc_exit.c) */
#define W6G_CALL_100ff3b0(code) Proc_Exit((uint32_t)(code))

struct PtrArray;
/*
 * Frees an array object (count at +4, element pointers at +8): for each non-NULL element calls fn(element) when fn
 * is given, else 0x100fefe0(element); then 0x100fefe0 on the pointer array (when set) and on the object.
 */
void __cdecl Array_Free(struct PtrArray *obj, void(__cdecl *fn)(void *));

#endif
