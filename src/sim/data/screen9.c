/* The screen: its mode, sizes, the line and drawing surfaces, the display rectangle, the HUD font (were HGSIM.DLL
   .data). */
#include "screen9.h"
HudFont g_hudFont = {.image = 0x0, .style = {0}};
Screen g_screen = {.modeRecord = 0x0, .height = 0x0, .refresh = 0x0, .lineSurface = 0x0, .lineWidth1 = 0x0, .lineHeight1 = 0x0, .lineLeft = 0x0, .lineTop = 0x0, .lineRight = 0x0, .lineBottom = 0x0, .lastY = 0x0, .pixelCount = 0x0, .width = 0x0, .pane = {0}, .lastX = 0x0, .centreX = 0, .centreY = 0, .rect = {0}, .order = {0}};
