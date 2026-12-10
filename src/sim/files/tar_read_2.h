#ifndef HG_SIM_FILES_TAR_READ_2_H
#define HG_SIM_FILES_TAR_READ_2_H
#include <stdint.h>
#include "../ai/ai_state_2.h"
#include "../libm/hg_math.h"
#include "crt_f.h"

struct TarArchive;
/* ---- files/tar_read_2.c ---- */
/*
 * Reads the tar headers of the stream [idx+0] (0x200 bytes into [0x10151ce4], Tar_ReadHeader into 0x1017e4d0)
 * and stores up to 100 entries of 12 bytes at idx+4 (name copy, position, size [0x1017e4ec]; count +0x4b4),
 * skipping each file's data rounded up to 0x200.
 */
void __cdecl Tar_ReadIndex(struct TarArchive *idx);

#endif
