#ifndef HG_SIM_FILES_PACK_UNLOAD_H
#define HG_SIM_FILES_PACK_UNLOAD_H
#include <stdint.h>
#include "../gear/model_alloc.h"

/* Did FreeLibrary on the archive's unpacker DLLs (handles at g_pack.unpackers[].library + i * 32); does nothing now (Pack_SetupUnpackers). */
void __cdecl Pack_UnloadUnpackers(void);

#endif
