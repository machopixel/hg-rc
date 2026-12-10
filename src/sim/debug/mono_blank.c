#include "../ai/hudobj_fill.h"
#include "mono_clear.h"
#include "../util/access.h"
#include "../data/mono.h"
#include "../data/records10.h"
#include "mono_blank.h"
static const char g_monoBlankLine[82] = "                                                                                ";  /* a line of spaces (was 0x10130ed0) */

// FUNCTION: HGSIM 0x10011be7
void __cdecl Mono_BlankRows(void)
{
    int row;

    for (row = 3; row < 0x19; row++) {
        if (g_monoEnabled != 0)
            Mono_PutText((const char *)((uint8_t *)g_monoBlankLine), 0, (short)row, 7);
    }
}
