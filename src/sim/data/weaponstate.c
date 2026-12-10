/* State of the weapon code (weaponstate.h): starting values as in 1.2's data; members not named start at zero. */
#include "weaponstate.h"

MissileView g_missileView = {
    .angle = 0.0f,
};
ShotBlast g_shotBlast = {
    .radius = 0.0f,
};
ShotWatch g_shotWatch = {
    .bigMissile = 0xffffffffu,
    .watched = 0xffffffffu,
};
WeaponFire g_weaponFire = {
    .armed = 0x1,
};
