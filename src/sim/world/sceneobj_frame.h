/*
 * Small functions of HGSIM.DLL between 0x100b388a and 0x100bc4f7.
 */
#ifndef HG_SIM_UNSORTED_100B_W5Z_H
#define HG_SIM_UNSORTED_100B_W5Z_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * When dword 0x1019a07c is set: sets dword 0x1017d228 to 1, calls the original 0x100b469d, clears both dwords.
 * Then calls the original 0x1003b534 and SceneObj_UpdateLists.
 */
void __cdecl SceneObj_FrameUpdate(void);

/* Calls the original 0x100b48de(i, dword at +0x10 of record i) for each record i (0x88 bytes each, from 0x101a2100) below dword 0x1017d218. */
void __cdecl SceneObj_LoadAll(void);

#endif
