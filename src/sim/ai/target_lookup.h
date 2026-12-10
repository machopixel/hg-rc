#ifndef HG_SIM_AI_TARGET_LOOKUP_H
#define HG_SIM_AI_TARGET_LOOKUP_H
#include <stdint.h>
#include "../menu/screen_find.h"

/*
 * id[0] is a record index and id[1] selects the table: 1 = 0x109a8640 (0x54-byte
 * records), 2 = the record pointers at 0x109e8b40, 4 = 0x109e9ba0 (0x50-byte
 * records). Returns 1 when the signed 16-bit word at record +0x24 (table 2: +0x1c,
 * table 4: +0) has bit 0x20 set and bit n (shift taken modulo 32) of the signed
 * 16-bit word at +0x26 (table 2: +0x1e, table 4: +6) is set; otherwise 0.
 */
int __cdecl Target_Lookup(const uint8_t *id, int n);

#endif
