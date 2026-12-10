/* The view and plugin state: the navigation answer, the debug log, the object filters and lists, the banner, the
   plugin library; the 3D sound parameters; the match statistics (were HGSIM.DLL .data). */
#include "view9.h"
#include "matchstats.h"
int32_t g_navMode = 0;
ScreenRect g_viewRect = {0};
uint32_t g_drawCells = 0;
void * g_bannerBlock = {0};
uint32_t g_animLoaded = 0;
uint32_t g_pickOn = 0;
void * g_farList = {0};
void * g_nearList = {0};
uint32_t g_monoObjectCount = 0;
uint32_t g_namesOnly = 0;
void * g_labelFont = {0};
uint32_t g_keyTextOnce = 0;
MatchStats g_matchStats = {0};
NavAnswer g_navAnswer = {0};
Listener3d g_sound3dListener = {0};
Buffer3d g_sound3dBuffer = {0};
char g_nameFilter[16] = {0};
