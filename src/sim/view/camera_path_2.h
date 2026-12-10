/*
 * Functions of HGSIM.DLL in 0x1004xxxx.
 */
#ifndef HG_SIM_UNSORTED_1004_W5Y_H
#define HG_SIM_UNSORTED_1004_W5Y_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Clears the dwords g_cameraState.path +0x10 and g_cameraState.path +0x28; when the signed dword at g_cameraState.keyCount is above 0 sets g_cameraState.path +0x188 to 1 and calls Camera_PathSetKey(0). */
void __cdecl Camera_PathStart(void);

#endif
