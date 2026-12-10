#ifndef HG_SIM_FILES_TAR_READ_H
#define HG_SIM_FILES_TAR_READ_H
#include <stdint.h>
#include "../ai/ai_entry.h"
#include "../libm/hg_math.h"

/*
 * Reads the numbers of a tar header (fields at the standard offsets, 0x100c6b30(width, text) each): mode (+0x64)
 * to out[8], mtime (+0x88) to out[0x24], size (+0x7c) to out[0x1c]. When the magic at +0x101 is "ustar  " (the
 * string at 0x10151ce8) sets *gnu = 1; otherwise *gnu = 0 and reads uid (+0x6c) to out[0x10] and gid (+0x74) to
 * out[0x14]. out[0] = 0 in both cases.
 */
void __cdecl Tar_ReadHeader(const char *header, void *out, uint32_t *gnu);

#endif
