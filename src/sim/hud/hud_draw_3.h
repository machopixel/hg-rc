/*
 * Game functions of HGSIM.DLL around 0x10070000..0x1007ffff.
 */
#ifndef HG_SIM_UNSORTED_1007_W13_H
#define HG_SIM_UNSORTED_1007_W13_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Draw method (+0x13c) of a view pane: nothing unless the word +4 and the mode +0x30 are set; +0xf8 = [0x109e89d8].
 * Modes other than 1, 2, 9..13 hand over to HudObj_ReplayIf: always when the word +6 is above 2; when it is 1, while
 * the flicker flag [0x10179d24] is set (cleared again when Rand_Mod(10) < 7), which a roll below 3 sets. Then by
 * mode: 3 rear view (camera Camera_CopyRecord copy, heading = the player's object +0x68 plus 180, or plus its +0x74 in
 * the replay [0x1096fbd0]; label "VP_RER" or a plain frame), 4 the replay camera (Camera_TargetPoint), 5 the view down
 * ("VP_DWN", angles 90 / 0 at the player's position +0x58), each rendered with View_RenderInset between Node_UnlinkTree /
 * Node_RelinkMovedTree of the object's node +0x48 and the render state saved (Hud_SavePaneA / Hud_SavePaneB) and put back;
 * 6 the map (View_DrawMap, when byte +9 of [0x1017b8c4] is set); 7 the selected weapon (Shot_UnwatchMissile, picked with
 * Shot_WatchMissile, else the frame is cleared with 0x100eb070, label "VP_WPN"); 8 Hud_DrawTargetView; 9 Hud_DrawSpeed;
 * 1 and any other mode the damage display Hud_DrawDamage.
 */
void __cdecl Hud_DrawViewPane(HudPtr pane);

#endif
