#ifndef HG_SIM_WORLD_OBJ_BYTE_H
#define HG_SIM_WORLD_OBJ_BYTE_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/ai_pick.h"

/*
 * Byte count: 0xb4 (+0xa4 when obj[0x28] is set), then for every block of the list at obj[0x2c] (next at +0xc):
 * 0x18 + 0x58 per entry (word count at +4) + 0x28 + the word at +2 of every 0x28-byte record (word count at +6,
 * records at the block + the dword at +8); plus 0x1002ff6e(obj).
 */
uint32_t __cdecl Obj_ByteSize(MdlPtr obj);

#endif
