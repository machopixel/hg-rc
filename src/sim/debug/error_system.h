#ifndef HG_SIM_DEBUG_ERROR_SYSTEM_H
#define HG_SIM_DEBUG_ERROR_SYSTEM_H
#include <stdint.h>
#include "../world/keyboard_flush.h"

/*
 * SystemError, the game's error report (code, then an optional printf format and its arguments): the text
 * "#%02X: " + the code's line in the SystemError section of the text file (Ini_GetValue), then ": " and the
 * formatted details, goes to 0x1017d618; [0x1017de18] = code. By the code (the original's table): a warning
 * (Error_Text), the game shut down (Game_ShutdownAll) and the fatal box (Error_Fatal), the fatal box alone, or
 * nothing more. With g_w28ErrorTrace set, it is told the code and format first (the launcher's trace.log line).
 */
void __cdecl Error_System(uint32_t code, const char *format, ...);

#endif
