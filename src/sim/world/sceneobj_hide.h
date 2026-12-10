/*
 * A function of 0x100b4342.
 */
#ifndef HG_SIM_UNSORTED_100B_W5A_H
#define HG_SIM_UNSORTED_100B_W5A_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Entry a of the 0x88-byte entries at 0x101a2100 (count [0x1017d218]; nothing for a out of range): bit 0x400
 * is set in its dword +0x18, bit 0x200 in +0x1c, and +0x20 and +0x24 become the signed 16-bit values b and c.
 * When b is not negative the entry b (not range checked) gets bit 0x800 in its dword +0x18 and 0x100b469d()
 * is called.
 */
void __cdecl SceneObj_Hide(int a, int b, int c);

#endif
