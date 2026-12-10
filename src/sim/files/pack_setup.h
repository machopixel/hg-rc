#ifndef HG_SIM_FILES_PACK_SETUP_H
#define HG_SIM_FILES_PACK_SETUP_H
#include <stdint.h>
#include "../gear/heap_alloc.h"

/*
 * Sets up the archive's unpackers, the table at g_pack.unpackers (entries 1..[g_pack.unpackerCount], 0x20 bytes each: the method's
 * name, a library handle at +0x18, its "Uncompress" at +0x1c). The original loaded each name as a DLL (retrying after
 * Sleep(2000) for ever); now "pkware.dll" and "zlib.dll" get our unpackers (util/unpack.h), the handle is 0, and any
 * other name an unpacker that always fails. Returns 1.
 */
int __cdecl Pack_SetupUnpackers(void);

#endif
