#ifndef HG_SIM_FILES_TAR_OPEN_H
#define HG_SIM_FILES_TAR_OPEN_H
#include <stdint.h>
#include "../ai/ai_state.h"
#include "../libm/hg_math.h"

/*
 * New record of 0x4bc bytes (Heap_Malloc; 0 when that fails) with the stream fopen(name, "rb") (0 is returned
 * when that fails, the record is not freed), +0x4b4 = 0, then 0x100c6cf5(record).
 */
struct TarArchive *__cdecl Tar_Open(const char *name);

struct TarArchive;
/* fread(buffer, 1, n, record's stream): n when all came, else -1. */
int __cdecl Tar_Read(struct TarArchive *rec, void *buffer, uint32_t n);

#endif
