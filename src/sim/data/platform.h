/* The platform layer's texts: the start-up animation's paths, the system error report and the plug-in loader,
   named. */
#ifndef HG_SIM_DATA_PLATFORM_H
#define HG_SIM_DATA_PLATFORM_H

#include "filestate.h"
#include "gearstate.h"

#include <stdint.h>


/* the system error code, the start-up animation's box and timer, the CPU id registers */
extern uint32_t g_errorLastCode;  /* (was 0x1017de18) */
extern uint32_t g_animBoxX;  /* (was 0x10199440) */
extern uint32_t g_animBoxY;  /* (was 0x10199444) */

/* the start-up animation's two file paths (built from the current drive) (was 0x10199340 and 0x101991c0) */
extern char g_animPathA[0x100];
extern char g_animPathB[256];
/* the CPU vendor text CPUID gives (ebx, edx, ecx) (was 0x101991a0) */
extern char g_cpuVendor[0x10];
#endif
