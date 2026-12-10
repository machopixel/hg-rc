#ifndef HG_SIM_FILES_FILE_WRITE_H
#define HG_SIM_FILES_FILE_WRITE_H
#include <stdint.h>
#include "../fx/node_set.h"

/*
 * With w = the low word of c: 0x100a7f8c(a, b, w) when w < 0xf000, else Tar_EntryOffset([0x1017d158], w - 0xf000). (The original also
 * compares the zero-extended w with -1, which never matches.)
 */
int __cdecl Archive_FindItem(int a, const char *b, int c);

#endif
