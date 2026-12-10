#ifndef HG_SIM_DEBUG_MONO_SHOW_H
#define HG_SIM_DEBUG_MONO_SHOW_H
#include <stdint.h>
#include "../ai/mono_show.h"

/* Prints a 50-character line (two sprintf of a 50.50 format over a blank) at row 1 and again at row 2 of the text screen when [0x10a3ade8] is set; then [0x1015d048] = 0. */
void __cdecl Mono_ShowStatusLines(void);

/* Like Mono_ShowStatusLines with a 12.12 format, one line at column 0x40, row 0, attribute 0x78; then [0x1015d050] = 0. */
void __cdecl Mono_ShowStatusShort(void);

#endif
