#ifndef HG_SIM_FILES_TAR_CLOSE_H
#define HG_SIM_FILES_TAR_CLOSE_H
#include <stdint.h>
#include "../hud/hudobj_replay.h"

struct TarArchive;
/* When the dword at p is non-zero runs 0x100fd760 on it; then 0x100fefe0(p). */
void __cdecl Tar_Close(struct TarArchive *p);

#endif
