/* The debug text screen's texts. */
#include "mono.h"
const uint8_t g_monoSpinnerGlyphs[4] = { 0x1e, 0x11, 0x1f, 0x10 };
uint32_t g_debugUnitMode = 0;
uint16_t g_orderLogCount = 0;
uint32_t g_debugExtraShotCheck = 0;
uint32_t g_monoEnabled = 0;
char g_monoBackgroundA[8] = "MSGBKGD";
char g_monoBackgroundB[8] = "MSGBKGD";
char g_monoBackgroundC[8] = "MSGBKGD";
char g_monoSpaces[0x51] = {0};
