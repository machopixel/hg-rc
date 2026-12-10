#ifndef HG_SIM_FILES_LANG_KEY_H
#define HG_SIM_FILES_LANG_KEY_H
#include <stdint.h>
#include "../hud/ai_choose.h"

/*
 * 0x1010d180 on both arguments; table = Array_BinarySearch(dword 0x1017d604, name, 0x100b971d); searches the chain
 * (key[0] ^ key[1]) % table[0] (signed) of the bucket array table+0x10, linked through +0x1c, for an entry whose
 * first 8 bytes equal key. Found: its dword +8 is decremented and 1 is returned; else 0.
 */
int __cdecl Name_Release(const uint32_t *key, const char *name);

#endif
