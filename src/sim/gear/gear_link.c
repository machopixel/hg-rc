#include "menu_clear.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../data/gearalloc.h"
#include "../util/access.h"
#include "../data/netgame.h"
#include "../data/world.h"

// FUNCTION: HGSIM 0x10072e35
void __cdecl Gear_LinkControlHeaders(GearPtr obj)
{
    GearAlloc *all = (GearAlloc *)(void *)obj;   /* the weapon slots, parts and links after the gear block */
    WSlotPtr p;
    LinkPtr q;
    int i;

    obj->slots = WPTR(all->slots);
    obj->parts = PPTR(all->parts);
    obj->links = LPTR(all->links);
    p = obj->slots;
    for (i = 0; i < 8; i++) {
        p->inUse.u32 = 0xffffffffu;
        p->weaponKind.u32 = 0xffffffffu;
        p->state.u32 = 0xffffffffu;
        p->at010.u32 = 0;
        p->at014 = 0;
        if (g_netActive == 0 || g_spawnPlayer != 0xffffffffu)
            p->group.u32 = 0;
        p->at018 = 0xffffffffu;
        p->at01c = 0;
        p->at02c.u32 = 0;
        p->at030.u32 = 0xffffffffu;
        p->at034 = 0;
        p->at104 = 0;
        p->at020.u32 = 0xffffffffu;
        p->at038.u32 = 0;
        p = WSLOT_AT(p, 1);
    }
    q = obj->links;   /* the 0x24-byte link records */
    for (i = 0; i < 0x24; i++) {
        q->at000 = 0xffff;
        q->at002.u16 = 0;
        q->at008 = 0;
        q->at00a = 0;
        q->at00c = 0;
        q->at010 = 0;
        q->at014 = 0;
        q = LINK_AT(q, 1);
    }
}
