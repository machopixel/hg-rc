#include "light_set_2.h"
#include "../misc/math_abs.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/records9.h"

// FUNCTION: HGSIM 0x100a8943
DrawRecord *__cdecl Scene_SortAlloc(void)
{
    uint8_t *old = g_sortNext;

    g_sortNext = old + sizeof(DrawRecord);
    if (old + sizeof(DrawRecord) + 0xC8 >= g_sortTop)
        g_projOk = 0;
    return (DrawRecord *)old;     /* the arena hands out its bytes as a record */
}

