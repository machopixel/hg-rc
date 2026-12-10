/* State of the weapon code that only src/sim/weapon uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. */
#ifndef HG_SIM_DATA_WEAPONSTATE_H
#define HG_SIM_DATA_WEAPONSTATE_H

#include <stdint.h>

/* The camera key of the watched missile: where it is and how it points, written by the shot steps while a shot is
   watched. Shot_UnwatchMissile hands the whole record to the camera code, which copies it as a camera key
   (Camera_CopyKey), so the members keep 1.2's order (1.2 0x107c1ee8..0x107c1f03). */
typedef struct MissileView {
    uint32_t from[3];           /* the position (floats' bits) */
    float angle;
    uint32_t word20;
    uint32_t word24;
    uint32_t started;
} MissileView;

/* The blast that is growing (Blast_Radius). */
typedef struct ShotBlast {
    float maxRadius;            /* the blast grows up to this radius (1.2 0x107c1ee0) */
    float radius;               /* (1.2 0x107c1f04) */
    float centre[3];
    uint32_t timeLeft;          /* (1.2 0x107c1f1c) */
} ShotBlast;

/* The shot the camera follows (Shot_WatchMissile / Shot_UnwatchMissile); both start as -1, none. */
typedef struct ShotWatch {
    uint32_t bigMissile;        /* (1.2 0x1010ad04) */
    uint32_t watched;
} ShotWatch;

/* Weapon_Handle's switches. */
typedef struct WeaponFire {
    uint32_t armed;             /* starts as 1 (1.2 0x10124518) */
    uint32_t missileFired;      /* (1.2 0x1014d464) */
} WeaponFire;

extern MissileView g_missileView;
extern ShotBlast g_shotBlast;
extern ShotWatch g_shotWatch;
extern WeaponFire g_weaponFire;

#endif
