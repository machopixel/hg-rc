#ifndef HG_SIM_MISC_GAMEKEY_LOAD_H
#define HG_SIM_MISC_GAMEKEY_LOAD_H
#include <stdint.h>


/* ---- misc/gamekey_load.c ---- */
/*
 * Reads "gamekey.map" (lines "ACTION KEY+KEY..." through Input_ReadLine, line count in [0x1015fdf8]): the key
 * names add their code from the 27-entry table at 0x101402d8 (ALT, CTRL, SHIFT, F1.., see the DLL), any other
 * name adds its first character (lower-cased below 0x80), and the byte of the action (table 0x1013ff00, 196
 * names) is stored at 0x10164bc8 + the 16-bit sum. First sets bytes 0x10164be8 = 'k' and 0x10164d39 = 'v'.
 * Returns 1, or 0 after an error report 0x11 (no file, bad line, no '+' part, unknown action, a different
 * action already at that sum).
 */
int __cdecl GameKey_LoadMap(void);

#endif
