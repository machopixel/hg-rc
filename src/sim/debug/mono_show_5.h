#ifndef HG_SIM_DEBUG_MONO_SHOW_5_H
#define HG_SIM_DEBUG_MONO_SHOW_5_H
#include <stdint.h>
#include "../ai/unit_pick.h"
#include "../libm/hg_math.h"

/* The mono-screen page [0x101303d0] when [0x1015d06c] is set (a new page blanks the rows first). */
void __cdecl Mono_ShowPage(void);

#endif
