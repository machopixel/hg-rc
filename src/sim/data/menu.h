/* the mission end, respawn and key request words, the screenshot GIF writer's state, named. */
#ifndef HG_SIM_DATA_MENU_H
#define HG_SIM_DATA_MENU_H


#include <stdint.h>

extern uint32_t g_objectiveEnd;  /* (was 0x1015ebf8) */
extern uint32_t g_animPlayerCount;  /* (was 0x1015f1c8) */
extern uint32_t g_endQuitTick;  /* (was 0x1015f1d0) */
extern uint32_t g_endFadeTick;  /* (was 0x1015f1d4) */
extern uint32_t g_keyFlag58;  /* (was 0x1015f1d8) */
extern uint32_t g_keyFlag28;  /* (was 0x1015f1e0) */
extern uint32_t g_endStarted;  /* (was 0x1015f1e4) */
extern uint32_t g_monoPresent;  /* (was 0x1015f1e8) */
extern uint32_t g_keyB0Allowed;  /* (was 0x1015f1ec) */
extern int32_t g_chatLineLength;  /* (was 0x1015f1f4) */
extern uint32_t g_codeTableLoaded;  /* (was 0x1015f1f8) */
extern uint32_t g_gameOver;  /* (was 0x1015f1fc) */
extern uint32_t g_respawnPending;  /* (was 0x1015f200) */
extern uint32_t g_screenshotRequest;  /* (was 0x1015f204) */
extern uint32_t g_respawnState;  /* (was 0x1015f208) */

/* the GIF writer's block of packed codes and the menu item widths */
extern int32_t g_menuItemWidths[2];  /* (was 0x10149950) */

#endif
