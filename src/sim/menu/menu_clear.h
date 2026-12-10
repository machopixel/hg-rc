#ifndef HG_SIM_MENU_MENU_CLEAR_H
#define HG_SIM_MENU_MENU_CLEAR_H
#include <stdint.h>
#include "../gear/menu_clear.h"

/* The last of the obj[0xc] dwords of the array at obj+8, or 0 when obj[0xc] <= 0. */
void *__cdecl Menu_Top(const void *obj);

/* obj+0xc = 0. */
void __cdecl Menu_Clear(void *obj);

#endif
