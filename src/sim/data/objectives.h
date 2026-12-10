/* The game's objectives data, named (were HGSIM.DLL data addresses). */
#ifndef HG_SIM_DATA_OBJECTIVES_H
#define HG_SIM_DATA_OBJECTIVES_H


#include <stdint.h>

/* the objectives' clock: the game time [0x1015dc78] / 181, set every frame (was 0x1037305c) */
extern int32_t g_objectiveTime;

#endif
