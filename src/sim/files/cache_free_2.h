#ifndef HG_SIM_FILES_CACHE_FREE_2_H
#define HG_SIM_FILES_CACHE_FREE_2_H
#include <stdint.h>
#include "../data/pack.h"
#include "../ai/ai_pending.h"

/* Releases the two handles at 0x1017d604 and 0x1017d600 (each with its own function of the DLL as the second argument) and, if [0x1017d5fc] is set, calls 0x100bd134. */
void __cdecl Cache_FreeAll(void);

/*
 * Stores the byte and the dword in g_pack.language / g_pack.itemHandler, then works on `path`: changes its extension (Path_ReplaceExtension) to the
 * strings at 0x10151554, calls 0x100bcd61, changes it to the one at 0x10151558, opens it with the mode string at 0x1015155c
 * into [g_pack.file] and calls Pack_SetupUnpackers. Returns 1 when everything worked, else 0.
 */
int __cdecl Pack_OpenArchive(char *path, PackItemHandlerFn value, int byte);

#endif
