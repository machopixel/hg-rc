#ifndef HG_SIM_DEBUG_CHEAT_MATCHES_H
#define HG_SIM_DEBUG_CHEAT_MATCHES_H
#include <stdint.h>
#include "../view/camera_path.h"

/*
 * 1 when the string s, with every character XOR 9, equals the last strlen(s) characters of
 * the string that ends at 0x109b94be (compared from the end backwards), else 0.
 */
int __cdecl Cheat_Matches(const char *s);

/* XORs 0x0a into every character of the (up to) 32 strings whose pointers are at 0x1013b384 and 0x1013b388 in each of 16 records of 12 bytes. */
void __cdecl Cheat_DecodeTexts(void);

#endif
