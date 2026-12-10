#ifndef HG_SIM_DEBUG_DEBUG_FILE_H
#define HG_SIM_DEBUG_DEBUG_FILE_H
#include <stdint.h>
#include "../ai/debug_file.h"

/* When [0x101668f4] and [0x101668f8] are not 0: fprintf((FILE *)[0x101668f8], "%s", text) and 1; else 0. */
int __cdecl Debug_FileText(const char *text);

#endif
