#ifndef HG_SIM_DEBUG_ERROR_FORMAT_H
#define HG_SIM_DEBUG_ERROR_FORMAT_H
#include <stdint.h>
#include "../world/sceneobj_frame.h"

/*
 * Formats the arguments with the original 0x100fc780 (format string at 0x10151484) into the buffer at 0x1017da18, passes that
 * to the original 0x1005f9aa and to Mono_PrintText, and returns the buffer.
 */
char *__cdecl Error_Format(const char *a, const char *b);

#endif
