/* the light list and light state, the text mode, the log file, the HUD pitch ladder sizes, the free-slot pool,
   named. */
#ifndef HG_SIM_DATA_POOL_H
#define HG_SIM_DATA_POOL_H

#include "renderown.h"
#include "keynameset.h"
#include "hudstate.h"

#include <stdint.h>

extern uint32_t g_lightAlways;  /* (was 0x101668d8) */
extern uint32_t g_pofSlotNext;  /* (was 0x101668e4) */
extern uint32_t g_textMultiByte;  /* (was 0x101668e8) */
extern uint32_t g_langLibrary;  /* (was 0x101668ec) */
extern uint32_t g_logOn;  /* (was 0x101668f4) */
extern void * g_logFile;  /* (was 0x101668f8) */

/* the light floats, the free-slot pool's tables and the pitch ladder's shape buffer */
extern float g_fogFloor;  /* the fog floor factor (was 0x101668cc) */

#endif
