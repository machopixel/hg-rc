/*
 * Functions of 0x10031917..0x1003ff72.
 */
#ifndef HG_SIM_UNSORTED_1003_W5A_H
#define HG_SIM_UNSORTED_1003_W5A_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct QuadNode;
/*
 * Frees a tree of blocks: when the dword p + 0x18 is 0 first the four blocks whose pointers are the
 * dwords p + 0x1c..0x28 (each the same way), then HeapFree(p). Nothing for a null p.
 */
void __cdecl Grid_FreeTree(struct QuadNode *p);

#endif
