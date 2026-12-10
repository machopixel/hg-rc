/* The two records of an animated pane pair (Pair_Start; Anim_FrameRect / Anim_FrameRectAlt take pair[0] and pair[1]
   as dwords): the moving state and the setup it moves between. */
#ifndef HG_SIM_DATA_ANIMPAIR_H
#define HG_SIM_DATA_ANIMPAIR_H

#include <stddef.h>
#include <stdint.h>
#include "../view/screen_types.h"

typedef struct AnimPairState {
    uint32_t state;             /* +0x0: 1 moving */
    uint32_t prevState;         /* +0x4: the state at the previous frame (0: start the move now) */
    uint32_t time;              /* +0x8: time into the move */
} AnimPairState;

typedef struct AnimPairSetup {
    int32_t duration;           /* +0x0: the move's length (16.16 divisor of time) */
    ScreenRect *rectA;          /* +0x4: one end */
    ScreenRect *rectB;          /* +0x8: the other end */
    ScreenRect *out;            /* +0xc: the rect written each frame (returned) */
} AnimPairSetup;

/* a pane pair: what a view, a panel or a HUD object holds to animate a rectangle (Pair_Start, Anim_FrameRect) */
typedef struct AnimPair {
    AnimPairState *state;
    AnimPairSetup *setup;
} AnimPair;

#endif
