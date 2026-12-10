/*
 * Original 0x10041cc6..0x100487d0: small routines on name strings and the string tables that are stored XOR-scrambled
 * in the DLL's data.
 */
#ifndef HG_SIM_UNSORTED_1004_W2E_H
#define HG_SIM_UNSORTED_1004_W2E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Calls Camera_PathClear. */
void __cdecl Camera_PathClearCall(void);
/* Clears the 0x118 bytes at g_cameraState.path +0x60 and the dwords g_cameraState.keyCount, g_cameraState.path +0x10, g_cameraState.path +0x28 and g_cameraState.path +0x188. */
void __cdecl Camera_PathClear(void);

#endif
