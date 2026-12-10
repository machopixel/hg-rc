/* The HUD: its 30 panels and their flags, the panels' values and the saved ones, the radar box, the map state, the
   replay restore words, the view mode and driver names (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_HUD9_H
#define HG_SIM_DATA_HUD9_H

#include "pointlight.h"
#include "renderown.h"
#include "hudstate.h"

#include <stdint.h>

struct HudObject;
extern struct HudObject * g_hudPanels[30];  /* the 30 panels (HeapAlloc 0x148, HudObj_Init) (was 0x109e88e0) */
extern uint32_t g_driverNameFlags;  /* bit 0: two driver names (was 0x109e89e0) */
extern char g_driverName[12];  /* (was 0x109e89e4) */
extern char g_driverName2[14];  /* (was 0x109e89f0) */
extern char g_netConnectText[256];  /* the text after "=" on the command line (was 0x109e89fe) */
extern uint32_t g_restoreA;  /* restored to [0x101355b8] (was 0x1096fbec) */
extern uint32_t g_hudPanelValues[7];  /* the seven objects' values (Hud_RestorePanels order) (was 0x1096fc00) */
extern uint32_t g_restoreHudMap;  /* restored to g_hudMapToggle (was 0x1096fc1c) */
extern int32_t g_restoreModeRequest;  /* restored to g_modeRequest (was 0x1096fc20) */
extern uint32_t g_hudPanelSaved[7];  /* the values saved to the file (was 0x1096fc40) */
extern uint32_t g_hudMap;  /* the map shown: 0 / 1 / 2 (was 0x10144fa0) */
extern uint32_t g_hudObjectsA;  /* (was 0x10144fa4) */
extern uint32_t g_hudObjectsB;  /* (was 0x10144fa8) */
extern uint32_t g_hudMapToggle;  /* (was 0x10144fac) */
extern const char * g_statusText;  /* the status line's text (was 0x109b98c0) */
extern PointLight g_linkNodes[256];  /* 0x4c-byte entries, a doubly linked list (was 0x109b16e0) */

#endif
