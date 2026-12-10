/* A value moving to a target over time (16 bytes; Value_StartTimed starts it, Value_MoveLinear steps it). */
#ifndef HG_SIM_DATA_VALUEMOVE_H
#define HG_SIM_DATA_VALUEMOVE_H

#include <stdint.h>

typedef struct ValueMove {
    int32_t time;           /* +0x0: g_simTime of the last step */
    int32_t target;         /* +0x4 */
    int32_t current;        /* +0x8 */
    int32_t duration;       /* +0xc: the time to go all the way */
} ValueMove;

typedef char ValueMove_Size[sizeof(ValueMove) == 0x10 ? 1 : -1];

#endif
