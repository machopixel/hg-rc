#ifndef HG_SIM_FILES_LANG_SETUP_H
#define HG_SIM_FILES_LANG_SETUP_H
#include <stdint.h>
#include "../debug/error_fatal.h"

/* Language setup: Lang_ReadIni(dll name g_langDllName, sim file g_langSimFile), the string table [0x1017d594] =
 * Lang_ReadFile(sim file), Text_InitStrings; then the language DLL is loaded (handle 0x101668ec) and three of its
 * functions fetched (0x1015dc60 / 0x1015dc3c / 0x1015dc5c): the first gets the language record [0x10144230]
 * (its +0xa goes to 0x10157590), the second decides the flag 0x101668e8 when the record's +0xe is set, the third
 * gets the record's language word and three buffers; the DLL is freed (handle cleared when that succeeds).
 * Without the DLL only Window_AfterMessageNone runs. */
void __cdecl Lang_Setup(void);

#endif
