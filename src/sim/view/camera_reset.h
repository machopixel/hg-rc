/*
 * Functions of 0x10040a37..0x1004ed37.
 */
#ifndef HG_SIM_UNSORTED_1004_W5A_H
#define HG_SIM_UNSORTED_1004_W5A_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The float at [[0x1014cae0] + 0x18] is set to 1.0 in [g_cameraState.zoom] and [g_cameraState.zoomAlt] first when flag is not
 * 0, then to [g_cameraState.zoom] when Camera_Mode() is 0, else to [g_cameraState.zoomAlt]. When that changed the float
 * (compared as floats): [0x1013a014] = 1 and Sound_PlayNamedSlot("AFXHDZMI", -2500, 0, 5, 0x50).
 */
void __cdecl Camera_ResetZoom(int flag);
/*
 * Switches the mode word [g_cameraState.viewBefore]: while [g_cameraState.view] is not 3 it takes that value, the record
 * [0x1014cae0] is saved to 0x109b9a20 (Camera_CopyRecord), [g_cameraState.zoomAlt] becomes 2.0 and Camera_ResetZoom(0) runs.
 * Then Shot_UnwatchMissile() gives a record to copy into [0x1014cae0] (Camera_CopyKey); without one the mode
 * [g_cameraState.viewBefore] is applied with Camera_SetMode and, when it is 2, the saved record is copied back.
 */
void __cdecl Camera_SwitchView(void);

#endif
