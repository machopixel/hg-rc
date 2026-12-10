#include "gear_alloc.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/gearalloc.h"
#include "heap_alloc.h"
#include "../view/view.h"
#include "menu_clear.h"
#include "../crt/heap_alloc_3.h"
#include "gear_control.h"

// FUNCTION: HGSIM 0x10072d88
int __cdecl Gear_AllocControl(uint32_t unused, UnitPtr owner)
{
    GearPtr rec;
    int i;

    (void)unused;
    owner->gearRec = 0;
    rec = Heap_AllocRaw((uint32_t)Gear_ControlSize());
    if (rec == 0)
        return 0;
    rec->unit = owner;
    for (i = 0; i < 10; i++)
        rec->mountNodes[i] = 0;
    owner->gearRec = GPTR(rec);
    owner->at02c = (uint32_t)sizeof(GearBlock);   /* 1.2: 0xc51 */
    Gear_LinkControlHeaders(rec);
    return 1;
}
