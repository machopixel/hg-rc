#include "../util/access.h"
#include "../data/records9.h"
#include "../data/modelentry.h"
#include "slot_set_2.h"

// FUNCTION: HGSIM 0x1003b45d
void __cdecl Slot_SetWord48(int32_t index, uint32_t value)
{
    MENTRY_AT(index)->word48.u32 = value;
}
