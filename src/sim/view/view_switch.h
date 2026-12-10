#ifndef HG_SIM_VIEW_VIEW_SWITCH_H
#define HG_SIM_VIEW_VIEW_SWITCH_H
#include <stdint.h>
#include "../fx/fx_step_2.h"
#include "../libm/hg_math.h"

/*
 * View-mode switches (mode [0x1015d1ac], requested mode [0x1015d1cc]): while the mode is at most 2 they let
 * View_SwitchMode switch, and if it is still at most 2 remember [0x1015d1c8] in [0x1015d104] (when the mode is not
 * 0), set [0x1015d1c8] to 1 (View_Switches) or 3 (View_SwitchTo3) and apply the entry of the table 0x1014c4c8 for
 * the mode through Pair_Start / Hud_ColourBlock. In mode 4 they only call View_SwitchMode when the request is at
 * most 2. View_Switches calls 0x10099c36 when Hud_ColourBlock finds nothing.
 */
void __cdecl View_Switches(void);

void __cdecl View_SwitchTo3(void);

#endif
