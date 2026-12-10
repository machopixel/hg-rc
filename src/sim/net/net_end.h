#ifndef HG_SIM_NET_NET_END_H
#define HG_SIM_NET_NET_END_H
#include <stdint.h>
#include "../view/camera_path_2.h"

/* Calls Objective_EvaluateAll(); when the flag at 0x1015f1fc is 0 sets it to 1 and clears the dwords 0x1015f1e4 and 0x1015f1d0. */
void __cdecl Net_EndGame(void);

#endif
