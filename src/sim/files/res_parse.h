#ifndef HG_SIM_FILES_RES_PARSE_H
#define HG_SIM_FILES_RES_PARSE_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/cache_dump.h"

struct ResStream;
/*
 * rec: word id, then an 8-character name at +2. Copies the name to out+6 (8 bytes, out[0xe] = 0), logs it when
 * [0x1015dc28] is set, sets out dword +0 = 1 and word +4 = id, and looks the name up with 0x100ba7d5(name,
 * [0x1014cefc], 0); when found, out +0xf/+0x13 = record +4/+8 and +0x17/+0x1b = the record, and returns out.
 * Not found: system error 0x2a ("%s ID %d") and 0.
 */
struct ResStream *__cdecl Res_ParseEntry(const uint8_t *rec, struct ResStream *out);

#endif
