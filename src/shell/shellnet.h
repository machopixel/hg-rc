/*
 * The multiplayer session (HGSHELL 1.2): the session class 0x1011e6cb (0x365b bytes, method table 0x101c5bc8) and
 * the parts of its ANET wrapper base 0x1002a5a2 (method table 0x101a7dd0) that it uses, as one class. The
 * application's +0x44. Where 1.2 called ANET (anet2.dll's dp* functions), the session calls the network helpers
 * (src/net/hgnet.h, ANET's calls, records, results and notices under HgNet_ names); each such call names the ANET
 * call and its 1.2 call site. Fields keep 1.2's offsets in their comments. Left out: what is dead in 1.2, Internet,
 * modem / serial.
 *
 * The virtual methods keep the order of 1.2's method table (0x101c5bc8; slot offsets in the comments). The
 * callbacks 1.2 reached through ANET's __stdcall thunks (0x1002a1c0 .. 0x1002a308, 0x1011e6b0) are the On* methods.
 */
#ifndef HG_SHELL_SHELLNET_H
#define HG_SHELL_SHELLNET_H

#include <cstdint>

#include "../net/hgnet.h"
#include "framework.h"
#include "hgstring.h"

class ShellChatLine;
class ShellListBox;
class ShellPilot;

/* A player of the session (0x1000f310 / 0x100130c0, 0x1a bytes): the name (the encoded pilot record as text), the
 * id, the status word (S1; after a mission the report bits of H8), the decoded pilot record (0x102 bytes). */
struct ShellNetPlayer {
    HgString name;               // +0x00
    uint16_t id = 0;             // +0x10 (this and the next two: 1.2's constructor leaves them unset)
    uint32_t flags = 0;          // +0x12
    uint8_t *decoded = nullptr;  // +0x16
};

/* A group of the session (0x1002ef10 / 0x1002ef90, 0x22 bytes): its name, id and members (ShellNetPlayer *). */
struct ShellNetGroup {
    HgString name;       // +0x00
    uint16_t id = 0;     // +0x10 (1.2's constructor leaves it unset)
    ShellList members;   // +0x12
};

/* A transport as dpEnumTransports gave it (0x1002e06e, 0xb2 bytes): the path, then the description (its name at
 * +0x8c, its capabilities at +0xae, which screen 0x15 reads). */
#pragma pack(push, 1)
struct ShellNetTransport {
    HgNetTransport path;        // +0x00
    HgNetTransportInfo info;    // +0x80
};
#pragma pack(pop)

#if 0 /* INTERNET (later) */
class ShellPairList;

/* A game server as dpEnumServers gave it (0x1002e27a; 0x1c bytes made by 0x1000f310): the name, the round trip in
 * ms, the server's timeout and flags. The server screen's list holds copies as its entries' numbers. */
struct ShellNetServer {
    HgString name;       // +0x00
    int32_t rtt = 0;     // +0x10
    int32_t timeout = 0; // +0x14
    int32_t flags = 0;   // +0x18
};
#endif

/* A name of the mission's player table (+0x352b, 8 bytes each, by unit slot): the name, the id, the state shown by
 * the sim's "DA" messages (2 at the start). */
struct ShellNetName {
    HgString *name;      // +0x00
    uint16_t id;         // +0x04
    uint16_t state;      // +0x06
};

class ShellNet {
public:
    ShellNet();                                  // 0x1011e6cb (base 0x1002a5a2)
    ~ShellNet();                                 // 0x1011e95d (base 0x1002a679)

    virtual int Create(int slot);                // slot 0x00, 0x1011ee0e
    virtual int Destroy();                       // slot 0x04, 0x1002abb8
    virtual void Pump();                         // slot 0x08, 0x1011f0bf
    virtual void Close();                        // slot 0x0c, 0x1012294c
    virtual void SetGameKind(int closed);        // slot 0x10, 0x10122fd5
    virtual int CreatePlayer(const HgString *name, int roomHost); // slot 0x14, 0x101229ec
    virtual void EnumPlayers();                  // slot 0x18, 0x1002d42a
    virtual int AllReady();                      // slot 0x1c, 0x10122dab
#if 0 /* INTERNET (later) */
    virtual void OnServer(const char *name, long rtt, long *timeout, long flags); // slot 0x20, 0x1002e27a
#endif
    virtual void OnCreated(HgNetSession *session, long flags); // slot 0x24, 0x1002e8f8
    virtual void OnSession(HgNetSession *session);             // slot 0x28, 0x1002e888
    virtual void OnJoined(HgNetSession *session);              // slot 0x2c, 0x1002e958
    virtual void OnGroup(uint16_t id, const char *name);       // slot 0x30, 0x1002e9fa
    virtual void OnGroupPlayer(uint16_t group, uint16_t id, const char *name); // slot 0x34, 0x1012a7f0
    virtual void OnListedPlayer(const char *name, uint16_t id); // slot 0x38, 0x1012ab0a
    virtual void OnPlayer(const char *name, uint16_t id);       // slot 0x3c, 0x1012a9ee
    virtual void OnCreatedPlayer(uint16_t id, const char *name); // slot 0x40, 0x1012a762
    virtual int JoinByIndex(int index);          // slot 0x44, 0x10129faa

    /* --- the wrapper (base class) --- */
    void SetDrawNow(int drawNow) { m_drawNow = drawNow; }      // 0x1002e058 (0 while a popup is up, 1 after)
    int ServerLost() const { return m_serverLost; }            // 0x1002dbf9
    int Result() const { return m_result; }                    // 0x1002dd05
    int Slot() const { return m_slot; }                        // 0x1002dc0a
    const ShellNetTransport *Transport(int slot) const { return m_transports[slot]; } // 0x1002d993
    HgString TransportPath() const;                            // 0x1002dbb5
    int16_t SessionKarma() const { return m_sessionKarma; }    // 0x1002ba9b
    int SessionCount();                                        // 0x1002ba7f
    void Session(int index, HgNetSession *out);                // 0x1002bb40
    int ListedSession(HgNetSession *out, int16_t karma);       // 0x1002bab0
    int PlayerCount() const { return m_players.Count(); }      // 0x1002d746
    int ListedCount();                                         // 0x1002d6b8
    void ListedPlayer(int index, ShellNetPlayer *out);         // 0x1002d6d4
    void EnumSessions(int16_t type);                           // 0x1002ba06
    void JoinLobby();                                          // 0x1002bb9a
    int JoinByKarma(int16_t karma);                            // 0x1002bcfc
    int JoinByName(const HgString *name);                      // 0x1002bd70
    int CreateChannel(int16_t type, int16_t maxPlayers, const HgString *name); // 0x1002c067
    int CreateGame(int16_t type, int16_t maxPlayers, const HgString *name, int password); // 0x1002c08a
    void SetSessionKind(int32_t kind);                         // 0x1002c212
    void ListedPlayers(int16_t karma);                         // 0x1002d5eb
    void CreateGroup(const HgString *name, uint16_t *id);      // 0x1002c6c7
    void JoinGroup(uint16_t group);                            // 0x1002c834
    void EnumGroups();                                         // 0x1002c4b9
    void EnumGroupPlayers(uint16_t group);                     // 0x1002c55b
    int GroupByName(const HgString *name, uint16_t *id);       // 0x1002c7b4
    int InGroup(const HgString *name, uint16_t player);        // 0x1002ca45
    void GroupAt(int index, ShellNetGroup *out);               // 0x1002cdf1
    int GroupCount();                                          // 0x1002ce7e
    int GroupSize(uint16_t group);                             // 0x1002ce9f
    void GroupPlayer(uint16_t group, int index, ShellNetPlayer *out); // 0x1002cf38
    void SendChat(uint16_t to, const HgString *text, int reliable); // 0x1002d03e ("S0")
    void SendStatus(uint32_t status);                          // 0x1002daf8 ("S1")
    uint32_t ReadyOf(uint16_t id);                             // 0x1002d9ad
    void WaitReadyToFreeze();                                  // 0x1002dcd1
    void PumpFor(int ms);                                      // 0x1002b714
    void AttachChat(ShellChatLine *line);                      // 0x1002dd2b (the chat line's Enter / Leave)
#if 0 /* INTERNET (later): the game servers, the update and the COOKIE.INI stats service (shellnet.cpp) */
    void EnumServers(ShellPairList *list);                     // 0x1002b786
    void SetGameServer(const HgString *name);                  // 0x1002b943
    void DetachServers() { m_serverList = nullptr; }           // 0x1002b9ee
    int GetAppVersion();                                       // 0x1002bf05 (dpGetAppVersion)
    int DownloadUpdate();                                      // 0x1002bf4c (dpDownloadUpdate)
    int CookieConnect();                                       // 0x1011ee52
    void CookieReport();                                       // 0x1012a0a9 ('R')
    int CookieStats(uint8_t *out);                             // 0x1012a01e ('Q', 0x70 bytes)
#endif
#if 0 /* MODEM/SERIAL: the commInitReq_t fields CreateTransport passes (0x1002a794) */
    void SetPhone(const HgString &phone) { phone.ToBytes(m_phone); }     // 0x1002dc48: +0x40
    void SetModemInit(const HgString &init) { init.ToBytes(m_modemInit); } // 0x1002dc66: +0xa4
    void SetPort(int32_t port) { m_port = port; }              // 0x1002dc9f: +0x10c
    void SetDialing(int32_t dialing) { m_dialing = dialing; }  // 0x1002dcb8: +0x110 (the spinner's 0 "Pulse", 1 "Tone")
#endif

    /* --- the session class --- */
    int CreatePilotPlayer(ShellPilot *pilot, int roomHost);    // 0x1012742d
    void RenamePilot(ShellPilot *pilot);                       // 0x1012715c
    void RepickHost(int cncs);                                 // 0x10122e49
    int AllReported();                                         // 0x1012936c
    void SendAccept(uint16_t to);                              // 0x10128e3a ("H5")
    void SendReject(uint16_t to);                              // 0x10128f1b ("H4")
    void SendAi();                                             // 0x10129220 ("H3")
    void SendReport(int32_t a, int32_t b);                     // 0x10129605 ("H8")
    void SendResult();                                         // 0x101298b6 ("HA")
    void SendPassword();                                       // 0x10129aa0 ("H6", the password +0x34cf)
    void SendMission(int32_t type, int32_t priority, int32_t seed, const void *territory); // 0x10129b68 ("H2")
    void ResendMission(int reliable);                          // 0x10129ce4 ("H2")
    void SendLaunch();                                         // 0x10129f2b ("H0")
    void SendGear(const char *file, uint32_t skills);          // 0x10128fb6 ("H1")
    void WriteNmsave();                                        // 0x1012331a
    const uint8_t *GearRecord(int index);                      // 0x10123021: the H1 record of that number, or null
    int MissionsLeft() const { return m_missionsLeft; }        // 0x10122aec: +0x1051
    int Region() const { return m_region; }                    // 0x10122c13: +0x1073
    const HgString *Scene() const { return &m_scene; }         // 0x10122c9b: +0x34df
    int RoomHostCncs();                                        // 0x10122d26
    int PlayerSideCount() const { return m_playerCount; }      // 0x10122d62: +0x363f
    uint8_t PlayerSide(int index) const { return m_playerSides[index]; } // 0x10122d76: +0x3643 + index
    void SetReport(ShellListBox *list) { m_report = list; }    // 0x1012a730: +0x3657
    void SetStats(int cncs, const uint8_t *missions, const uint8_t *career); // 0x101230b1
    void ApplyResults(int cncs, uint8_t *missions);            // 0x101231f8
    int LaunchAsked() const { return m_launchAsked; }          // 0x10129ff6: +0x1049
    int CookieConnected() const { return m_cookie; }           // 0x1012a00a
    int LastType() const { return m_lastType; }                // 0x10122ad8
    int SimSeen() const { return m_simSeen; }                  // 0x10122a39
    int Rejected() const { return m_rejected; }                // 0x10122a9d
    int Accepted() const { return m_accepted; }                // 0x10122ab1
    int BecameHost() const { return m_becameHost; }            // 0x10122cae
    void ClearBecameHost() { m_becameHost = 0; }               // 0x10122cc2
    int IsRoomHost() const;                                    // 0x10122cda
    int Type() const { return m_type; }                        // 0x10122b00: +0x1077
    int SceneType() const { return m_field107b; }              // 0x10122b14: +0x107b
    void SetSceneType(int32_t type) { m_field107b = type; }    // 0x10122b55
    void SetMissionsLeft(int32_t left) { m_missionsLeft = left; } // 0x10122b6e
    int32_t Ai0() const { return m_ai[0]; }                    // 0x10122bd2: +0x105d
    int32_t Ai1() const { return m_ai[1]; }                    // 0x10122bff: +0x1061
    void SetAi0(int32_t ai) { m_ai[0] = ai; }                  // 0x10122bb9
    void SetAi1(int32_t ai) { m_ai[1] = ai; }                  // 0x10122be6
    void SetSkillBits(uint32_t bits) { m_skillBits = bits; }   // 0x10122c63
    void SetScene(const HgString &scene) { m_scene = scene; }  // 0x10122c7c

    static void Decode(const HgString *name, uint8_t *out); // 0x1011eaed (the session list draws with it too)
    static void Unencode(uint8_t *record);       // 0x1011ec41
    uint8_t *Briefing() { return m_briefing; }                 // 0x10122ac5
    void SetSide1055(int32_t v) { m_side1055 = v; }            // 0x10122b87
    void SetSide1059(int32_t v) { m_side1059 = v; }            // 0x10122ba0
    void SetRegion(int32_t region) { m_region = region; }      // 0x10122c27
    void SetType(int32_t type) { m_type = type; }              // 0x10122b28
    void SetGearFile(const char *file);                        // 0x10122c40
    void SetPassword(const HgString *password) { m_password = *password; } // 0x10122fb6 (+0x34cf: the game's password)
    void SetPlayerCount(int count) { m_playerCount = count; }  // 0x10122d49: +0x363f
    void SetPlayerSide(int index, uint8_t side) { m_playerSides[index] = side; } // 0x10122d8f: +0x3643 + index
    void SetParamWords(int32_t a, int32_t b) { m_word34f3 = a; m_word34f7 = b; } // 0x1012a70b: +0x34f3, +0x34f7

private:
    void Startup();                              // 0x1002a32f
    void OnTransport(const HgNetTransport *path, const HgNetTransportInfo *info); // 0x1002e06e
    int CreateTransport(int slot);               // 0x1002a794
    void CloseSession();                         // 0x1002c0c7
    int CreatePlayerNamed(const HgString *name); // 0x1002c2f9
    int Join(int index);                         // 0x1002be41
    int OpenSession(int16_t type, int16_t maxPlayers, const HgString *name, uint32_t kind); // 0x1002bf91
    void FreeGroups();                           // 0x1002d8ad
    void FreePlayers();                          // 0x1002d804
    void Busy() { m_busy = 1; }                  // 0x1002ee98
    void NotBusy() { m_busy = 0; }               // 0x1002ee80
    void WaitBusy();                             // 0x1002eeb0
    int ReadNmsave(const char *file);            // 0x1012760b
    void MakeNmsaveHeader(uint8_t *header, uint8_t **players); // 0x10127d36 (the players' records apart)
    static void SortPlayers(uint8_t *players, int count);      // 0x10128577
    static int GroupLevel(ShellNetGroup *group);               // 0x10123cba
    void TallyResults();                         // 0x1011eed5
    void ShowSimLine(HgString *line);            // the pump's "append, select the last, draw" of the sim lines

    static void EncodePilot(ShellPilot *pilot, uint8_t *out); // 0x1011ea4b
    static void Encode(uint8_t *record);         // 0x1011ed6a

#if 0 /* INTERNET (later) */
    static int HGNET_CB ServerThunk(const char *host, long rtt, long *timeout, long flags, void *ctx); // 0x1002a1d7
#endif
    static void HGNET_CB TransportThunk(const HgNetTransport *path, const HgNetTransportInfo *info, void *ctx); // 0x1002a1c0
    static int HGNET_CB SessionThunk(HgNetSession *s, long *timeout, long flags, void *ctx);  // 0x1002a202
    static int HGNET_CB CreatedThunk(HgNetSession *s, long *timeout, long flags, void *ctx);  // 0x1002a221
    static int HGNET_CB JoinedThunk(HgNetSession *s, long *timeout, long flags, void *ctx);   // 0x1002a244
    static void HGNET_CB CreatedPlayerThunk(uint16_t id, char *name, long flags, void *ctx);   // 0x1002a25c
    static void HGNET_CB ListedPlayerThunk(uint16_t id, char *name, long flags, void *ctx);    // 0x1002a277
    static void HGNET_CB PlayerThunk(uint16_t id, char *name, long flags, void *ctx);          // 0x1002a2b2
    static void HGNET_CB GroupThunk(uint16_t id, char *name, long flags, void *ctx);           // 0x1002a2ed
    static void HGNET_CB GroupPlayerThunk(uint16_t id, char *name, long flags, void *ctx);     // 0x1002a308
    static void HGNET_CB PilotPlayerThunk(uint16_t id, char *name, long flags, void *ctx);     // 0x1011e6b0

    /* --- the wrapper's fields --- */
    uint32_t m_token = 0;              // +0x004 1.2: the dp_t *
    int m_serverLost = 0;              // +0x008
    int m_drawNow = 1;                 // +0x00c
    uint32_t m_commReq[11];            // +0x010 ANET's commInitReq_t (reqLen, sessionId, ...)
    int m_result = 0;                  // +0x03c
#if 0 /* MODEM/SERIAL */
    char m_phone[0x64];                // +0x040
    char m_modemInit[0x64];            // +0x0a4
    int32_t m_baud;                    // +0x108
    int32_t m_port;                    // +0x10c
    int32_t m_dialing;                 // +0x110
#endif
    uint32_t m_status = 0;             // +0x114 this machine's S1 word
    int m_inGame = 0;                  // +0x118 in a game session (not the lobby or a channel)
    ShellNetPlayer m_own;              // +0x11c this machine's player
    int16_t m_sessionKarma = 0;        // +0x136
    int16_t m_sessionType = 0;         // +0x138
    int m_busy = 0;                    // +0x13a
    ShellNetTransport *m_transports[4]; // +0x13e IPX, Internet, Modem, Null Modem
    int m_slot = 0;                    // +0x14e
#if 0 /* INTERNET (later) */
    ShellList m_servers;               // +0x152 0x1c-byte records: the name, round trip, timeout, flags
    ShellPairList *m_serverList;       // +0x162 the server screen's list
    int m_server;                      // +0x166 the chosen server's index
    char m_serverName[0x64];           // +0x16a
#endif
    int m_sessionCount = 0;            // +0x1ce
    HgNetSession m_sessions[HGNET_MAX_SESSIONS]; // +0x1d2 the listed sessions
#if 0 /* INTERNET (later) */
    uint8_t m_appParam[0x21];          // +0xdb2 dpGetAppVersion's record
#endif
    int m_listedCount = 0;             // +0xdd3
    ShellNetPlayer m_listed[HGNET_MAX_LISTED_PLAYERS]; // +0xdd7 the players of a listed session
    ShellList m_players;               // +0x1013 ShellNetPlayer *
    ShellList m_groups;                // +0x1023 ShellNetGroup *
    ShellChatLine *m_chat = nullptr;   // +0x1045 the chat line (its own list shows the lines)

    /* --- the session class's fields --- */
    int m_launchAsked = 0;             // +0x1049
    int32_t m_lastType = -1;           // +0x104d the type of the mission just played (from NMSAVE)
    int32_t m_missionsLeft = 0;        // +0x1051
    int32_t m_side1055 = 0;            // +0x1055
    int32_t m_side1059 = 0;            // +0x1059
    int32_t m_ai[2] = {0, 0};          // +0x105d / +0x1061 the AI per side (H3)
    uint32_t m_skillBits = 0;          // +0x1065
    int m_cookie = 0;                  // +0x1069 the COOKIE.INI stats server is connected (Internet)
    uint16_t m_roomHost = 0;           // +0x106d
    int m_missionSent = 0;             // +0x106f an H2 was sent (0x10129b68)
    int32_t m_region = 0;              // +0x1073
    int32_t m_type = -1;               // +0x1077 the next mission's type
    int32_t m_field107b = -1;          // +0x107b
    int32_t m_priority = 0;            // +0x107f
    int32_t m_seed = 0;                // +0x1083
    uint8_t m_territory[0x4c];         // +0x1087
    uint8_t m_briefing[0x23f0];        // +0x10d3
    int m_rejected = 0;                // +0x34c3 (H4)
    int m_accepted = 0;                // +0x34c7 (H5)
    int m_becameHost = 0;              // +0x34cb
    HgString m_password;               // +0x34cf the game's password (string 0xf; H6 compares with it)
    HgString m_scene;                  // +0x34df the mission's scene (Launch's string 2)
    uint16_t m_kills[2] = {0, 0};      // +0x34ef / +0x34f1 the sides' kill masks
    int32_t m_word34f3 = 0;            // +0x34f3
    int32_t m_word34f7 = 0;            // +0x34f7
    int m_reportsIn = 0;               // +0x34fb
    int m_resultDone = 0;              // +0x34ff
    int32_t m_won[2] = {0, 0};         // +0x3503 / +0x3507
    int32_t m_field350b = 0;           // +0x350b
    int32_t m_field350f = 0;           // +0x350f
    int m_reported = 0;                // +0x3513
    char m_gearFile[0x14];             // +0x3517 the room's gear file (0x10122c40)
    ShellNetName m_names[0x20];        // +0x352b by unit slot
    int m_ownIndex = 0;                // +0x362b
    ShellList m_gears;                 // +0x362f the H1 records (10 + model data, 0xf0 bytes at least)
    int m_playerCount = 0;             // +0x363f
    uint8_t m_playerSides[4] = {0, 0, 0, 0}; // +0x3643
    uint8_t m_stats[8];                // +0x3647 .. +0x364e
    int m_simSeen = 0;                 // +0x364f sim messages came in this session
    int32_t m_field3653 = 0;           // +0x3653
    ShellListBox *m_report = nullptr;  // +0x3657 the after-action screen's text list
};

#endif
