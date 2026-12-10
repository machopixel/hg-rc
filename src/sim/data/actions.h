/* The action routine numbers: 16 state routines, 8 kind routines and 6 entry routines, as routine numbers
   (src/sim/routines.h) for the dispatchers in misc/actioncalls.c. */
#ifndef HG_SIM_DATA_ACTIONS_H
#define HG_SIM_DATA_ACTIONS_H


#include <stdint.h>

#define ACTION_STATE 0             /* g_actionRoutines[ACTION_STATE + i]: an object's state routine */
#define ACTION_KIND 16             /* [ACTION_KIND + i]: an entry's kind routine (0 for kind 0) */
#define ACTION_ENTRY 24            /* [ACTION_ENTRY + i]: an entry's routine */
extern uint32_t g_actionRoutines[0x1e];  /* (was 0x10130e58) */

#endif
