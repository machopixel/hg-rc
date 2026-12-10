#ifndef HG_SIM_AI_GROUP_LEADER_3_H
#define HG_SIM_AI_GROUP_LEADER_3_H
#include <stdint.h>
#include "../misc/fns_1004.h"

/* dword at 0x101116b2 + index * 0xAA */
int __cdecl Group_Leader(int index);

/* dword at g_groups[].leader + index * 0x6C, 0 if index >= 16 */
int __cdecl Unit_SideOf(int index);

/* 0x109e8b40[index] points to a record; dword at g_groups[].notLocal + record[+8] * 0x6C */
int __cdecl Target_SideOf(int index);

#endif
