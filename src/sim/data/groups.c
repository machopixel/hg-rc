/* The groups (see groups.h). */
#include "groups.h"
    /* 0x109b7d40..0x109b83ff, all zero in the DLL's stored data */

typedef char GroupSize[sizeof(Group) == 0x6c ? 1 : -1];     /* the layout above */
Group g_groups[GROUP_COUNT] = {0};
