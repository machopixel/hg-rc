#include "../misc/group_for.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "access.h"
#include "../data/sim9.h"
#include "word_clear.h"

// FUNCTION: HGSIM 0x10013040
uint16_t __cdecl Word_ClearLow(const void *obj, uint16_t unused1, uint16_t unused2)
{
    (void)obj;
    (void)unused1;
    (void)unused2;
    return 0;
}
