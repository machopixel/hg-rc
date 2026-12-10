#ifndef HG_SIM_INPUT_FORCE_START_H
#define HG_SIM_INPUT_FORCE_START_H
#include <stdint.h>
#include "../gear/animplayer_release.h"

/*
 * Force feedback start (FFORCE.DLL's TSFF_InitSystem, now platform/force.h): without a device prints the string at
 * g_textForceLoadError ("Error loading TS_SFRCE.dll") as debug text and returns 0, as the original did without the DLL;
 * otherwise Force_Init(a, b).
 */
int __cdecl Force_Start(uint32_t a, uint32_t b);

/*
 * When dword 0x1015ef3c is set: Force_Effect with the request table g_forceTable and, for a negative result, the
 * text of format g_formatForceError as debug text; returns the result. Returns 0x8004050f without a force-feedback device
 * (the original: FFORCE.DLL missing), and 0 when 0x1015ef3c is 0.
 */
int __cdecl Force_Play(void);

#endif
