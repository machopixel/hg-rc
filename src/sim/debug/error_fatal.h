/*
 * Game functions of HGSIM.DLL around 0x10050000..0x1005ffff.
 */
#ifndef HG_SIM_UNSORTED_1005_W11_H
#define HG_SIM_UNSORTED_1005_W11_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* The fatal-error box for message group code (0x6e / 0x6f / 0x70 / other) with the item text key (+ the number
 * value for 0x6f): once only (0x101653c8) and not for the key at 0x10141da4; the text is built into 0x1015f468
 * with sprintf from the string table, Debug_FileText logs it, the cursor is shown (ShowCursor until visible) for
 * MessageBoxA; answer 2 (Cancel) ends the game (Game_ShutdownAll, exit(code)); a cursor that was hidden is hidden
 * again. */
void __cdecl Error_FatalBox(int code, const char *value, const char *key);

#endif
