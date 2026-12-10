#ifndef HG_SIM_CORE_TIMER_SLOT_H
#define HG_SIM_CORE_TIMER_SLOT_H
#include <stdint.h>
#include "../util/util.h"

struct TimerNode;
/* clears dword +8 and byte +0x54 of *(obj+0x54) */
void **__cdecl Timer_SlotOf(struct TimerNode *p);

/* return p + 4 */
struct TimerNode *__cdecl Timer_Current(void);

#endif
