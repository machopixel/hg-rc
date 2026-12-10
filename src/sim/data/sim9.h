/* The simulation's clocks, counters and running effects: the event lock, the blast, the key node lists, the hash
   table, the frame and real time, the CD title (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_SIM9_H
#define HG_SIM_DATA_SIM9_H

#include "corestate.h"
#include "menustate.h"
#include "filestate.h"
#include "weaponstate.h"
#include "fxstate.h"
#include "hudstate.h"
#include "../util/access.h"

#include <stdint.h>

extern uint32_t g_eventLockUntil;  /* the event lock ends once the time is past it (was 0x1015dbc8) */
extern uint32_t g_cmdlineP;  /* command line letter P (was 0x1015dc24) */
extern uint32_t g_nameLookupOn;  /* (was 0x1015dc28) */
extern int32_t g_unitCount;  /* units (gears) made so far (was 0x1015dc64) */
extern int32_t g_slotTableCount;  /* the 0x50-byte slot table's entries (was 0x1015dc68) */
extern uint32_t g_simTime;  /* the game time (was 0x1015dc78) */
extern uint32_t g_realTime;  /* the real time (ticks) (was 0x1015dc7c) */
extern uint32_t g_frameTime;  /* the time step of this frame (was 0x1015dc80) */
extern uint32_t g_timerMode;  /* 0 reads the time from the timer (was 0x1015dc84) */
extern uint32_t g_timerFast;  /* the step times 8 (was 0x1015dc8c) */
extern int32_t g_timerWaitMs;  /* the least step (was 0x1015dc94) */
extern uint32_t g_timersReady;  /* (was 0x1015dca0) */
extern char g_cdTitle[12];  /* the CD's title (8 letters; the track number from +5) (was 0x1015dcb0) */

#endif
