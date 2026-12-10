/* A scrambled file (File_OpenRead): the open
   stream, the position the scrambling is keyed on, and the open mode (1 write, 2 append, 3 update). Pack_Open seeks
   it, Pack_Read and FileRec_WriteScrambled move the position. */
#ifndef HG_SIM_DATA_FILEREC_H
#define HG_SIM_DATA_FILEREC_H

#include <stdint.h>
#include "../util/access.h"

struct CrtStream;

typedef struct FileRec {
    struct CrtStream *stream;   /* the open stream */
    uint32_t pos;               /* the position the scrambling is keyed on */
    uint32_t mode;              /* 0 read (File_OpenRead); 1.2's other modes: 1 write, 2 append, 3 update */
} FileRec;

#endif
