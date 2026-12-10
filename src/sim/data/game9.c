/* The game's global state: quit flags, the own player, the heaps, the game window, the screen mode, the game's
   modes and the replay buffer (were HGSIM.DLL .data). */
#include "game9.h"
uint32_t g_quitRequested = 0;
uint32_t g_quitCount = 0;
struct TimerNode * g_worldTimer = {0};
uint8_t * g_gameConfig = 0;
uint32_t g_playerSelf = 0;
uint32_t g_simDeadline = 0;
uint32_t g_cmdlineR = 0;
uint32_t g_instance = 0;
struct HgWinHeap *g_heapCurrent = 0;
struct HgWinHeap *g_heapSmall = 0;
struct HgWinHeap *g_heapDefault = 0;
struct HgWinHeap *g_heapMediumA = 0;
struct HgWinHeap *g_heapMediumB = 0;
struct HgWinHeap *g_heapLarge = 0;
struct HgWinHeap *g_heapModels = 0;
struct HgWinHeap *g_heapUnpack = 0;
uint32_t g_simRunning = 0;
uint32_t g_debugOverlay = 0;
uint32_t g_clockResume = 0;
uint32_t g_linesAccelerated = 0;
uint32_t g_netSetupFlags = 0;
uint32_t g_wtbLogCount = 0;
uint32_t g_imageSizeCount = 0;
void * g_replayBuffer = {0};
int32_t g_replayBufferSize = 0;
