#ifndef HG_SIM_VIEW_STATE_H
#define HG_SIM_VIEW_STATE_H
#include <stdint.h>
#include "../misc/fns_1004.h"

/* Mode value at 0x1015ef04. With [0x10179cd4] set it is taken from [g_cameraState.lockedMode] (1 if that was -1). */
void __cdecl Camera_SetMode(int mode);

int __cdecl Camera_Mode(void);

/* Copies six dwords from src to dst and sets dst[6] = 1; returns 0 if either is NULL. */
int __cdecl Camera_CopyRecord(const uint32_t *src, uint32_t *dst);

#endif
