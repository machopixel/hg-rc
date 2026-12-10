#include "../misc/fns.h"
#include "../data/renderstate.h"
#include "options_is.h"

#define BITS (&g_renderOptions.lightLevel)

// FUNCTION: HGSIM 0x1003327f
void __cdecl Options_Toggle(uint32_t mask)
{
    *BITS ^= mask;
}

// FUNCTION: HGSIM 0x100332a3
void __cdecl Options_SetBits(uint32_t mask, int on)
{
    if (on != 0)
        *BITS &= ~mask;
    else
        *BITS |= mask;
}
