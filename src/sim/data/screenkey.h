/* A screen key node (Screen_AddKey, 0x18 bytes, zeroed; g_screenKeys.listHead / g_screenKeys.listTail): a
   key (the g_timerObjects index of its panel, 1..0xd), whether its panel is open and whether it should be
   (Screen_UpdateAll opens or closes it to match), the open panel (a TextPanel; Panel_Open sets it, Panel_Close
   clears it) and the next node. */
#ifndef HG_SIM_DATA_SCREENKEY_H
#define HG_SIM_DATA_SCREENKEY_H

#include <stdint.h>
#include "../util/access.h"

struct TextPanel;
typedef struct ScreenKey {
    int32_t key;            /* +0x0 */
    int32_t state;          /* +0x4: 1 open */
    int32_t wanted;         /* +0x8: 1 open, 0 closed */
    struct TextPanel *panel; /* +0xc: its panel, 0 closed */
    uint32_t unused10;      /* +0x10 */
    struct ScreenKey *next; /* +0x14 */
} ScreenKey;



#endif
