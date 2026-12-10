/* The call slots' state words (was 0x1012ff58, its first 8 words; the action sets that followed them there are
   data/unitactions.h). */
#ifndef HG_SIM_DATA_CALLSLOTS_H
#define HG_SIM_DATA_CALLSLOTS_H

#include <stdint.h>

extern uint32_t g_callSlotStates[8];    /* the state word per call slot (Menu_SlotState) */

#endif
