#ifndef HG_SIM_NET_NET_ASSIGN_H
#define HG_SIM_NET_NET_ASSIGN_H
#include <stdint.h>
#include "../gear/geartype_value1e.h"

/* ---- net/net_assign.c ---- */
/*
 * Every record PTRTAB(i), i < [0x1015dc64], with dword +0x14 == 3 gets +0xc = [0x1017b8c8]; after Mission_ResetSides() each
 * such record gets +0xc = idx with idx = Group_Leader(rec +8), or Group_PickLeader(rec +8) when that is -1, or [0x1017b8c8]
 * when both are; when PTRTAB(idx) +0x14 is neither 0 nor 1, idx = Net_ObjectOfKey(word [0x1015ecd8]) instead.
 */
void __cdecl Net_AssignOwners(void);

#endif
