#ifndef HG_SIM_FILES_SETTINGS_SET_7_H
#define HG_SIM_FILES_SETTINGS_SET_7_H
#include <stdint.h>
#include "../world/node_set_3.h"

/* When dword 0x1017d1b8 is set: Node_RelinkMovedTree (flag != 0) or Node_UnlinkTree (flag == 0) on it, Node_Update on it, dword 0x1017d1b0 = flag. */
void __cdecl Settings_SetFollower(int flag);

#endif
