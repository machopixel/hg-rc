#ifndef HG_SIM_FILES_ARCHIVE_FREE_2_H
#define HG_SIM_FILES_ARCHIVE_FREE_2_H
#include <stdint.h>
#include "../data/filerec.h"
#include "../world/node_set_2.h"

/*
 * r = original 0x100fe830(buf, 1, count, dword at f); Data_Unscramble(buf, r, dword at f+4);
 * the dword at f+4 grows by r; returns r.
 */
uint32_t __cdecl Pack_Read(FileRec *f, void *buf, uint32_t count);

#endif
