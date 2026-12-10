/* The view and plugin state: the navigation answer, the debug log, the object filters and lists, the banner, the
   plugin library; the 3D sound parameters; the match statistics (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_VIEW9_H
#define HG_SIM_DATA_VIEW9_H

#include "worldstate.h"
#include "gamewindow.h"
#include "navanswer.h"
#include "sound3d.h"

#include <stdint.h>

extern NavAnswer g_navAnswer;  /* the selected navigation point, relative (data/navanswer.h) (was 0x1015e4c0) */
extern int32_t g_navMode;  /* (was 0x1015e4f8) */
extern char g_nameFilter[16];  /* the object name filter (was 0x1015e508) */
#include "../view/screen_types.h"
extern ScreenRect g_viewRect;  /* the view rectangle (the display rectangle, 0, 0, width - 1, height - 1) (was 0x1015e518) */
extern uint32_t g_drawCells;  /* (was 0x1015e52c) */
extern void * g_bannerBlock;  /* (was 0x1015e534) */
extern uint32_t g_animLoaded;  /* (was 0x1015e538) */
extern uint32_t g_pickOn;  /* (was 0x1015e540) */
extern void * g_farList;  /* the far pass's object list (was 0x1015e544) */
extern void * g_nearList;  /* the near pass's object list (was 0x1015e548) */
extern uint32_t g_monoObjectCount;  /* (was 0x1015e54c) */
extern uint32_t g_namesOnly;  /* (was 0x1015e550) */
extern void * g_labelFont;  /* the font for the objects' names (was 0x1015e554) */
extern Listener3d g_sound3dListener;  /* the 3D listener's parameters (data/sound3d.h) (was 0x109e36e0) */
extern Buffer3d g_sound3dBuffer;  /* a 3D buffer's parameters (data/sound3d.h) (was 0x109e3720) */
struct SlotImage;
extern uint32_t g_keyTextOnce;  /* the key text is built once (was 0x101653c8) */

#endif
