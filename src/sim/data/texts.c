/* The game's texts. */
#include "texts.h"

const char *g_txtRespawnTitle;
struct LangTable * g_langTextTable = {0};
AnimDrawRecord g_animDraw = {0};
void * g_animBackground = {0};
void * g_animFrames = {0};
uint32_t g_animFrameCount = 0;
const char * g_animNameBackground = {0};
const char * g_animNameFrames = {0};
struct PtrArray * g_cacheTypes = {0};
char g_errorText[0x800] = {0};
char g_txtMessageLine3[256] = {0};
char g_txtMessageLine1[256] = {0};
char g_txtMessageLine2[256] = {0};
