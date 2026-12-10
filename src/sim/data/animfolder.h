/* The animation players' registration table (AnimPlayer_Register / AnimPlayer_ResetAll):
   0x60 entries of 8 bytes at g_folderEntries, and the count of those in use at the start of g_folderTable (-1 before
   the first reset). atNNN: meaning not clear yet. */
#ifndef HG_SIM_DATA_ANIMFOLDER_H
#define HG_SIM_DATA_ANIMFOLDER_H

#include <stdint.h>
#include "../util/access.h"
#include "records10.h"

#define ANIM_FOLDER_ENTRIES 0x60

typedef struct AnimFolderEntry {
    uint32_t key;           /* +0x0: the registered key (its low word), -1 free */
    int16_t at004;
    int16_t at006;
} AnimFolderEntry;

/* g_folderTable: the count first (-1 before the first reset), then four words 1.2 never reads (3, 0xf0, 0xffff, 0xffff) */
typedef struct AnimFolderTable {
    int32_t count;          /* +0x0 */
    uint32_t at004, at008, at00c, at010;
} AnimFolderTable;

typedef char AnimFolderEntry_Size[sizeof(AnimFolderEntry) == 8 ? 1 : -1];
typedef char AnimFolderTable_Size[sizeof(AnimFolderTable) == 0x14 ? 1 : -1];

#define AFOLDER_AT(i) (&g_folderEntries[(i)])
/* the entries in use */
#define AFOLDER_COUNT (g_folderTable.count)

extern AnimFolderEntry g_folderEntries[96];  /* (was 0x109b95c0) */
extern AnimFolderTable g_folderTable;  /* data/animfolder.h (was 0x1013b360) */
#endif
