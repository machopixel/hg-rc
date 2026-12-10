#ifndef HG_SIM_MISSION_MISSION_OPEN_H
#define HG_SIM_MISSION_MISSION_OPEN_H
#include <stdint.h>
#include "../world/node_set_3.h"

/*
 * Res_CollectAll(); Tar_Close on dword 0x1017d158 when set; copies name to 0x101c6520; dword 0x1017d158 =
 * 0x100c6e27(name), which is returned.
 */
struct TarArchive;
struct TarArchive *__cdecl Mission_OpenArchive(const char *name);

#endif
