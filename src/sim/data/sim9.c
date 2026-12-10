/* The simulation's clocks, counters and running effects: the event lock, the blast, the key node lists, the hash
   table, the frame and real time, the CD title (were HGSIM.DLL .data). */
#include "sim9.h"
uint32_t g_cmdlineP = 0;
uint32_t g_nameLookupOn = 0;
int32_t g_unitCount = 0;
int32_t g_slotTableCount = 0;
uint32_t g_simTime = 0;
uint32_t g_realTime = 0;
uint32_t g_frameTime = 0;
uint32_t g_timerMode = 0;
uint32_t g_timerFast = 0;
int32_t g_timerWaitMs = 0;
uint32_t g_timersReady = 0;
uint32_t g_eventLockUntil = 0;
char g_cdTitle[12] = {0};
