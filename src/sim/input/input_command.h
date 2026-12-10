/*
 * Game functions of HGSIM.DLL around 0x10040000..0x1004ffff with a stack overflow in the original, settled by
 * the shipped data.
 */
#ifndef HG_SIM_UNSORTED_1004_W14_H
#define HG_SIM_UNSORTED_1004_W14_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The sim's command dispatcher: runs the game command `cmd`. In a network game ([0x1015ec58]) without bit 0 of
 * [0x1017b94c] every command but 0x76, 0x4b and 0x4c only shows "Waiting for players...Function deactivated."
 * ([0x101c45c0]) with Hud_ShowMessage. Otherwise by command: view, pane and HUD switches (HudObj_NextMode of the view
 * objects 0x109e88e8.., the pane mode +0x30 of [0x109e88e8], flags in 0x1015fd50..0x1015fdd0), the camera modes
 * (Menu_SetSlotMode .. Debug_UnitMode6, single player only), the map cycle [0x10144fa0], the lance orders 0x5d..0x63
 * (Unit_FindBySlot / Unit_IdOf for the target group, Screen_Toggle or the order [0x10151d50] in a network game),
 * auto-eject (0x54) and time compression (0xb0) with their messages, and the HUD sound / sensor commands. The
 * commands 0x32..0x3b set the throttle [0x1015fd40] = (cmd - 0x32) * [0x101115f0] and [0x1015fd5d] = 1. Any other
 * command goes to Debug_OnKey (its low 16 bits) when [0x1015f1e8] is set. Each switch that the player's unit
 * (0x109e8b40[[0x1017b8c8]], word +0x1c bit 0x2000) reports gets its HUD sound with Sound_PlayNamedSlot.
 */
void __cdecl Input_Command(uint32_t cmd);

#endif
