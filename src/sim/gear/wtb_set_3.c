#include <stdint.h>
#include "../util/x87_less.h"
#include "../data/world.h"
#include "wtb_set_3.h"

// FUNCTION: HGSIM 0x100e2756
void __cdecl Wtb_SetOffset(int a, int b, int c)
{
    g_wtb.offsetX = (float)a;
    g_wtb.offsetY = (float)b;
    g_wtb.offsetZ = (float)c;
}
