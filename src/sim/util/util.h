/*
 * Small helpers of HGSIM.DLL shared across the whole simulation: lookups in
 * the DLL's global tables, accessors of record fields, a ring of 128 table
 * values. Names are Sim_<address> where the code
 * alone does not show what the function is for.
 */
#ifndef HG_SIM_UTIL_H
#define HG_SIM_UTIL_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Value of the first of `count` 8-byte (value, key) pairs whose key == key, else 0. */
const char *__cdecl Pairs_Find(short key, const void *pairs, short count);

/* ---- ring of 128 table values (util/ring.c) ---- */

/* Next value of the table at 0x101cffc0, modulo m. Index in dword 0x1017cd38, wraps to 0 on reaching 127. */
int __cdecl Rand_Mod(int m);
/* Next value of the table at 0x101cfce0. Index in dword 0x1017cd3c, wraps to 0 on reaching 127. */
uint32_t __cdecl Rand_NextTable(void);   /* obj+0x28 = value */
void __cdecl Node_SetObject(NodePtr obj, MdlPtr value);   /* obj+0x8c = value, obj+0x94 |= 1 */
MdlPtr __cdecl Node_Object(NodePtr obj);                /* return obj+0x8c */
void __cdecl Node_GetPosition(NodePtr obj, uint32_t *a, uint32_t *b, uint32_t *c); /* reads obj+0x70, +0x74, +0x78 */
void __cdecl Node_GetLocalPosition(NodePtr obj, uint32_t *a, uint32_t *b, uint32_t *c); /* reads obj+0x30, +0x34, +0x38 */
void __cdecl Node_SetLocalPosition(NodePtr obj, uint32_t a, uint32_t b, uint32_t c);
void __cdecl Model_AddPoint(MdlPtr obj, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                          uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9,
                          uint32_t a10, uint32_t a11);
void __cdecl Model_AddByte(MdlPtr obj, struct ModelPoly *buf, unsigned char byte);

#endif
