#ifndef HG_SIM_FILES_CARCFG_LOAD_H
#define HG_SIM_FILES_CARCFG_LOAD_H
#include <stdint.h>
#include "../misc/fx_spawn.h"

/* Returns File_SaveRecord("HGCAR.CFG", 0x101653e0), both pointers into the DLL's data. */
int __cdecl CarCfg_Load(void);

#endif
