/* An animation's key frames: a count, then that many packed 0x39-byte keys (an animation record's +0x31c;
   Table_FindKeyMod / Table_NextFree, Anim_Step's events). Packed: the fields sit at odd offsets. Layout checked below.
   */
#ifndef HG_SIM_DATA_ANIMKEY_H
#define HG_SIM_DATA_ANIMKEY_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct AnimKey {
    int32_t time;               /* +0x0: the frame number (keys are in rising order) */
    char sound[9];              /* +0x4: the sound to play, zero-ended (empty: none) */
    uint32_t foot;              /* +0xd: the foot event (0 / 1: a free key for Table_NextFree) */
    uint32_t grenade;           /* +0x11: 1 throws */
    uint32_t loop;              /* +0x15 */
    uint32_t from[4];           /* +0x19 */
    uint32_t to[4];             /* +0x29 */
} AnimKey;
#pragma pack(pop)
typedef char AnimKey_foot_At[offsetof(AnimKey, foot) == 0xd ? 1 : -1];
typedef char AnimKey_to_At[offsetof(AnimKey, to) == 0x29 ? 1 : -1];
typedef char AnimKey_Size[sizeof(AnimKey) == 0x39 ? 1 : -1];

/* the count of the key table at tab, and its key i */
#define ANIM_KEY_COUNT(tab) (*(const int32_t *)(const void *)(tab))
#define ANIM_KEY_AT(tab, i) ((AnimKey *)(void *)((uint8_t *)(uintptr_t)(tab) + 4) + (i))

#endif
