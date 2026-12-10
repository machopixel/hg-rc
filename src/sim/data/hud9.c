/* The HUD: its 30 panels and their flags, the panels' values and the saved ones, the radar box, the map state, the
   replay restore words, the view mode and driver names (were HGSIM.DLL .data). */
#include "hud9.h"
uint32_t g_hudMap = 0x1;
uint32_t g_hudObjectsA = 0x1;
uint32_t g_hudObjectsB = 0x1;
uint32_t g_hudMapToggle = 0x1;
uint32_t g_restoreA = 0;
uint32_t g_hudPanelValues[7] = {0};
uint32_t g_restoreHudMap = 0;
int32_t g_restoreModeRequest = 0;
uint32_t g_hudPanelSaved[7] = {0};
const char * g_statusText = {0};
struct HudObject * g_hudPanels[30] = {0};
uint32_t g_driverNameFlags = 0;
char g_driverName[12] = {0};
char g_driverName2[14] = {0};
char g_netConnectText[256] = {0};
PointLight g_linkNodes[256] = {0};
