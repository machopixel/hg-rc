#ifndef HG_SIM_FILES_RES_STREAM_H
#define HG_SIM_FILES_RES_STREAM_H
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_bounds.h"

struct ResStream;
/*
 * Steps the stream obj to its next block: the block obj[0x1b] is 0xc bytes long when its first dword is [0x101349e8],
 * else its second dword says the length. When the next block lies before obj[0x17] + obj[0xf] it becomes obj[0x1b]
 * and is returned if its length (+4) is from 8 to obj[0x13]; otherwise error 0x2c is reported with 0x100bc280
 * (text 0x10134fd8, obj + 6, the word obj[4]). Returns 0 except in the first case.
 */
void *__cdecl Res_StreamNextBlock(struct ResStream *obj);

/*
 * When the hash table [0x1015dc30] exists: 0x10027fb8 on every node of its 0x3f1 chains (next at +8), clears
 * 0x109f13e0, 0x109f13f0, 0x109f13f4 and frees the table with HeapFree([0x1017b8f8], 1, table).
 */
void __cdecl Res_FreeAll(void);

#endif
