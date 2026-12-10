/*
 * SimMain, the sim's entry point and frame loop.
 */
#ifndef HG_SIM_UNSORTED_1008_W21_H
#define HG_SIM_UNSORTED_1008_W21_H

#include <stdint.h>

#ifndef _WIN32
#define __stdcall
#endif

/*
 * SimMain(instance, unused, command line, network block, unused, window), HGSIM.DLL's export in 1.2, called by the
 * launcher: the heaps and memory set-up, the command line (mission name and switches), the display mode, about sixty
 * subsystem starts (each followed by the network poll 0x1003e291), then, inside a __try / __finally, the frame loop
 * (until [0x1017b8bc] reaches 3: the per-frame systems, the render loop through the display driver's slots, the
 * pause and mission-end handling) and the shutdown, and finally the heaps freed. Returns 0xff when [0x1015ebf8] is
 * set, else 0. The __finally shows the error box (when [0x1015dca0] is set) only when an exception unwinds through
 * SimMain.
 *
 * Every Windows call goes through src/platform/sim_platform.h.
 * The function is compiled without optimisation (#pragma optimize off in misc_simmain.c).
 *
 * Deviation: the display driver's start record (0x50 bytes, built only at 640 x 480)
 * gets 0 in the fields the original never sets.
 */
uint32_t __cdecl SimMain(uint32_t instance, uint32_t unused1, char *cmdline, uint8_t *net, uint32_t unused2,
                           uint32_t window);

#endif
