/* State of the menu and screen code that only src/sim/menu uses: were single globals of 1.2's data (1.2 addresses
   in the comments). Put back to their starting values by Data_ResetAll. */
#ifndef HG_SIM_DATA_MENUSTATE_H
#define HG_SIM_DATA_MENUSTATE_H

#include <stdint.h>

/* The screen's key nodes and the last key (Screen_AddKey, Screen_FindKey, Screen_UpdateAll, the Menu_ key code). */
struct ScreenKey;
typedef struct ScreenKeys {
    int32_t nodesFrozen;        /* when set, key marks leave the nodes alone (1.2 0x1078d0bc) */
    struct ScreenKey *listTail; /* the key node list's last node */
    struct ScreenKey *listHead; /* the key node list */
    int32_t last;               /* the last key code (1.2 0x1078d0c8) */
} ScreenKeys;

/* Screen_ShowNoisy's state. */
typedef struct NoisyScreen {
    int32_t offset;             /* (1.2 0x1014a54c) */
    uint32_t forced;
} NoisyScreen;

extern ScreenKeys g_screenKeys;
extern NoisyScreen g_noisyScreen;

#endif
