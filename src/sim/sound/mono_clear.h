/*
 * Original 0x10007a8e..0x1000fee8. The first group is the debug output on the text screen at 0xB0000 (see
 * debug/mono_clear.h): a spinner in the top right corner, a status line on row 0 and a scrolling log in rows 3..23,
 * all guarded by the dword 0x10a3ade8. The second group works on a table of named records.
 */
#ifndef HG_SIM_UNSORTED_1000_W2E_H
#define HG_SIM_UNSORTED_1000_W2E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The table of 0x14-byte entries from 0x10a39200 (dword use count at +0, name at +4;
 * count of names in [0x10a38de0]). Returns the index of the entry holding the name, whose
 * count is incremented, or else stores the name in the first entry with count 0
 * (count 1) and returns that index. An empty name and a full table give SOUND_NONE (data/soundnames.h; not in 1.2).
 */
int __cdecl Sound_NameIndex(const char *name);
/* With the block at [0x1015d0a4] set: finds the entry of that name (Sound_NameIndex) and sets the first of 16 non-zero states (+0x54) whose id (+0x2d4) is that index to 3. */
void __cdecl Sound_StopByName(const char *name);

#endif
