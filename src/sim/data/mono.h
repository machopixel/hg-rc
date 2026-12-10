/* The debug text screen's texts, named. */
#ifndef HG_SIM_DATA_MONO_H
#define HG_SIM_DATA_MONO_H

#include "debugstate.h"
#include "viewstate.h"

#include <stdint.h>

extern char g_monoBackgroundA[8];  /* "MSGBKGD" (was 0x1012dce8) */
extern char g_monoBackgroundB[8];  /* "MSGBKGD" (was 0x1012de04) */
extern char g_monoBackgroundC[8];  /* "MSGBKGD" (was 0x1012de60) */

/* the debug text screen's state: cursor rows, spinner, page and list window, debug modes */
extern uint32_t g_debugUnitMode;  /* (was 0x1015d100) */
extern uint32_t g_debugExtraShotCheck;  /* (was 0x1015d114) */
extern uint32_t g_monoEnabled;  /* (was 0x10a3ade8) */

/* where the three mono readouts are drawn on the game screen (x, y; View_ScalePoint scales them in place) */
/* the four spinner glyphs (was 0x1012dca0) */
extern const uint8_t g_monoSpinnerGlyphs[4];
/* a line of 80 spaces and its zero (Mono_Enable fills it; the original's zero lands on the next datum, which only the
   original's own code uses) (was 0x10a3ae20) */
extern char g_monoSpaces[0x51];
/* the times the AI table logged an order (10 at most) (was 0x1015d10c, a 16-bit count) */
extern uint16_t g_orderLogCount;

#endif
