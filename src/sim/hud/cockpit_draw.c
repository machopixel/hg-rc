#include "../world/poly_contains.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../view/view.h"
#include "../util/access.h"
#include "hud_draw_11.h"
#include "hud_draw_5.h"
#include "../data/weapons.h"
#include "hudobj.h"
#include "../routines.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "cockpit_draw.h"
#include "../misc/hudobj.h"
#include "../util/rect_scale_5.h"

typedef void(__cdecl *Method)(void *self, uint32_t arg);
typedef void(__cdecl *MethodNoArg)(void *self);

// FUNCTION: HGSIM 0x1002b68f
void __cdecl Cockpit_DrawWidgets(const struct GearBlock *owner)
{
    int i;
    int k = 3;
    WSlotPtr rec;
    WSlotPtr recs = owner->slots;

    for (i = 0; i < 8; i++)
        (WSLOT_AT(recs, (uint32_t)i))->at104 = (uint32_t)i;
    rec = recs;
    for (i = 0; i < 8; i++) {
        HudPtr obj = HUD_PANEL(k);
        int32_t *area;

        /* An empty slot (WEAPON_NONE) gets an empty name: its panel is never drawn (Hud_DrawWeaponPanel leaves at
           once). 1.2 read the 8 characters before its table there. */
        {
            const WeaponDef *wdef = Weapon_Get(rec->weaponKind.s32);
            HudObj_Method114(obj, wdef != NULL ? wdef->name : "");
        }
        HudObj_Method110(obj, (uint32_t)i);
        obj->method138 = RT_Hud_DrawWeaponSlot;
        obj->method13c = RT_Hud_DrawWeaponPanel;
        if (g_language != 0) {
            obj->at0d4.u32 = 0x11ec;
            obj->at0d8.u32 = 0x6666;
            obj->at0dc.u32 = 0x11ec;
            obj->at0e0.u32 = 0x51f;
        } else {
            obj->at0d4.u32 = 0xccd;
            obj->at0d8.u32 = 0x199a;
            obj->at0dc.u32 = 0xb333;
            obj->at0e0.u32 = 0x199a;
        }
        obj->at0e4.u32 = 0x199a;
        obj->at0e8.u32 = 0xcccd;
        area = (int32_t *)(uintptr_t)obj->pane;
        Rect_ScalePoint(SCREEN_RECT_AT(area, 0), SCREEN_POINT_AT(HUDADDR(obj, at0d4), 0), SCREEN_POINT_AT(HUDADDR(obj, at0d4), 0));
        area = (int32_t *)(uintptr_t)obj->pane;
        Rect_ScalePoint(SCREEN_RECT_AT(area, 0), SCREEN_POINT_AT(HUDADDR(obj, at0dc), 0), SCREEN_POINT_AT(HUDADDR(obj, at0dc), 0));
        area = (int32_t *)(uintptr_t)obj->pane;
        Rect_ScalePoint(SCREEN_RECT_AT(area, 0), SCREEN_POINT_AT(HUDADDR(obj, at0e4), 0), SCREEN_POINT_AT(HUDADDR(obj, at0e4), 0));
        k++;
        if (rec->inUse.u32 == 0)
            rec->weaponKind.u32 = 0xffffffffu;
        rec = WSLOT_AT(rec, 1);
    }
}

// FUNCTION: HGSIM 0x1002c113
void __cdecl Cockpit_DrawAll(void)
{
    UnitPtr entry = PTRTAB(g_playerSelf);
    int n;

    Cockpit_DrawWidgets((const void *)(uintptr_t)entry->gearRec);
    for (n = 0; n < 0x1e; n++) {
        HudPtr obj = HUD_PANEL(n);

        HudObj_Method10c(obj, g_cockpit.call10c[n]);
        obj = HUD_PANEL(n);
        HudObj_Method124(obj, g_cockpit.call124[n]);
        obj = HUD_PANEL(n);
        HudObj_Method12c(obj, 0);
        if (g_cockpit.shown[n] != 0) {
            obj = HUD_PANEL(n);
            HudObj_Method130(obj);
        }
    }
}
