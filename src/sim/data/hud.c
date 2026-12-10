/* The HUD's gauge smoothers and the own side. */
#include "hud.h"

typedef char SmootherSize[sizeof(Smoother) == 0x10 ? 1 : -1];

typedef char HudGlitchSize[sizeof(HudGlitch) == 0xf8 ? 1 : -1];
const uint32_t g_hudGlitchPairs[10][2] = {
    { 0x0, 0x53 },
    { 0x1, 0x56 },
    { 0x6, 0x62 },
    { 0x7, 0x68 },
    { 0x8, 0x59 },
    { 0x9, 0x65 },
    { 0xa, 0x6b },
    { 0xb, 0x5c },
    { 0xc, 0x6e },
    { 0xd, 0x5f },
};
uint32_t g_ownSide = 0xffffffffu;
uint32_t g_hudPaletteOn = 0;
uint32_t g_hudAltLabels = 0;
HudShotMark * g_hudShotMarkAt = {0};
uint32_t g_tallyTime = 0;
uint32_t g_tallyTick = 0;
uint32_t g_tallyStep = 0;
uint32_t g_tallyBlinks = 0;
uint32_t g_tallyWhich = 0;
uint32_t g_tallyShown = 0;
uint16_t g_hudPalettes[17][0x100] = {0};
uint16_t g_hudColours[0x100] = {0};
HudGlitch g_hudGlitch = {0};
char g_tallyNone[4] = {0};
char g_tallyText[0x108] = {0};
