#ifndef HG_SIM_CORE_TIME_FORMAT_2_H
#define HG_SIM_CORE_TIME_FORMAT_2_H
#include <stdint.h>
#include "../ai/ai_set.h"
#include "../libm/hg_math.h"

/*
 * Formats the frame count n as "%2.2d:%2.2d:%05.2f" in the buffer at 0x1017e5c0 (returned): n / 0x9f150, then
 * (n % 0x9f150) / 0x2a6c, then the rest divided by 181.0 (the qword at 0x1012bc60).
 */
char *__cdecl Time_FormatFrames(int n);

#endif
