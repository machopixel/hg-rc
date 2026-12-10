#ifndef HG_SIM_FILES_ARCHIVE_ITEM_2_H
#define HG_SIM_FILES_ARCHIVE_ITEM_2_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../render/archive_item.h"

/*
 * Item `sub` (16 bits) of an archive: below 0xf000 -1 (1.2 read the archive there; deleted as dead code); else item sub - 0xf000 of
 * the record 0x1017d158 (Tar_SeekEntry size, Tar_Read read, Tar_AfterRead): -1 when there is no such item or the
 * read is short, else 0.
 */
int __cdecl Archive_Read(int index, const char *key, uint32_t sub, void *buffer);

#endif
