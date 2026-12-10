#ifndef HG_SIM_DEBUG_DEBUG_LOG_H
#define HG_SIM_DEBUG_DEBUG_LOG_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/cache_dump.h"

/* Appends text to "hgdebug.txt" (mode "a"; fclose is called even when the open failed) and prints it with
 * Mono_PrintText. */
void __cdecl Debug_LogText(const char *text);

#endif
