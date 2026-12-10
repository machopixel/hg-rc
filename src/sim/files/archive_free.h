#ifndef HG_SIM_FILES_ARCHIVE_FREE_H
#define HG_SIM_FILES_ARCHIVE_FREE_H
#include <stdint.h>
#include "../data/filerec.h"
#include "../libm/hg_math.h"
#include "../world/node_turn.h"

/* Opens a file "rb" (Crt_FOpen) behind a FileRec {stream, 0, 0} from Heap_Malloc; 0 on failure. */
FileRec *__cdecl File_OpenRead(const char *name);

#endif
