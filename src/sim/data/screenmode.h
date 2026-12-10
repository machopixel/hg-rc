/* The screen mode record (Screen_AllocMode, 0x18 bytes zeroed; g_screen.modeRecord): the
   mode's width and height, then four words it sets and nothing in the port reads by name (1, 0x100 - the palette
   size -, 1, 0). Screen_NearestMode and Camera_SetAspect take it as an int32_t array. */
#ifndef HG_SIM_DATA_SCREENMODE_H
#define HG_SIM_DATA_SCREENMODE_H

#include <stdint.h>
#include "../util/access.h"

typedef struct ScreenMode {
    uint32_t width;         /* +0x0 */
    uint32_t height;        /* +0x4 */
    uint32_t at08;          /* +0x8: 1 */
    uint32_t colours;       /* +0xc: 0x100 */
    uint32_t at10;          /* +0x10: 1 */
    uint32_t at14;          /* +0x14: 0 */
} ScreenMode;

typedef char ScreenMode_Size[sizeof(ScreenMode) == 0x18 ? 1 : -1];


#endif
