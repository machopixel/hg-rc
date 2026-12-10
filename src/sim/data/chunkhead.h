/* The head of a world / mission file chunk: its tag and its size in bytes, head
   included. The chunk types that follow it (FormationChunk, MissionFileSide, EmitterChunk, ...) repeat these two
   words as their first fields. */
#ifndef HG_SIM_DATA_CHUNKHEAD_H
#define HG_SIM_DATA_CHUNKHEAD_H

#include <stdint.h>
#include "../util/access.h"

typedef struct ChunkHead {
    uint32_t tag;           /* +0x0 */
    uint32_t size;          /* +0x4 */
} ChunkHead;

typedef char ChunkHead_Size[sizeof(ChunkHead) == 8 ? 1 : -1];



/* the records after a chunk's head, as type T */
#define CHUNK_ENTRIES(p, T) ((const T *)(const void *)((const ChunkHead *)(const void *)(p) + 1))

/* a side record of the groups chunk (Group_SetRecords) */
typedef struct SideChunkEntry {
    uint32_t force;         /* +0x0 */
    uint32_t notLocal;      /* +0x4 */
    char name[0x10];        /* +0x8 */
} SideChunkEntry;
typedef char SideChunkEntry_Size[sizeof(SideChunkEntry) == 0x18 ? 1 : -1];

#endif
