#ifndef HG_SIM_FILES_TAR_ENTRY_H
#define HG_SIM_FILES_TAR_ENTRY_H
#include <stdint.h>
#include "../ai/tar_entry.h"

struct TarArchive;
/* The dword at obj + 0xc + 12 * index, or -1 when index is negative or not below the signed dword at +0x4b4. */
int __cdecl Tar_EntryOffset(struct TarArchive *obj, int index);

#endif
