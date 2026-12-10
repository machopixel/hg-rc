/* The view presets and the animation players, named (was HGSIM.DLL data 0x10185400 and 0x109b94e0). */
#ifndef HG_SIM_DATA_VIEWS_H
#define HG_SIM_DATA_VIEWS_H

#include "viewstate.h"

#include <stdint.h>

#include "../view/screen_types.h"

/* A view's screen rectangle preset (View_SetRects fills them; the world file's VIEW chunk sets 0..8): a ScreenRect. */

/* 11 presets are filled (View_SetRects); Camera_PushOverride reads the preset a view record names, unchecked. The table runs
   to 27 records, the 0x220 bytes up to the next datum the original names (0x10185620): a preset of 11..26 reads the
   zero records there, as in the original. */
#define VIEW_RECTS 11
#define VIEW_RECT_SLOTS 11
extern ScreenRect g_viewRects[VIEW_RECT_SLOTS];

/* the playing animations' records (AnimPlayer_Add adds one; 7 at most, [0x1015f1c8] in use) (was 0x109b94e0). The
   readers (AnimPlayer_Release, AnimPlayer_Play) take the index from mission data, unchecked; the table runs to
   56 slots, the 0xe0 bytes up to the next datum the original names (0x109b95c0): an index of 7..55 reads a zero slot
   there and the call returns, as in the original. */
#define ANIM_PLAYERS 7
#define ANIM_PLAYER_SLOTS 8
struct AnimPlayer;
extern struct AnimPlayer * g_animPlayers[ANIM_PLAYER_SLOTS];

#endif
