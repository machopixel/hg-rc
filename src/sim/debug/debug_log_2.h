#ifndef HG_SIM_DEBUG_DEBUG_LOG_2_H
#define HG_SIM_DEBUG_DEBUG_LOG_2_H
#include <stdint.h>
#include "../files/node_set.h"

/*
 * Does nothing (an empty function). Callers pass three arguments (the
 * addresses 0x1013513c and 0x1013511c and the number 0x1a4), which it ignores.
 */
void __cdecl Debug_LogNone(void);

#endif
