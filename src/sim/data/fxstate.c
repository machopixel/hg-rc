/* State of the effect code (fxstate.h): starting values as in 1.2's data; members not named start at zero. */
#include "fxstate.h"

EffectView g_effectView = {
    .cameraSlot = 0xffffffffu,
};
Emitters g_emitters = {
    .state = 0x1,
};
DebrisTable g_debrisTable;
