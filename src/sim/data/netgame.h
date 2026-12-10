/* the network game's state: the session words, the message buffers, the message tags and texts, named. */
#ifndef HG_SIM_DATA_NETGAME_H
#define HG_SIM_DATA_NETGAME_H

#include <stdint.h>
#include "../../net/hgnet.h"

/* one player of the network game record (0x1e bytes) */
#pragma pack(push, 1)
typedef struct NetGamePlayer {
    uint8_t unknown00[0x1a];
    uint16_t object;            /* 0x1a the player's object (unit) index */
    uint8_t side;               /* 0x1c */
    uint8_t unknown1d;
} NetGamePlayer;

/* the network game record: a 0x13c-byte block that SimMain fills (NetSave_Load) and hands to Net_GameStart */
#pragma pack(pop)   /* NetGame is not packed */
typedef struct NetGame {
    uint8_t unknown00[0xc];
    uint32_t session;           /* 0x00c */
    NetPlayerId ownKey;         /* 0x010 this machine's player key */
    int32_t playerCount;        /* 0x012 */
    NetPlayerId *keys;          /* 0x016 the players' keys (0xfa01: left) */
    uint8_t unknown1a[4];
    char name[0x100];           /* 0x01e */
    uint8_t unknown11e[8];
    NetGamePlayer *players;     /* 0x126 */
    uint8_t unknown12a[0xc];
    uint8_t kind;               /* 0x136 2: the resend interval is 0x2d */
    uint8_t sideCount[2];       /* 0x137 one per side: an object's +0x168 points at its side's; sent in "NR" */
    uint8_t unknown139[3];
} NetGame;

/* the message buffers: 0x100-byte heap blocks made at the network game start (Net_GameStart) */
extern uint8_t * g_netRecv;  /* the received message (was 0x1015d008) */
extern uint8_t * g_netMsgCO;  /* "CO" (a position) (was 0x1015d084) */
extern uint8_t * g_netMsgDA;  /* "DA" (the unit state) (was 0x1015ec88) */
extern uint8_t * g_netMsgWE;  /* "WE" (was 0x1015ec90) */
extern uint8_t * g_netMsgShort;  /* the two-byte messages ("LA" "GO" "KA" "EG" "SU" "SS") (was 0x1015ec94) */
extern uint8_t *g_netMsgKI;      /* "KI" (was 0x1015ec98) */
extern uint8_t * g_netMsgCA;  /* "CA" (was 0x1015ec9c) */
extern uint8_t * g_netMsgTC;  /* "CA" / "TC" (the handover of a computer gear) (was 0x1015eca0) */
extern uint8_t * g_netMsgAI;  /* "AI" (was 0x1015eca4) */
extern uint8_t * g_netMsgRG;  /* "RG" (was 0x1015eca8) */
extern uint8_t * g_netMsgOR;  /* "OR" (was 0x1015ecac) */
extern uint8_t * g_netMsgDM;  /* "DM" (was 0x1015ecb0) */
extern uint8_t * g_netMsgPU;  /* "PU" (was 0x1015ecb4) */
extern uint8_t * g_netMsgDR;  /* "DR" (was 0x1015ecb8) */
extern uint8_t * g_netMsgDS;  /* "DS" (was 0x1015ecbc) */
extern uint8_t * g_netMsgNR;  /* "NR" (was 0x1015ecc0) */
extern uint8_t * g_netMsgSN;  /* "SN" (was 0x1015ecc4) */
extern uint8_t * g_netMsgCH;  /* "CH" (was 0x1015ecc8) */

/* the message tags (received / sent) and the network texts */
extern const char g_netFmtNameText7[8];     /* "'%s' %s" (was 0x1013ae28) */
extern const char g_netFmtNameText8[8];     /* "'%s' %s" (was 0x1013ae40) */
extern const char g_netFmtNameTextName2[16]; /* "'%s' %s '%s'." (was 0x1013ae30) */
extern const char g_netFmtResurrected2[20];  /* "'%s' resurrected." (was 0x1013ae48) */

/* the session words */
extern uint32_t g_netResendTicks;  /* (was 0x1013ac9c) */
extern uint32_t g_netNrSentA;      /* (was 0x1013aca0) */
extern uint32_t g_netNrSentB;      /* (was 0x1013aca4) */
extern uint32_t g_netSnSize;  /* (was 0x1015d08c) */
extern uint32_t g_netSetupDone;  /* (was 0x1015ec54) */
extern uint32_t g_netActive;  /* (was 0x1015ec58) */
extern uint32_t g_netPlayerCount;  /* (was 0x1015ec5c) */
extern int16_t g_netHostHeard;  /* the host was heard this frame (was 0x1015ec60) */
extern uint32_t g_netSyncCount;  /* (was 0x1015ec68) */
extern uint32_t g_netRxCount;  /* (was 0x1015ec6c) */
extern uint32_t g_netRxUnknown;  /* (was 0x1015ec70) */
extern uint32_t g_netSuSent;  /* (was 0x1015ec74) */
extern uint32_t g_netHandoverNext; /* (was 0x1015ec78) */
extern uint32_t g_netGameGiven;  /* (was 0x1015ec84) */
extern uint32_t g_netFirstBlockSize;  /* (was 0x1015ec8c) */
extern uint32_t g_netState;  /* (was 0x1015eccc) */
extern uint32_t g_netRole;  /* (was 0x1015ecd0) */
extern uint32_t g_netSession;  /* (was 0x1015ecd4) */
extern uint32_t g_netTallied;  /* (was 0x1015ecdc) */
extern uint32_t g_netNextResendA;  /* (was 0x1015ece0) */
extern uint32_t g_netNextResendB;  /* (was 0x1015ece4) */
extern uint32_t g_netSsSent;  /* (was 0x1015ece8) */
extern uint32_t g_netNextHandover; /* (was 0x1015ecec) */

/* the 16-bit session words and the message lag */
extern NetPlayerId g_netOwnKey;  /* this machine's player key (was 0x1013acac) */
extern uint16_t g_netLeavingKey;  /* the key of the player leaving (was 0x1013acb0) */
extern uint16_t g_netGoPending;  /* (was 0x1015ec7c) */
extern NetPlayerId g_netHostKey;  /* the host's key, the lowest key heard (was 0x1015ecd8) */
extern float g_netLag;  /* the smoothed message lag (was 0x1015d088; 1.2 0x107cb42c) */

extern NetGame * g_netGame;  /* the network game record (was 0x1015d004) */

#endif
