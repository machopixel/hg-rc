#ifndef HG_SIM_AI_GROUP_LEADER_2_H
#define HG_SIM_AI_GROUP_LEADER_2_H
#include <stdint.h>
#include "../debug/debug_fix.h"

/*
 * Dword +4 of the 0x6c-byte group record (table g_groups[].leader) selected by the
 * dword +8 of the table-0x109e8b40 record that dword 0x1017b8c8 indexes.
 */
uint32_t __cdecl Group_LeaderCount(void);

#endif
