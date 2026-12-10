#ifndef HG_SIM_CORE_TIME_FORMAT_H
#define HG_SIM_CORE_TIME_FORMAT_H
#include <stdint.h>
#include "../ai/ai_aim.h"
#include "../libm/hg_math.h"

/* Writes seconds as "%2.2d:%2.2d:%2.2d" (hours, minutes, seconds) to the buffer at 0x1017e5d0 and returns it. */
char *__cdecl Time_FormatHms(int seconds);

#endif
