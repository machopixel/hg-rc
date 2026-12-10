/* The platform layer's texts: the start-up animation's paths, the system error report and the plug-in loader. */
#include "platform.h"
uint32_t g_errorLastCode = 0;
uint32_t g_animBoxX = 0;
uint32_t g_animBoxY = 0;
char g_cpuVendor[0x10] = {0};
char g_animPathB[256] = {0};
char g_animPathA[0x100] = {0};
