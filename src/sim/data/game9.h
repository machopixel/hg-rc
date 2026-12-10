/* The game's global state: quit flags, the own player, the heaps, the game window, the screen mode, the game's
   modes and the replay buffer (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_GAME9_H
#define HG_SIM_DATA_GAME9_H

#include "gamewindow.h"

#include <stdint.h>

struct HgWinHeap;     /* a heap (crt/hg_winheap.h) */

extern uint32_t g_quitRequested;  /* set when the game should end (was 0x1017b8b8) */
extern uint32_t g_quitCount;  /* closes and quit requests counted (window close adds 2) (was 0x1017b8bc) */
struct TimerNode;
extern struct TimerNode * g_worldTimer;  /* the world loader's timer handle (Timer_Add) (was 0x1017b8c0) */
extern uint8_t * g_gameConfig;  /* the game configuration record (was 0x1017b8c4) */
extern uint32_t g_playerSelf;  /* the own player's index (was 0x1017b8c8) */
extern uint32_t g_simDeadline;  /* SimMain's timer deadline (the tick count + 0xb5) (was 0x1017b8cc) */
extern uint32_t g_cmdlineR;  /* command line letter R (was 0x1017b8d4) */
/* 0x45554 (was 0x1017b8f0): the game window, kept by the platform now (Plat_GameWindow) */
extern uint32_t g_instance;  /* the program instance (was 0x1017b8f4) */
extern struct HgWinHeap *g_heapCurrent;  /* the heap allocations go to (was 0x1017b8f8) */
extern struct HgWinHeap *g_heapSmall;  /* a heap of 0xaa000 bytes (was 0x1017b8fc) */
extern struct HgWinHeap *g_heapDefault;  /* the heap g_heapCurrent goes back to (was 0x1017b900) */
extern struct HgWinHeap *g_heapMediumA;  /* a heap of 0x177000 bytes (was 0x1017b904) */
extern struct HgWinHeap *g_heapMediumB;  /* a heap of 0x177000 bytes (was 0x1017b908) */
extern struct HgWinHeap *g_heapLarge;  /* a heap of 0x36b000 bytes (was 0x1017b90c) */
extern struct HgWinHeap *g_heapModels;  /* the heap model records go to when set (was 0x1017b910) */
extern struct HgWinHeap *g_heapUnpack;  /* the heap unpacked data goes to when set (was 0x1017b914) */
extern uint32_t g_simRunning;  /* a mission is running (not the shell) (was 0x1017b92c) */
extern uint32_t g_debugOverlay;  /* the debug overlay key was pressed (was 0x1017b930) */
extern uint32_t g_clockResume;  /* the clock resumes on activation (was 0x1017b934) */
extern uint32_t g_linesAccelerated;  /* lines drawn by the renderer (was 0x1017b948) */
extern uint32_t g_netSetupFlags;  /* bit 0: the network tables are set up (was 0x1017b94c) */
extern uint32_t g_wtbLogCount;  /* lines written to the WTB log (was 0x1017b950) */
extern uint32_t g_imageSizeCount;  /* adds loaded images' sizes up when set (was 0x1017b954) */
extern void * g_replayBuffer;  /* the replay buffer (Plat_BlockAlloc) (was 0x1017b958) */
extern int32_t g_replayBufferSize;  /* its size (was 0x1017b95c) */

#endif
