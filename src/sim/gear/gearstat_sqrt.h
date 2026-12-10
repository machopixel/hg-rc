/*
 * 0x1004c362, which calls the C library square root. Built with SSE doubles like the real build.
 */
#ifndef HG_SIM_UNSORTED_1004_W5X_H
#define HG_SIM_UNSORTED_1004_W5X_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library's sqrt (a double on the stack, the result in st(0)). */
#define SIM_CALL_100fca04 hg_sqrt

/*
 * truncate(sqrt(GearWord_Low(word))) + the dword at 0x10124ec8 + 0x98 * GearWord_High(word). The original
 * truncates with the compiler's _ftol helper (0x100fcb08, st(0) in, eax out), which is an ordinary cast here.
 */
int __cdecl GearStat_SqrtPlusOption(uint32_t word);

#endif
