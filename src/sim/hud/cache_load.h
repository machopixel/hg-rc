/*
 * Functions of 0x100b45b4..0x100bcd61 (the debug unit boxes, the language text file, the resource cache and its hash
 * tables, the packed resource file).
 */
#ifndef HG_SIM_UNSORTED_100B_W8Y_H
#define HG_SIM_UNSORTED_100B_W8Y_H

#include <stdint.h>
#include "../crt/crt_f.h"
#include "../crt/crt_c.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * (key: word +0, name +2; ext, the 4-character file extension, 2, &size, 0); loads a resource and returns its data (0
 * when there is none), sets the key word.
 */
/*
 * Sets up entry i of the table 0x101a2100 again; returns the index of the entry it ended at, or -1.
 */
/* fseek(stream, offset, origin), fread(buffer, size, count, stream). */
#define W8Y_CALL_100fef30 ((void *(__cdecl *)(uint32_t))Heap_Malloc) /* malloc on [0x1017b8f8] */

/*
 * Loads the resource name.ext (both upper-cased): the heap [0x1017b914] chosen from ext (WTB [0x1017b904], XEL, WAV,
 * 3DI, MLT / TLT / GDF / BWD / SDF), the cached block when there is one (Cache_Find); otherwise the file
 * "name.ext<language letter>" (0x100b9dde, kept in [0x1017d5f8]), else "name.ext", else the pack (Pack_Find) while
 * [0x1017d5fc] is set, else the search path (Cache_OpenLoose). A file is read whole into a block of that heap (assert
 * at syscache.c lines 0x442 / 0x46c / 0x4bb when it cannot be had) and closed; the block is filed with Cache_Add. The
 * size goes to *outSize when given; [0x1017b914] is cleared. Returns the block or 0. ext must be at most 6 characters
 * (the original formats ext and the letter into 8 bytes of its stack).
 */
/* When set, called at the start of every Cache_Load file load (the loading animation's tick). */
extern void(__cdecl *g_w8yLoadPoll)(void);
/*
 * When set, Cache_Load first tries 1.2's "Patch\name.ext<letter>" and "Patch\name.ext" (1.2 0x100a2bc9), before the
 * 1.0 files. Set by Sim_Begin, src/launcher/simrun.c.
 */
extern int g_w8yPatch;

#endif
