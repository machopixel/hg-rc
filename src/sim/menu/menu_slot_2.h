#ifndef HG_SIM_MENU_MENU_SLOT_2_H
#define HG_SIM_MENU_MENU_SLOT_2_H
#include <stdint.h>
#include "../ai/unit_can.h"

/* Dword table at 0x1012ff58 for i < 8 (signed), 7 otherwise. */
int32_t __cdecl Menu_SlotState(int32_t i);

#endif
