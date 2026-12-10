/* the debug screens' state: the group cursor, the mono readouts' show / clear flags and counters, the frame-rate
   meter. */
#include "debug.h"

uint32_t g_wtbTexelTotal;
uint32_t g_debugTestTextures = 0;
uint32_t g_monoClearCacheItems = 0;
uint32_t g_monoShowPage = 0;
uint32_t g_newRecordTag = 0;
uint32_t g_shotCurveCount = 0;
SoundState * g_soundState = {0};
void * g_soundDevice = {0};
