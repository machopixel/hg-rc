/*
 * The multiplayer session (shellnet.h), ported from HGSHELL 1.2's session class 0x1011e6cb and its ANET wrapper
 * base 0x1002a5a2. Where 1.2 called ANET, the session calls the network helpers (src/net/hgnet.h); each call names
 * the ANET function and its 1.2 call site. Deviations and recorded 1.2 bug fixes:
 *   - the listed sessions are bounded at 32 (0x1002e888, 0x1002e8f8) and a listed session's players at 22
 *     (0x1012ab0a), as HgNet's own bounds;
 *   - EnumPlayers (0x1002d42a) keeps the ready words and decoded records of at most 8 players across the
 *     enumeration (1.2 wrote them to an 8-entry stack array without a bound: a lobby of more than 8 overran it);
 *   - the encoded pilot record is built in 25 bytes (0x1012742d, 0x1012715c: 1.2's 24-byte buffer took the pilot
 *     name's NUL one byte past its end for a 16-byte name); the "d2" name copy gets its NUL (1.2 read the 24 copied
 *     bytes as a string with no end);
 *   - a failed player create clears the busy flag (0x1002c2f9, 0x1012742d: 1.2 left it set, and the next wait never
 *     ended), as 1.2's other wrappers do after a failed call;
 *   - "d5" names a member it did not find among the players from HgNet_GetPlayerName when that succeeds (1.2 used
 *     the name only when the call failed, i.e. an unset buffer);
 *   - the group-member enumeration's 6-byte context is freed after the call (1.2 leaked it each time);
 *   - "H1" copies at most the model data that arrived (1.2 copied the message's length word unchecked); its record
 *     is sized to it (below).
 * Batch 4:
 *   - "H1" (0x10128fb6 / 0x10120af6) carries the gear file's whole model data: the message and the records are 10 bytes
 * plus the model data, 0xf0 at least (1.2: always 0xf0, so a
 *     gear of more than 12 model parts overran its stack message and the heap record); the length word bounds it to
 *     0xffff bytes (3640 parts); HgNet's limit is GameNetworkingSockets' (hgnet.h); the pump's receive buffer holds
 *     HgNet's largest message (1.2: 0x202 bytes, on the stack); a gear file that cannot be read sends none;
 *   - the NMSAVE.CFG header (0x10127d36) writes at most as many player records as the session has players, takes
 *     the last record for this machine when it is not among them (1.2 wrote and searched past the records), leaves
 *     the transport path out without a transport, cuts it to the header's 0x3f bytes and writes 0 for the records'
 *     heap pointer (+0x10, read by nothing from the file); the room host's side starts at 0 (1.2 unset);
 *   - the units files (0x1012331a) bound the AI levels to the 27 gears of the tables and the names to their fields
 *     (1.2 read past the tables for a level from another machine above 0x1a; strcpy), and are not made without
 *     players (1.2 read through null);
 *   - SetStats / ApplyResults (0x101230b1 / 0x101231f8) read at most the 1024 objectives hgmsn.cfg's record holds.
 * Internet-only code is kept converted in `#if 0 // INTERNET (later)` blocks, modem / serial code in
 * `#if 0 // MODEM/SERIAL` blocks.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <memory>

#include "shellnet.h"
#include "../net/nmsave.h"
#include "cfgfiles.h"
#include "gear.h"
#include "lists.h"
#include "pilot.h"
#include "rmg.h"
#include "screens_briefing.h"
#include "screens_net.h"
#include "text.h"

extern "C" {
#include "../platform/plat.h"
}

/* static strings of 1.2, made with the language as it was at start (0) */
static HgString g_netCncsForces("CNCS Forces", 0);   // 0x10257428
static HgString g_netAstForces("AST Forces", 0);     // 0x102574c8
static HgString g_netDot('.');                       // 0x102573e8

#if 0 /* INTERNET (later) */
/* 0x10203a88 (0x100 bytes up to the next data): the game server's address; shellnet.ini may replace it */
static char g_netServerAddress[0x100] = "206.79.108.85";

/*
 * The COOKIE.INI stats service (HGSHELL 0x101199c0 .. 0x10119d41, hgshell's only Winsock calls): not converted (GNS
 * cannot speak plain TCP). What 1.2 did, as a reference for
 * the server side:
 *   - Cookie_Connect 0x101199c0: WSAStartup, a TCP socket bound and connected to the host COOKIE.INI names, port
 *     3333; 0 when connected. Cookie_Close 0x10119aca: the socket closed, WSACleanup.
 *   - the send 0x10119c6f and the receive 0x10119d41 wait up to 60 s for the whole buffer; not 0 on a failure.
 *   - 'G' 0x10119b0d (Launch's time and region, a comment in HGApp:Launch); 'Q' 0x10119b97: 10 ("not connected")
 *     without a connection, else 'Q' (1 byte) sent and 0x71 bytes received: 'D' then the pilot's 0x70-byte stats
 *     (8 results, 19 territory fractions, 4 bytes unused) copied out (0), another first byte 5, a failed send or
 *     receive 1; 'R' 0x10119c1d (the room host's result, ShellNet:CookieReport).
 * A future version supplies these with the same results.
 */
int Cookie_Connect(const char *host);
void Cookie_Close();
int Cookie_Query(uint8_t *stats);   /* 'Q' */
void Cookie_Report(uint8_t flags, uint8_t region, uint32_t sides, uint32_t won, const uint8_t *stats, int32_t a,
                   int32_t b);       /* 'R' */
#endif

static uint16_t Word(const uint8_t *p)
{
    uint16_t v;

    memcpy(&v, p, 2);
    return v;
}

static uint32_t Dword(const uint8_t *p)
{
    uint32_t v;

    memcpy(&v, p, 4);
    return v;
}

static void PutWord(uint8_t *p, uint16_t v)
{
    memcpy(p, &v, 2);
}

static void PutDword(uint8_t *p, uint32_t v)
{
    memcpy(p, &v, 4);
}

/* ---------------------------------------------------------------- construction */

/* FUNCTION: HGSHELL 0x1011e6cb (the base 0x1002a5a2 first: its lists and player records, 0x1002a32f, then
 * srand(time)); then the session's fields, nmsave.cfg (a mission was played: the session goes on) */
ShellNet::ShellNet()
{
    Startup();
    srand((unsigned)time(nullptr));
    m_launchAsked = 0;
    m_missionSent = 0;
    m_lastType = -1;
    m_type = -1;
    m_field107b = -1;
    memset(m_briefing, 0, sizeof(m_briefing));
    m_ai[0] = 0;
    m_ai[1] = 0;
    m_roomHost = 0;
    m_rejected = 0;
    m_accepted = 0;
    m_becameHost = 0;
    m_cookie = 0;
    memset(m_names, 0, sizeof(m_names));
    m_skillBits = 0;
    m_result = 0;
    m_reportsIn = 0;
    m_resultDone = 0;
    m_won[0] = 0;
    m_won[1] = 0;
    m_field350b = 0;
    m_reported = 0;
    m_field3653 = 0;
    m_report = nullptr;
    m_kills[0] = 0;
    m_kills[1] = 0;
    m_playerCount = 0;
    memset(m_stats, 0, sizeof(m_stats));
    m_simSeen = 0;
    m_inGame = ReadNmsave("nmsave.cfg");
    if (m_inGame != 0)
        m_field350f = InGroup(&g_netCncsForces, m_roomHost);
}

/* FUNCTION: HGSHELL 0x1011e95d: the names of the mission's players; the base 0x1002a679: the groups, the players,
 * the transports (1.2 also emptied a list of strings at +0x1035 that nothing fills) */
ShellNet::~ShellNet()
{
    for (int i = 0; i < 0x20; i++) {
        if (m_names[i].name != nullptr)
            delete m_names[i].name;
    }
#if 0 /* INTERNET (later) */
    if (m_cookie != 0)
        Cookie_Close();                     /* 0x10119aca */
#endif
    FreeGroups();
    FreePlayers();
#if 0 /* INTERNET (later) */
    WaitBusy();                             /* 0x1002b9cd */
    m_servers.Clear();
#endif
    for (int i = 0; i < 4; i++) {
        if (m_transports[i] != nullptr)
            delete m_transports[i];
    }
}

/* FUNCTION: HGSHELL 0x1002a32f: the wrapper's fields and the transports */
void ShellNet::Startup()
{
    HgNetTransport dir;

    m_sessionKarma = -1;
#if 0 /* INTERNET (later) */
    FILE *file;

    m_server = -1;
    m_serverName[0] = '\0';
    file = fopen("shellnet.ini", "r");      /* the server address 0x10203a88 (only Internet's 0x1002b943 uses it) */
    if (file != nullptr) {
        fscanf(file, "%s", g_netServerAddress);
        fclose(file);
    }
#endif
    /* dpini_SetFile("gtest.ini") (0x1002a3d0): ANET's settings file; the helpers read theirs from hgrc.cfg */
    HgNet_SetLog(1);                        /* dp_enableDebugPrint(1) (0x1002a3da) */
    for (int i = 0; i < 4; i++)
        m_transports[i] = nullptr;
    m_token = 0;
    m_chat = nullptr;
    m_sessionCount = 0;
    m_busy = 0;
    m_listedCount = 0;
    m_status = 0;
    m_inGame = 0;
#if 0 /* INTERNET (later) */
    m_serverList = nullptr;
#endif
    m_serverLost = 0;
    m_drawNow = 1;
#if 0 /* MODEM/SERIAL */
    HgString("AT DT ", 0).ToBytes(m_modemInit);
    m_baud = 0x9600;
    m_phone[0] = '\0';
    m_port = 0;
    m_dialing = 0;
#endif
    memset(&dir, 0, sizeof(dir));
    strcpy(dir.path, "anet");
    m_result = HgNet_EnumTransports(&dir, TransportThunk, this);   /* dpEnumTransports (0x1002a583) */
}

void HGNET_CB ShellNet::TransportThunk(const HgNetTransport *path, const HgNetTransportInfo *info, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnTransport(path, info);
}

/* FUNCTION: HGSHELL 0x1002e06e: a transport kept in its slot by name */
void ShellNet::OnTransport(const HgNetTransport *path, const HgNetTransportInfo *info)
{
    HgString name(info->name, g_shellLanguage);
    int slot;

    if (name.Equals(HgString("Internet", g_shellLanguage)))
        slot = 1;
    else if (name.Equals(HgString("Null Modem", g_shellLanguage)))
        slot = 3;
    else if (name.Equals(HgString("Modem", g_shellLanguage)))
        slot = 2;
    else if (name.Equals(HgString("IPX", g_shellLanguage)))
        slot = 0;
    else
        slot = -1;
    if (slot > -1) {
        ShellNetTransport *record = new ShellNetTransport;

        memcpy(&record->path, path, sizeof(record->path));
        memcpy(&record->info, info, sizeof(record->info));
        m_transports[slot] = record;
    }
}

/* FUNCTION: HGSHELL 0x1002dbb5: the current transport's path */
HgString ShellNet::TransportPath() const
{
    return HgString(m_transports[m_slot]->path.path, g_shellLanguage);
}

/* ---------------------------------------------------------------- the session's life */

/* FUNCTION: HGSHELL 0x1011ee0e */
int ShellNet::Create(int slot)
{
    m_slot = slot;
#if 0 /* INTERNET (later) */
    if (slot == 1)
        CookieConnect();                    /* 0x1011ee52 */
#endif
    m_result = CreateTransport(slot);
    return m_result;
}

/* FUNCTION: HGSHELL 0x1002a794: the network started on a transport. 1.2 also set the global 0x10257170, which
 * nothing reads. */
int ShellNet::CreateTransport(int slot)
{
    int result = 0;
    uint32_t a, b;

    m_slot = slot;
    m_serverLost = 0;
    switch (m_slot) {
    case 0:
        memset(m_commReq, 0, sizeof(m_commReq));
        a = (uint32_t)rand();
        b = (uint32_t)rand();
        m_commReq[1] = a | b << 0x10 | (uint32_t)time(nullptr) | (uint32_t)clock();
        m_commReq[0] = 0x2c;
        /* dpCreate(&dp, transport, &commInitReq, NULL) (0x1002a843): the helpers take only the transport */
        result = HgNet_Create(&m_token, &m_transports[m_slot]->path);
        m_result = result;
        Pump();
        break;
#if 0 /* INTERNET (later) */
    case 1: {
        int best = 0x7fffffff;
        ShellNetServer *chosen = nullptr;

        memset(m_commReq, 0, sizeof(m_commReq));
        a = (uint32_t)rand();
        b = (uint32_t)rand();
        m_commReq[1] = a | b << 0x10 | (uint32_t)time(nullptr) | (uint32_t)clock();
        m_commReq[0] = 0x2c;
        result = HgNet_Create(&m_token, &m_transports[m_slot]->path);     /* dpCreate (0x1002a8e3) */
        m_result = result;
        if (m_result == 0) {
            Pump();
            EnumServers(nullptr);                                           /* 0x1002b786 */
            WaitBusy();
            if (m_servers.First() != 0) {
                do {
                    ShellNetServer *server = static_cast<ShellNetServer *>(m_servers.Get());

                    if (server->rtt < best) {
                        best = server->rtt;
                        chosen = server;
                    }
                } while (m_servers.Next() != 0);
                SetGameServer(&chosen->name);                               /* 0x1002b943 */
                HgNet_GetAppVersion(m_token, m_appParam);                   /* dpGetAppVersion (0x1002a9b1) */
            }
            Pump();
        }
        break;
    }
#endif
#if 0 /* MODEM/SERIAL */
    case 2:
    case 3:
        memset(m_commReq, 0, sizeof(m_commReq));
        a = (uint32_t)rand();
        b = (uint32_t)rand();
        m_commReq[1] = a | b << 0x10 | (uint32_t)time(nullptr) | (uint32_t)clock();
        m_commReq[0] = 0x2c;
        m_commReq[8] = (uint32_t)(uintptr_t)m_modemInit;   /* modeministr */
        m_commReq[7] = (uint32_t)(uintptr_t)m_phone;       /* phonenum */
        m_commReq[3] = m_port;                             /* portnum */
        m_commReq[2] = m_baud;                             /* baud */
        m_commReq[9] = 0;
        if (m_slot == 2)
            m_commReq[10] = m_dialing == 1;                /* dialing_method */
        /* dpCreate (0x1002aa90 modem, 0x1002ab72 null modem): the helpers have no modem or serial transport */
        result = HgNet_Create(&m_token, &m_transports[m_slot]->path);
        m_result = result;
        Pump();
        break;
#endif
    }
    return result;
}

/* FUNCTION: HGSHELL 0x1002abb8 */
int ShellNet::Destroy()
{
    if (m_token != 0) {
        WaitBusy();
        m_result = HgNet_Destroy(m_token);  /* dpDestroy(dp, 0) (0x1002abd9) */
        m_token = 0;
    }
    return m_result;
}

/* FUNCTION: HGSHELL 0x1012294c: the session left, the room's state cleared */
void ShellNet::Close()
{
    m_inGame = 0;
    m_roomHost = 0;
    CloseSession();
    m_launchAsked = 0;
    m_missionSent = 0;
    m_lastType = -1;
    memset(m_briefing, 0, sizeof(m_briefing));
    m_ai[0] = 0;
    m_ai[1] = 0;
    m_becameHost = 0;
    m_simSeen = 0;
}

/* FUNCTION: HGSHELL 0x1002c0c7: dpClose, the groups and players freed, this machine's player cleared, then 100
 * pumps (the listed sessions stay) */
void ShellNet::CloseSession()
{
    WaitBusy();
    m_result = HgNet_Close(m_token);        /* dpClose (0x1002c0df) */
    m_inGame = 0;
    FreeGroups();
    FreePlayers();
    m_own.name = HgString();
    m_own.id = 0;
    m_own.flags = 0;
    m_own.decoded = nullptr;
    for (int i = 0; i < 100; i++)
        Pump();
}

/* FUNCTION: HGSHELL 0x1002eeb0: the pump until the callback the last call waits for came (no time limit, as 1.2) */
void ShellNet::WaitBusy()
{
    while (m_busy != 0)
        Pump();
}

/* FUNCTION: HGSHELL 0x1002b714: the pump for ms milliseconds (1.2: ftime; here the platform's millisecond clock) */
void ShellNet::PumpFor(int ms)
{
    uint32_t start = Plat_TicksMs();

    while ((int)(Plat_TicksMs() - start) < ms)
        Pump();
}

/* FUNCTION: HGSHELL 0x1002dcd1: the pump while reliable messages are not yet acknowledged (Launch) */
void ShellNet::WaitReadyToFreeze()
{
    WaitBusy();
    while (HgNet_ReadyToFreeze(m_token) == HGNET_BUSY)   /* dpReadyToFreeze (0x1002dce7) */
        Pump();
}

/* ---------------------------------------------------------------- sessions */

int HGNET_CB ShellNet::SessionThunk(HgNetSession *s, long *, long, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnSession(s);
    return s != nullptr;
}

int HGNET_CB ShellNet::CreatedThunk(HgNetSession *s, long *, long flags, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnCreated(s, flags);
    return s != nullptr;
}

int HGNET_CB ShellNet::JoinedThunk(HgNetSession *s, long *, long, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnJoined(s);
    return 0;
}

/* FUNCTION: HGSHELL 0x1002ba06: the sessions of a type listed again (the template holds only the type; 1.2 left
 * the rest of it unset) */
void ShellNet::EnumSessions(int16_t type)
{
    HgNetSession filter;

    WaitBusy();
    m_sessionType = type;
    m_sessionCount = 0;
    memset(&filter, 0, sizeof(filter));
    filter.sessionType = (uint16_t)m_sessionType;
    Busy();
    m_result = HgNet_EnumSessions(m_token, &filter, 0, SessionThunk, this);   /* dpEnumSessions (0x1002ba60) */
    Pump();
}

/* FUNCTION: HGSHELL 0x1002e888: a session with players (or a server's) listed; the end clears busy */
void ShellNet::OnSession(HgNetSession *session)
{
    if (session == nullptr) {
        NotBusy();
    } else if (session->currentPlayers > 0 || (session->flags & 8) != 0) {
        if (m_sessionCount < HGNET_MAX_SESSIONS) {  /* see the top */
            memcpy(&m_sessions[m_sessionCount], session, sizeof(HgNetSession));
            m_sessionCount++;
        }
    }
}

/* FUNCTION: HGSHELL 0x1002ba7f */
int ShellNet::SessionCount()
{
    WaitBusy();
    return m_sessionCount;
}

/* FUNCTION: HGSHELL 0x1002bb40 */
void ShellNet::Session(int index, HgNetSession *out)
{
    WaitBusy();
    if (index < 0 || m_sessionCount <= index)
        memset(out, 0, sizeof(HgNetSession));
    else
        memcpy(out, &m_sessions[index], sizeof(HgNetSession));
}

/* FUNCTION: HGSHELL 0x1002bab0: the listed session of a karma; 0 when none */
int ShellNet::ListedSession(HgNetSession *out, int16_t karma)
{
    int i;

    WaitBusy();
    for (i = 0; i < m_sessionCount && m_sessions[i].karma != karma; i++) {
    }
    if (i < m_sessionCount)
        memcpy(out, &m_sessions[i], sizeof(HgNetSession));
    return i < m_sessionCount;
}

/* FUNCTION: HGSHELL 0x1002bb9a: the first listed lobby (kind 1) with room joined, else a lobby created */
void ShellNet::JoinLobby()
{
    int joined;

    WaitBusy();
#if 0 /* INTERNET (later) */
    if (m_slot == 1) {
        for (int i = 0; m_sessionCount == 0 && i < 6; i++) {
            EnumSessions(m_sessionType);
            WaitBusy();
        }
    }
#endif
    joined = 0;
    for (int i = 0; i < m_sessionCount && joined == 0; i++) {
        if (m_sessions[i].dwUser1 == 1 && m_sessions[i].currentPlayers < m_sessions[i].maxPlayers)
            joined = JoinByIndex(i);
    }
    if (joined == 0) {
        HgString lobby("lobby", g_shellLanguage);

        OpenSession(m_sessionType, 0x16, &lobby, 1);
    }
}

/* FUNCTION: HGSHELL 0x1002bcfc */
int ShellNet::JoinByKarma(int16_t karma)
{
    int joined = 0;

    WaitBusy();
    for (int i = 0; i < m_sessionCount && joined == 0; i++) {
        if (m_sessions[i].karma == karma)
            joined = JoinByIndex(i);
    }
    return joined;
}

/* FUNCTION: HGSHELL 0x1002bd70 */
int ShellNet::JoinByName(const HgString *name)
{
    int joined = 0;

    WaitBusy();
    for (int i = 0; i < m_sessionCount && joined == 0; i++) {
        if (HgString(m_sessions[i].sessionName, g_shellLanguage).Equals(*name))
            joined = JoinByIndex(i);
    }
    return joined;
}

/* FUNCTION: HGSHELL 0x10129faa: the room's state cleared, then the join */
int ShellNet::JoinByIndex(int index)
{
    m_rejected = 0;
    m_accepted = 0;
    m_simSeen = 0;
    m_roomHost = 0;
    return Join(index);
}

/* FUNCTION: HGSHELL 0x1002be41: a listed session joined; the wait for the answer */
int ShellNet::Join(int index)
{
    WaitBusy();
    Busy();
    m_sessionKarma = m_sessions[index].karma;
    m_result = HgNet_Open(m_token, &m_sessions[index], JoinedThunk, this);   /* dpOpen (0x1002be94) */
    if (m_result == 0)
        WaitBusy();
    else
        NotBusy();
    Pump();
    return m_result == 0;
}

/* FUNCTION: HGSHELL 0x1002e958: the join's answer (NULL: refused, result 0x15) */
void ShellNet::OnJoined(HgNetSession *session)
{
    if (session == nullptr) {
        m_inGame = 0;
        m_result = 0x15;
    } else {
        m_inGame = (session->dwUser1 & 8) != 0;
    }
    NotBusy();
}

/* FUNCTION: HGSHELL 0x1002c067 (Ghidra's CDialog::CreateIndirect): a channel, kind 2 */
int ShellNet::CreateChannel(int16_t type, int16_t maxPlayers, const HgString *name)
{
    return OpenSession(type, maxPlayers, name, 2);
}

/* FUNCTION: HGSHELL 0x1002c08a: a game, kind 8, 0x1008 with a password */
int ShellNet::CreateGame(int16_t type, int16_t maxPlayers, const HgString *name, int password)
{
    uint32_t kind = 8;

    if (password != 0)
        kind = 0x1008;
    return OpenSession(type, maxPlayers, name, kind);
}

/* FUNCTION: HGSHELL 0x1002bf91: a session created (the session left first by the caller, as 1.2's screens do);
 * the callback is waited for by the next call */
int ShellNet::OpenSession(int16_t type, int16_t maxPlayers, const HgString *name, uint32_t kind)
{
    HgNetSession session;

    WaitBusy();
    memset(&session, 0, sizeof(session));
    session.sessionType = (uint16_t)type;
    session.maxPlayers = maxPlayers;
    name->ToBytes(session.sessionName);
    session.flags = HGNET_SESSION_CREATE;
    session.dwUser1 = (int32_t)kind;
    Busy();
    m_result = HgNet_Open(m_token, &session, CreatedThunk, this);   /* dpOpen (0x1002bffc) */
    if (m_result != 0)
        NotBusy();
    Pump();
    m_inGame = (kind & 7) == 0 || m_result != 0;
    return m_result == 0;
}

/* FUNCTION: HGSHELL 0x1002e8f8: the session created (no NULL test, as 1.2: the helpers never call it with NULL) */
void ShellNet::OnCreated(HgNetSession *session, long)
{
    if (m_sessionCount < HGNET_MAX_SESSIONS) {  /* see the top */
        memcpy(&m_sessions[m_sessionCount], session, sizeof(HgNetSession));
        m_sessionCount++;
    }
    m_sessionKarma = session->karma;
    NotBusy();
}

/* FUNCTION: HGSHELL 0x1002c212: the session's kind (dwUser1) changed (refused off the master, as ANET) */
void ShellNet::SetSessionKind(int32_t kind)
{
    HgNetSession session;
    uint32_t size = sizeof(session);

    m_result = HgNet_GetSessionDesc(m_token, &session, &size);   /* dpGetSessionDesc (0x1002c231) */
    if (m_result == 0) {
        session.dwUser1 = kind;
        m_result = HgNet_SetSessionDesc(m_token, &session, 0);    /* dpSetSessionDesc (0x1002c25b) */
    }
}

/* FUNCTION: HGSHELL 0x10122fd5: a game open (8) or closed (0x18), + 0x1000 with a password */
void ShellNet::SetGameKind(int closed)
{
    int32_t kind;

    if (closed == 0)
        kind = 8;
    else
        kind = 0x18;
    if (m_password.Length() != 0)
        kind |= 0x1000;
    SetSessionKind(kind);
}

/* ---------------------------------------------------------------- players */

void HGNET_CB ShellNet::CreatedPlayerThunk(uint16_t id, char *name, long, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnCreatedPlayer(id, name);
}

void HGNET_CB ShellNet::PilotPlayerThunk(uint16_t id, char *name, long, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnCreatedPlayer(id, name);
}

void HGNET_CB ShellNet::PlayerThunk(uint16_t id, char *name, long, void *ctx)
{
    if (id == HGNET_ID_END)
        static_cast<ShellNet *>(ctx)->OnPlayer(nullptr, 0);
    else
        static_cast<ShellNet *>(ctx)->OnPlayer(name, id);
}

void HGNET_CB ShellNet::ListedPlayerThunk(uint16_t id, char *name, long, void *ctx)
{
    if (id == HGNET_ID_END)
        static_cast<ShellNet *>(ctx)->OnListedPlayer(nullptr, 0);
    else
        static_cast<ShellNet *>(ctx)->OnListedPlayer(name, id);
}

/* FUNCTION: HGSHELL 0x101229ec: a player of a name; as the room's host, its id kept as the host's */
int ShellNet::CreatePlayer(const HgString *name, int roomHost)
{
    int created = CreatePlayerNamed(name);

    if (created != 0 && roomHost != 0) {
        WaitBusy();
        m_roomHost = m_own.id;
    }
    return created;
}

/* FUNCTION: HGSHELL 0x1002c2f9 (busy cleared on a failure: see the top) */
int ShellNet::CreatePlayerNamed(const HgString *name)
{
    char bytes[200];

    WaitBusy();
    name->ToBytes(bytes);
    Busy();
    m_result = HgNet_CreatePlayer(m_token, CreatedPlayerThunk, this, bytes);   /* dpCreatePlayer (0x1002c350) */
    if (m_result != 0)
        NotBusy();
    Pump();
    return m_result == 0;
}

/* FUNCTION: HGSHELL 0x1012742d: this machine's player, named with the pilot's encoded record (busy cleared on a
 * failure and the record built in 25 bytes: see the top) */
int ShellNet::CreatePilotPlayer(ShellPilot *pilot, int roomHost)
{
    uint8_t record[0x19];

    m_missionSent = 0;
    WaitBusy();
    EncodePilot(pilot, record);
    Encode(record);
    Busy();
    m_result = HgNet_CreatePlayer(m_token, PilotPlayerThunk, this, reinterpret_cast<const char *>(record));
    /* dpCreatePlayer (0x10127483) */
    if (m_result != 0)
        NotBusy();
    if (roomHost != 0) {
        WaitBusy();
        m_roomHost = m_own.id;
    }
    return m_result == 0;
}

/* FUNCTION: HGSHELL 0x1012715c: this machine's player renamed with the pilot's new record (25 bytes: see the top) */
void ShellNet::RenamePilot(ShellPilot *pilot)
{
    uint8_t record[0x19];

    WaitBusy();
    EncodePilot(pilot, record);
    Encode(record);
    m_result = HgNet_SetPlayerName(m_token, m_own.id, reinterpret_cast<const char *>(record));
    /* dpSetPlayerName (0x1012719f) */
}

/* FUNCTION: HGSHELL 0x1012a762: this machine's player created */
void ShellNet::OnCreatedPlayer(uint16_t id, const char *name)
{
    m_own.id = id;
    m_own.name = HgString(name, g_shellLanguage);
    m_own.flags = 0;
    m_own.decoded = new uint8_t[0x102];
    Decode(&m_own.name, m_own.decoded);
    Unencode(m_own.decoded);
    NotBusy();
}

/* FUNCTION: HGSHELL 0x1002d42a: the session's players listed again; the ready words and decoded records of the
 * players still there are kept (at most 8: see the top) */
void ShellNet::EnumPlayers()
{
    struct Kept {
        uint16_t id;
        uint32_t flags;
        uint8_t *decoded;
    } kept[8];
    int count;
    int more;

    memset(kept, 0, sizeof(kept));
    count = 0;
    more = m_players.First();
    while (more != 0) {
        ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Get());

        if (count < 8) {
            kept[count].id = player->id;
            kept[count].flags = player->flags;
            kept[count].decoded = player->decoded;
            player->decoded = nullptr;
            count++;
        }
        more = m_players.Next();
    }
    FreePlayers();
    WaitBusy();
    m_listedCount = 0;
    Busy();
    m_result = HgNet_EnumPlayers(m_token, nullptr, PlayerThunk, this, 0x6d6);   /* dpEnumPlayers (0x1002d500) */
    WaitBusy();
    more = m_players.First();
    while (more != 0) {
        ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Get());
        int i;

        for (i = 0; i < count && player->id != kept[i].id; i++) {
        }
        if (i < count) {
            player->flags = kept[i].flags;
            if (kept[i].decoded != nullptr) {
                if (player->decoded != nullptr)
                    delete[] player->decoded;
                player->decoded = kept[i].decoded;
            }
        }
        more = m_players.Next();
    }
    Pump();
}

/* FUNCTION: HGSHELL 0x1012a9ee: a player of the session (NULL: the end) */
void ShellNet::OnPlayer(const char *name, uint16_t id)
{
    ShellNetPlayer *player;

    if (name == nullptr) {
        NotBusy();
        return;
    }
    if (id == m_own.id) {
        player = &m_own;
    } else {
        player = new ShellNetPlayer;
        player->name = HgString(name, g_shellLanguage);
        player->id = id;
        player->flags = 0;
        player->decoded = new uint8_t[0x102];
        Decode(&player->name, player->decoded);
        Unencode(player->decoded);
    }
    m_players.InsertAfter(player);
}

/* FUNCTION: HGSHELL 0x1002d5eb: the players of a listed session (the helpers' first answer is only the end) */
void ShellNet::ListedPlayers(int16_t karma)
{
    int i;

    WaitBusy();
    for (i = 0; i < m_sessionCount && m_sessions[i].karma != karma; i++) {
    }
    if (i < m_sessionCount) {
        m_listedCount = 0;
        Busy();
        m_result = HgNet_EnumPlayers(m_token, &m_sessions[i], ListedPlayerThunk, this, 0x6d6);
        /* dpEnumPlayers (0x1002d680) */
        if (m_result != 0)
            NotBusy();
        WaitBusy();
        Pump();
    }
}

/* FUNCTION: HGSHELL 0x1012ab0a: a player of a listed session (at most 22: see the top; NULL: the end). 1.2 never
 * frees the decoded records of the listed players. */
void ShellNet::OnListedPlayer(const char *name, uint16_t id)
{
    ShellNetPlayer *player;

    if (name == nullptr) {
        NotBusy();
        return;
    }
    if (m_listedCount >= HGNET_MAX_LISTED_PLAYERS)
        return;
    player = &m_listed[m_listedCount];
    player->name = HgString(name, g_shellLanguage);
    player->id = id;
    player->flags = 0;
    player->decoded = new uint8_t[0x102];
    Decode(&player->name, player->decoded);
    Unencode(player->decoded);
    m_listedCount++;
}

/* FUNCTION: HGSHELL 0x1002d6b8 */
int ShellNet::ListedCount()
{
    WaitBusy();
    return m_listedCount;
}

/* FUNCTION: HGSHELL 0x1002d6d4 */
void ShellNet::ListedPlayer(int index, ShellNetPlayer *out)
{
    WaitBusy();
    out->name = m_listed[index].name;
    out->id = m_listed[index].id;
    out->flags = m_listed[index].flags;
    out->decoded = m_listed[index].decoded;
}

/* FUNCTION: HGSHELL 0x10122dab: 1 when every other player's ready byte is set (in a game) */
int ShellNet::AllReady()
{
    int ready = 0;

    if (m_inGame != 0 && m_players.First() != 0) {
        ready = 1;
        do {
            ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Get());

            if (player != &m_own)
                ready = ready != 0 && (player->flags & 0xff) != 0;
            if (ready == 0)
                return 0;
        } while (m_players.Next() != 0);
    }
    return ready;
}

/* FUNCTION: HGSHELL 0x1002d804: the players freed (this machine's record only emptied) */
void ShellNet::FreePlayers()
{
    WaitBusy();
    while (m_players.First() != 0) {
        ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Remove());

        if (player->decoded != nullptr) {
            delete[] player->decoded;
            player->decoded = nullptr;
        }
        if (player != &m_own && player != nullptr)
            delete player;
    }
    m_players.Clear();
}

/* FUNCTION: HGSHELL 0x10122cda: 1 when this machine's player is the room's host */
int ShellNet::IsRoomHost() const
{
    return m_own.id != 0 && m_own.id == m_roomHost;
}

/* FUNCTION: HGSHELL 0x10122c40 */
void ShellNet::SetGearFile(const char *file)
{
    strcpy(m_gearFile, file);
}

/* ---------------------------------------------------------------- the pilot record as a player name */

/* FUNCTION: HGSHELL 0x1011ea4b: the pilot's stats and name in 24 bytes (+0 / +2 words, +4 .. +6 bytes, +7 the
 * name's byte count, +8 the name with its NUL; the buffer is 25 bytes: see the top) */
void ShellNet::EncodePilot(ShellPilot *pilot, uint8_t *out)
{
    int16_t first;

    memset(out, 0, 0x18);
    pilot->Name()->ToBytes(reinterpret_cast<char *>(out + 8));
    out[7] = (uint8_t)pilot->Name()->Bytes();
    first = (int16_t)pilot->Field(4);
    PutWord(out, (uint16_t)first);
    PutWord(out + 2, (uint16_t)((int16_t)pilot->Field(3) - first));
    out[4] = (uint8_t)pilot->Field(7);
    out[5] = (uint8_t)pilot->Field(2);
    out[6] = (uint8_t)pilot->CombatPriority(0);
}

/* FUNCTION: HGSHELL 0x1011ed6a: no NUL in the header (+1 per byte, +0x101 per word, a 0xff low byte as | 0x8000) */
void ShellNet::Encode(uint8_t *record)
{
    for (int i = 0; i < 2; i++) {
        uint16_t word = Word(record + i * 2);

        if ((word & 0xff) == 0xff)
            word |= 0x8000;
        else
            word = (uint16_t)(word + 0x101);
        PutWord(record + i * 2, word);
    }
    record[4]++;
    record[5]++;
    record[6]++;
}

/* FUNCTION: HGSHELL 0x1011eaed: the record back from the name's characters (each word from two characters, the
 * first in the high byte, as 1.2), the pilot name its last +7 characters */
void ShellNet::Decode(const HgString *name, uint8_t *out)
{
    PutWord(out, (uint16_t)(*name->CharAt(0) << 8 | *name->CharAt(1)));
    PutWord(out + 2, (uint16_t)(*name->CharAt(2) << 8 | *name->CharAt(3)));
    out[4] = (uint8_t)*name->CharAt(4);
    out[5] = (uint8_t)*name->CharAt(5);
    out[6] = (uint8_t)*name->CharAt(6);
    out[7] = (uint8_t)*name->CharAt(7);
    name->Right(out[7]).ToBytes(reinterpret_cast<char *>(out + 8));
}

/* FUNCTION: HGSHELL 0x1011ec41 */
void ShellNet::Unencode(uint8_t *record)
{
    for (int i = 0; i < 2; i++) {
        uint16_t word = Word(record + i * 2);

        if ((word & 0x8000) == 0x8000)
            word &= 0x7fff;
        else
            word = (uint16_t)(word - 0x101);
        PutWord(record + i * 2, word);
    }
    record[4]--;
    record[5]--;
    record[6]--;
}

/* ---------------------------------------------------------------- groups */

void HGNET_CB ShellNet::GroupThunk(uint16_t id, char *name, long, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnGroup(id, name);
}

/* the 6-byte context of 0x1002c55b: the session and the group */
struct ShellNetGroupContext {
    ShellNet *net;
    uint16_t group;
};

void HGNET_CB ShellNet::GroupPlayerThunk(uint16_t id, char *name, long, void *ctx)
{
    ShellNetGroupContext *context = static_cast<ShellNetGroupContext *>(ctx);

    context->net->OnGroupPlayer(context->group, id, name);
}

/* FUNCTION: HGSHELL 0x1002c6c7: a group (the master only), its record kept */
void ShellNet::CreateGroup(const HgString *name, uint16_t *id)
{
    char bytes[0x20];

    name->ToBytes(bytes);
    WaitBusy();
    *id = HGNET_ID_END;
    m_result = HgNet_CreateGroup(m_token, id, bytes);   /* dpCreateGroup (0x1002c716) */
    if (m_result == 0) {
        ShellNetGroup *group = new ShellNetGroup;

        group->name = *name;
        group->id = *id;
        m_groups.InsertAfter(group);
    }
    Pump();
}

/* FUNCTION: HGSHELL 0x1002c834: this machine's player added to a group (to the last group's list when the group
 * is not known, as 1.2) */
void ShellNet::JoinGroup(uint16_t group)
{
    WaitBusy();
    m_result = HgNet_AddPlayerToGroup(m_token, group, m_own.id);   /* dpAddPlayerToGroup (0x1002c85c) */
    if (m_result == 0 && m_groups.First() != 0) {
        ShellNetGroup *record;

        do {
            record = static_cast<ShellNetGroup *>(m_groups.Get());
            if (record->id == group)
                break;
        } while (m_groups.Next() != 0);
        record->members.InsertAfter(&m_own);
    }
    Pump();
}

/* FUNCTION: HGSHELL 0x1002c4b9: the groups listed again, then each group's players */
void ShellNet::EnumGroups()
{
    int more;

    FreeGroups();
    WaitBusy();
    Busy();
    m_result = HgNet_EnumGroups(m_token, nullptr, GroupThunk, this, 1000);   /* dpEnumGroups (0x1002c4f1) */
    WaitBusy();
    more = m_groups.First();
    while (more != 0) {
        EnumGroupPlayers(static_cast<ShellNetGroup *>(m_groups.Get())->id);
        more = m_groups.Next();
    }
    Pump();
}

/* FUNCTION: HGSHELL 0x1002e9fa: a group (NULL: the end) */
void ShellNet::OnGroup(uint16_t id, const char *name)
{
    ShellNetGroup *group;

    if (name == nullptr) {
        NotBusy();
        return;
    }
    group = new ShellNetGroup;
    group->id = id;
    group->name = HgString(name, g_shellLanguage);
    m_groups.InsertAfter(group);
}

/* FUNCTION: HGSHELL 0x1002c55b: a group's players listed again (the context freed after the call: see the top) */
void ShellNet::EnumGroupPlayers(uint16_t group)
{
    ShellNetGroupContext *context;

    WaitBusy();
    if (m_groups.First() != 0) {
        ShellNetGroup *record;
        int more = 1;

        do {
            record = static_cast<ShellNetGroup *>(m_groups.Get());
            if (record->id == group)
                break;
            more = m_groups.Next();
        } while (more != 0);
        if (more != 0 && record->members.First() != 0) {
            do {
                ShellNetPlayer *player = static_cast<ShellNetPlayer *>(record->members.Swap(nullptr));

                if (player->decoded != nullptr) {
                    delete[] player->decoded;
                    player->decoded = nullptr;
                }
                if (player != &m_own && player != nullptr)
                    delete player;
            } while (record->members.Next() != 0);
            record->members.Clear();
        }
    }
    context = new ShellNetGroupContext;
    context->net = this;
    context->group = group;
    m_result = HgNet_EnumGroupPlayers(m_token, group, nullptr, GroupPlayerThunk, context, 1000);
    /* dpEnumGroupPlayers (0x1002c6a8) */
    delete context;
    Pump();
}

/* FUNCTION: HGSHELL 0x1012a7f0: a player of a group (the end clears busy); this machine's player is its own
 * record, given its S1 word and named again (0x1012a762) */
void ShellNet::OnGroupPlayer(uint16_t group, uint16_t id, const char *name)
{
    ShellNetGroup *record;

    if (id == HGNET_ID_END) {
        NotBusy();
        return;
    }
    m_groups.First();
    do {
        record = static_cast<ShellNetGroup *>(m_groups.Get());
        if (record->id == group)
            break;
    } while (m_groups.Next() != 0);
    if (record->id == group) {
        int found = 0;
        int more = record->members.First();

        while (more != 0 && static_cast<ShellNetPlayer *>(record->members.Get())->id != id) {
            found = record->members.Next();
            more = found;
        }
        if (found == 0) {
            ShellNetPlayer *player;

            if (id == m_own.id) {
                player = &m_own;
                m_own.flags = m_status;
                OnCreatedPlayer(id, name);
            } else {
                player = new ShellNetPlayer;
                player->id = id;
                player->name = HgString(name, g_shellLanguage);
                player->flags = 0;
                player->decoded = new uint8_t[0x102];
                Decode(&player->name, player->decoded);
                Unencode(player->decoded);
            }
            record->members.InsertAfter(player);
        }
    }
}

/* FUNCTION: HGSHELL 0x1002c7b4: a group's id by name */
int ShellNet::GroupByName(const HgString *name, uint16_t *id)
{
    int found = 0;
    int more;

    WaitBusy();
    more = m_groups.First();
    while (more != 0) {
        ShellNetGroup *group = static_cast<ShellNetGroup *>(m_groups.Get());

        if (name->Equals(group->name)) {
            found = 1;
            *id = group->id;
        }
        if (found != 0)
            break;
        more = m_groups.Next();
    }
    return found;
}

/* FUNCTION: HGSHELL 0x1002ca45: 1 when the player is in the group of that name (in the last group when no group
 * has the name, as 1.2) */
int ShellNet::InGroup(const HgString *name, uint16_t player)
{
    int in = 0;

    if (m_groups.First() != 0) {
        ShellNetGroup *group;

        do {
            group = static_cast<ShellNetGroup *>(m_groups.Get());
            if (group->name.Differs(*name) == 0)
                break;
        } while (m_groups.Next() != 0);
        if (group->members.First() != 0) {
            ShellNetPlayer *member;

            do {
                member = static_cast<ShellNetPlayer *>(group->members.Get());
                if (member->id == player)
                    break;
            } while (group->members.Next() != 0);
            if (member->id == player)
                in = 1;
        }
    }
    return in;
}

/* FUNCTION: HGSHELL 0x1002cdf1: group index's name and id */
void ShellNet::GroupAt(int index, ShellNetGroup *out)
{
    WaitBusy();
    if (index < m_groups.Count()) {
        ShellNetGroup *group;

        m_groups.First();
        for (int i = 0; i < index; i++)
            m_groups.Next();
        group = static_cast<ShellNetGroup *>(m_groups.Get());
        out->name = group->name;
        out->id = group->id;
    }
}

/* FUNCTION: HGSHELL 0x1002ce7e */
int ShellNet::GroupCount()
{
    WaitBusy();
    return m_groups.Count();
}

/* FUNCTION: HGSHELL 0x1002ce9f: a group's member count (0 unknown, -1 without groups) */
int ShellNet::GroupSize(uint16_t group)
{
    int size = -1;

    WaitBusy();
    if (m_groups.First() != 0) {
        ShellNetGroup *record;

        do {
            record = static_cast<ShellNetGroup *>(m_groups.Get());
            if (record->id == group)
                break;
        } while (m_groups.Next() != 0);
        if (record->id == group)
            size = record->members.Count();
        else
            size = 0;
    }
    return size;
}

/* FUNCTION: HGSHELL 0x1002cf38: member index of a group */
void ShellNet::GroupPlayer(uint16_t group, int index, ShellNetPlayer *out)
{
    WaitBusy();
    if (m_groups.First() != 0) {
        ShellNetGroup *record;

        do {
            record = static_cast<ShellNetGroup *>(m_groups.Get());
            if (record->id == group)
                break;
        } while (m_groups.Next() != 0);
        if (record->id == group && index < record->members.Count() && record->members.First() != 0) {
            ShellNetPlayer *member;

            for (int i = 0; i < index; i++)
                record->members.Next();
            member = static_cast<ShellNetPlayer *>(record->members.Get());
            out->name = member->name;
            out->id = member->id;
            out->flags = member->flags;
            out->decoded = member->decoded;
        }
    }
}

/* FUNCTION: HGSHELL 0x1002d8ad: the groups and their members freed (this machine's record only emptied) */
void ShellNet::FreeGroups()
{
    WaitBusy();
    while (m_groups.First() != 0) {
        ShellNetGroup *group = static_cast<ShellNetGroup *>(m_groups.Remove());

        while (group->members.First() != 0) {
            ShellNetPlayer *player = static_cast<ShellNetPlayer *>(group->members.Remove());

            if (player->decoded != nullptr) {
                delete[] player->decoded;
                player->decoded = nullptr;
            }
            if (player != &m_own && player != nullptr)
                delete player;
        }
        if (group != nullptr)
            delete group;
    }
}

/* FUNCTION: HGSHELL 0x10122e49: the room's host picked again: the lowest id of the departed host's side ("CNCS
 * Forces" when cncs is 1) when that side has players, else of the other side */
void ShellNet::RepickHost(int cncs)
{
    uint16_t lowestCncs = 0;
    uint16_t lowestOther = 0;

    m_groups.First();
    do {
        ShellNetGroup *group = static_cast<ShellNetGroup *>(m_groups.Get());
        int isCncs = group->name.Equals(g_netCncsForces);
        int more = group->members.First();

        while (more != 0) {
            uint16_t id = static_cast<ShellNetPlayer *>(group->members.Get())->id;

            if (isCncs == 0) {
                if (lowestOther == 0 || id < lowestOther)
                    lowestOther = id;
            } else if (lowestCncs == 0 || id < lowestCncs) {
                lowestCncs = id;
            }
            more = group->members.Next();
        }
    } while (m_groups.Next() != 0);
    if ((cncs == 1 && lowestCncs != 0) || lowestOther == 0)
        m_roomHost = lowestCncs;
    else
        m_roomHost = lowestOther;
    if (m_roomHost == m_own.id)
        m_becameHost = 1;
}

/* ---------------------------------------------------------------- messages sent */

/* FUNCTION: HGSHELL 0x1002d03e: "S0", a chat line (unreliable 0xf9 bytes, reliable 0xf4), also shown here */
void ShellNet::SendChat(uint16_t to, const HgString *text, int reliable)
{
    WaitBusy();
    if (reliable == 0) {
        uint8_t message[0x101];

        memset(message, 0, sizeof(message));
        PutWord(message, 0x3053);
        text->ToBytes(reinterpret_cast<char *>(message + 2));
        m_result = HgNet_Send(m_token, m_own.id, to, HGNET_SEND_UNRELIABLE, message, 0xf9);   /* dpSend (0x1002d0d3) */
    } else {
        uint8_t message[0xfc];

        memset(message, 0, sizeof(message));
        PutWord(message, 0x3053);
        text->ToBytes(reinterpret_cast<char *>(message + 2));
        m_result = HgNet_Send(m_token, m_own.id, to, HGNET_SEND_RELIABLE, message, 0xf4);     /* dpSend (0x1002d145) */
    }
    if (m_chat != nullptr) {
        m_chat->Append(new HgString(*text));
        if (m_drawNow != 0)
            m_chat->Draw();
    }
    Pump();
}

/*
 * FUNCTION: HGSHELL 0x1002dd2b: the chat line the session's lines go to (null: none). A line that shows the server
 * (only the Internet lobby's) gets "Server:  " and the server's name (Internet, later), then "Channel:  " and the
 * current session's name when it is listed, drawn now when allowed.
 */
void ShellNet::AttachChat(ShellChatLine *line)
{
    HgNetSession session;

    m_chat = line;
    if (line == nullptr || line->ShowsServer() == 0)
        return;
#if 0 /* INTERNET (later) */
    line->Append(new HgString(HgString(Text_Lookup(g_shellText, "Server:  "), g_shellLanguage) +
                              HgString(m_serverName, g_shellLanguage)));
#endif
    if (ListedSession(&session, m_sessionKarma) != 0)
        line->Append(new HgString(HgString(Text_Lookup(g_shellText, "Channel:  "), g_shellLanguage) +
                                  HgString(session.sessionName, g_shellLanguage)));
    if (m_drawNow != 0)
        line->Draw();
}

/* FUNCTION: HGSHELL 0x1002daf8: "S1", this machine's status word (ready) to every player */
void ShellNet::SendStatus(uint32_t status)
{
    uint8_t message[8];

    WaitBusy();
    m_status = status;
    m_own.flags = m_status;
    PutWord(message, 0x3153);
    PutWord(message + 2, m_own.id);
    PutDword(message + 4, m_status);
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_UNRELIABLE, message, 8);   /* dpSend (0x1002db8d) */
    Pump();
}

/* FUNCTION: HGSHELL 0x1002d9ad: a player's ready mark: this machine's status word; another player's, 1 when its
 * status word is 1; 0 for a player not in the list (or with no players) */
uint32_t ShellNet::ReadyOf(uint16_t id)
{
    ShellNetPlayer *player;

    if (m_players.First() == 0)
        return 0;
    if (id == m_own.id)
        return m_status;
    do {
        player = static_cast<ShellNetPlayer *>(m_players.Get());
        if (player->id == id)
            break;
    } while (m_players.Next() != 0);
    if (player->id != id)
        return 0;
    return player->flags == 1;
}

/* FUNCTION: HGSHELL 0x10128e3a: "H5", the password accepted */
void ShellNet::SendAccept(uint16_t to)
{
    uint8_t message[8];

    WaitBusy();
    PutWord(message, 0x3548);
    m_result = HgNet_Send(m_token, m_own.id, to, HGNET_SEND_RELIABLE, message, 2);   /* dpSend (0x10128e70) */
    Pump();
}

/* FUNCTION: HGSHELL 0x10128f1b: "H4", rejected from the room */
void ShellNet::SendReject(uint16_t to)
{
    uint8_t message[8];

    WaitBusy();
    PutWord(message, 0x3448);
    m_result = HgNet_Send(m_token, m_own.id, to, HGNET_SEND_RELIABLE, message, 2);   /* dpSend (0x10128f51) */
    Pump();
}

/* FUNCTION: HGSHELL 0x10129220: "H3", the AI of each side */
void ShellNet::SendAi()
{
    uint8_t message[10];

    WaitBusy();
    PutWord(message, 0x3348);
    PutDword(message + 2, (uint32_t)m_ai[0]);
    PutDword(message + 6, (uint32_t)m_ai[1]);
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_RELIABLE, message, 10);   /* dpSend (0x1012926b) */
    Pump();
}

/* FUNCTION: HGSHELL 0x10129605: "H8", this machine's after-action report (once: not after "HA") */
void ShellNet::SendReport(int32_t a, int32_t b)
{
    uint8_t message[0x16];

    if (m_resultDone != 0)
        return;
    WaitBusy();
    m_simSeen = 0;
    m_won[0] = a;
    m_won[1] = b;
    m_reported = 1;
    PutWord(message, 0x3848);
    PutDword(message + 2, (uint32_t)a);
    PutDword(message + 6, (uint32_t)b);
    PutWord(message + 0xa, m_kills[0]);
    PutWord(message + 0xc, m_kills[1]);
    memcpy(message + 0xe, m_stats, 8);
    m_own.flags = (uint32_t)a << 8 | (uint32_t)b << 0x10 | 0x80000000u;
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_RELIABLE, message, 0x16);   /* dpSend (0x1012971f) */
    Pump();
}

/* FUNCTION: HGSHELL 0x101298b6: "HA", the game's result (the room's host, once), then the host picked again and
 * the game open again */
void ShellNet::SendResult()
{
    uint8_t message[0x12];

    if (m_resultDone != 0)
        return;
    WaitBusy();
    TallyResults();
    PutWord(message, 0x4148);
    PutDword(message + 6, (uint32_t)m_won[0]);
    PutDword(message + 0xa, (uint32_t)m_won[1]);
    PutDword(message + 2, (uint32_t)m_field350b);
    PutWord(message + 0xe, m_kills[0]);
    PutWord(message + 0x10, m_kills[1]);
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_RELIABLE, message, 0x12);   /* dpSend (0x10129941) */
    m_resultDone = 1;
    Pump();
    RepickHost(m_field350b);
    m_becameHost = 0;
    SendStatus(0);
#if 0 /* INTERNET (later) */
    CookieReport();                         /* 0x1012a0a9: 'R' to the COOKIE.INI stats server */
#endif
    SetGameKind(0);
}

/* FUNCTION: HGSHELL 0x1011eed5: which side won, from the players' report bits (+0x350b: the room's host's side
 * is "CNCS Forces"'s when both or neither won) */
void ShellNet::TallyResults()
{
    int hostCncs = InGroup(&g_netCncsForces, m_roomHost);
    int more;

    m_field350b = hostCncs;
    if (m_resultDone != 0)
        return;
    more = m_players.First();
    while (more != 0) {
        ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Get());

        if ((player->flags & 0xff00) == 0) {
            if ((player->flags & 0xff0000) != 0)
                m_won[1] = 1;
        } else {
            m_won[0] = 1;
        }
        more = m_players.Next();
    }
    if (m_won[0] == m_won[1])
        m_field350b = hostCncs == 0;
    else
        m_field350b = m_won[0];
}

/* FUNCTION: HGSHELL 0x10129aa0: "H6", the password (+0x34cf, set from string 0xf first) to the room's host */
void ShellNet::SendPassword()
{
    uint8_t message[0x6c];

    WaitBusy();
    PutWord(message, 0x3648);
    m_password.ToBytes(reinterpret_cast<char *>(message + 2));
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_RELIABLE, message, 0x66);   /* dpSend (0x10129aeb) */
    Pump();
}

/* FUNCTION: HGSHELL 0x10129b68: "H2", the room's mission (kept for later resends) */
void ShellNet::SendMission(int32_t type, int32_t priority, int32_t seed, const void *territory)
{
    uint8_t message[0x5a];

    if (m_token == 0)
        return;
    WaitBusy();
    m_type = type;
    m_priority = priority;
    m_seed = seed;
    memcpy(m_territory, territory, sizeof(m_territory));
    PutWord(message, 0x3248);
    PutDword(message + 2, (uint32_t)type);
    message[6] = (uint8_t)priority;
    PutDword(message + 7, (uint32_t)seed);
    message[0xb] = (uint8_t)m_missionsLeft;
    message[0x58] = (uint8_t)m_ai[0];
    message[0x59] = (uint8_t)m_ai[1];
    memcpy(message + 0xc, territory, 0x4c);
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_RELIABLE, message, 0x5a);   /* dpSend (0x10129c2c) */
    m_missionSent = 1;
    Pump();
}

/* FUNCTION: HGSHELL 0x10129ce4: "H2" again (once one was sent) */
void ShellNet::ResendMission(int reliable)
{
    uint8_t message[0x5a];

    WaitBusy();
    if (m_missionSent == 0)
        return;
    PutWord(message, 0x3248);
    PutDword(message + 2, (uint32_t)m_type);
    message[6] = (uint8_t)m_priority;
    PutDword(message + 7, (uint32_t)m_seed);
    message[0xb] = (uint8_t)m_missionsLeft;
    message[0x58] = (uint8_t)m_ai[0];
    message[0x59] = (uint8_t)m_ai[1];
    memcpy(message + 0xc, m_territory, 0x4c);
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, reliable != 0, message, 0x5a);   /* dpSend (0x10129d9f) */
    Pump();
}

/* FUNCTION: HGSHELL 0x10129f2b: "H0", the launch (after the mission once more, reliably) */
void ShellNet::SendLaunch()
{
    uint8_t message[10];

    ResendMission(1);
    WaitBusy();
    m_launchAsked = 1;
    PutWord(message, 0x3048);
    PutDword(message + 2, (uint32_t)m_ai[0]);
    PutDword(message + 6, (uint32_t)m_ai[1]);
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_RELIABLE, message, 10);   /* dpSend (0x10129f8d) */
    Pump();
}

/*
 * FUNCTION: HGSHELL 0x10128fb6: "H1", this machine's gear file (the GDF's whole model data: see the top) and skill
 * bits to everyone, reliably; its record (id, skill bits, length, the model data; 0xf0 bytes at least) kept with the
 * others' (+0x362f). A gear file that cannot be read sends no model
 * data (1.2 read through the null file).
 */
void ShellNet::SendGear(const char *file, uint32_t skills)
{
    std::unique_ptr<uint8_t[]> message;
    uint32_t messageSize;
    uint8_t *record;
    ShellGdf *gdf;
    uint32_t length = 0;

    gdf = Gdf_Load(file);
    WaitBusy();
    if (gdf != nullptr && gdf->extra != nullptr)
        length = gdf->extraSize;
    if (length > 0xffff)        /* the message's length word (see the top) */
        length = 0xffff;
    messageSize = 10 + length < 0xf0 ? 0xf0 : 10 + length;    /* 1.2's 0xf0 at least */
    message.reset(new uint8_t[messageSize]);
    memset(message.get(), 0, messageSize);
    PutWord(message.get(), 0x3148);
    PutWord(message.get() + 2, m_own.id);
    PutDword(message.get() + 4, skills);
    PutWord(message.get() + 8, (uint16_t)length);
    if (length != 0)
        memcpy(message.get() + 10, gdf->extra, length);
    record = new uint8_t[messageSize];
    memset(record, 0, messageSize);
    PutWord(record, m_own.id);
    PutDword(record + 2, skills);
    PutDword(record + 6, length);
    if (length != 0)
        memcpy(record + 10, gdf->extra, length);
    m_gears.InsertAfter(record);
    m_result = HgNet_Send(m_token, m_own.id, HGNET_ID_ALL, HGNET_SEND_RELIABLE, message.get(), messageSize);   /* dpSend (0x101290d4) */
    Gdf_Free(gdf);
    Pump();
}

/* FUNCTION: HGSHELL 0x10123021: the H1 record of that number in the list, null past its end */
const uint8_t *ShellNet::GearRecord(int index)
{
    const uint8_t *record = nullptr;
    int more = m_gears.First();

    if (more != 0) {
        record = static_cast<const uint8_t *>(m_gears.Get());
        for (int i = 0; i < index; i++) {
            more = m_gears.Next();
            if (more != 1)
                break;
            record = static_cast<const uint8_t *>(m_gears.Get());
        }
        if (more == 0)
            record = nullptr;
    }
    return record;
}

/* FUNCTION: HGSHELL 0x10122d26: 1 when the room's host is in the CNCS group */
int ShellNet::RoomHostCncs()
{
    return InGroup(&g_netCncsForces, m_roomHost);
}

/* FUNCTION: HGSHELL 0x10123cba: the average combat priority (the decoded record's byte 6) of a group's members, 0
 * for an empty group (a member without a decoded record counts 0: 1.2 read through null) */
int ShellNet::GroupLevel(ShellNetGroup *group)
{
    int sum = 0;

    if (group->members.First() == 0)
        return 0;
    do {
        const ShellNetPlayer *member = static_cast<const ShellNetPlayer *>(group->members.Get());

        if (member->decoded != nullptr)
            sum += member->decoded[6];
    } while (group->members.Next() != 0);
    return sum / group->members.Count();
}

/* FUNCTION: HGSHELL 0x10128577: count records of 0x1e bytes in id order (+0x18); the unit slots (+0x1a) stay where
 * they were */
void ShellNet::SortPlayers(uint8_t *players, int count)
{
    uint8_t swap[0x1e];

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - (i + 1); j++) {
            uint8_t *a = players + j * 0x1e;
            uint8_t *b = players + (j + 1) * 0x1e;

            if (Word(b + 0x18) < Word(a + 0x18)) {
                uint16_t slot = Word(a + 0x1a);

                memcpy(swap, a, 0x1e);
                memcpy(a, b, 0x1e);
                memcpy(b, swap, 0x1e);
                PutWord(a + 0x1a, Word(b + 0x1a));
                PutWord(b + 0x1a, slot);
            }
        }
    }
}

/*
 * FUNCTION: HGSHELL 0x10127d36: NMSAVE.CFG's 0x66-byte header and its players' 0x1e-byte records (*players, null
 * without players): +0 the helpers' session token (decision 8a; 1.2 ANET's dp_t *), +4 the players' count, +8 this
 * machine's record, +0xc the record of the lowest id, +0x10 0 (1.2 the records' heap pointer, which nothing reads
 * from the file), +0x14 the word 0x12, +0x20 the transport's slot, +0x21 / +0x22 the sides' counts (+0x1055 /
 * +0x1059, this machine's side first), +0x23 the missions left, +0x24 the next mission's type, +0x25 the region,
 * +0x26 the transport's path. The records: the first group's members, then the second's, each group in id order:
 * the decoded pilot name, +0x18 the id, +0x1a the unit slot (the first group's from 0, the second's after the first
 * group's players and AI), +0x1c 1 for the CNCS group, +0x1d the rank (decoded record byte 5). When both sides have
 * players and the room's host is CNCS with the first record AST (or the host AST with the first record CNCS), the
 * leading side's slots go after the other's players and AI.
 */
void ShellNet::MakeNmsaveHeader(uint8_t *header, uint8_t **out)
{
    uint8_t *players = nullptr;
    int32_t count;

    memset(header, 0, 0x66);
    PutDword(header, m_token);
    count = m_players.Count();
    PutDword(header + 4, (uint32_t)count);
    switch (m_slot) {
    case 0:
        header[0x20] = 0;
        break;
    case 1:
        header[0x20] = 1;
        break;
    case 2:
        header[0x20] = 2;
        break;
    case 3:
        header[0x20] = 3;
        break;
    }
    if (count != 0) {
        ShellNetGroup *group;
        int index = 0;
        int16_t slot = 0;
        int first = 0;
        int ownFound = 0;
        int hostCncs = 0;       /* 1.2: unset when the room's host is in neither group */
        int cncs;
        int own;
        uint16_t lowest = 0;

        players = new uint8_t[(size_t)count * 0x1e];
        memset(players, 0, (size_t)count * 0x1e);
        m_groups.First();
        group = static_cast<ShellNetGroup *>(m_groups.Get());
        cncs = group->name.Equals(g_netCncsForces) != 0;
        if (group->members.First() != 0) {
            do {
                const ShellNetPlayer *member = static_cast<const ShellNetPlayer *>(group->members.Get());

                if (m_own.id == member->id)
                    ownFound = 1;
                if (member->id == m_roomHost)
                    hostCncs = cncs == 1;
                if (index < count) {    /* see the top */
                    uint8_t *record = players + index * 0x1e;

                    if (member->decoded != nullptr) {
                        strncpy(reinterpret_cast<char *>(record), reinterpret_cast<const char *>(member->decoded + 8),
                                0x17);
                        record[0x1d] = member->decoded[5];
                    }
                    PutWord(record + 0x18, member->id);
                    record[0x1c] = (uint8_t)cncs;
                    PutWord(record + 0x1a, (uint16_t)slot);
                }
                index++;
                slot++;
            } while (group->members.Next() != 0);
            first = index < count ? index : count;
            SortPlayers(players, first);
        }
        slot = (int16_t)(slot + (ownFound == 0 ? (int16_t)m_ai[1] : (int16_t)m_ai[0]));
        m_groups.Next();
        group = static_cast<ShellNetGroup *>(m_groups.Get());
        cncs = group->name.Equals(g_netCncsForces) != 0;
        if (group->members.First() != 0) {
            do {
                const ShellNetPlayer *member = static_cast<const ShellNetPlayer *>(group->members.Get());

                if (member->id == m_roomHost)
                    hostCncs = cncs == 1;
                if (index < count) {
                    uint8_t *record = players + index * 0x1e;

                    if (member->decoded != nullptr) {
                        strncpy(reinterpret_cast<char *>(record), reinterpret_cast<const char *>(member->decoded + 8),
                                0x17);
                        record[0x1d] = member->decoded[5];
                    }
                    PutWord(record + 0x18, member->id);
                    record[0x1c] = (uint8_t)cncs;
                    PutWord(record + 0x1a, (uint16_t)slot);
                }
                index++;
                slot++;
            } while (group->members.Next() != 0);
            SortPlayers(players + first * 0x1e, (index < count ? index : count) - first);
        }
        for (own = 0; own < count - 1 && Word(players + own * 0x1e + 0x18) != m_own.id; own++) {
        }
        PutDword(header + 8, (uint32_t)own);
        for (int i = 0; i < count; i++) {
            uint16_t id = Word(players + i * 0x1e + 0x18);

            if (lowest == 0 || id < lowest) {
                PutDword(header + 0xc, (uint32_t)i);
                lowest = id;
            }
        }
        PutWord(header + 0x14, 0x12);
        if (players[own * 0x1e + 0x1c] == 1) {
            header[0x21] = (uint8_t)m_side1055;
            header[0x22] = (uint8_t)m_side1059;
        } else {
            header[0x22] = (uint8_t)m_side1055;
            header[0x21] = (uint8_t)m_side1059;
        }
        header[0x23] = (uint8_t)m_missionsLeft;
        header[0x24] = (uint8_t)m_type;
        header[0x25] = (uint8_t)m_region;
        if (m_slot >= 0 && m_slot < 4 && m_transports[m_slot] != nullptr)   /* 1.2 read any slot */
            strncpy(reinterpret_cast<char *>(header + 0x26), m_transports[m_slot]->path.path, 0x3f);
        if (players[0x1c] != players[(count - 1) * 0x1e + 0x1c]) {
            int16_t otherAi;    /* 1.2 [ebp-0x1c] */
            int16_t ownAi;      /* 1.2 [ebp-0x60] */
            int lead;

            if (players[own * 0x1e + 0x1c] == 0) {
                otherAi = (int16_t)m_ai[1];
                ownAi = (int16_t)m_ai[0];
            } else {
                otherAi = (int16_t)m_ai[0];
                ownAi = (int16_t)m_ai[1];
            }
            if (hostCncs != 0 && players[0x1c] == 0) {
                for (lead = 0; players[lead * 0x1e + 0x1c] == 0; lead++) {
                }
                for (int i = 0; i < count; i++) {
                    if (i < lead)
                        PutWord(players + i * 0x1e + 0x1a, (uint16_t)(i + otherAi + (count - lead)));
                    else
                        PutWord(players + i * 0x1e + 0x1a, (uint16_t)(i - lead));
                }
            } else if (hostCncs == 0 && players[0x1c] == 1) {
                for (lead = 0; players[lead * 0x1e + 0x1c] == 1; lead++) {
                }
                for (int i = 0; i < count; i++) {
                    if (i < lead)
                        PutWord(players + i * 0x1e + 0x1a, (uint16_t)(i + ownAi + (count - lead)));
                    else
                        PutWord(players + i * 0x1e + 0x1a, (uint16_t)(i - lead));
                }
            }
        }
    }
    *out = players;
}

/* a unit record's text field: at most size - 1 bytes and the NUL (1.2: strcpy) */
static void PutText(uint8_t *field, const char *text, size_t size)
{
    strncpy(reinterpret_cast<char *>(field), text, size - 1);
    field[size - 1] = 0;
}

/* the AI gears of a side by the average combat priority of the other's players (0 .. 0x1a), 9-byte names */
static const char g_netNorthAiGears[0x1b][9] = {    // 0x101c59d8
    "GDHUNTER", "GDHUNTER", "GDHUNTER", "GDHUNTER", "GDHUNTER", "GFJAGUAR", "GFJAGUAR", "GFJAGUAR", "GCGRIZLY",
    "GCGRIZLY", "GCGRIZLY", "GCGRIZLY", "GCGRIZLY", "GEHUNTER", "GEHUNTER", "GEHUNTER", "GEHUNTER", "GEHUNTER",
    "SAMAMOTH", "SAMAMOTH", "SAMAMOTH", "SAMAMOTH", "GGKODIAK", "GGKODIAK", "GGKODIAK", "GGKODIAK", "GGKODIAK"};
static const char g_netSouthAiGears[0x1b][9] = {    // 0x101c5ad0
    "GRJAGERA", "GRJAGERA", "GRJAGERA", "GRJAGERA", "GOGILA0A", "GOGILA0A", "GNMAMBAA", "GNMAMBAA", "GNMAMBAA",
    "GTSCOBRA", "GTSCOBRA", "GTSCOBRA", "GTSCOBRA", "GPGMAMBA", "GPGMAMBA", "GPGMAMBA", "SNNAGA0A", "SNNAGA0A",
    "SNNAGA0A", "SNNAGA0A", "SNNAGA0A", "SNNAGA0A", "GSKCOBRA", "GSKCOBRA", "GSKCOBRA", "GSKCOBRA", "GSKCOBRA"};

/* the two sides' units files when neither is this machine's USERSTAR.BWD (made with the language at start, 0) */
static HgString g_netEn00Star("EN00STAR.BWD", 0);   // 0x10257578
static HgString g_netEn01Star("EN01STAR.BWD", 0);   // 0x10257618

/*
 * FUNCTION: HGSHELL 0x1012331a: the mission's files, on every machine (the "H0" handler and the host's Launch):
 * this machine's gear file sent ("H1", the room's gear file +0x3517 and the skill bits +0x1065), the session pumped
 * until every player's H1 record is in, the AI levels taken (the CNCS group's average combat priority picks the
 * South AI's gear, the AST group's the North AI's), NMSAVE.CFG's header made (0x10127d36); then the units files:
 * for mission type 0xd, EN00STAR.BWD .. EN07STAR.BWD, one per unit slot of the first eight players (the leader
 * flag set, the slot as the side byte; a file without a player stays empty); otherwise the CNCS players (the
 * highest rank the leader) and the North AI ("North AI %d", the North AI gear), then the AST players and the South
 * AI the same, each side to USERSTAR.BWD when only one side has players, else to EN00STAR.BWD / EN01STAR.BWD by the
 * room's host's side. The unit records: +4 the side flag, +5 the leader flag, +6 2 for an AI, +0x18 0x4006, +0x1a
 * 0x400, +0x1c "GEAR%04d" with the id (the gear files Launch writes) or the AI gear, +0x2e and +0x44 the name.
 * Then NMSAVE.CFG: the header and the players' records (0x1011df27).
 */
void ShellNet::WriteNmsave()
{
    ShellUnitFile north;
    ShellUnitFile south;
    ShellNetGroup *group;
    uint8_t header[0x66];
    uint8_t *players = nullptr;
    uint8_t unit[0x5a];
    char file[0x10];
    int32_t count;
    int32_t own;
    int northLevel;         /* 1.2 [ebp-0x140] */
    int southLevel;         /* 1.2 [ebp-0x100] */
    int northAi;
    int southAi;
    int northLeader = -1;
    int southLeader = -1;
    uint8_t northRank = 0;
    uint8_t southRank = 0xb;
    int hostCncs = 0;       /* 1.2: unset when the room's host is not among the players */
    int oneSide;
    FILE *out;

    SendGear(m_gearFile, m_skillBits);
    do {
        Pump();
    } while (m_gears.Count() < m_players.Count());
    m_groups.First();
    group = static_cast<ShellNetGroup *>(m_groups.Get());
    if (group->name.Equals(g_netCncsForces) != 0) {
        southLevel = GroupLevel(group);
        m_groups.Next();
        northLevel = GroupLevel(static_cast<ShellNetGroup *>(m_groups.Get()));
    } else {
        northLevel = GroupLevel(group);
        m_groups.Next();
        southLevel = GroupLevel(static_cast<ShellNetGroup *>(m_groups.Get()));
    }
    if (northLevel > 0x1a)      /* see the top: 1.2 read past the tables */
        northLevel = 0x1a;
    if (southLevel > 0x1a)
        southLevel = 0x1a;
    MakeNmsaveHeader(header, &players);
    count = (int32_t)Dword(header + 4);
    own = (int32_t)Dword(header + 8);
    if (players != nullptr) {   /* 1.2 read through null without players */
        if (players[own * 0x1e + 0x1c] == 1) {
            northAi = m_ai[0];
            southAi = m_ai[1];
        } else {
            southAi = m_ai[0];
            northAi = m_ai[1];
        }
        for (int i = 0; i < count; i++) {
            const uint8_t *record = players + i * 0x1e;

            if (Word(record + 0x18) == m_roomHost)
                hostCncs = record[0x1c] == 1;
            if (record[0x1c] == 1) {
                if (northLeader == -1 || record[0x1d] > northRank) {
                    northLeader = i;
                    northRank = record[0x1d];
                }
            } else if (southLeader == -1 || record[0x1d] > southRank) {
                southLeader = i;
                southRank = record[0x1d];
            }
        }
        oneSide = northLeader == -1 || southLeader == -1;
        memset(unit, 0, sizeof(unit));
        unit[4] = hostCncs != 0 ? 0 : 1;
        unit[6] = 0;
        PutWord(unit + 0x18, 0x4006);
        PutWord(unit + 0x1a, 0x400);
        if (m_type == 0xd) {
            unit[5] = 1;
            for (int i = 0; i < 8; i++) {
                int number = i;

                north.Begin();
                if (i < count) {
                    const uint8_t *record = players + i * 0x1e;

                    unit[4] = record[0x1a];
                    number = unit[4];
                    snprintf(reinterpret_cast<char *>(unit + 0x1c), 0x12, "GEAR%04d", Word(record + 0x18));
                    PutText(unit + 0x2e, reinterpret_cast<const char *>(record), 0x16);
                    PutText(unit + 0x44, reinterpret_cast<const char *>(record), 0x16);
                    north.AddUnit(unit);
                }
                snprintf(file, sizeof(file), "EN0%dSTAR.BWD", number);
                north.Write(HgString(file, 0));
            }
        } else {
            if (northLeader != -1) {
                north.Begin();
                for (int i = 0; i < count; i++) {
                    const uint8_t *record = players + i * 0x1e;

                    if (record[0x1c] != 1)
                        continue;
                    unit[5] = i == northLeader ? 1 : 0;
                    snprintf(reinterpret_cast<char *>(unit + 0x1c), 0x12, "GEAR%04d", Word(record + 0x18));
                    PutText(unit + 0x2e, reinterpret_cast<const char *>(record), 0x16);
                    PutText(unit + 0x44, reinterpret_cast<const char *>(record), 0x16);
                    north.AddUnit(unit);
                }
                PutText(unit + 0x1c, g_netNorthAiGears[northLevel], 0x12);
                unit[5] = 0;
                unit[6] = 2;
                for (int i = 0; i < northAi; i++) {
                    snprintf(reinterpret_cast<char *>(unit + 0x2e), 0x16, "North AI %d", i);
                    PutText(unit + 0x44, reinterpret_cast<const char *>(unit + 0x2e), 0x16);
                    north.AddUnit(unit);
                }
                if (oneSide != 0)
                    north.Write(HgString("USERSTAR.BWD", g_shellLanguage));
                else if (hostCncs == 0)
                    north.Write(g_netEn01Star);
                else
                    north.Write(g_netEn00Star);
            }
            unit[4] = hostCncs != 0 ? 1 : 0;
            unit[6] = 0;
            if (southLeader != -1) {
                south.Begin();
                for (int i = 0; i < count; i++) {
                    const uint8_t *record = players + i * 0x1e;

                    if (record[0x1c] != 0)
                        continue;
                    unit[5] = i == southLeader ? 1 : 0;
                    snprintf(reinterpret_cast<char *>(unit + 0x1c), 0x12, "GEAR%04d", Word(record + 0x18));
                    PutText(unit + 0x2e, reinterpret_cast<const char *>(record), 0x16);
                    PutText(unit + 0x44, reinterpret_cast<const char *>(record), 0x16);
                    south.AddUnit(unit);
                }
                PutText(unit + 0x1c, g_netSouthAiGears[southLevel], 0x12);
                unit[5] = 0;
                unit[6] = 2;
                for (int i = 0; i < southAi; i++) {
                    snprintf(reinterpret_cast<char *>(unit + 0x2e), 0x16, "South AI %d", i);
                    PutText(unit + 0x44, reinterpret_cast<const char *>(unit + 0x2e), 0x16);
                    south.AddUnit(unit);
                }
                if (oneSide != 0)
                    south.Write(HgString("USERSTAR.BWD", g_shellLanguage));
                else if (hostCncs == 0)
                    south.Write(g_netEn00Star);
                else
                    south.Write(g_netEn01Star);
            }
        }
    }
    out = fopen("nmsave.cfg", "wb");        /* 0x1011df27 */
    if (out != nullptr) {
        /* the file in its own layout (src/net/nmsave.h): the fields read from
           1.2's header and records, which MakeNmsaveHeader still builds as 1.2 did */
        NmSaveHeader h;
        uint8_t buf[NMSAVE_HEADER_SIZE];

        memset(&h, 0, sizeof(h));
        h.token = Dword(header);
        h.count = (uint32_t)count;
        h.own = Dword(header + 8);
        h.slot = header[0x20];
        h.sides[0] = header[0x21];
        h.sides[1] = header[0x22];
        h.missionsLeft = header[0x23];
        h.nextType = header[0x24];
        h.region = header[0x25];
        memcpy(h.path, header + 0x26, NMSAVE_PATH_SIZE);
        NmSave_EncodeHeader(buf, &h);
        fwrite(buf, NMSAVE_HEADER_SIZE, 1, out);
        for (int i = 0; players != nullptr && i < count; i++) {
            const uint8_t *r = players + i * 0x1e;
            NmSavePlayer p;
            uint8_t rec[NMSAVE_PLAYER_SIZE];

            memcpy(p.name, r, NMSAVE_NAME_SIZE);
            p.id = Word(r + 0x18);
            p.slot = Word(r + 0x1a);
            p.side = r[0x1c];
            NmSave_EncodePlayer(rec, &p);
            fwrite(rec, NMSAVE_PLAYER_SIZE, 1, out);
        }
        fclose(out);
    }
    delete[] players;                       /* 0x10128e13 */
}

/*
 * FUNCTION: HGSHELL 0x101230b1: after a mission (0x27, once): eight of HGCAR.CFG's statistics bytes kept (+0x3647 ..
 * +0x364e, sent with "H8"), and this side's kill mask (+0x34ef for CNCS, +0x34f1 for AST) gets a bit for each of
 * hgmsn.cfg's objectives done (at most the record's 1024 objectives: 1.2 read past it)
 */
void ShellNet::SetStats(int cncs, const uint8_t *missions, const uint8_t *career)
{
    int32_t count = (int32_t)Dword(missions + 4);

    m_stats[0] = career[0x126];
    m_stats[1] = career[0x12a];
    m_stats[2] = career[0x12c];
    m_stats[3] = career[0x12e];
    m_stats[4] = career[0x118];
    m_stats[5] = career[0x11c];
    m_stats[6] = career[0x11e];
    m_stats[7] = career[0x120];
    if (count > (CFG_MISSIONS_SIZE - 0x14) / 0x54)
        count = (CFG_MISSIONS_SIZE - 0x14) / 0x54;
    for (int i = 0; i < count; i++) {
        if (Dword(missions + 0x14 + i * 0x54) != 0) {
            if (cncs == 0)
                m_kills[1] = (uint16_t)(m_kills[1] | (uint16_t)(1u << (i & 0x1f)));
            else
                m_kills[0] = (uint16_t)(m_kills[0] | (uint16_t)(1u << (i & 0x1f)));
        }
    }
}

/*
 * FUNCTION: HGSHELL 0x101231f8: once every report is in (0x27's timer): hgmsn.cfg's outcome (+0x10) 2 when this
 * side won (+0x3503 for CNCS, +0x3507 for AST), else 3, and each objective done when this side's kill mask has its
 * bit (at most the record's 1024 objectives, as SetStats)
 */
void ShellNet::ApplyResults(int cncs, uint8_t *missions)
{
    int32_t count = (int32_t)Dword(missions + 4);
    uint16_t mask = cncs == 0 ? m_kills[1] : m_kills[0];
    int32_t won = cncs == 0 ? m_won[1] : m_won[0];

    PutDword(missions + 0x10, won == 0 ? 3 : 2);
    if (count > (CFG_MISSIONS_SIZE - 0x14) / 0x54)
        count = (CFG_MISSIONS_SIZE - 0x14) / 0x54;
    for (int i = 0; i < count; i++)
        PutDword(missions + 0x14 + i * 0x54, ((uint32_t)mask & (1u << (i & 0x1f))) == 0 ? 0 : 1);
}

/* FUNCTION: HGSHELL 0x1012936c: 1 when every other player's after-action report came (once this machine's went) */
int ShellNet::AllReported()
{
    if (m_reported != 0 && m_reportsIn == 0 && m_players.First() != 0) {
        m_reportsIn = 1;
        do {
            ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Get());

            if (player != &m_own)
                m_reportsIn = player->flags != 0;
            if (m_reportsIn == 0)
                break;
        } while (m_players.Next() != 0);
    }
    return m_reportsIn;
}

/* ---------------------------------------------------------------- nmsave.cfg */

/* FUNCTION: HGSHELL 0x1012760b (with the file reader 0x1011de90 and 0x10128e13): after a network mission, the
 * session goes on: the helpers' token, the session's karma, this machine's player, the mission's player names by
 * unit slot, the missions left (one taken), the last type, the region; the transport found by its path; the file
 * deleted */
int ShellNet::ReadNmsave(const char *file)
{
    /* the file in its own layout (src/net/nmsave.h): a wrong magic or version
       takes the same path as a missing file */
    uint8_t buf[NMSAVE_HEADER_SIZE];
    NmSaveHeader header = {0};
    NmSavePlayer *players = nullptr;
    int32_t count = 0;
    int32_t own;
    FILE *in;
    HgNetSession session;
    uint32_t size;
    int read = 0;

    in = fopen(file, "rb");
    if (in != nullptr) {
        if (fread(buf, NMSAVE_HEADER_SIZE, 1, in) == 1 && NmSave_DecodeHeader(buf, &header) != 0) {
            count = (int32_t)header.count;
            read = count != 0;
        }
        if (read != 0) {
            players = static_cast<NmSavePlayer *>(calloc((size_t)count, sizeof(NmSavePlayer)));
            for (int i = 0; i < count; i++) {
                uint8_t rec[NMSAVE_PLAYER_SIZE];

                memset(rec, 0, sizeof(rec));
                fread(rec, NMSAVE_PLAYER_SIZE, 1, in);
                NmSave_DecodePlayer(rec, &players[i]);
            }
        }
        fclose(in);
    }
    if (read == 0)
        return 0;
    m_token = header.token;
    size = sizeof(session);
    m_result = HgNet_GetSessionDesc(m_token, &session, &size);   /* dpGetSessionDesc (0x1012767a) */
    m_sessionKarma = session.karma;
    own = (int32_t)header.own;
    m_own.name = HgString(players[own].name, g_shellLanguage);
    m_own.id = players[own].id;
    m_own.flags = 0;
    m_own.decoded = nullptr;
    m_ownIndex = own;
    for (int i = 0; i < 0x20; i++)
        m_names[i].name = nullptr;
    for (int i = 0; i < count; i++) {
        uint16_t slot = players[i].slot;

        m_names[slot].name = new HgString(players[i].name, g_shellLanguage);
        m_names[slot].id = players[i].id;
        m_names[slot].state = 2;
    }
    m_missionsLeft = header.missionsLeft - 1;
    m_lastType = header.nextType;
    m_region = header.region;
    m_slot = -1;
    for (int i = 0; i < 4 && m_slot == -1; i++) {
        if (m_transports[i] != nullptr && strcmp(m_transports[i]->path.path, header.path) == 0)
            m_slot = i;
    }
    free(players);
    Plat_FileDelete(file);                  /* DeleteFileA */
    m_rejected = 0;
    m_accepted = 1;
    return 1;
}

/* ---------------------------------------------------------------- the pump */

/* the sim lines' tail in the after-action list: the line added, the last one selected, drawn now when allowed */
void ShellNet::ShowSimLine(HgString *line)
{
    m_report->Append(line);
    m_report->Select(m_report->Count() - 1);
    if (m_drawNow != 0)
        m_report->Draw();
}

/*
 * FUNCTION: HGSHELL 0x1011f0bf: the session's messages handled until three receives in a row found nothing (a
 * message received resets the count, as 1.2's loop). Notices of the helpers (from 0): "d1" / "d2" a player came /
 * left (the room's host picked again when it was the host), "d5" / "d6" a group member added / removed, "d7" this
 * machine is the master (the record read, nothing else). The shell's own: "S0" chat, "S1" a status word, "S2" asks
 * for ours, "H0" launch (NMSAVE.CFG written, Launch asked), "H1" a gear file, "H2" the room's mission (generated
 * here too), "H3" the AI, "H4" rejected, "H5" accepted, "H6" a password (the host answers H5 or H4), "H7" pick the
 * host, "H8" a report, "HA" the result. The sim's ("KA", "GO", "CH", "DA", "DM", "PU", "SU") mark the session as
 * already in the mission and are shown in the after-action list. Result 16 marks the server lost.
 */
void ShellNet::Pump()
{
    std::unique_ptr<uint8_t[]> buffer;      /* HgNet's largest message and a NUL (see the top) */
    uint8_t *msg;
    uint16_t from = 0;
    uint16_t to = 0;
    uint32_t size = 0;
    int result;
    int tries;

    if (m_token == 0)
        return;
    buffer.reset(new uint8_t[HGNET_MAXLEN_RELIABLE + 1]);
    msg = buffer.get();
    do {
        result = HGNET_EMPTY;
        tries = 0;
        while (tries < 3 && result == HGNET_EMPTY) {
            size = HGNET_MAXLEN_RELIABLE;
            result = HgNet_Receive(m_token, &from, &to, 0, msg, &size);   /* dpReceive (0x1011f1da) */
            tries++;
        }
        if (result != HGNET_OK && result != HGNET_EMPTY) {
            m_result = result;
            if (m_result == HGNET_HOST_NOT_RESPONDING) {
                m_serverLost = 1;
#if 0 /* INTERNET (later) */
                m_server = -1;
#endif
            }
            continue;
        }
        if (result == HGNET_EMPTY)
            continue;
        switch (Word(msg)) {
        case 0x3053: {  /* "S0": a chat line (0x1011f81a) */
            char name[0x18];

            m_result = HgNet_GetPlayerName(m_token, from, name, 0x18);   /* dpGetPlayerName (0x1011f835) */
            Unencode(reinterpret_cast<uint8_t *>(name));
            msg[size] = 0;
            if (m_chat != nullptr) {
                m_chat->Append(new HgString(HgString(name + 8, g_shellLanguage) +
                                            HgString(":  ", g_shellLanguage) +
                                            HgString(reinterpret_cast<const char *>(msg + 2), g_shellLanguage)));
                if (m_drawNow != 0)
                    m_chat->Draw();
            }
            break;
        }
        case 0x3048: {  /* "H0": the launch (0x101209a4) */
            if (m_inGame != 0 && m_launchAsked == 0) {
                int senderCncs = InGroup(&g_netCncsForces, from);

                if (InGroup(&g_netCncsForces, m_own.id) == 0) {
                    if (senderCncs == 0) {
                        m_ai[0] = (int32_t)Dword(msg + 2);
                        m_ai[1] = (int32_t)Dword(msg + 6);
                    } else {
                        m_ai[0] = (int32_t)Dword(msg + 6);
                        m_ai[1] = (int32_t)Dword(msg + 2);
                    }
                } else if (senderCncs == 0) {
                    m_ai[0] = (int32_t)Dword(msg + 6);
                    m_ai[1] = (int32_t)Dword(msg + 2);
                } else {
                    m_ai[0] = (int32_t)Dword(msg + 2);
                    m_ai[1] = (int32_t)Dword(msg + 6);
                }
                WriteNmsave();
                m_launchAsked = 1;
            }
            break;
        }
        case 0x3153: {  /* "S1": a player's status word (0x101208db) */
            if (m_inGame != 0) {
                int more = m_players.First();

                if (more != 0) {
                    ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Get());

                    while (more != 0 && player->id != Word(msg + 2)) {
                        more = m_players.Next();
                        if (more != 0)
                            player = static_cast<ShellNetPlayer *>(m_players.Get());
                    }
                    if (more != 0)
                        player->flags = Dword(msg + 4);
                }
            }
            break;
        }
        case 0x3148: {  /* "H1": a player's gear file, kept (0x10120af6) */
            uint32_t length = Word(msg + 8);
            uint8_t *record;

            if (length > (size < 10 ? 0 : size - 10))   /* what arrived (see the top) */
                length = size < 10 ? 0 : size - 10;
            record = new uint8_t[10 + length < 0xf0 ? 0xf0 : 10 + length];
            memset(record, 0, 10 + length < 0xf0 ? 0xf0 : 10 + length);
            PutWord(record, Word(msg + 2));
            PutDword(record + 2, Dword(msg + 4));
            PutDword(record + 6, length);
            memcpy(record + 10, msg + 10, length);
            m_gears.InsertAfter(record);
            break;
        }
        case 0x3248: {  /* "H2": the room's mission from its host, generated here too (0x10120e5b) */
            if (m_inGame != 0 && m_launchAsked == 0 && m_roomHost != m_own.id) {
                ShellNetGroup group0;
                ShellNetGroup group1;
                ShellRandomMission *mission;
                const float *territory = reinterpret_cast<const float *>(msg + 0xc);
                int senderCncs = InGroup(&g_netCncsForces, from);
                int ownCncs;
                int size0, size1;

                m_type = (int32_t)Dword(msg + 2);
                m_missionsLeft = (int8_t)msg[0xb];
                if (m_roomHost == 0)
                    m_roomHost = from;
                GroupAt(0, &group0);
                GroupAt(1, &group1);
                size0 = GroupSize(group0.id);
                size1 = GroupSize(group1.id);
                ownCncs = InGroup(&g_netCncsForces, m_own.id);
                if (size0 < 1 || size1 < 1) {
                    mission = new ShellRandomMission(1, m_type, 0, ownCncs == 0, (int8_t)msg[6], 0, 0, 0, territory);
                } else if (ownCncs == 0) {
                    if (senderCncs == 0) {
                        mission = new ShellRandomMission(m_type, 0, 1, 0, g_netAstForces, g_netCncsForces,
                                                         (int8_t)msg[6], territory);
                        m_ai[0] = (int8_t)msg[0x58];
                        m_ai[1] = (int8_t)msg[0x59];
                    } else {
                        mission = new ShellRandomMission(m_type, 0, 1, 1, g_netCncsForces, g_netAstForces,
                                                         (int8_t)msg[6], territory);
                        m_ai[0] = (int8_t)msg[0x59];
                        m_ai[1] = (int8_t)msg[0x58];
                    }
                } else if (senderCncs == 0) {
                    mission = new ShellRandomMission(m_type, 0, 0, 1, g_netAstForces, g_netCncsForces,
                                                     (int8_t)msg[6], territory);
                    m_ai[0] = (int8_t)msg[0x59];
                    m_ai[1] = (int8_t)msg[0x58];
                } else {
                    mission = new ShellRandomMission(m_type, 0, 0, 0, g_netCncsForces, g_netAstForces,
                                                     (int8_t)msg[6], territory);
                    m_ai[0] = (int8_t)msg[0x58];
                    m_ai[1] = (int8_t)msg[0x59];
                }
                mission->Seed((int)Dword(msg + 7));
                mission->Generate(&m_region, 1, m_briefing);
                m_scene = mission->SceneFile()->Left(8);
                m_field107b = mission->SceneTypeBySide();
                m_playerCount = mission->RawObjectCount();
                for (int i = 0; i < m_playerCount; i++)
                    m_playerSides[i] = (uint8_t)mission->Object(i);
                SetSide1055(mission->SideValue0());
                SetSide1059(mission->SideValue1());
                SetRegion(m_region);
                delete mission;
            }
            break;
        }
        case 0x3164: {  /* "d1": a player came (0x1011fabc) */
            uint16_t id = Word(msg + 2);

            if (m_players.First() != 0) {
                int found = 0;

                do {
                    ShellNetPlayer *player = static_cast<ShellNetPlayer *>(m_players.Get());

                    if (player->id == id) {
                        found = 1;
                        m_players.Remove();
                        if (player != &m_own) {
                            if (player->decoded != nullptr) {
                                delete[] player->decoded;
                                player->decoded = nullptr;
                            }
                            delete player;
                        }
                    }
                } while (found == 0 && m_players.Next() != 0);
            }
            if (id == m_own.id) {
                m_players.InsertAfter(&m_own);
            } else {
                ShellNetPlayer *player = new ShellNetPlayer;

                player->name = HgString(reinterpret_cast<const char *>(msg + 0x10), g_shellLanguage);
                player->id = id;
                player->flags = 0;
                player->decoded = new uint8_t[0x102];
                Decode(&player->name, player->decoded);
                Unencode(player->decoded);
                m_players.InsertAfter(player);
                if (m_chat != nullptr) {
                    m_chat->Append(new HgString(
                        HgString(reinterpret_cast<const char *>(player->decoded + 8), g_shellLanguage) +
                        HgString(Text_Lookup(g_shellText, " has entered the room."), g_shellLanguage)));
                    if (m_drawNow != 0)
                        m_chat->Draw();
                }
                if (m_inGame != 0)
                    SendStatus(m_status);
            }
            break;
        }
        case 0x3264: {  /* "d2": a player left (0x1011ff24) */
            uint16_t id = Word(msg + 2);
            int more = m_players.First();

            if (more != 0) {
                ShellNetPlayer *player;
                int cncs;
                int groups;

                if (m_chat != nullptr && id != m_own.id) {
                    uint8_t record[0x19];   /* the name's NUL: see the top */

                    memcpy(record, msg + 0x10, 0x18);
                    record[0x18] = 0;
                    Unencode(record);
                    m_chat->Append(new HgString(
                        HgString(reinterpret_cast<const char *>(record + 8), g_shellLanguage) +
                        HgString(Text_Lookup(g_shellText, " has left the room."), g_shellLanguage)));
                    if (m_drawNow != 0)
                        m_chat->Draw();
                }
                cncs = 0;
                player = static_cast<ShellNetPlayer *>(m_players.Get());
                while (more != 0 && player->id != id) {
                    more = m_players.Next();
                    if (more != 0)
                        player = static_cast<ShellNetPlayer *>(m_players.Get());
                }
                if (more != 0) {
                    m_players.Remove();
                    if (player->decoded != nullptr) {
                        delete[] player->decoded;
                        player->decoded = nullptr;
                    }
                    if (player != &m_own)
                        delete player;
                }
                groups = m_groups.First();
                while (groups != 0) {
                    ShellNetGroup *group = static_cast<ShellNetGroup *>(m_groups.Get());
                    int found = 0;
                    ShellNetPlayer *member = nullptr;

                    if (group->members.First() != 0) {
                        do {
                            member = static_cast<ShellNetPlayer *>(group->members.Get());
                            found = member->id == id;
                            if (found != 0)
                                break;
                        } while (group->members.Next() != 0);
                        if (found != 0) {
                            cncs = cncs != 0 || group->name.Equals(g_netCncsForces) != 0;
                            group->members.Remove();
                            if (member->decoded != nullptr) {
                                delete[] member->decoded;
                                member->decoded = nullptr;
                            }
                            if (member != &m_own)
                                delete member;
                        }
                    }
                    groups = m_groups.Next();
                }
                if (more != 0 && m_inGame != 0 && id == m_roomHost)
                    RepickHost(cncs);
            }
            break;
        }
        case 0x3253:    /* "S2": our status word asked for (0x101208af; nothing in 1.2 sends it) */
            if (m_inGame != 0)
                SendStatus(m_status);
            break;
        case 0x3448:    /* "H4": rejected by the room's host (0x10120b91) */
            if (m_inGame != 0 && m_roomHost != m_own.id)
                m_rejected = 1;
            break;
        case 0x3348: {  /* "H3": the AI of each side (0x10120c1d) */
            if (m_inGame != 0 && m_roomHost != m_own.id) {
                int senderCncs = InGroup(&g_netCncsForces, from);

                if (InGroup(&g_netCncsForces, m_own.id) == 0) {
                    if (senderCncs == 0) {
                        m_ai[0] = (int32_t)Dword(msg + 2);
                        m_ai[1] = (int32_t)Dword(msg + 6);
                    } else {
                        m_ai[0] = (int32_t)Dword(msg + 6);
                        m_ai[1] = (int32_t)Dword(msg + 2);
                    }
                } else if (senderCncs == 0) {
                    m_ai[0] = (int32_t)Dword(msg + 6);
                    m_ai[1] = (int32_t)Dword(msg + 2);
                } else {
                    m_ai[0] = (int32_t)Dword(msg + 2);
                    m_ai[1] = (int32_t)Dword(msg + 6);
                }
            }
            break;
        }
        case 0x3564: {  /* "d5": a group member added (0x1012043c) */
            if (m_groups.First() != 0) {
                ShellNetGroup *group;

                do {
                    group = static_cast<ShellNetGroup *>(m_groups.Get());
                    if (group->id == Word(msg + 2))
                        break;
                } while (m_groups.Next() != 0);
                if (group->id == Word(msg + 2)) {
                    ShellNetPlayer *member = new ShellNetPlayer;

                    member->id = Word(msg + 4);
                    member->flags = 0;
                    if (m_players.First() != 0) {
                        ShellNetPlayer *player;

                        do {
                            player = static_cast<ShellNetPlayer *>(m_players.Get());
                            if (player->id == member->id)
                                break;
                        } while (m_players.Next() != 0);
                        if (player->id == member->id) {
                            member->name = player->name;
                        } else {
                            char name[0x1e];

                            if (HgNet_GetPlayerName(m_token, Word(msg + 4), name, 0x1e) == 0)   /* see the top */
                                member->name = HgString(name, g_shellLanguage);   /* dpGetPlayerName (0x101205e3) */
                        }
                    }
                    member->decoded = new uint8_t[0x102];
                    Decode(&member->name, member->decoded);
                    Unencode(member->decoded);
                    group->members.InsertAfter(member);
                    if (m_inGame != 0 && m_roomHost == m_own.id)
                        ResendMission(1);
                }
            }
            break;
        }
        case 0x3548:    /* "H5": the password accepted (0x10120bd7) */
            if (m_inGame != 0 && m_roomHost != m_own.id)
                m_accepted = 1;
            break;
        case 0x3664: {  /* "d6": a group member removed (0x101206aa) */
            if (m_groups.First() != 0) {
                ShellNetGroup *group;

                do {
                    group = static_cast<ShellNetGroup *>(m_groups.Get());
                    if (group->id == Word(msg + 2))
                        break;
                } while (m_groups.Next() != 0);
                if (group->id == Word(msg + 2) && group->members.First() != 0) {
                    ShellNetPlayer *member;

                    do {
                        member = static_cast<ShellNetPlayer *>(group->members.Get());
                        if (member->id == Word(msg + 4))
                            break;
                    } while (group->members.Next() != 0);
                    if (member->id == Word(msg + 4)) {
                        group->members.Remove();
                        if (member->decoded != nullptr) {
                            delete[] member->decoded;
                            member->decoded = nullptr;
                        }
                        if (member != &m_own)
                            delete member;
                    }
                }
            }
            break;
        }
        case 0x3648: {  /* "H6": a password for the room's host: H5 when it is ours (or we have none), else H4
                           (0x10120d67) */
            if (m_inGame != 0 && m_roomHost == m_own.id) {
                if (m_password.Length() != 0 &&
                    HgString(reinterpret_cast<const char *>(msg + 2), g_shellLanguage).Equals(m_password) == 0) {
                    SendReject(from);
                    break;
                }
                SendAccept(from);
            }
            break;
        }
        case 0x3764: {  /* "d7": this machine is the session's master (0x1012083c): the record read, not used */
            if (m_inGame != 0) {
                HgNetSession session;
                uint32_t length = sizeof(session);

                m_result = HgNet_GetSessionDesc(m_token, &session, &length);   /* dpGetSessionDesc (0x10120864) */
            }
            break;
        }
        case 0x3748:    /* "H7": pick the room's host (0x1012087a; nothing in 1.2 sends it) */
            if (m_inGame != 0)
                RepickHost((int)Dword(msg + 2));
            break;
        case 0x4144: {  /* "DA" (sim): a player's gear state (0x10121b8e) */
            m_simSeen = 1;
            if (m_report != nullptr) {
                int16_t index = (int16_t)msg[2];
                int16_t state = (int16_t)(Word(msg + 7) & 0xf);
                ShellNetName *name = &m_names[index];
                int shown = 0;

                if ((int16_t)name->state != state) {
                    switch (state) {
                    case 2:
                        if (name->name != nullptr) {
                            m_report->Append(new HgString(*name->name +
                                                          HgString(" regenerated.", g_shellLanguage)));
                            shown = 1;
                        }
                        name->state = (uint16_t)state;
                        break;
                    case 3:
                        if (name->name != nullptr) {
                            m_report->Append(new HgString(*name->name +
                                                          HgString(" has shutdown.", g_shellLanguage)));
                            shown = 1;
                        }
                        name->state = (uint16_t)state;
                        break;
                    case 4: {
                        ShellNetName *killer = &m_names[(int16_t)Word(msg + 5)];

                        if (name->name != nullptr && killer->name != nullptr) {
                            m_report->Append(new HgString(*killer->name + HgString(" killed ", g_shellLanguage) +
                                                          *name->name + g_netDot));
                            shown = 1;
                        }
                        name->state = (uint16_t)state;
                        break;
                    }
                    case 7:
                        if (name->name != nullptr) {
                            m_report->Append(new HgString(*name->name +
                                                          HgString(" self-destructed.", g_shellLanguage)));
                            shown = 1;
                        }
                        name->state = (uint16_t)state;
                        break;
                    default:
                        break;
                    }
                    if (shown != 0) {
                        m_report->Select(m_report->Count() - 1);
                        if (m_drawNow != 0)
                            m_report->Draw();
                    }
                }
            }
            break;
        }
        case 0x3848: {  /* "H8": a player's after-action report (0x1011f4a8) */
            if (m_resultDone == 0) {
                int more;

                m_kills[0] |= Word(msg + 0xa);
                m_kills[1] |= Word(msg + 0xc);
                for (int i = 0; i < 8; i++) {
                    if (m_stats[i] < msg[0xe + i])
                        m_stats[i] = msg[0xe + i];
                }
                more = m_players.First();
                if (more != 0) {
                    ShellNetPlayer *player;

                    do {
                        player = static_cast<ShellNetPlayer *>(m_players.Get());
                        if (player->id == from)
                            break;
                        more = m_players.Next();
                    } while (more != 0);
                    if (more != 0)
                        player->flags = Dword(msg + 2) << 8 | Dword(msg + 6) << 0x10 | 0x80000000u;
                }
            }
            break;
        }
        case 0x414b:    /* "KA" (sim) */
            m_simSeen = 1;
            break;
        case 0x4148:    /* "HA": the game's result from the room's host (0x1011f709) */
            if (m_resultDone == 0) {
                m_simSeen = 0;
                m_reportsIn = 1;
                m_resultDone = 1;
                m_won[0] = (int32_t)Dword(msg + 6);
                m_won[1] = (int32_t)Dword(msg + 0xa);
                m_field350b = (int32_t)Dword(msg + 2);
                m_kills[0] = Word(msg + 0xe);
                m_kills[1] = Word(msg + 0x10);
                RepickHost((int)Dword(msg + 2));
                m_becameHost = 0;
                SendStatus(0);
#if 0 /* INTERNET (later) */
                CookieReport();             /* 0x1012a0a9: 'R' to the COOKIE.INI stats server */
#endif
                SetGameKind(0);
            }
            break;
        case 0x4d44: {  /* "DM" (sim): a hit (0x101222ab) */
            m_simSeen = 1;
            if (m_report != nullptr && m_names[(int16_t)Word(msg + 3)].name != nullptr &&
                m_names[msg[2]].name != nullptr) {
                ShowSimLine(new HgString(*m_names[(int16_t)Word(msg + 3)].name +
                                         HgString(" scored a hit on ", g_shellLanguage) + *m_names[msg[2]].name +
                                         g_netDot));
            }
            break;
        }
        case 0x4843: {  /* "CH" (sim): a chat line from the mission (0x10121893) */
            char name[0x18];

            m_simSeen = 1;
            if (m_report != nullptr) {
                m_result = HgNet_GetPlayerName(m_token, from, name, 0x18);   /* dpGetPlayerName (0x101218dd) */
                if (m_result == 0)
                    ShowSimLine(new HgString(HgString(name + 8, g_shellLanguage) + HgString(": ", g_shellLanguage) +
                                             HgString(reinterpret_cast<const char *>(msg + 2), g_shellLanguage)));
            }
            break;
        }
        case 0x4f47:    /* "GO" (sim) */
            m_simSeen = 1;
            break;
        case 0x5550:    /* "PU" (sim): a weapon picked up (0x1012255e) */
            m_simSeen = 1;
            if (m_report != nullptr && m_names[msg[2]].name != nullptr)
                ShowSimLine(new HgString(*m_names[msg[2]].name + HgString(" picked up a weapon.", g_shellLanguage)));
            break;
        case 0x5553: {  /* "SU" (sim): success declared (0x10122708) */
            char name[0x18];

            m_simSeen = 1;
            if (m_report != nullptr) {
                m_result = HgNet_GetPlayerName(m_token, from, name, 0x18);   /* dpGetPlayerName (0x10122746) */
                if (m_result == 0)
                    ShowSimLine(new HgString(HgString(name + 8, g_shellLanguage) +
                                             HgString(" has declared success!", g_shellLanguage)));
            }
            break;
        }
        default:
            break;
        }
    } while (tries < 3);
}

#if 0 /* INTERNET (later): the game servers, the update and the COOKIE.INI stats service (HgNet_EnumServers,
         HgNet_SetGameServer and HgNet_GetAppVersion are in hgnet.h's own #if 0 block; dpDownloadUpdate has no
         HgNet call yet; the Cookie_* functions are declared at the top). Used by screens 0x32, 0x3b and 0x2d
         (screens_net.cpp). */

/* FUNCTION: HGSHELL 0x1002b786: the game servers listed again into the server screen's list */
void ShellNet::EnumServers(ShellPairList *list)
{
    m_serverList = list;
    if (list != nullptr && list->Count() == 0) {
        list->AddItem(new HgString("Looking for servers", g_shellLanguage), nullptr);
        list->Draw();
    }
    WaitBusy();
    Busy();
    m_servers.Clear();
    m_server = -1;
    m_result = HgNet_EnumServers(m_token, 2000, ServerThunk, this);   /* dpEnumServers (0x1002b865) */
    if (m_result != 0)
        NotBusy();
    Pump();
}

/* FUNCTION: HGSHELL 0x1002b943: the chosen server (its name also kept in the address buffer 0x10203a88) */
void ShellNet::SetGameServer(const HgString *name)
{
    WaitBusy();
    name->ToBytes(g_netServerAddress);
    name->ToBytes(m_serverName);
    m_result = HgNet_SetGameServer(m_token, g_netServerAddress);   /* dpSetGameServer (0x1002b98a) */
    if (m_result == 0)
        m_serverLost = 0;
}

/* FUNCTION: HGSHELL 0x1002a1d7: dpEnumServers' callback; 1.2 went on while a server came (a name) */
int HGNET_CB ShellNet::ServerThunk(const char *host, long rtt, long *timeout, long flags, void *ctx)
{
    static_cast<ShellNet *>(ctx)->OnServer(host, rtt, timeout, flags);
    return host != nullptr;
}

/*
 * FUNCTION: HGSHELL 0x1002e27a (slot 0x20): a server answered (no name: the enumeration ended). It is kept in
 * m_servers (the chosen one's number noted); in the server screen's list "Looking for servers" (the only entry, with
 * no number) goes, then the entry whose number has the server's name gets its figures and the text "name: rtt ms",
 * or a new entry is added with a copy of the server as its number; the list drawn.
 */
void ShellNet::OnServer(const char *name, long rtt, long *timeout, long flags)
{
    ShellNetServer *server;

    if (name == nullptr) {
        NotBusy();
        return;
    }
    if (strcmp(name, m_serverName) == 0)
        m_server = m_servers.Count();
    server = new ShellNetServer;
    server->name = HgString(name, g_shellLanguage);
    server->rtt = (int32_t)rtt;
    server->timeout = (int32_t)*timeout;
    server->flags = (int32_t)flags;
    m_servers.InsertAfter(server);
    if (m_serverList != nullptr) {
        int found = 0;
        int count;

        if (m_serverList->Count() == 1 && m_serverList->SelectedData() == nullptr)
            m_serverList->Clear();
        count = m_serverList->Count();
        for (int i = 0; found == 0 && i < count; i++) {
            ShellNetServer *entry = reinterpret_cast<ShellNetServer *>(m_serverList->DataAt(i));

            if (entry->name.Equals(server->name) != 0) {
                HgString *text;

                found = 1;
                entry->rtt = server->rtt;
                entry->timeout = server->timeout;
                entry->flags = server->flags;
                text = static_cast<HgString *>(m_serverList->EntryAt(i));
                *text = entry->name;
                *text += HgString(": ", g_shellLanguage) + HgString::Number(entry->rtt) +   /* 0x10024cd4 */
                         HgString(" ms", g_shellLanguage);
            }
        }
        if (found == 0) {
            ShellNetServer *entry = new ShellNetServer;
            HgString *text;

            entry->name = server->name;
            entry->rtt = server->rtt;
            entry->timeout = server->timeout;
            entry->flags = server->flags;
            text = new HgString(entry->name);
            *text += HgString(": ", g_shellLanguage) + HgString::Number(entry->rtt) + HgString(" ms", g_shellLanguage);
            m_serverList->AddItem(text, reinterpret_cast<int *>(entry));
        }
        m_serverList->Draw();
    }
}

/* FUNCTION: HGSHELL 0x1002bf05: 1 when dpGetAppVersion succeeds (its record at +0xdb2; the Internet lobby then asks
 * the patch question) */
int ShellNet::GetAppVersion()
{
    return HgNet_GetAppVersion(m_token, m_appParam) == 0;   /* dpGetAppVersion (0x1002bf25) */
}

/* FUNCTION: HGSHELL 0x1002bf4c: the newer version downloaded; 1 when it was */
int ShellNet::DownloadUpdate()
{
    /* m_result = dpDownloadUpdate(m_token, m_appParam) (0x1002bf6c): HgNet has no equivalent (hgnet.h: "no
       conversion"); a future version gives one with ANET's results */
    return m_result == 0;
}

/* FUNCTION: HGSHELL 0x1012a01e: 'Q', this machine's pilot's stats from the COOKIE.INI server (0x10119b97) into out
 * (0x70 bytes); 1 when they came. Only outside a launch and on the Internet; a failure drops the connection. */
int ShellNet::CookieStats(uint8_t *out)
{
    int ok = 0;
    int result;

    if (m_launchAsked == 0 && m_slot == 1) {
        WaitBusy();
        if (m_cookie == 0) {
            memset(out, 0, 0x70);
            result = 10;    /* 1.2 left the result unset here: 10 ("not connected", as 0x10119b97 returns) */
        } else {
            result = Cookie_Query(out);
        }
        if (result == 0) {
            ok = 1;
        } else {
            m_cookie = 0;
            m_result = result;
        }
    }
    return ok;
}

/* FUNCTION: HGSHELL 0x1011ee52: COOKIE.INI's host connected on TCP 3333 (0x101199c0); 0xb without the file */
int ShellNet::CookieConnect()
{
    int result = 0xb;

    if (m_slot == 1) {
        FILE *file = fopen("cookie.ini", "r");

        if (file != nullptr) {
            char host[0x20];

            fscanf(file, "%s", host);
            fclose(file);
            result = Cookie_Connect(host);
            m_cookie = result == 0;
        }
    }
    return result;
}

/* FUNCTION: HGSHELL 0x1012a0a9: 'R', the room host's result report to the stats server (0x10119c1d) */
void ShellNet::CookieReport()
{
    if (m_slot == 1 && m_roomHost == m_own.id) {
        uint8_t flags;
        uint8_t region;
        uint32_t sides = 0;
        uint32_t won = 0;
        uint8_t stats[10];
        uint8_t hostCncs;

        WaitBusy();
        hostCncs = (uint8_t)(m_field350f & 1);
        flags = (uint8_t)(hostCncs << 1 | 1 | (m_won[0] & 1) << 2 | (m_won[1] & 1) << 3 | m_lastType << 4);
        memcpy(stats, m_stats, 4);
        stats[4] = 0;
        memcpy(stats + 5, m_stats + 4, 4);
        stats[9] = 0;
        region = (uint8_t)m_region;
        for (int i = 0; i < m_playerCount; i++)
            sides |= 1u << (m_playerSides[i] & 0x1f);
        /* the region byte and the side bits: whole when one side won as the type asks (type 4: the bits as won,
           type 7: neither), else the region alone */
        if ((m_won[0] != 0 && hostCncs != 0) || (m_won[1] != 0 && hostCncs == 0)) {
            if (m_type == 4)
                won = sides;
            else if (m_type != 7)
                sides = 0;
        } else if (m_won[0] == 0 && m_won[1] == 0) {
            sides = 0;
        }
        if (m_cookie != 0)
            Cookie_Report(flags, region, sides, won, stats, m_word34f3, m_word34f7);
    }
}
#endif
