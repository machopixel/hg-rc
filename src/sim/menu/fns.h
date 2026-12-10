/*
 * Functions of HGSIM.DLL around 0x10074bfa: set or clear the dword at +8 of the list node that Screen_FindKey finds
 * by key.
 */
#ifndef HG_SIM_UNSORTED_1007_H
#define HG_SIM_UNSORTED_1007_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Unless [0x1015dbcc] is set, sets the dword at +8 of the node with this key to 1; returns 1 if a node was found, else 0. */
int __cdecl Screen_Request(int32_t key);
/* Clears the dword at +8 of the node with this key, if there is one. */
void __cdecl Screen_Release(int32_t key);

#endif
