/*
 * Original 0x10021ac0..0x10028981: initialisers of two tables, thin wrappers around the library routines of
 * world/str_compare.h and an object initialiser.
 */
#ifndef HG_SIM_UNSORTED_1002_W2E_H
#define HG_SIM_UNSORTED_1002_W2E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Mem_Move(dst, src, n), returns dst. */
void *__cdecl Mem_MoveRet(void *dst, const void *src, uint32_t n);
/* Mem_Fill(dst, c, n), returns dst. */
void *__cdecl Mem_FillRet(void *dst, int c, uint32_t n);

#endif
