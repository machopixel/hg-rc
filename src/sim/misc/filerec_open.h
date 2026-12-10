/*
 * The scrambled file records of 0x100ae344..0x100ae68f. A record is three dwords: { FILE *stream; position (the
 * scramble seed of the next byte); mode (1 "wb", 2 "ab", 3 "r+b") }.
 */
#ifndef HG_SIM_UNSORTED_100A_W7P_H
#define HG_SIM_UNSORTED_100A_W7P_H

#include <stdint.h>
#include "../data/filerec.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* fclose(stream); when that answers non-zero returns it (the record stays), else frees the record and returns 0. */
int __cdecl FileRec_Close(FileRec *rec);

#endif
