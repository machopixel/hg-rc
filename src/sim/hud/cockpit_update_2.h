#ifndef HG_SIM_HUD_COCKPIT_UPDATE_2_H
#define HG_SIM_HUD_COCKPIT_UPDATE_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../weapon/blast_damage.h"

/* Per-frame cockpit update of the own unit (view = obj, unit = [obj]): Hud_BlinkMessage, the camera 0x100d1f90 when
 * [0x1017e618] is set, the view mode [0x109e89d8] = obj+0x4f0 (the panel [0x109e8920]'s +0x13c unless mode 2;
 * nothing more in modes 4 and 5), the headings 0x109e88bc = fmod(fmod(unit+0x68, 360) + 360, 360) and 0x109e88b8 =
 * fmod(obj+0xc, 360), the differences to the aim heading (wrapped into -180..180) and the aim distance, the flags
 * g_collide.viewKey (Unit_SetTurretAim in mode 2) and 0x1015f1d8 (bit 8 of obj+0x560), Collide_PlayPendingSound(obj), then by mode the
 * mode routine (View_SwitchToMap / View_Switches / View_SwitchTo3, unless a replay byte and the network flag say no) and
 * the 30 panels' routine +0x13c / +0x138 / +0x140; mode 2 ends with Hud_DrawMap. */
void __cdecl Cockpit_Update(GearPtr obj);

/* Cockpit setup of the own unit (widgets = (table 0x109e8b40 [0x1017b8c8])+0x28): the 30 panel flags 0x109e8960 set (but panel 2,
 * and panel 11 for a network game without replay), the 30 panels 0x109e88e0 made (HeapAlloc 0x148, HudObj_Init) and set up
 * through their routines, Cockpit_DrawWidgets(widgets), the routines of panels 18, 1, 11..19, 25 set, Hud_LayoutAll,
 * 0x1015ef1c / 0x1015ef20, Mercs_Load, Hud_ScaleAnchors, View_LayoutAll (not for a network game without replay), the
 * 0xfe01-byte block 0x1015dc2c, 0x1015dc38 read through 0x1008cdc9 (default 0x51f) and 0x1017e5e8 = [0x109e3e1c] / 50. */
void __cdecl Cockpit_Setup(void);

#endif
