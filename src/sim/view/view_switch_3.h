#ifndef HG_SIM_VIEW_VIEW_SWITCH_3_H
#define HG_SIM_VIEW_VIEW_SWITCH_3_H
#include <stdint.h>
#include "../fx/fx_step.h"

/*
 * Switches the mode [0x1015d1ac] to the wanted one [0x1015d1cc] (the previous one goes to [0x1015d098]),
 * saving/restoring the values 0x1014bef0.. and the driver slot 0x1014cb3c around modes 3, 4 and 5.
 * Returns 1 when the modes differed.
 */
int32_t __cdecl View_SwitchMode(void);

#endif
