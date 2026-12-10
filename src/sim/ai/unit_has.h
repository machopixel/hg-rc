/*
 * Small leaf functions of HGSIM.DLL around 0x1001083a..0x1001c102.
 */
#ifndef HG_SIM_UNSORTED_1001_W2K_H
#define HG_SIM_UNSORTED_1001_W2K_H


#include "../util/access.h"
#include <stddef.h>
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Returns the low 16 bits of sel, except: sel 0x40 gives the low 16 bits of b,
 * 0x25 those of c and 0x2a those of d. Only the low 16 bits of the result are
 * defined (the original leaves the caller's upper half in eax).
 */
unsigned __cdecl Action_ResolveKey(unsigned sel, unsigned b, unsigned c, unsigned d);
/* 1 if the signed 16-bit key is listed in one of the three lists at obj+0x174, +0x178, +0x17c, else 0. A list is a word count followed (at +2) by a pointer to 4-byte entries whose first word is the key. */
int __cdecl Unit_HasActionKey(UnitPtr obj, int key);
/* 0x109e8b40[index] points to a record; its dword at +0x10, or -1 when the pointer is 0. */
int __cdecl Unit_IdOf(unsigned index);

#endif
