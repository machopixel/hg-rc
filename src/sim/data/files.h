/* The data files' modes, the user file's lines and the file name formats, named. */
#ifndef HG_SIM_DATA_FILES_H
#define HG_SIM_DATA_FILES_H



/* The animation records of the "ANFLOBJICID" tables by id (Anim_LoadRecords fills them; was 0x10a1d6c0) */
#include <stdint.h>
#define ANIM_RECORDS 0x320
struct AnimValues;
extern struct AnimValues * g_animRecords[ANIM_RECORDS];

/* The packed-sample decoder's buffer (1.2 0x101248a4; was 0x10152794..0x10152fd4): a byte window (the expansion
   scratch, then the decoded block from +0x400) and 16 delta dwords on the odd address +0x801 (1.2 0x100c7100 writes and
   reads them indexed by 4). The decoder and its helpers are deleted (dead in 1.0 and 1.2), so nothing in
   the port uses it. */
#pragma pack(push, 1)
typedef struct DecodeBuffer {
    uint8_t window[0x801];
    uint32_t delta[16];
} DecodeBuffer;
#pragma pack(pop)
typedef char DecodeBuffer_Size[sizeof(DecodeBuffer) == 0x841 ? 1 : -1];

#endif
