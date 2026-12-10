/* A cache "where" record (Cache_ReadWhere, 0xc bytes; g_fileCache.records holds them): a file
   extension and the directories to look for loose files of it in (Cache_OpenLoose). */
#ifndef HG_SIM_DATA_CACHEWHERE_H
#define HG_SIM_DATA_CACHEWHERE_H

#include <stdint.h>
#include "../util/access.h"

typedef struct CacheWhere {
    char ext[8];            /* +0x0: Str_CopyN'd, 8 at most */
    struct PtrArray *dirs;  /* +0x8: the directory names */
} CacheWhere;



#endif
