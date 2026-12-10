#ifndef HG_SIM_DEBUG_ERROR_FATAL_2_H
#define HG_SIM_DEBUG_ERROR_FATAL_2_H
#include <stdint.h>
#include "../hud/ai_choose.h"

/*
 * Fatal error: Game_Shutdown(); text = Error_Format(dword 0x10151414, code); Clock_Close(); Input_CloseAll();
 * ShowCursor(1) until the count is not negative; ShowWindow(dword 0x1017b8f0, 7); MessageBoxA(0, text, 0x1015146c,
 * 0x12010); Window_AfterMessageNone (empty log function); 0x100ff3b0(0xff).
 */
void __cdecl Error_Fatal(const char *code);

/* text = Error_Format(dword 0x10151418, code); dword 0x1017de18 = 0; returns text. */
char *__cdecl Error_Text(const char *code);

#endif
