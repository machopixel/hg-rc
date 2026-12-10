/*
 * 0x10045xxx..0x10048xxx: the network library loaded by name (three exported functions kept at 0x1015ef40, 0x1015ef44
 * and 0x1015ef48; module state in 0x1015ef3c), and the table of seven records at g_animPlayers.
 */
#ifndef HG_SIM_UNSORTED_1004_W4W_H
#define HG_SIM_UNSORTED_1004_W4W_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* For index >= 0 AnimPlayer_Release(index); for a negative index AnimPlayer_Release(0..6). */
void __cdecl AnimPlayer_ReleaseOne(int index);

/*
 * Releases the record in entry `index` of the pointer table at g_animPlayers: when its dword +0x18 is set it calls
 * Res_Unuse(dword +0x14 + dword 0x101c64f0, dword 0x1014cec0); frees the record and clears the entry.
 */
void __cdecl AnimPlayer_Release(int index);

#endif
