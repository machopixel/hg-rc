/* The game configuration record (g_gameConfig, 0x17 bytes from HGNETCFG / the difficulty file, Settings_Load). Packed:
   its dwords are at odd offsets. atNNN: meaning not clear yet. */
#ifndef HG_SIM_DATA_GAMECONFIG_H
#define HG_SIM_DATA_GAMECONFIG_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#pragma pack(push, 1)
typedef struct GameConfig {
    uint8_t at000;              /* +0x0: toggled by a cheat code */
    uint8_t at001;              /* +0x1: toggled by a cheat code; cleared by the menus and in network games */
    uint8_t splashDamage;       /* +0x2 */
    uint8_t collisionDamage;    /* +0x3 */
    uint8_t heatTracking;       /* +0x4 */
    uint8_t damageLevel;        /* +0x5: Gear_ScaleDamage's factor 12 / 6 / 1; 2 in network games */
    uint8_t at006[2];
    uint8_t regenerate;         /* +0x8: the end screen offers a respawn */
    uint8_t at009;              /* +0x9 */
    uint8_t teams;              /* +0xa: a team game: units are told apart by side, and respawns use up the side's lives */
    uint32_t skyPhase;          /* +0xb: network games: overrides the world's sky phase */
    int32_t gravity;            /* +0xf: network games, non-zero: overrides the planet's gravity */
    uint32_t temperature;       /* +0x13: network games, non-zero: overrides the planet's temperature */
} GameConfig;
#pragma pack(pop)

typedef char GameConfig_skyPhase_At[offsetof(GameConfig, skyPhase) == 0xb ? 1 : -1];
typedef char GameConfig_Size[sizeof(GameConfig) == 0x17 ? 1 : -1];

#define GAMECFG ((GameConfig *)(void *)g_gameConfig)

#endif
