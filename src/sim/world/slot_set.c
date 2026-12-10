#include "../data/modelentry.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "slot_set.h"

// FUNCTION: HGSIM 0x1003b449
void __cdecl Slot_SetKey(int index, uint32_t value)
{
    MENTRY_AT(index)->key.u32 = value;
}
