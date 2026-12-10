/*
 * A function around 0x100d3491.
 */
#ifndef HG_SIM_UNSORTED_100D_W5B_H
#define HG_SIM_UNSORTED_100D_W5B_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif


/*
 * When the counter [0x1017e65c] is not 0: Fade_StepPalette(0x1017e620), decrement the counter and, when it reaches 0,
 * [0x10152420] = [0x10152428] and either 0x100d3510([0x1015242c], [0x1017e658], 0) when [0x1017e658] is set or
 * [0x1017e650] = 1. Then, when [0x1017e660] is set, Palette_Rotate(0x1017e640).
 */
void __cdecl Palette_FadeStep(void);

#endif
