#ifndef HG_SIM_INPUT_CTL_NUDGE_H
#define HG_SIM_INPUT_CTL_NUDGE_H
#include <stdint.h>
#include "../ai/audio_mission.h"

/*
 * x = f / 3840.0f (as float); returns Ctl_NudgeClamped(x, n * 2, 1), a float that the callee leaves in
 * st(0) and this function passes on in st(0). The first argument is not used.
 */
float __cdecl Ctl_NudgeSmall(const void *unused, float f, int n);

#endif
