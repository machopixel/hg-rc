/* State of the file code that only src/sim/files uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. */
#ifndef HG_SIM_DATA_FILESTATE_H
#define HG_SIM_DATA_FILESTATE_H

#include <stdint.h>

/* The file cache's set-up (Cache_Start, Cache_Load, Cache_OpenLoose, Cache_FreeAll). */
typedef struct FileCache {
    uint8_t driveLetter;        /* (1.2 0x1014bdb8) */
    uint32_t pack;
    struct PtrArray *records;   /* the CacheWhere records (Cache_ReadWhere) */
    uint32_t intelCpu;
    uint32_t timeRoutine;
} FileCache;

/* The loaded resource items: their count, the list from first to last and the hash chains (Res_* and Cache_UseItem). */
struct ResNode;

typedef struct ResItems {
    uint32_t count;             /* (1.2 0x107f96a0) */
    struct ResNode *first;
    struct ResNode *last;
    struct ResNode **hashChains;          /* the 0x3f1 hash chains, next at +8 (1.2 0x107c1f30) */
    uint32_t hashLogCount;      /* "dbugcch<n>.log" files written (1.2 0x107c1f34) */
} ResItems;

/* What CPUID gave (Cache_Start, Cache_ChooseClock). */
typedef struct CpuId {
    uint32_t edx;               /* (1.2 0x101630b0) */
    uint32_t ecx;
    uint32_t ebx;
} CpuId;

extern FileCache g_fileCache;
extern ResItems g_resItems;
extern CpuId g_cpuId;

#endif
