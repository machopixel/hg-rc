#ifndef HG_SIM_DEBUG_MONO_BLANK_H
#define HG_SIM_DEBUG_MONO_BLANK_H
#include <stdint.h>
#include "../ai/hudobj_fill.h"

/* Writes the 64-space string at 0x10130ed0 on rows 3..24 of the text screen (attribute 7) when [0x10a3ade8] is set. */
void __cdecl Mono_BlankRows(void);

#endif
