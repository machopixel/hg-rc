/* The data the game's key handlers use, named (were HGSIM.DLL data addresses). */
#ifndef HG_SIM_DATA_KEYS_H
#define HG_SIM_DATA_KEYS_H

#include <stdint.h>
#include "../view/screen_types.h"

/* Sound names, as stored in the DLL's data (12-byte slots). */
extern const char g_soundAfxhdmsb[12];       /* "AFXHDMSB": key 0x5f (Input_Command) (was 0x1013b790) */
extern const char g_soundAfxhdwps[12];       /* "AFXHDWPS": key 0x53 (Input_Command) (was 0x1013b874) */

/* "cache.log": the file key 0xcc writes the cache list to (Input_Command) (was 0x1013b880) */
extern const char g_cacheLogName[16];

/* Automatic ejection on (key 0x54, option 0x54) (was 0x101452d0, 1 at the start) */
extern int32_t g_autoEject;

/* The debug kill of the player's unit (keys 0x79..0x8a, Debug_OnKey): the weapon / system and the kind, -1 none
   (Gear_FrameUpdate hands both to Damage_PartHit) (were 0x1014b930 / 0x1014b934) */
extern int32_t g_debugKillSystem;
extern int32_t g_debugKillKind;

/* The pane of the full-screen shapes (Pause_DrawShape, Pause_Enter) (was 0x1014b938): its image, then its rectangle
   in 16.16 fractions of the screen until it is fitted, then in pixels (view/screen_types.h); and its "not yet fitted"
   flag (was 0x1014b94c, 1 at the start) */
extern ScreenRect g_shapePane;
extern int32_t g_shapePaneUnfitted;

/* The key number of each extended key's scan code below 0x59 (0 none; Key_SetState) (was 0x10143c00) */
extern const int32_t g_extendedKeys[0x59];

#endif
