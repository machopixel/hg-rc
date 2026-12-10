#include "../weapon/damage_part.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "hud_draw_9.h"
#include "hud_draw.h"
#include "../world/str_compare.h"
#include "../data/labels.h"
#include "../data/weapons.h"
#include "../data/hud.h"
#include "../data/game9.h"
#include "../crt/str_compare.h"
#include "hud_draw_19.h"
#include "../files/image_blit_2.h"

/* The labels are the 16-byte entries of g_hudLabels (at most 8 characters), so the
 * original's 16-byte stack buffers hold them. */
// FUNCTION: HGSIM 0x10062b7c
int __cdecl Hud_DrawAimLabel(GearPtr rec, float yaw, float pitch, float range)
{
    char a[16], b[16], c[16];
    int32_t x, y;
    uint32_t kind; WSlotPtr slot;
    UnitPtr unit;
    const WeaponDef *wdef;
    int locked = 0, alt = g_hudAltLabels != 0;

    Str_Copy(c, alt ? g_hudShapeNames[0x34] : g_hudShapeNames[0x33]);
    slot = WSLOT_AT(rec->slots, rec->selectedSlot.u32);
    if (slot->weaponKind.s32 == -1) {
        if (Hud_ProjectRay(rec, &x, &y) == 0)
            return locked;
        Image_BlitNamed((uint32_t)x, (uint32_t)y, (alt ? g_hudShapeNames[0x36] : g_hudShapeNames[0x35]));
        return 0;
    }
    wdef = Weapon_Get((int32_t)(slot->weaponKind.u32));
    kind = wdef->kind.u;
    if (slot->state.u32 == 1) {
        if (kind == 0x3e || kind == 0x3f) {
            Str_Copy(a, alt ? g_hudShapeNames[0x3c] : g_hudShapeNames[0x3b]);
            Str_Copy(b, alt ? g_hudShapeNames[0x3e] : g_hudShapeNames[0x3d]);
        } else if (kind == 2 || kind == 1 || kind == 0) {
            Str_Copy(b, alt ? g_hudShapeNames[0x38] : g_hudShapeNames[0x37]);
            Str_Copy(a, alt ? g_hudShapeNames[0x3a] : g_hudShapeNames[0x39]);
        } else {
            Str_Copy(b, alt ? g_hudShapeNames[0x34] : g_hudShapeNames[0x33]);
            Str_Copy(a, alt ? g_hudShapeNames[0x34] : g_hudShapeNames[0x33]);
        }
        if ((wdef->flags86.u & 1) == 0) {
            /* in range and within 3 degrees in both axes of a selected target: the "locked" label */
            unit = rec->unit;
            if (unit->selection.u32 != 0 && (unit->selection.u32 & 0x1100) == 0 &&
                range > wdef->value4c.f && !(range >= wdef->range.f) &&
                3.0 > (double)pitch && !(-3.0 >= (double)pitch) && 3.0 > (double)yaw && !(-3.0 >= (double)yaw)) {
                locked = 1;
                Str_Copy(c, a);
            } else {
                Str_Copy(c, b);
            }
        } else if ((rec->stateFlags & 0x80) != 0) {
            Str_Copy(c, alt ? g_hudShapeNames[0x3e] : g_hudShapeNames[0x3d]);
        } else {
            Str_Copy(c, alt ? g_hudShapeNames[0x3c] : g_hudShapeNames[0x3b]);
        }
    } else if (kind == 0x3e || kind == 0x3f) {
        Str_Copy(b, g_hudShapeNames[0x3b]);
    } else if (kind == 2 || kind == 1 || kind == 0) {
        Str_Copy(a, alt ? g_hudShapeNames[0x3a] : g_hudShapeNames[0x39]);
    } else {
        Str_Copy(c, alt ? g_hudShapeNames[0x36] : g_hudShapeNames[0x35]);
    }
    if (Hud_ProjectRay(rec, &x, &y) == 0)
        return locked;
    Image_BlitNamed((uint32_t)x, (uint32_t)y, c);
    Hud_DrawWeaponGauge(PTRTAB(g_playerSelf), x - 0x28, y + 0x14, (const uint8_t *)wdef);
    return locked;
}
