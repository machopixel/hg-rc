/* An opened tar archive (Tar_Open, 0x4bc bytes): its stream and an index of up to 100
   entries Tar_ReadIndex reads from the headers. atNNN: not read. */
#ifndef HG_SIM_DATA_TARARCHIVE_H
#define HG_SIM_DATA_TARARCHIVE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#define TAR_ENTRIES 100

typedef struct TarEntry {
    char *name;             /* a heap copy of the entry's name */
    uint32_t offset;        /* +0x4: where its data starts in the file */
    uint32_t size;          /* +0x8 */
} TarEntry;

typedef struct TarArchive {
    void *file;             /* +0x0: the CrtStream */
    TarEntry entries[TAR_ENTRIES]; /* +0x4 */
    int32_t count;          /* +0x4b4 */
    uint32_t at4b8;
} TarArchive;



#endif
