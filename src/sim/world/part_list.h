/*
 * 0x10038xxx..0x1003exxx: the singly linked list of 0x698 byte records at dword 0x109e3760 (head) / 0x109e3770 (tail;
 * next pointer at +0x690, previous at +0x694), a counted table block, and the table of library handles at 0x1015ea8c.
 */
#ifndef HG_SIM_UNSORTED_1003_W4W_H
#define HG_SIM_UNSORTED_1003_W4W_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Allocates a block of 0x2c + count*4 bytes (not cleared by the heap), stores the six arguments at +0..+0x14 and the count at +0x18, clears
 * +0x1c..+0x2b and, when count > 0, the count dwords after that. Returns the block. When the allocation fails it prints
 * the string at 0x10138c44 with Mono_PrintText and returns 0.
 */
void *__cdecl Grid_NewNode(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                           int count);

/* Allocates the first record (0x698 bytes), makes it head and tail (0x109e3760, 0x109e3770) and clears its links and +8. */
void __cdecl Part_ListInit(void);

/* Frees every record of the list that starts at dword 0x109e3760 (the head dword itself is left unchanged). */
void __cdecl Part_ListFree(void);

/* Part_ListInit(). */
void __cdecl Part_ListInitCall(void);

/* Part_ListFree(). */
void __cdecl Part_ListFreeCall(void);

#endif
