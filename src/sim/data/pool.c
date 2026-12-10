/* the light list and light state, the text mode, the log file, the HUD pitch ladder sizes, the free-slot pool. */
#include "pool.h"
float g_fogFloor = 0;
uint32_t g_lightAlways = 0;
uint32_t g_pofSlotNext = 0;
uint32_t g_textMultiByte = 0;
uint32_t g_langLibrary = 0;
uint32_t g_logOn = 0;
void * g_logFile = {0};
