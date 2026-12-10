#ifndef HG_SIM_VIEW_VIEW_SWITCH_2_H
#define HG_SIM_VIEW_VIEW_SWITCH_2_H
#include <stdint.h>
#include "../files/settings_set.h"

/*
 * Saves the dword 0x1015d1c8 in 0x1015d104 and sets 0x1015d1c8 to 4; then, by the signed dword at 0x1015d1ac:
 * up to 2 calls View_Draw(); exactly 4 with the signed dword 0x1015d1cc up to 2 calls View_SwitchMode().
 */
void __cdecl View_SwitchToMap(void);

#endif
