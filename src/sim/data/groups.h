/* The groups (the sides' units), named (was HGSIM.DLL data 0x109b7d40..0x109b83ff). */
#ifndef HG_SIM_DATA_GROUPS_H
#define HG_SIM_DATA_GROUPS_H


#include <stdint.h>

#define GROUP_COUNT 16
#define GROUP_MEMBERS 8
#define GROUP_EXTRA_MEMBER 4    /* the member slot that holds the extra unit when hasExtra is set */

/* One group (0x6c bytes). */
typedef struct Group {
    int32_t leader;             /* +0x00: the unit index of its current unit (its record), -1 none */
    int32_t memberCount;        /* +0x04: the members listed from members[0] */
    uint32_t hasExtra;          /* +0x08: members[GROUP_EXTRA_MEMBER] holds the extra unit */
    uint32_t force;             /* +0x0c: the force the group plays for (from the forces block, Group_SetRecords) */
    uint32_t unused10;          /* +0x10: only cleared */
    uint32_t notLocal;          /* +0x14: 0 when the group is the local player's, else 1 */
    uint32_t profile;           /* +0x18: its AI profile, an index into the profile list 0x109b68e0 */
    uint32_t members[GROUP_MEMBERS];    /* +0x1c: unit indices */
    float matrix[12];           /* +0x3c: the leader's 3x4 placement matrix (Group_PlaceLeader) */
} Group;

extern Group g_groups[GROUP_COUNT];

#endif
