#ifndef HG_SIM_PLATFORM_WINDOW_PROC_H
#define HG_SIM_PLATFORM_WINDOW_PROC_H
#include <stdint.h>
#include "../world/keyboard_flush.h"

intptr_t __stdcall Window_Proc(void *window, uint32_t message, uintptr_t wParam, intptr_t lParam);

#endif
