#ifndef HG_SIM_MENU_MENU_SET_7_H
#define HG_SIM_MENU_MENU_SET_7_H
#include <stdint.h>
#include "../gear/anim_is.h"

/* When both pointers are non-null and b (a MenuOption) has a list: the list's routine = the dword at 0x10149a90. */
void __cdecl Menu_SetRecordRoutine(const void *a, const void *b);

#endif
