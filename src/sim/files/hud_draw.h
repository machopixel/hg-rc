/*
 * Game functions of HGSIM.DLL around 0x100b0000..0x100bffff that read uninitialised stack in the original; converted
 * with fixed start values.
 */
#ifndef HG_SIM_UNSORTED_100B_W12_H
#define HG_SIM_UNSORTED_100B_W12_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The language letter from lang.ini (g_nameLangIni, mode g_modeReadIni): its first line (fgets, 256 bytes); when it holds
 * "language =" (g_keyLanguage), the last character before trailing newlines / spaces, upper-cased (toupper of the DLL);
 * without "language =", the line's first character upper-cased (0 for an empty line); 'X' (0x58) without the file.
 * The original reads stack leftovers in the last two cases. */
int __cdecl Lang_ReadLanguageIni(void);

#endif