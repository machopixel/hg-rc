#ifndef HG_SIM_HUD_HUD_DRAW_19_H
#define HG_SIM_HUD_HUD_DRAW_19_H
#include "../util/access.h"
#include <stdint.h>
#include "../weapon/damage_part.h"

/* The weapon label of the HUD for the selected weapon slot of rec (+0x4fc): the slot's state text (localised strings
 * 0x109e854c.., the second set while [0x10176930] is set) placed at the aim point (Hud_ProjectRay, Image_BlitNamed) and the
 * weapon gauge (Hud_DrawWeaponGauge). A simple weapon of an armed slot shows the 'locked' text and returns 1 when the selected
 * target is within the weapon's range (+0x4c..+0x50) and within 3 of yaw and pitch. */
int __cdecl Hud_DrawAimLabel(GearPtr rec, float yaw, float pitch, float range);

#endif
