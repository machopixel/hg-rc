/* State of the gear code that only src/sim/gear uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. The WTB reader's state is in wtb.h (g_wtb), the
   model pair table in scene.h (g_modelPairs). */
#ifndef HG_SIM_DATA_GEARSTATE_H
#define HG_SIM_DATA_GEARSTATE_H

#include <stdint.h>

/* The animation on the loading screen (Anim_StartLoading, Anim_LoadingTick). */
typedef struct LoadingAnim {
    uint32_t frameY;            /* where the frame is drawn (1.2 0x1014bd68) */
    uint32_t frameX;
    uint32_t timer;             /* (1.2 0x1014bd9c) */
    uint32_t frame;             /* the frame shown (1.2 0x1014bdb4) */
    uint32_t timerPeriod;       /* (1.2 0x101632e8) */
} LoadingAnim;

/* What the player's gear keeps from frame to frame (Gear_FrameUpdate and its helpers). */
typedef struct PlayerFrame {
    uint32_t viewOn;            /* (1.2 0x10148e00) */
    float steerHeading;         /* the player's heading (1.2 0x10148e24) */
    uint32_t unitReady;         /* the player unit was set up (1.2 0x10148e30) */
    uint32_t radarStarted;      /* the radar sweep was started (1.2 0x10148e3c) */
    uint32_t alarmTime;         /* (1.2 0x10148e48) */
} PlayerFrame;

extern LoadingAnim g_loadingAnim;
extern PlayerFrame g_playerFrame;

#endif
