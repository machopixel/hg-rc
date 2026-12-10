/* An animation player (0x1c bytes, AnimPlayer_Add; g_animPlayers holds up to 7): a shape strip played on a
   pane by AnimPlayer_Play. Layout checked below. */
#ifndef HG_SIM_DATA_ANIMPLAYER_H
#define HG_SIM_DATA_ANIMPLAYER_H

#include <stddef.h>
#include <stdint.h>

typedef struct AnimPlayer {
    uint32_t state;             /* +0x0: 0 new, 2 playing, 3 held on the last frame, 1 done */
    int32_t frameCount;         /* +0x4: the strip's shapes (Gfx_ShapeCount) */
    int32_t frameTime;          /* +0x8: time per frame */
    uint32_t start;             /* +0xc: g_simTime of the first frame, 0 not started */
    uint32_t flags;             /* +0x10: 1 play once, 2 hold the last frame, 8 release when done */
    uint32_t item;              /* +0x14: the strip's resource number (plus g_language) */
    void *shape;                /* +0x18: the loaded strip (Cache_UseItem), 0 not loaded */
} AnimPlayer;
#if UINTPTR_MAX == 0xffffffffu
typedef char AnimPlayer_Size[sizeof(AnimPlayer) == 0x1c ? 1 : -1];
#endif

#endif
