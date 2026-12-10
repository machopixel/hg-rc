/*
 * The network helpers. Where 1.2 called Activision's ANET (anet2.dll), the game now calls these helpers, which do the
 * work with Valve's GameNetworkingSockets (the Steam networking API, third_party/gns, target hg_gns). What ANET did
 * and GNS has no function for (sessions, player ids and names, groups, "to everybody" over links between every pair of machines, LAN
 * discovery, the "d1".."d9" notices, callbacks ending with an end marker) is written here as close to ANET / 1.2 as
 * known; each helper cites the ANET source (https://github.com/InBetweenNames/anet: h/anet.h, h/aneterr.h,
 * src/dp/dp2.c) it follows. Plain C interface (the sim is C; GNS's headers are C++ only), implemented in
 * src/net/hgnet.cpp. One network state per process (1.2 kept one dp_t: HGSHELL 0x1002a794 stores every slot's
 * dp_t in the same field), shared by the shell and the sim (they run in one process).
 *
 * The helpers by number:
 *   H1  transport record        HgNet_EnumTransports
 *   H2  state, token, start/stop HgNet_Create, HgNet_Destroy, HgNet_Present, HgNet_Shutdown
 *   H3  LAN discovery           HgNet_EnumSessions, HgNet_EnumPlayers (a listed session)
 *   H4  session record          HgNet_Open (create), HgNet_GetSessionDesc, HgNet_SetSessionDesc
 *   H5  join handshake          HgNet_Open (join)
 *   H6  player table            HgNet_CreatePlayer, HgNet_SetPlayerName, HgNet_GetPlayerName, HgNet_NumPlayers,
 *                               HgNet_EnumPlayers
 *   H7  groups                  HgNet_CreateGroup, HgNet_AddPlayerToGroup, HgNet_EnumGroups, HgNet_EnumGroupPlayers
 *   H8  frame and routing       HgNet_Send
 *   H9  receive queue           HgNet_Receive
 *   H10 leave notices           HgNet_Close; inside HgNet_Receive ("d6" / "d2"; master lost: ANET's election,
 *                               "d7" to the new master, "d9" when it fails)
 *   H11 asynchronous callbacks  run from HgNet_Receive, every sequence ends with NULL / HGNET_ID_END
 *   H12 ready to freeze         HgNet_ReadyToFreeze
 *   H13 log                     HgNet_SetLog
 *
 * Records and numbers keep 1.2's byte layout and values (the game reads them: session record offsets, notice
 * bodies, result codes 0 / 2 / 6 / 16, the end marker 0xfa01). The token every call takes is one fixed non-zero
 * number, never an address (NMSAVE.CFG's 4-byte field carries it from the shell to the sim).
 */
#ifndef HG_NET_HGNET_H
#define HG_NET_HGNET_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
#define HGNET_CB __stdcall /* the callbacks are __stdcall as ANET's (anet.h dp_PASCAL; 1.2's thunks end with ret n) */
#else
#define HGNET_CB
#endif

/* ---- results (ANET's values, aneterr.h, which the game tests) ---- */
#define HGNET_OK 0
#define HGNET_EMPTY 2                  /* HgNet_Receive: nothing waiting */
#define HGNET_FULL 3
#define HGNET_BADSIZE 4
#define HGNET_BAD 5                    /* also: a token that is not one of ours */
#define HGNET_BUSY 6                   /* HgNet_ReadyToFreeze: reliable data not yet acknowledged; HgNet_Open: a
                                          session is already open (dp2.c:6153-6157); HgNet_CreatePlayer: a create
                                          callback still pending (dpCreatePlayer) */
#define HGNET_ALREADY 7
#define HGNET_BUG 8
#define HGNET_NETWORK_NOT_PRESENT 13
#define HGNET_HOST_NOT_RESPONDING 16   /* ANET: the game server's handle lost (dp2.c:8922); not handed out on LAN */
#define HGNET_CLOSED 18
#define HGNET_PEER_CLOSED 24

/* ---- ids, as 1.2's anet2.dll ---- */
/* a player's network id (ANET's 16-bit player id; the sim calls it a player key). 1.2's HGSIM pushed it in a 32-bit
   register whose upper half held leftovers (a length, a buffer address); only these 16 bits were ever the id. */
typedef uint16_t NetPlayerId;
#define HGNET_ID_ALL 0                 /* to: every other player; from 0: a notice */
#define HGNET_FIRST_PLAYER_ID 40       /* the host's block 40..43, the next machine 44..47, ... (dpOpen 0x10008a00:
                                          next host block 10; join 0x10008eb0: firstId = block << 2) */
#define HGNET_IDS_PER_MACHINE 4        /* dpCreatePlayer 0x1000ad10: firstId + 4 <= nextId -> FULL; id & 0xfffc */
#define HGNET_FIRST_GROUP_ID 8         /* dpOpen 0x10008a00: firstGId = nextGId = 8; 4 group tables, ids 8..11 */
#define HGNET_MAX_GROUPS 4             /* dpCreateGroup 0x1000d8b0: firstGId + 4 <= nextGId -> FULL */
#define HGNET_ID_END 0xfa01            /* the end call of an enumeration (dp_ID_NONE) */

#define HGNET_SEND_UNRELIABLE 0
#define HGNET_SEND_RELIABLE 1          /* HgNet_Send's flags bit 0 */

#define HGNET_NAME_LEN 24              /* a player name: Heavy Gear's 24-byte encoded pilot record, raw bytes */
#define HGNET_SESSION_NAME_LEN 32
#define HGNET_MAX_SESSIONS 32          /* listed sessions (a fix of a 1.2 bug) */
#define HGNET_MAX_LISTED_PLAYERS 22    /* players of a listed session (a fix of a 1.2 bug) */
/* The largest message: GameNetworkingSockets' (k_cbMaxSteamNetworkingSocketsMessageSizeSend, 512 KB) less HgNet's
   5-byte frame (kind, from, to). ANET's were 249 / 244 (aneterr.h); lifted so the shell's "H1" carries a whole gear. */
#define HGNET_MAXLEN_UNRELIABLE (512 * 1024 - 5)
#define HGNET_MAXLEN_RELIABLE (512 * 1024 - 5)
#define HGNET_TIMEOUT_SECS 41          /* dp_PLAYER_TIMEOUT_SECS: a silent machine is dropped */

#define HGNET_SESSION_CREATE 0x01      /* HgNetSession.flags in HgNet_Open: create (dp_SESSION_FLAGS_CREATESESSION) */
#define HGNET_SESSION_ENABLE_NEWPLAYERS 0x04  /* stored on create; a listed session without it cannot be joined */
#define HGNET_SESSION_USE_SERVER_KARMA 0x80   /* stored on create, and set in the caller's record (0x100098b0) */

#define HGNET_PLAYER_LOCAL 1           /* the enumeration's flags (dp_EPC_FLAGS_LOCAL / REMOTE) */
#define HGNET_PLAYER_REMOTE 2

#define HGNET_TRANSPORT_VISIBLE 1      /* HgNetTransportInfo.capabilities (comm_DRIVER_IS_VISIBLE) */

/* the notices HgNet_Receive hands out with from = 0, to = 0: 'd' then a digit, then the body */
#define HGNET_NOTE_ADDPLAYER 0x3164    /* "d1" + HgNetPlayerRec */
#define HGNET_NOTE_DELPLAYER 0x3264    /* "d2" + HgNetPlayerRec */
#define HGNET_NOTE_ADDGROUP 0x3364     /* "d3" + HgNetGroupRec */
#define HGNET_NOTE_ADDMEMBER 0x3564    /* "d5" + HgNetMemberRec */
#define HGNET_NOTE_DELMEMBER 0x3664    /* "d6" + HgNetMemberRec */
#define HGNET_NOTE_HOST 0x3764         /* "d7", tag only: this machine is now the session's master (anet.h
                                          dp_USER_HOST_PACKET_ID; dp2.c dp_election_become_master) */
#define HGNET_NOTE_SESSIONLOST 0x3964  /* "d9" + HgNetSession */

#pragma pack(push, 1)
/* the session record, 0x5f bytes (anet.h dp_session_t; the shell reads it by offset) */
typedef struct HgNetSession {
    char dummy;                        /* 0x00 */
    unsigned char adrMaster[10];       /* 0x01 ours: the host's IPv4 (4), game port (2), discovery port (2), big-endian */
    uint16_t masterPseudoplayer;       /* 0x0b */
    uint16_t sessionType;              /* 0x0d Heavy Gear's: 0x44e */
    int16_t karma;                     /* 0x0f random, non-zero: the session's id for the shell */
    int16_t maxPlayers;                /* 0x11 */
    int16_t currentPlayers;            /* 0x13 */
    int16_t flags;                     /* 0x15 */
    char sessionName[HGNET_SESSION_NAME_LEN]; /* 0x17 */
    char szUserField[10];              /* 0x37 */
    char szPassword[10];               /* 0x41 */
    int32_t dwReserved1;               /* 0x4b ours: the hosting machine's random number */
    int32_t dwUser1;                   /* 0x4f Heavy Gear's session kind */
    unsigned char reserved2[12];       /* 0x53 */
} HgNetSession;

/* "d1" / "d2" body, 0x37 bytes (anet.h dp_playerId_t: id +0, name +0xe; the game reads them after the 2-byte tag) */
typedef struct HgNetPlayerRec {
    uint16_t id;
    int16_t karma;
    unsigned char adr[10];
    char name[HGNET_NAME_LEN];
    unsigned char bloblen;
    unsigned char blob[16];
} HgNetPlayerRec;

/* "d3" body, 0x1e bytes (groups callback 0x10005b40: the 2-byte key, the key again, the name, the session karma) */
typedef struct HgNetGroupRec {
    uint16_t id;
    uint16_t id2;                      /* the group id again (1.2: no karma) */
    char name[HGNET_NAME_LEN];
    int16_t sessionKarma;
} HgNetGroupRec;

/* "d5" / "d6" body, 6 bytes (anet.h dp_addPlayerToGroup_packet_t) */
typedef struct HgNetMemberRec {
    uint16_t group;
    uint16_t player;
    int16_t sessionKarma;
} HgNetMemberRec;

/* a transport's path, 128 bytes (anet.h dp_transport_t) */
typedef struct HgNetTransport {
    char path[128];
} HgNetTransport;

/* a transport's description, 0x32 bytes (anet.h comm_driverInfo_t) */
typedef struct HgNetTransportInfo {
    char signature[8];
    uint32_t recordLen;
    char name[32];
    int16_t version;
    int16_t capabilities;
    int16_t needs;
} HgNetTransportInfo;
#pragma pack(pop)

/* ---- callbacks (as ANET's: __stdcall, the caller's context last) ---- */
typedef void(HGNET_CB *HgNetTransportCallback)(const HgNetTransport *path, const HgNetTransportInfo *info, void *ctx);
/* a session (or NULL: the end / a failed join); the result is not used */
typedef int(HGNET_CB *HgNetSessionCallback)(HgNetSession *s, long *timeout, long flags, void *ctx);
/* a player or group (id, name with a NUL after its 24 bytes, HGNET_PLAYER_*), then (HGNET_ID_END, NULL, 0) */
typedef void(HGNET_CB *HgNetPlayerCallback)(uint16_t id, char *name, long flags, void *ctx);

/* ---- H13: log ---- */
/* 1.2: dp_enableDebugPrint(1) (HGSHELL 0x1002a3da). The helpers' lines and GNS's warnings go to debug.log. */
void HgNet_SetLog(int on);

/* ---- H1: the transport ---- */
/* 1.2: dpEnumTransports (HGSHELL 0x1002a583, dir "anet"). Calls cb once: path "<dir>\wipx2.dll" (1.2's IPX file
   name, an inert string: Launch passes it as -N=, NMSAVE.CFG +0x26 keeps it), name "IPX" (HGSHELL 0x1002e06e: slot 0,
   the LAN game), HGNET_TRANSPORT_VISIBLE. */
int HgNet_EnumTransports(const HgNetTransport *dir, HgNetTransportCallback cb, void *ctx);

/* ---- H2: state, token, start and stop ---- */
/* 1.2: dpCreate (HGSHELL 0x1002a843..). Starts GNS (GameNetworkingSockets_Init) on the first call; *token = the state's token. Only the H1 transport is accepted (HGNET_BAD otherwise); HGNET_ALREADY
   while the state exists (one state, as 1.2's one dp_t). Opens the game port and the discovery port (kept until
   HgNet_Destroy); HGNET_NETWORK_NOT_PRESENT and nothing open when either cannot be opened (as 1.2: wipx2.dll's
   commInit could not bind its IPX socket -> dp_RES_NETWORK_NOT_PRESENT; screen 0x3a then shows "Unable to connect to
   the network."). */
int HgNet_Create(uint32_t *token, const HgNetTransport *transport);
/* 1.2: dpDestroy (HGSHELL 0x1002abd9). Leaves the session (and the background lobby, which is handed over) and
   closes the token's sockets. A pending create callback is not called (anet2.dll dpDestroy 0x10007e20 does not; the
   shell calls dpClose first). */
int HgNet_Destroy(uint32_t token);
/* 1 when the network is running and a token is in a session (the shell opened one), else 0. The sim's case 'N'
   (Net_AttachSession, HGSIM 0x1003c5a0) asks it where 1.2 looked for the loaded anet2.dll. */
uint32_t HgNet_Present(void);
/* What 1.2's FreeLibrary of anet2.dll did (HG 0x4011e0): the state destroyed (connections closed at once),
   GameNetworkingSockets_Kill. Nothing when the network was never started. */
void HgNet_Shutdown(void);

/* ---- H3, H4, H5: sessions ---- */
/* 1.2: dpEnumSessions (HGSHELL 0x1002ba60, timeout 0). As ANET: cb per session of filter->sessionType (0: all) heard
   of on the LAN, inside the call (at most HGNET_MAX_SESSIONS); then cb(NULL) inside the call when timeout is 0, else
   from HgNet_Receive after timeout ms. */
int HgNet_EnumSessions(uint32_t token, const HgNetSession *filter, long timeout, HgNetSessionCallback cb, void *ctx);
/* 1.2: dpOpen (HGSHELL 0x1002bffc create, 0x1002be94 join). HGNET_BUSY and no callback while a session is open or
   being joined (ANET, dp2.c:6153-6167). s->flags & HGNET_SESSION_CREATE: create and host it;
   decided at once (a failure is only the result), cb(record) from HgNet_Receive. Otherwise join the listed s:
   HGNET_FULL at once when its record is full (ANET); else cb(record) or cb(NULL) (refused, full, no answer within
   15 s) from HgNet_Receive. */
int HgNet_Open(uint32_t token, HgNetSession *s, HgNetSessionCallback cb, void *ctx);
/* 1.2: dpClose (HGSHELL 0x1002c0df). The others get "d6" / "d2" for this machine's players; when this machine is
   the master they elect a new one (ANET's hand-over). A pending create callback gets (HGNET_ID_END, "", 0) inside
   the call (anet2.dll dpClose 0x1000a090). A lobby (dwUser1 1) this machine masters stays open in the background
   instead (differs from 1.2; at most one). */
int HgNet_Close(uint32_t token);
/* 1.2: dpGetSessionDesc (HGSHELL 0x1002c231, 0x10120864, 0x1012767a). *len: in, the buffer size (NULL: enough);
   out, sizeof(HgNetSession). HGNET_CLOSED without a session (ANET). */
int HgNet_GetSessionDesc(uint32_t token, HgNetSession *out, uint32_t *len);
/* 1.2: dpSetSessionDesc (HGSHELL 0x1002c25b). As anet2.dll 0x10008650 / 0x10008560: on the master (also a machine
   that votes for itself in an election) changes dwUser1, maxPlayers, szUserField, sessionName and re-announces the
   record; anywhere else, also without a session, HGNET_BAD, nothing changed or sent. */
int HgNet_SetSessionDesc(uint32_t token, const HgNetSession *s, long flags);

/* ---- H6: players ---- */
/* 1.2: dpCreatePlayer (HGSHELL 0x1002c350, 0x10127483; anet2.dll 0x1000ad10). As ANET's myplayers: the next id of
   this machine's block goes into this machine's own players; cb(id, name, LOCAL), then "d1", when the player enters
   the session's players: on the master (also a machine that votes for itself in an election) inside this call, on a
   client from HgNet_Receive when the master publishes it back (after an election, once the new master's Victory
   came). The session closing first: cb(HGNET_ID_END, "", 0) (dpClose; inside HgNet_Close, from HgNet_Receive when
   the session is lost). HGNET_BUSY while a callback is pending, HGNET_CLOSED without a session, HGNET_FULL. */
int HgNet_CreatePlayer(uint32_t token, HgNetPlayerCallback cb, void *ctx, const char *name);
/* 1.2: dpSetPlayerName (HGSHELL 0x1012719f). A player of this machine's own players (HGNET_EMPTY otherwise, ANET);
   every machine gets the new name through the master (on a client: when the master publishes it back). */
int HgNet_SetPlayerName(uint32_t token, uint16_t id, const char *name);
/* 1.2: dpGetPlayerName (HGSHELL 0x1011f835, ...). At most len - 1 bytes, NUL-terminated; HGNET_EMPTY: unknown id. */
int HgNet_GetPlayerName(uint32_t token, uint16_t id, char *buf, uint32_t len);
/* 1.2: dpNumPlayers (HGSIM12 0x10035bdd, 0x100356f4, 0x1003602f). The session's players, 0 without one. */
int HgNet_NumPlayers(uint32_t token);
/* 1.2: dpEnumPlayers (HGSIM12 0x1003601d; HGSHELL 0x1002d500, 0x1002d680). s NULL (or the current session): at once,
   cb per player then cb(HGNET_ID_END, NULL, 0). A listed session (ANET's remote enumeration, timeout unused): its
   host is asked over the discovery port; the first call gives only the end call, a later call lists what has
   arrived (at most HGNET_MAX_LISTED_PLAYERS) then the end, all inside the call. */
int HgNet_EnumPlayers(uint32_t token, const HgNetSession *s, HgNetPlayerCallback cb, void *ctx, long timeout);

/* ---- H7: groups ---- */
/* 1.2: dpCreateGroup (HGSHELL 0x1002c716; anet2.dll 0x1000d8b0). Master only (HGNET_BAD otherwise, also without a
   session); ids 8..11, a fifth HGNET_FULL; the id at once, "d3" on every machine. */
int HgNet_CreateGroup(uint32_t token, uint16_t *id, const char *name);
/* 1.2: dpAddPlayerToGroup (HGSHELL 0x1002c85c; anet2.dll 0x1000db20). A client for its own players; "d5" on every
   machine through the master (on a client: when the master publishes it back). Results as 1.2: HGNET_CLOSED without
   a session or for a group id outside 8..11; HGNET_BUG for an unknown group, a player whose machine is not in the
   session or who is not in the players, on a client a player not its own; HGNET_ALREADY. */
int HgNet_AddPlayerToGroup(uint32_t token, uint16_t group, uint16_t player);
/* 1.2: dpEnumGroups (HGSHELL 0x1002c4f1). s must be NULL (HGNET_BAD, as ANET); the current session's groups, then
   the end call (only the end and HGNET_CLOSED without a session). */
int HgNet_EnumGroups(uint32_t token, const HgNetSession *s, HgNetPlayerCallback cb, void *ctx, long timeout);
/* 1.2: dpEnumGroupPlayers (HGSHELL 0x1002c6a8). As HgNet_EnumGroups; an unknown group HGNET_BUG (no call). */
int HgNet_EnumGroupPlayers(uint32_t token, uint16_t group, const HgNetSession *s, HgNetPlayerCallback cb, void *ctx,
                           long timeout);

/* ---- H8, H9, H12: messages ---- */
/* 1.2: dpSend (HGSIM12 0x1006a879 / 0x1006a8ad; HGSHELL 15 sites). Straight to the machines it is for, as ANET's
   dpSend (dp2.c:10016-10060), nothing relayed: to HGNET_ID_ALL: every other machine; a player: the machine of its id
   block (this machine's: delivered here); a group: its members' machines once (not this one); HGNET_PEER_CLOSED for
   an id with no machine that is not a group. flags & HGNET_SEND_RELIABLE: GNS reliable, else unreliable
   (both without Nagle). At most HGNET_MAXLEN_RELIABLE / _UNRELIABLE bytes (HGNET_BADSIZE). The buffer is only
   read. */
int HgNet_Send(uint32_t token, NetPlayerId from, NetPlayerId to, int flags, const void *buf, uint32_t size);
/* 1.2: dpReceive (HGSIM12 0x1006a904; HGSHELL 0x1011f1da). Runs the network and the pending callbacks; then
   HGNET_OK with one message (*from, *to, *size; notices with from = to = 0) or HGNET_EMPTY. *size: in, the buffer
   size. flags: unused (as 1.2's 0). */
int HgNet_Receive(uint32_t token, uint16_t *from, uint16_t *to, int flags, void *buf, uint32_t *size);
/* 1.2: dpReadyToFreeze (HGSHELL 0x1002dce7). HGNET_BUSY while any link of the session has reliable data not yet
   acknowledged (dpio_ReadyToFreeze), else HGNET_OK. */
int HgNet_ReadyToFreeze(uint32_t token);

#if 0 /* INTERNET (later): Activision-style game servers and services, converted to GNS calls, not compiled. */
/* 1.2: dpEnumServers (HGSHELL 0x1002b865). */
typedef int(HGNET_CB *HgNetServerCallback)(const char *host, long roundtripMs, long *timeout, long flags, void *ctx);
int HgNet_EnumServers(uint32_t token, long timeout, HgNetServerCallback cb, void *ctx);
/* 1.2: dpSetGameServer (HGSHELL 0x1002b98a). */
int HgNet_SetGameServer(uint32_t token, const char *host);
/* 1.2: dpGetAppVersion (HGSHELL 0x1002a9b1, 0x1002bf25); dpDownloadUpdate (0x1002bf6c) has no conversion. */
int HgNet_GetAppVersion(uint32_t token, void *app);
/* 1.2: dpReportScore (HGSIM12 0x1003523a). */
int HgNet_ReportScore(uint32_t token, uint16_t id, long score);
#endif

#ifdef __cplusplus
}
#endif

#endif
