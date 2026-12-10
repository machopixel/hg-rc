#ifndef HG_SIM_FILES_TAR_SEEK_H
#define HG_SIM_FILES_TAR_SEEK_H
#include <stdint.h>
#include "../ai/ai_aim_2.h"

struct TarArchive;
/*
 * Seeks in a file (fseek through Sim_100feb20, origin 0): obj[0] is the file, the record idx (12 bytes each, from
 * obj + 4) holds the offset at +4 and a value at +8. Returns that value, or -1 for idx -1 or when the seek fails.
 */
int __cdecl Tar_SeekEntry(struct TarArchive *obj, int idx);

#endif
