#ifndef HG_SIM_INPUT_FORCE_EXIT_H
#define HG_SIM_INPUT_FORCE_EXIT_H
#include <stdint.h>
#include "../gear/heap_alloc.h"

/*
 * Force feedback stop (FFORCE.DLL's TSFF_ExitSystem, now platform/force.h's Force_Exit). Returns 0 when force
 * feedback is not in use ([0x1015ef3c] == 0), 0x8004050f without a device (the original: FFORCE.DLL missing), else
 * Force_Exit's result (a negative one is reported as debug text).
 */
int __cdecl Force_ExitSystem(void);

#endif
