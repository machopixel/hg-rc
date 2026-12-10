/* The match statistics (g_matchStats, 0x21c bytes in 1.2's layout: the HGCAR record CarCfg_Load writes). 16-bit
   counters, most at odd offsets, so packed. The names come from Stats_WriteKills'
   text formats; atNNN: meaning not clear yet. Kill tables are by unit class (0xb) and team slot (2). */
#ifndef HG_SIM_DATA_MATCHSTATS_H
#define HG_SIM_DATA_MATCHSTATS_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"
#include "view9.h"

#define STATS_CLASSES 0xb

#pragma pack(push, 1)
typedef struct MatchStats {
    uint8_t at000[7];
    uint16_t enemyMechKills;                            /* +0x7 */
    uint16_t neutralMechKills;                          /* +0x9 */
    uint16_t friendlyMechKills;                         /* +0xb */
    uint16_t at00d, at00f, at011;                       /* +0xd: kills by side (Target_Destroyed) */
    uint16_t at013;                                     /* +0x13: the player's shots (Weapon_Fire / Weapon_Launch) */
    uint16_t at015, at017, at019;                       /* +0x15: the player's hits by the hit unit's side 1, 2, 0 */
    uint16_t at01b;                                     /* +0x1b */
    uint8_t at01d;                                      /* +0x1d: 1 / 2 / 4; bit 4 picks the special palette */
    uint16_t at01e;                                     /* +0x1e */
    uint16_t matesEnemyMechs;                           /* +0x20 */
    uint16_t matesNeutralMechs;                         /* +0x22 */
    uint16_t matesFriendlyMechs;                        /* +0x24 */
    uint16_t at026, at028, at02a;                       /* +0x26 */
    uint16_t at02c;                                     /* +0x2c: as +0x13, the second count */
    uint16_t at02e, at030, at032;                       /* +0x2e: as +0x15..0x19, by side 0, 2, 1 */
    uint16_t at034, at036, at038;                       /* +0x34 */
    uint16_t at03a, at03c, at03e, at040, at042, at044;  /* +0x3a: Match_Tally */
    uint16_t enemyOtherKills[STATS_CLASSES];            /* +0x46 */
    uint16_t neutralOtherKills[STATS_CLASSES];          /* +0x5c */
    uint16_t friendlyOtherKills[STATS_CLASSES];         /* +0x72 */
    uint16_t matesEnemyOther[2][STATS_CLASSES];         /* +0x88 */
    uint16_t matesNeutralOther[2][STATS_CLASSES];       /* +0xb4 */
    uint16_t matesFriendlyOther[2][STATS_CLASSES];      /* +0xe0 */
    uint16_t at10c, at10e, at110, at112, at114;         /* +0x10c */
    uint16_t southernKilledBy[7];                       /* +0x116 */
    uint16_t northernKilledBy[7];                       /* +0x124 */
    uint32_t at132;                                     /* +0x132 */
    uint16_t at136, at138;                              /* +0x136 */
    uint32_t at13a, at13e;                              /* +0x13a */
    uint16_t at142[2];                                  /* +0x142: by team slot */
    uint16_t at146[2];                                  /* +0x146: by team slot */
    uint16_t unitCount;                                 /* +0x14a */
    uint8_t at14c[0xc8];                                /* +0x14c: 1.2's kill table (ours is g_w34Kills) */
    HgWord scorer;                                      /* +0x214: the player the "SU" message names, -1 none */
    uint32_t cheated;                                   /* +0x218: set by every cheat code */
} MatchStats;
#pragma pack(pop)

typedef char MatchStats_matesFriendlyOther_At[offsetof(MatchStats, matesFriendlyOther) == 0xe0 ? 1 : -1];
typedef char MatchStats_southernKilledBy_At[offsetof(MatchStats, southernKilledBy) == 0x116 ? 1 : -1];
typedef char MatchStats_at142_At[offsetof(MatchStats, at142) == 0x142 ? 1 : -1];
typedef char MatchStats_scorer_At[offsetof(MatchStats, scorer) == 0x214 ? 1 : -1];
typedef char MatchStats_Size[sizeof(MatchStats) == 0x21c ? 1 : -1];

extern MatchStats g_matchStats;  /* the match statistics (16-bit counters; the kill table at +0x14c, the scorer at +0x214) (was 0x101653e0) */
#define STATS (&g_matchStats)

#endif
