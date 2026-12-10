/*
 * Original 0x10012843.
 */
#ifndef HG_SIM_UNSORTED_1001_W3S_H
#define HG_SIM_UNSORTED_1001_W3S_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Group `index` of the 0x6c-byte table at g_groups[].leader (dword 0 = the current record, see
 * Group_Leader). Takes the records Group_Members(index, list, 1) lists and picks the first one
 * whose id (+4) differs from the current one and whose word +0x1c has none of the bits 6; if
 * the group lists any record at all, Group_SetLeader(index, id) is called (id = -1 when none was
 * found). Returns id, or -1.
 */
int __cdecl Group_PickLeader(int index);

#endif
