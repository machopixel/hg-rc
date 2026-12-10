#ifndef HG_SIM_MENU_MENU_POP_H
#define HG_SIM_MENU_MENU_POP_H
#include <stdint.h>
#include "../mission/objective_condition.h"

/*
 * The counterpart of Menu_Push (view.h): count at +0xc, array pointer at
 * +8. When the count is above 0: sets [0x1017e5ec] to 0 if it was 1, lowers it
 * and returns the dword it now points to; otherwise returns 0.
 */
void *__cdecl Menu_Pop(void *stack);

#endif
