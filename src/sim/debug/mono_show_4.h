#ifndef HG_SIM_DEBUG_MONO_SHOW_4_H
#define HG_SIM_DEBUG_MONO_SHOW_4_H
#include <stdint.h>
#include "../gear/sound_pan.h"

/*
 * When the dword [0x10a3ade8] is not zero: writes 14 blanks at column 0x2f of row 0 of the text screen
 * (attribute 0x78). Then clears the dword [0x1015d028].
 */
void __cdecl Mono_ShowBlankLine(void);

#endif
