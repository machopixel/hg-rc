/*
 * The network helpers on GameNetworkingSockets (src/net/hgnet.h). Where 1.2 called ANET, the game calls these; each GNS
 * call does the part GNS can do, and
 * the rest (what ANET did that GNS has no function for) is written here after ANET's source
 * (https://github.com/InBetweenNames/anet; h/anet.h, h/aneterr.h, src/dp/dp2.c, cited by function name). Our own
 * code: nothing of ANET's source is used.
 *
 * Design
 * - One network state, as 1.2 had one dp_t: HGSHELL's dpCreate wrapper 0x1002a794 (one caller, 0x1011ee0e) writes
 *   every transport slot's dp_t into the same field (this + 4). Its token is one fixed non-zero number.
 * - Every machine speaks to every machine, as ANET:
 *   every machine of a session has a link (GNS connection) to every other one, as ANET's comm handles (dp2.c
 *   dp_hosts_cb opened one per host record and keyed it by the host's first id, commHdl4dpid). Here too every
 *   machine opens one for every host record it gets (OpenLink: the joiner from the join answer, the members when the
 *   master announces the joiner), unless a link from that machine came first (dpio_openHdl2 returned the existing
 *   handle); when both opened one, the one the lower first id opened is kept. The game's messages go
 *   straight to the machines they are for (dpSend, dp_getHdls / dp_getBroadcastHdls / dp_getGroupHdls): to 0 = every
 *   other machine's link, never this one; to a player = the link of its id block's machine (this machine's block:
 *   delivered here); to a group = each member's machine once, never this one. Nothing is relayed.
 * - The master (the session's creator, or an election's winner) keeps ANET's master part: it listens on the game
 *   port's join requests (GNS CreateListenSocketIP), hands out the id blocks, answers joins, and publishes the
 *   session record and the player / group / hosts tables to every machine, as ANET's master published its dptab
 *   tables; every machine gives its own game the notices of its tables' changes ("d1" / "d2" / "d3" / "d5" / "d6":
 *   dp_players_cb / dp_player_notify, dp_group_players_cb, on every host, to PLAYER_ME only).
 * - A link that closes deletes that host on this machine (dp_openHdl_cb deletes its host record on every machine;
 *   dp_hosts_cb then its players, "d6" / "d2"); the master also tells every machine. The master's link closing
 *   starts the hand-over, as 1.2's anet2.dll (dp_openHdl_cb 0x10007340, election start 0x1000bb80, dpHandleVote
 *   0x1000bc20, dpElectMaster 0x1000c380, Victory 0x1000cf00, dpPoll 0x1000cfa0; 1.2's dp2.c is not the 2001
 *   source): the votes go to every machine and every machine tallies them all (lowest live first id; the winner
 *   needs every host's vote; deadline 41 s / 2); the winner becomes the master and gets "d7"; a failed election
 *   ends the session with "d9". No 16 (ANET gave it only for a game server).
 * - Background lobby (differs from 1.2): when the game closes a lobby (dwUser1 1)
 *   this machine masters, the lobby stays open here in the background (master part, discovery answers) without this
 *   machine's players, while the game's own session is the next one. At most one. It is handed over when the machine
 *   leaves the network (HgNet_Destroy / HgNet_Shutdown) and closed when no other machine is left in it.
 * - The ports: as 1.2's IPX transport (anet\wipx2.dll commInit opens its one socket, IPX socket 0x52a4, and fails
 *   with comm_STATUS_NETWORK_NOT_PRESENT when it cannot bind it), HgNet_Create opens the game port and the discovery
 *   port and fails with HGNET_NETWORK_NOT_PRESENT when either cannot be opened; both stay open until HgNet_Destroy.
 * - LAN discovery (H3) replaces ANET's IPX broadcast tables: a plain UDP socket (not GNS); queries to the LAN's
 *   broadcast addresses every 0.5 s from HgNet_Create on, a silent session dropped after 3 s (Q-7).
 * - Ids as ANET hands them out (aneterr.h dp_FIRST_DPID 40; one block of dp_PLAYERS_PER_HOST ids per machine in
 *   joining order, the creator first; dpCreatePlayer: ids within a block in creation order): 4 ids per machine, as
 *   anet2.dll (0x1000ad10), so the host's players have the lowest ids, which is how both the shell (0x10122e49) and
 *   the sim (Net_EnumPlayerCallback) pick the host. Group ids 8..11 (0x10008a00, 0x1000d8b0).
 * - Messages: ANET's reliable flag -> GNS k_nSteamNetworkingSend_ReliableNoNagle, otherwise UnreliableNoNagle, per
 *   link (Q-5; 1.2's behaviour kept: no sequence numbers, no duplicate filter). A closed link's last messages are
 *   read before its host is deleted, so the "d2" made from that link comes after them.
 * - Callbacks: where ANET called back inside the call (dpEnumSessions, dpEnumPlayers, dpEnumGroups,
 *   dpEnumGroupPlayers, dpCreatePlayer on the master, dpClose's end of a pending dpCreatePlayer), so do these; the
 *   asynchronous ones (dpOpen, a client's dpCreatePlayer, the end of a dpEnumSessions with a timeout) are queued and
 *   run from HgNet_Receive, as ANET ran them from dpReceive. A join gives up after 15 s (Q-8).
 * - The pump (GNS RunCallbacks, discovery, receive, the join's and the election's deadlines) runs inside
 *   HgNet_Receive and HgNet_ReadyToFreeze, as ANET did its work inside dpReceive (dp_election_poll included). No
 *   thread of our own: the relay it served is gone, and the wire (acknowledgements, resends, keep-alives, the 41 s
 *   timeout) is kept by GNS's own service thread (steamnetworkingsockets_socketthread.cpp SteamNetworkingThreadProc,
 *   started at :3829), whatever the game does. Everything runs on the game's thread.
 * - A machine silent for 41 s is dropped (GNS TimeoutConnected = dp_PLAYER_TIMEOUT_SECS, anet.h).
 */
#include "hgnet.h"

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(HgNetSession) == 0x5f, "the session record is 0x5f bytes (anet.h dp_session_t)");
static_assert(sizeof(HgNetPlayerRec) == 0x37, "the player record is 0x37 bytes (anet.h dp_playerId_t)");
static_assert(sizeof(HgNetGroupRec) == 0x1e, "the group record is 0x1e bytes (anet.h dp_groupId_t)");
static_assert(sizeof(HgNetMemberRec) == 6, "the member record is 6 bytes");
static_assert(sizeof(HgNetTransportInfo) == 0x32, "the transport description is 0x32 bytes (anet.h comm_driverInfo_t)");
#endif

// Built only with GameNetworkingSockets (third_party/net.cmake: MSVC for now). Without it this file compiles nothing.
#ifdef HGNET_HAVE_GNS

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include <steam/steamnetworkingsockets.h>
#include <steam/isteamnetworkingutils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <random>
#include <vector>

extern "C" void DebugPrintf(const char *fmt, ...);              // launcher/debug.h

// a message and its 5-byte frame (MessageFrame) must fit GNS's largest send
static_assert(HGNET_MAXLEN_RELIABLE + 5 <= k_cbMaxSteamNetworkingSocketsMessageSizeSend, "HgNet's reliable limit");
static_assert(HGNET_MAXLEN_UNRELIABLE + 5 <= k_cbMaxSteamNetworkingSocketsMessageSizeSend, "HgNet's unreliable limit");
extern "C" const char *Hooks_ConfigString(const char *key);   // hooks/hook.h (hgrc.cfg "key=value")

namespace {

using Clock = std::chrono::steady_clock;
using Ms = std::chrono::milliseconds;

// ---- constants ------------------------------------------------------------------------------------------------

constexpr uint32_t kToken = 1;                            // the one state's token (non-zero; NMSAVE.CFG +0)
constexpr int kPlayersPerHost = HGNET_IDS_PER_MACHINE;
constexpr uint16_t kFirstGroupId = HGNET_FIRST_GROUP_ID;
constexpr uint16_t kEndGroupId = HGNET_FIRST_GROUP_ID + HGNET_MAX_GROUPS;   // ids 8..11 (the 4 group tables)
constexpr unsigned kMaxIds = 64000;                       // aneterr.h dp_MAXDPIDS
constexpr uint16_t kIdNameServer = 0;                     // anet.h dp_ID_NAMESERVER
constexpr uint16_t kDefaultGamePort = 27215;             // hgrc.cfg netport= (Q-15)
constexpr uint16_t kDefaultDiscoveryPort = 27216;         // hgrc.cfg netdiscport= (Q-15)
constexpr int kProbeIntervalMs = 500;     // discovery queries (Q-7)
constexpr int kListedLifeMs = 3000;       // a session not heard of for this long is dropped from the list (Q-7)
constexpr int kJoinTimeoutMs = 15000;     // a join: connection + answer (Q-8)
// the election's deadline (anet2.dll 0x1000bb80: now + dpio maxRxInterval / 2; maxRxInterval 41 x 1000 ms, 0x10010220)
constexpr int kMaxRxIntervalMs = HGNET_TIMEOUT_SECS * 1000;
constexpr int kElectionLenMs = kMaxRxIntervalMs / 2;
constexpr int16_t kSessionIsServer = 0x08;          // anet.h dp_SESSION_FLAGS_ISSERVER
constexpr int16_t kSessionMigrateForbidden = 0x20;  // anet.h dp_SESSION_FLAGS_MIGRATE_FORBIDDEN
constexpr uint16_t kIdNone = HGNET_ID_END;          // dp_ID_NONE: the tally's start (0x1000bc20)
constexpr int32_t kKindLobby = 1;                   // HG's dwUser1 for the lobby (HGSHELL 0x1002bb9a)
const char kTransportFile[] = "wipx2.dll"; // 1.2's IPX transport file name (Q-6: an inert string)
const char kTransportName[] = "IPX";      // HGSHELL 0x1002e06e: "IPX" -> slot 0 (the LAN game)

// discovery packets (plain UDP): "HGRC", version, operation, then the operation's fields (little-endian)
const uint8_t kMagic[4] = {'H', 'G', 'R', 'C'};
constexpr uint8_t kDiscVersion = 1;
constexpr uint8_t kOpQuery = 'q';         // (nothing)                     -> kOpSession
constexpr uint8_t kOpSession = 's';       // u16 game port, u16 discovery port, HgNetSession
constexpr uint8_t kOpPlayersQuery = 'r';  // u16 karma                     -> kOpPlayers
constexpr uint8_t kOpPlayers = 'a';       // u16 karma, u8 n, n x (u16 id, 24-byte name)

// session frames on the GNS connections (first byte); a game message keeps its bytes after the 5-byte header
enum : uint8_t {
    kFrMessage = 'M',      // u16 from, u16 to, payload: a game message, sent straight to its machine (never relayed)
    kFrJoin = 'J',         // client -> host: u16 karma, u16 the client's game port
    kFrAccept = 'A',       // host -> client: u16 firstId, HgNetSession, players, groups, hosts, u16 master (snapshot)
    kFrRefuse = 'F',       // host -> client: u8 reason (1 no such session, 2 full)
    kFrPlayerAdd = 'P',    // u16 id, u16 karma, 24-byte name
    kFrPlayerDel = 'p',    // u16 id (host -> clients: a machine left)
    kFrPlayerName = 'N',   // u16 id, 24-byte name
    kFrGroupAdd = 'G',     // u16 id, 24-byte name
    kFrMemberAdd = 'E',    // u16 group, u16 player
    kFrSessionDesc = 'D',  // host -> clients: HgNetSession
    kFrLeave = 'L',        // client -> host: leaving
    kFrHostAdd = 'H',      // host -> clients: u16 firstId, u32 IPv4, u16 game port (ANET's hosts table entry)
    kFrHostDel = 'h',      // host -> clients: u16 firstId
    kFrHello = 'I',        // a direct link to another member, first frame: u16 karma, u16 the opener's firstId
    kFrVote = 'V',         // to every machine: u16 the id voted for (dpSendVote's 2 bytes; the voter is the link's)
    kFrVictory = 'W',      // new master -> every machine, tag only (dpSendVictory)
};

// ---- small helpers --------------------------------------------------------------------------------------------

std::atomic<bool> g_log;

void Log(const char *fmt, ...)
{
    if (!g_log)
        return;
    char buf[220];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, args);
    va_end(args);
    DebugPrintf("hgnet: %s\n", buf);
}

struct Out {
    std::vector<uint8_t> b;
    void u8(unsigned v) { b.push_back(static_cast<uint8_t>(v)); }
    void u16(unsigned v)
    {
        u8(v & 0xff);
        u8((v >> 8) & 0xff);
    }
    void u32(uint32_t v)
    {
        u16(v & 0xffff);
        u16(v >> 16);
    }
    void bytes(const void *p, size_t n)
    {
        const uint8_t *q = static_cast<const uint8_t *>(p);
        b.insert(b.end(), q, q + n);
    }
};

struct In {
    const uint8_t *p;
    size_t n;
    size_t i = 0;
    bool ok = true;
    In(const void *data, size_t size) : p(static_cast<const uint8_t *>(data)), n(size) {}
    unsigned u8()
    {
        if (i + 1 > n) {
            ok = false;
            return 0;
        }
        return p[i++];
    }
    unsigned u16()
    {
        unsigned a = u8();
        return a | (u8() << 8);
    }
    uint32_t u32()
    {
        uint32_t a = u16();
        return a | (static_cast<uint32_t>(u16()) << 16);
    }
    void bytes(void *d, size_t k)
    {
        if (i + k > n) {
            ok = false;
            std::memset(d, 0, k);
            return;
        }
        std::memcpy(d, p + i, k);
        i += k;
    }
};

std::mt19937 &Rng()
{
    static std::mt19937 rng(static_cast<uint32_t>(std::random_device{}()) ^
                            static_cast<uint32_t>(Clock::now().time_since_epoch().count()));
    return rng;
}

// a random non-zero karma (ANET's dp_karma_t, anet_map section 2a)
int16_t NewKarma()
{
    int16_t k;
    do
        k = static_cast<int16_t>(Rng()() & 0xffff);
    while (k == 0);
    return k;
}

// a player's karma: dpCreatePlayer 0x1000ad10, rand() & 0x7fff until non-zero
int16_t NewPlayerKarma()
{
    int16_t k;
    do
        k = static_cast<int16_t>(Rng()() & 0x7fff);
    while (k == 0);
    return k;
}

// a name up to its first NUL, at most max bytes, NUL-padded, never converted (the encoded pilot record carries bytes
// >= 0x80). Player names: max HGNET_NAME_LEN (24), so the field may hold no NUL; every reader stops at 24 (the "d1" /
// "d2" record's next byte, bloblen, is 0). 1.2 kept at most 23 (dpCreatePlayer 0x1000ad10 / dpSetPlayerName
// 0x1000b140 strncpy 24, then the pack 0x1000aee0 stops at 23), which cut the 16th byte of a 16-byte pilot name (the
// shell's 24-byte record 0x1011ea4b: 8 header bytes + the name, the new-pilot field takes 16 bytes, 0x101490b5): a
// 1.2 bug, fixed. Group names: max 23, as 1.2 (dpCreateGroup
// 0x1000d8b0 keeps at most 0x17 bytes).
void CopyName(uint8_t out[HGNET_NAME_LEN], const char *name, size_t max)
{
    std::memset(out, 0, HGNET_NAME_LEN);
    if (name == nullptr)
        return;
    size_t n = 0;
    while (n < max && n < HGNET_NAME_LEN && name[n] != '\0')
        n++;
    std::memcpy(out, name, n);
}

constexpr size_t kPlayerNameMax = HGNET_NAME_LEN;      // 24: the shell's whole encoded pilot record (fixes a 1.2 bug)
constexpr size_t kGroupNameMax = HGNET_NAME_LEN - 1;   // 23 (dpCreateGroup 0x1000d8b0)

// hgrc.cfg netport= / netdiscport= (Q-15); ANET read its settings from gtest.ini (dpini_SetFile, HGSHELL 0x1002a3d0)
uint16_t ConfigPort(const char *key, uint16_t def)
{
    const char *text = Hooks_ConfigString(key);
    if (text == nullptr)
        return def;
    char *end = nullptr;
    unsigned long v = std::strtoul(text, &end, 10);
    if (end == text || *end != '\0' || v == 0 || v > 65535) {
        Log("hgrc.cfg %s=%s is not a port; %u used", key, text, def);
        return def;
    }
    return static_cast<uint16_t>(v);
}

uint16_t GamePort() { return ConfigPort("netport", kDefaultGamePort); }
uint16_t DiscoveryPort() { return ConfigPort("netdiscport", kDefaultDiscoveryPort); }

// ---- plain UDP sockets (discovery) ------------------------------------------------------------------------------

#ifdef _WIN32
using Sock = SOCKET;
const Sock kNoSock = INVALID_SOCKET;
void CloseSock(Sock s) { closesocket(s); }
#ifndef SIO_UDP_CONNRESET
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR, 12)
#endif
#else
using Sock = int;
const Sock kNoSock = -1;
void CloseSock(Sock s) { close(s); }
#endif

bool g_winsock;

// a non-blocking IPv4 UDP socket bound to any address, port (0: any); kNoSock when it fails
Sock UdpSocket(uint16_t port, bool broadcast)
{
    Sock s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == kNoSock)
        return kNoSock;
#ifdef _WIN32
    u_long nb = 1;
    ioctlsocket(s, FIONBIO, &nb);
    // an ICMP "port unreachable" must not fail the next recvfrom
    BOOL reset = FALSE;
    DWORD got = 0;
    WSAIoctl(s, SIO_UDP_CONNRESET, &reset, sizeof reset, nullptr, 0, &got, nullptr, nullptr);
#else
    fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK);
#endif
    if (broadcast) {
        int on = 1;
        setsockopt(s, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char *>(&on), sizeof on);
    }
    sockaddr_in sa;
    std::memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);
    sa.sin_port = htons(port);
    if (bind(s, reinterpret_cast<sockaddr *>(&sa), sizeof sa) != 0) {
        CloseSock(s);
        return kNoSock;
    }
    return s;
}

void SendTo(Sock s, uint32_t ip, uint16_t port, const std::vector<uint8_t> &data)
{
    sockaddr_in sa;
    std::memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(ip);
    sa.sin_port = htons(port);
    sendto(s, reinterpret_cast<const char *>(data.data()), static_cast<int>(data.size()), 0,
           reinterpret_cast<sockaddr *>(&sa), sizeof sa);
}

// one datagram, or false when none is waiting
bool RecvFrom(Sock s, uint8_t *buf, int size, int *got, uint32_t *ip, uint16_t *port)
{
    for (;;) {
        sockaddr_in sa;
#ifdef _WIN32
        int len = sizeof sa;
#else
        socklen_t len = sizeof sa;
#endif
        int n = static_cast<int>(recvfrom(s, reinterpret_cast<char *>(buf), size, 0, reinterpret_cast<sockaddr *>(&sa),
                                          &len));
        if (n >= 0) {
            *got = n;
            *ip = ntohl(sa.sin_addr.s_addr);
            *port = ntohs(sa.sin_port);
            return true;
        }
#ifdef _WIN32
        int err = WSAGetLastError();
        if (err == WSAECONNRESET || err == WSAEMSGSIZE)
            continue;
#endif
        return false;
    }
}

// where the discovery queries go: the LAN's broadcast (as ANET's IPX transport broadcast; no per-adapter broadcasts)
std::vector<uint32_t> BroadcastTargets()
{
    return std::vector<uint32_t>{0xffffffffu};
}

// adrMaster of a listed session (ANET kept the master's address there; never read by the game): IPv4, game port,
// discovery port, big-endian
void PutAddress(HgNetSession *s, uint32_t ip, uint16_t gamePort, uint16_t discPort)
{
    std::memset(s->adrMaster, 0, sizeof s->adrMaster);
    s->adrMaster[0] = static_cast<unsigned char>(ip >> 24);
    s->adrMaster[1] = static_cast<unsigned char>(ip >> 16);
    s->adrMaster[2] = static_cast<unsigned char>(ip >> 8);
    s->adrMaster[3] = static_cast<unsigned char>(ip);
    s->adrMaster[4] = static_cast<unsigned char>(gamePort >> 8);
    s->adrMaster[5] = static_cast<unsigned char>(gamePort);
    s->adrMaster[6] = static_cast<unsigned char>(discPort >> 8);
    s->adrMaster[7] = static_cast<unsigned char>(discPort);
}

void GetAddress(const HgNetSession *s, uint32_t *ip, uint16_t *gamePort, uint16_t *discPort)
{
    const unsigned char *a = s->adrMaster;
    *ip = (static_cast<uint32_t>(a[0]) << 24) | (static_cast<uint32_t>(a[1]) << 16) |
          (static_cast<uint32_t>(a[2]) << 8) | a[3];
    *gamePort = static_cast<uint16_t>((a[4] << 8) | a[5]);
    *discPort = static_cast<uint16_t>((a[6] << 8) | a[7]);
}

// ---- the state (H2) ----------------------------------------------------------------------------------------------

struct Player {
    uint16_t id;
    int16_t karma;
    uint8_t name[HGNET_NAME_LEN];
};

// the machine a player id belongs to: ANET hands each machine a block of dp_PLAYERS_PER_HOST ids and keys the machine
// by the block's first id (dp2.c dpHandleJoinSession: firstId = dp_PLAYERS_PER_HOST * hostid; dp_hosts_cb deletes
// the players firstId .. firstId + dp_PLAYERS_PER_HOST - 1 with their machine)
uint16_t BlockOf(uint16_t id) { return static_cast<uint16_t>(id - id % kPlayersPerHost); }

struct Group {
    uint16_t id;
    uint8_t name[HGNET_NAME_LEN];
    std::vector<uint16_t> members;
};

// ANET's hosts table (dp2.c: one record per machine of the session, keyed by its first id, held by every machine):
// here with the address the machine's game port listens on, so that every machine can open its links to the others
struct Host {
    uint16_t firstId;
    uint32_t ip;                 // as the master saw it (0: not known; the master's own record on the master)
    uint16_t port;               // its game port
};

// A link to another machine of the session (ANET: its comm handle, keyed by the machine's first id: dpid2commHdl /
// commHdl4dpid). Every machine has one to every other: on the master the joined machines' connections, on another
// machine the master's connection and the links to the other members.
struct Machine {
    HSteamNetConnection conn;
    uint16_t firstId;
    bool outgoing = false;       // this machine opened the connection (GNS ConnectByIPAddress), not accepted it
};

// the election's votes (dp +0x14c, 0x1000bb80): one per voter (1.2 keys them by the voter's handle), the id voted
// for; kept until the election ends (0x1000bbe0 frees the table), never aged
struct Vote {
    uint16_t voter;
    uint16_t candidate;
};

struct Event {
    enum Kind { kCall, kMessage } kind;
    uint16_t from = 0, to = 0;
    std::vector<uint8_t> data;
    std::function<void()> call;
};

struct Listed {                  // a session heard of on the LAN (ANET's sessions table)
    HgNetSession rec;
    uint32_t ip;
    uint16_t gamePort;
    Clock::time_point seen;
};

struct Remote {                  // the players of a listed session (dpEnumPlayers of a remote session)
    int16_t karma;
    uint32_t ip;
    uint16_t discPort;
    std::vector<Player> players;
};

struct EnumEnd {                 // the NULL call of a dpEnumSessions with a timeout, due at
    HgNetSessionCallback cb;
    void *ctx;
    Clock::time_point at;
};

// One session as this machine sees it. The current one is the game's; the background lobby is a lobby this machine
// still masters after its player closed it: it has no
// player on this machine and hands nothing to the game.
struct Session {
    bool background = false;
    enum Role { kNone, kHost, kClient } role = kNone;
    HgNetSession sess = {};
    std::vector<Player> players; // sorted by id
    std::vector<Group> groups;   // in creation order
    std::vector<Host> hosts;     // ANET's hosts table, this machine included
    uint16_t firstId = 0, nextId = 0;
    uint16_t masterId = 0;       // ANET's hMaster as a first id: the master, or in an election the one voted for
    std::vector<Machine> machines;   // the links to the other machines (see Machine)
    std::vector<Machine> spare;      // a second connection to a machine already linked: both opened one (OpenLink);
                                     // read until its opener closes it, never sent on (see PendingHandle's hello)

    // This machine's own tables (myplayers {4}, grmyplayers {9}; anet2.dll 0x100098b0: no table callback), on every
    // machine. dpCreatePlayer / dpSetPlayerName write myplayers, dpAddPlayerToGroup grmyplayers (on the master for
    // any player). They go to their subscriber (the master this machine subscribed to, dp_subscribe_host 0x10009fd0),
    // whose dp_subscribe_client (0x10009480) maps them straight into its players / group players; they reach this
    // machine's players (record, "d1", the create callback) / the group ("d5") when the master publishes them back.
    // On the master (hMaster == PLAYER_ME, also a machine that voted for itself) dpCreatePlayer / dpSetPlayerName /
    // dpAddPlayerToGroup also write players / the group's players at once (0x1000ad10, 0x1000b140, 0x1000db20).
    std::vector<Player> myPlayers;
    std::vector<std::pair<uint16_t, uint16_t>> myMembers;   // (group, player)
    uint16_t subscriber = 0;     // the machine this machine's own tables go to (dp_subscribe_host); 0 when none or
                                 // when its link closed (dp_openHdl_cb's dptab_deletePeer, 0x10007340)
    HgNetPlayerCallback createCb = nullptr;   // dpCreatePlayer's callback (+0xa4): pending until the player enters
    void *createCtx = nullptr;                // players (0x10005770) or dpClose (0x1000a090)
    // the machines this machine publishes players / hosts / groups / group players / the session record to
    // (dp_subscribe_client 0x10009480: on the master at each join, on an election's winner for every host); a machine
    // goes when its link closes (dptab_deletePeer)
    std::vector<uint16_t> subscribers;

    // master
    unsigned hostBlocks = 0;
    uint16_t nextGroup = kFirstGroupId;

    // client
    HSteamNetConnection hostConn = k_HSteamNetConnection_Invalid;   // the link to masterId (none: this machine)
    bool joining = false;
    HgNetSession joinRec = {};
    HgNetSessionCallback joinCb = nullptr;
    void *joinCtx = nullptr;
    Clock::time_point joinDeadline;

    // election (anet2.dll dp +0x144 deadline, +0x148 hosts at the start, +0x14c votes)
    bool electing = false;       // the votes table exists (0x1000bb80 .. 0x1000bbe0)
    int startHosts = 0;          // the hosts table's size at the start (minus 1 when a vote started it)
    Clock::time_point electionDeadline;
    std::vector<Vote> votes;
    bool pleaseClose = false;    // dp +0x88: closed (dpClose, no "d9") by the next pump (dpPoll 0x1000cfa0)
    bool leave = false;          // the background lobby yielded its master role: closed by the next pump
};

struct Closed {
    HSteamNetConnection conn;
    bool graceful;               // ClosedByPeer (ANET: FIN received) rather than a timeout / failure
};

struct State {
    bool used = false;
    Session cur;                 // the game's session
    Session bg;                  // the background lobby (at most one)
    // 1.2's dptab has a peer PLAYER_ME only once this machine, not being the master, set itself as master (set master
    // 0x1000c170: dptab_addPeer(new handle) before dptab_changePublisher); the dptab lives as long as the dp_t
    // (dpCreate .. dpDestroy). Without it a machine whose hMaster is PLAYER_ME cannot follow another (changePublisher
    // from PLAYER_ME answers 0x12): the original creator of a session.
    bool selfPeer = false;

    // GNS: one listen socket on the game port and one poll group for every connection, shared by both sessions;
    // opened by HgNet_Create, as wipx2.dll's commInit opened its one socket
    HSteamListenSocket listen = k_HSteamListenSocket_Invalid;
    HSteamNetPollGroup poll = k_HSteamNetPollGroup_Invalid;
    uint16_t gamePort = 0;
    std::vector<HSteamNetConnection> pending;  // accepted, first frame (join or hello) not yet read
    std::vector<Closed> closed;                // connections the peer closed / that failed (status callback)

    // the discovery port, opened by HgNet_Create; answered for the sessions this machine masters
    Sock discListen = kNoSock;
    uint16_t discPort = 0;

    // discovery (looking for sessions), from HgNet_Create on
    Sock probe = kNoSock;
    uint16_t probePort = 0;                    // the discovery port the queries go to
    Clock::time_point nextProbe;
    std::vector<uint32_t> targets;
    std::vector<Listed> listed;
    std::vector<Remote> remotes;
    std::vector<EnumEnd> enumEnds;

    std::deque<Event> events;                  // the current session's, for HgNet_Receive

    State() { bg.background = true; }
};

State g_state;
bool g_gnsUp;
ISteamNetworkingSockets *g_sockets;

State *Find(uint32_t token)
{
    if (token != kToken || !g_state.used)
        return nullptr;
    return &g_state;
}

Player *FindPlayer(Session &S, uint16_t id)
{
    for (Player &p : S.players)
        if (p.id == id)
            return &p;
    return nullptr;
}

Group *FindGroup(Session &S, uint16_t id)
{
    for (Group &g : S.groups)
        if (g.id == id)
            return &g;
    return nullptr;
}

Machine *FindMachine(Session &S, HSteamNetConnection c)
{
    for (Machine &m : S.machines)
        if (m.conn == c)
            return &m;
    return nullptr;
}

Host *FindHost(Session &S, uint16_t firstId)
{
    for (Host &h : S.hosts)
        if (h.firstId == firstId)
            return &h;
    return nullptr;
}

void RemoveHostEntry(Session &S, uint16_t firstId)
{
    S.hosts.erase(std::remove_if(S.hosts.begin(), S.hosts.end(), [&](const Host &h) { return h.firstId == firstId; }),
                  S.hosts.end());
}

void AddPlayer(Session &S, const Player &p)
{
    auto at = std::lower_bound(S.players.begin(), S.players.end(), p.id,
                               [](const Player &a, uint16_t id) { return a.id < id; });
    S.players.insert(at, p);
}

// a player of this machine (its own id block)
bool IsLocal(const Session &S, uint16_t id) { return S.firstId != 0 && BlockOf(id) == S.firstId; }

bool InSession(const Session &S) { return S.role != Session::kNone; }

// hMaster == PLAYER_ME: the session's master, or a machine that voted for itself in an election (anet2.dll tests
// `hMaster == -2` in dpCreatePlayer 0x1000ad10, dpSetPlayerName 0x1000b140, dpAddPlayerToGroup 0x1000db20,
// dpCreateGroup 0x1000d8b0 and the session record's set 0x10008560)
bool IsMaster(const Session &S) { return S.firstId != 0 && S.masterId == S.firstId; }

HgNetSession CurrentDesc(const Session &S)
{
    HgNetSession s = S.sess;
    s.currentPlayers = static_cast<int16_t>(S.players.size());
    return s;
}

// the IPv4 address a connection comes from (the master records a joiner's address for the hosts table)
uint32_t RemoteIp(HSteamNetConnection c)
{
    SteamNetConnectionInfo_t info;
    if (g_sockets->GetConnectionInfo(c, &info))
        return info.m_addrRemote.GetIPv4();
    return 0;
}

// ---- the event queue (H9: what HgNet_Receive hands out) -----------------------------------------------------------

void QueueMessage(Session &S, uint16_t from, uint16_t to, const void *data, size_t size)
{
    if (S.background)
        return;   // the background lobby has no player on this machine: nothing goes to the game
    Event e;
    e.kind = Event::kMessage;
    e.from = from;
    e.to = to;
    e.data.assign(static_cast<const uint8_t *>(data), static_cast<const uint8_t *>(data) + size);
    g_state.events.push_back(std::move(e));
}

// a game message (frame 'M', or this machine's own block in Route) for HgNet_Receive. dp2.c dp_receive, after the
// envelope checks, for every user packet (the loopback queue's included): "Enforce restriction that you can't send
// to yourself": env->src != dp_ID_NAMESERVER && env->src == env->dest → dp_RES_AGAIN (dropped; dpReceive goes on to
// the next packet). dp_ID_NAMESERVER is 0 (anet.h), so a message from 0 to 0 is kept.
void QueueGameMessage(Session &S, uint16_t from, uint16_t to, const void *data, size_t size)
{
    if (from != kIdNameServer && from == to)
        return;
    QueueMessage(S, from, to, data, size);
}

// H11: a game callback, run from HgNet_Receive
void QueueCall(std::function<void()> call)
{
    Event e;
    e.kind = Event::kCall;
    e.call = std::move(call);
    g_state.events.push_back(std::move(e));
}

void PutTag(uint8_t *b, unsigned tag)
{
    b[0] = static_cast<uint8_t>(tag & 0xff);
    b[1] = static_cast<uint8_t>(tag >> 8);
}

// "d1" / "d2": the tag and the player record (id +2, name +0x10 counting the tag: HGSHELL 0x1011fabc / 0x1011ff24,
// the sim's net_process.c); ANET queued them with from 0, to 0
void NoticePlayer(Session &S, unsigned tag, const Player &p)
{
    uint8_t b[2 + sizeof(HgNetPlayerRec)];
    HgNetPlayerRec r;
    std::memset(&r, 0, sizeof r);
    r.id = p.id;
    r.karma = p.karma;
    std::memcpy(r.name, p.name, HGNET_NAME_LEN);
    PutTag(b, tag);
    std::memcpy(b + 2, &r, sizeof r);
    QueueMessage(S, 0, 0, b, sizeof b);
}

// "d3": the tag and the group record (groups callback 0x10005b40: +0 id, +2 id again, +4 name, +0x1c session karma)
void NoticeGroup(Session &S, unsigned tag, const Group &g)
{
    uint8_t b[2 + sizeof(HgNetGroupRec)];
    HgNetGroupRec r;
    std::memset(&r, 0, sizeof r);
    r.id = g.id;
    r.id2 = g.id;
    std::memcpy(r.name, g.name, HGNET_NAME_LEN);
    r.sessionKarma = S.sess.karma;
    PutTag(b, tag);
    std::memcpy(b + 2, &r, sizeof r);
    QueueMessage(S, 0, 0, b, sizeof b);
}

// "d5" / "d6": the tag, group +2, player +4, session karma +6 (HGSHELL 0x1012043c / 0x101206aa)
void NoticeMember(Session &S, unsigned tag, uint16_t group, uint16_t player)
{
    uint8_t b[2 + sizeof(HgNetMemberRec)];
    HgNetMemberRec r;
    r.group = group;
    r.player = player;
    r.sessionKarma = S.sess.karma;
    PutTag(b, tag);
    std::memcpy(b + 2, &r, sizeof r);
    QueueMessage(S, 0, 0, b, sizeof b);
}

// ---- sending on GNS (H8) -------------------------------------------------------------------------------------------

// GNS SendMessageToConnection: ANET's reliable flag -> ReliableNoNagle, otherwise UnreliableNoNagle (Q-5)
void Send(HSteamNetConnection c, const Out &o, bool reliable)
{
    if (c == k_HSteamNetConnection_Invalid)
        return;
    EResult r = g_sockets->SendMessageToConnection(c, o.b.data(), static_cast<uint32>(o.b.size()),
                                                   reliable ? k_nSteamNetworkingSend_ReliableNoNagle
                                                            : k_nSteamNetworkingSend_UnreliableNoNagle,
                                                   nullptr);
    if (r != k_EResultOK)
        Log("send on connection %u: result %d", c, static_cast<int>(r));
}

HSteamNetConnection LinkConn(const Session &S, uint16_t first);

// a change of this machine's published tables to each subscriber except one (0: none excepted), as dptab_set sends a
// changed record to every subscriber of the table (0x100136e0). A machine with no subscriber (a client; a machine
// voting for itself) sends nothing.
void Broadcast(Session &S, const Out &o, HSteamNetConnection except)
{
    for (uint16_t first : S.subscribers) {
        HSteamNetConnection c = LinkConn(S, first);
        if (c != except)
            Send(c, o, true);
    }
}

Out PlayerFrame(uint8_t fr, const Player &p)
{
    Out o;
    o.u8(fr);
    o.u16(p.id);
    if (fr == kFrPlayerAdd)
        o.u16(static_cast<uint16_t>(p.karma));
    if (fr != kFrPlayerDel)
        o.bytes(p.name, HGNET_NAME_LEN);
    return o;
}

Out MemberFrame(uint16_t group, uint16_t player)
{
    Out o;
    o.u8(kFrMemberAdd);
    o.u16(group);
    o.u16(player);
    return o;
}

// master: a players table change to every machine except one (0: none). ANET's dptab_set sends a changed record to
// every subscriber of the table, the machine it came from included (dptab.c: no subscriber skipped).
void SendPlayer(Session &S, uint8_t fr, const Player &p, HSteamNetConnection except)
{
    Broadcast(S, PlayerFrame(fr, p), except);
}

// master: a group membership to every machine except one (0: none)
void SendMember(Session &S, uint16_t group, uint16_t player, HSteamNetConnection except)
{
    Broadcast(S, MemberFrame(group, player), except);
}

// a change of this machine's own tables (myplayers / grmyplayers) to their subscriber (dptab_set sends to the table's
// subscribers). The subscriber is the master this machine last subscribed to (none on the session's creator); once
// that machine's link closed it is gone (dptab_deletePeer in 0x10007340) and the change stays here until a Victory
// subscribes the new master (0x1000cf00).
void SendToSubscriber(Session &S, const Out &o)
{
    if (S.subscriber == 0 || S.subscriber == S.firstId)
        return;
    Send(LinkConn(S, S.subscriber), o, true);
}

void SendHost(Session &S, const Host &h, HSteamNetConnection except)
{
    Out o;
    o.u8(kFrHostAdd);
    o.u16(h.firstId);
    o.u32(h.ip);
    o.u16(h.port);
    Broadcast(S, o, except);
}

void SendHostDel(Session &S, uint16_t firstId, HSteamNetConnection except)
{
    Out o;
    o.u8(kFrHostDel);
    o.u16(firstId);
    Broadcast(S, o, except);
}

// master: the session record to every machine (ANET's dp_setSessionDesc publishes it)
void SendSessionDesc(Session &S)
{
    Out o;
    o.u8(kFrSessionDesc);
    HgNetSession cur = CurrentDesc(S);
    o.bytes(&cur, sizeof cur);
    Broadcast(S, o, 0);
}

// ---- table changes, with ANET's notices on this machine (H6, H7, H10) ------------------------------------------------

// removes a player: "d6" for each of its groups, then "d2" (ANET deletes the group entries before it sends DELPLAYER)
void RemovePlayer(Session &S, uint16_t id)
{
    Player *p = FindPlayer(S, id);
    if (p == nullptr)
        return;
    for (Group &g : S.groups) {
        auto it = std::find(g.members.begin(), g.members.end(), id);
        if (it != g.members.end()) {
            g.members.erase(it);
            NoticeMember(S, HGNET_NOTE_DELMEMBER, g.id, id);
        }
    }
    Player copy = *p;
    S.players.erase(S.players.begin() + (p - S.players.data()));
    NoticePlayer(S, HGNET_NOTE_DELPLAYER, copy);
}

// a machine's players go with its host record (dp2.c dp_hosts_cb: the ids firstId .. firstId + dp_PLAYERS_PER_HOST
// - 1 deleted; dp_players_cb gives "d6" / "d2" for each); returns what was removed
std::vector<Player> DropMachinePlayers(Session &S, uint16_t firstId)
{
    std::vector<Player> gone;
    for (const Player &p : S.players)
        if (BlockOf(p.id) == firstId)
            gone.push_back(p);
    for (const Player &p : gone)
        RemovePlayer(S, p.id);
    return gone;
}

Player *FindMine(Session &S, uint16_t id)
{
    for (Player &p : S.myPlayers)
        if (p.id == id)
            return &p;
    return nullptr;
}

// A player entered this machine's players table (players callback 0x100058d0 -> player notify 0x10005770): when it
// is of this machine's id block and a create callback is pending, the callback (id, name, local) first and then
// cleared; then "d1" to this machine's game. now: the table was set inside the game's own call (dpCreatePlayer /
// dpSetPlayerName on the master), where 1.2's callback ran before the call returned; otherwise it runs from
// HgNet_Receive, in order with the notices (1.2: inside dpReceive).
void NotifyCreated(Session &S, const Player &p, bool now)
{
    if (IsLocal(S, p.id) && S.createCb != nullptr) {
        HgNetPlayerCallback cb = S.createCb;
        void *ctx = S.createCtx;
        S.createCb = nullptr;
        S.createCtx = nullptr;
        uint16_t id = p.id;
        std::vector<char> nm(p.name, p.name + HGNET_NAME_LEN);
        nm.push_back('\0');
        if (now)
            cb(id, nm.data(), HGNET_PLAYER_LOCAL, ctx);
        else
            QueueCall([cb, ctx, id, nm]() mutable { cb(id, nm.data(), HGNET_PLAYER_LOCAL, ctx); });
    }
    NoticePlayer(S, HGNET_NOTE_ADDPLAYER, p);
}

// The session closes with a create callback pending: dp2.c dpClose (and dpCastoffSession) calls it once as
// dpCreatePlayer_cb(dp_ID_NONE, "", 0, context) and clears it. now: inside the game's own close (HgNet_Close /
// HgNet_Destroy, as ANET's dpClose called it); otherwise queued for HgNet_Receive (a session lost inside the pump: ANET's
// dpReceive ran dpClose for pleaseClose).
void FailPendingCreate(Session &S, bool now)
{
    if (S.createCb == nullptr)
        return;
    HgNetPlayerCallback cb = S.createCb;
    void *ctx = S.createCtx;
    S.createCb = nullptr;
    S.createCtx = nullptr;
    if (now) {
        char empty[1] = {'\0'};
        cb(HGNET_ID_END, empty, 0, ctx);
    } else {
        QueueCall([cb, ctx] {
            char empty[1] = {'\0'};
            cb(HGNET_ID_END, empty, 0, ctx);
        });
    }
}

// master: a record into players (dpCreatePlayer / dpSetPlayerName with hMaster == PLAYER_ME; a client's myplayers
// record, which dp_subscribe_client maps straight into the master's players), published to every subscriber, the
// machine it came from included; unchanged data is not passed on (dptab_set's bIgnore). A new player: player notify
// ("d1"; the create callback for this machine's own, inside the call when now); a changed one (a rename): no notice
// (0x10005770 acts on created and deleted records only).
void MasterPutPlayer(Session &S, const Player &p, bool now)
{
    Player *q = FindPlayer(S, p.id);
    if (q == nullptr) {
        AddPlayer(S, p);
        SendPlayer(S, kFrPlayerAdd, p, 0);
        NotifyCreated(S, p, now);
        return;
    }
    if (std::memcmp(q->name, p.name, HGNET_NAME_LEN) == 0)
        return;
    std::memcpy(q->name, p.name, HGNET_NAME_LEN);
    SendPlayer(S, kFrPlayerName, *q, 0);
}

// master: a membership into the group's players (dpAddPlayerToGroup on the master; a client's grmyplayers record,
// which dp_subscribe_client maps into the master's group players table), published to every machine, the sender
// included; "d5" here (dp_group_players_cb). Already there: nothing (bIgnore).
void MasterPutMember(Session &S, uint16_t gid, uint16_t pid)
{
    Group *g = FindGroup(S, gid);
    if (g == nullptr || std::find(g->members.begin(), g->members.end(), pid) != g->members.end())
        return;
    g->members.push_back(pid);
    SendMember(S, gid, pid, 0);
    NoticeMember(S, HGNET_NOTE_ADDMEMBER, gid, pid);
}

// client: dp_subscribe_host: the subscriber gets this machine's whole myplayers and grmyplayers tables (dptab.c
// dptab_addSubscriber: "Now send the existing contents of the table!")
void SendMine(Session &S)
{
    for (const Player &p : S.myPlayers)
        SendToSubscriber(S, PlayerFrame(kFrPlayerAdd, p));
    for (const std::pair<uint16_t, uint16_t> &m : S.myMembers)
        SendToSubscriber(S, MemberFrame(m.first, m.second));
}

void ClearSession(Session &S)
{
    bool background = S.background;
    S = Session();
    S.background = background;
}

// the link to a machine of the session (none: no link, or this machine)
HSteamNetConnection LinkConn(const Session &S, uint16_t first)
{
    for (const Machine &m : S.machines)
        if (m.firstId == first)
            return m.conn;
    return k_HSteamNetConnection_Invalid;
}

// a machine's second connection (Session::spare), if any, closed
void DropSpare(Session &S, uint16_t first)
{
    for (size_t i = S.spare.size(); i-- > 0;)
        if (S.spare[i].firstId == first) {
            g_sockets->CloseConnection(S.spare[i].conn, 0, nullptr, false);
            S.spare.erase(S.spare.begin() + static_cast<std::ptrdiff_t>(i));
        }
}

// every link and second connection of a session closed (it is left, closed or lost)
void CloseLinks(Session &S, const char *why, bool linger)
{
    for (const Machine &m : S.machines)
        g_sockets->CloseConnection(m.conn, 0, why, linger);
    for (const Machine &m : S.spare)
        g_sockets->CloseConnection(m.conn, 0, why, linger);
    S.machines.clear();
    S.spare.clear();
}

// a link's handle closed here: the link goes (and is no longer the master's, if it was)
void DropLink(Session &S, uint16_t first)
{
    DropSpare(S, first);
    for (size_t i = 0; i < S.machines.size(); i++)
        if (S.machines[i].firstId == first) {
            HSteamNetConnection c = S.machines[i].conn;
            S.machines.erase(S.machines.begin() + static_cast<std::ptrdiff_t>(i));
            if (S.hostConn == c)
                S.hostConn = k_HSteamNetConnection_Invalid;
            g_sockets->CloseConnection(c, 0, nullptr, false);
            return;
        }
}

// a machine's handle closed, on this machine only (dp_openHdl_cb deletes its host record; dp_hosts_cb its players,
// with "d6" / "d2")
void DropHost(Session &S, uint16_t first)
{
    DropLink(S, first);
    RemoveHostEntry(S, first);
    DropMachinePlayers(S, first);
}

// a machine's link closed: it is no longer a peer of this machine's tables (dp_openHdl_cb's dptab_deletePeer,
// 0x10007340 -> 0x10012bf0): neither a subscriber of the published tables nor the subscriber of its own ones
void DeletePeer(Session &S, uint16_t first)
{
    S.subscribers.erase(std::remove(S.subscribers.begin(), S.subscribers.end(), first), S.subscribers.end());
    if (S.subscriber == first)
        S.subscriber = 0;
}

// master: a machine left (HgNet_Close, its connection closed or timed out after 41 s): its link, host record and
// players go here and on every other machine (frames 'p', 'h'; 1.2: the master's hosts / players tables publish the
// deletions)
void MasterDropHost(Session &S, uint16_t first, const char *why)
{
    Log("machine %u left session %d (%s)", first, S.sess.karma, why);
    DropSpare(S, first);
    for (size_t i = 0; i < S.machines.size(); i++)
        if (S.machines[i].firstId == first) {
            HSteamNetConnection c = S.machines[i].conn;
            S.machines.erase(S.machines.begin() + static_cast<std::ptrdiff_t>(i));
            g_sockets->CloseConnection(c, 0, "left", true);
            break;
        }
    DeletePeer(S, first);
    RemoveHostEntry(S, first);
    for (const Player &p : DropMachinePlayers(S, first))
        SendPlayer(S, kFrPlayerDel, p, 0);
    SendHostDel(S, first, 0);
}

void HandleVote(Session &S, uint16_t voter, bool hasVote, uint16_t candidate);

// master: the machine on connection c left; a running election is counted again (0x10007340: dpHandleVote(dp,
// PLAYER_NONE, NULL, 0) while the hosts count at the start is above 0)
void RemoveMachine(Session &S, HSteamNetConnection c, const char *why)
{
    Machine *m = FindMachine(S, c);
    if (m == nullptr)
        return;
    uint16_t first = m->firstId;
    MasterDropHost(S, first, why);
    if (InSession(S) && S.electing)
        HandleVote(S, 0, false, 0);
}

// client: the join answer never came, was a refusal, or the connection failed: cb(NULL) (0x1002e958 handles NULL)
void JoinFailed(Session &S, const char *why)
{
    Log("join failed (%s)", why);
    if (S.hostConn != k_HSteamNetConnection_Invalid)
        g_sockets->CloseConnection(S.hostConn, 0, "join failed", false);
    CloseLinks(S, "join failed", false);   // members' links that came before the answer (OpenLink)
    S.hostConn = k_HSteamNetConnection_Invalid;
    S.joining = false;
    HgNetSessionCallback cb = S.joinCb;
    void *ctx = S.joinCtx;
    if (cb != nullptr)
        QueueCall([cb, ctx] {
            long timeout = 0;
            cb(nullptr, &timeout, 0, ctx);
        });
}

// The session is lost, as 1.2's anet2.dll. d9: "d9" first (0x10005680: tag 0x3964 + the 0x5f-byte record from
// dpGetSessionDesc, 0x61 bytes, to PLAYER_ME), queued by: the master's handle closed in a session that may not
// migrate (0x10007340), the election's quorum lost (0x1000bc20), its deadline passed (dpPoll 0x1000cfa0), this
// machine's own host record deleted (hosts callback 0x10005100). Without d9 (pleaseClose only): set-master failing
// or the leader missing after the deadline (0x1000bc20). Then dpClose (0x1000a090): the pending create callback is
// called (dp_ID_NONE, "") inside dpReceive, so before the game reads "d9" (queued here ahead of it); the tables are
// deleted with dptab_deleteTable, which runs no callbacks, so the players of the machines still linked get no "d6" /
// "d2"; only the handles dpClose closes itself go through dp_openHdl_cb and delete their host's record and players
// ("d6" / "d2", after "d9"): hMaster's (when it is another machine) and those of the players table's subscribers.
// No 16: dpReceive gives it only for the game server's handle, which LAN play has not.
void SessionLost(Session &S, const char *why, bool d9)
{
    Log("session %d lost (%s)%s", S.sess.karma, why, d9 ? "" : ", no d9");
    FailPendingCreate(S, false);
    if (d9) {
        uint8_t b[2 + sizeof(HgNetSession)];
        HgNetSession s = CurrentDesc(S);
        PutTag(b, HGNET_NOTE_SESSIONLOST);
        std::memcpy(b + 2, &s, sizeof s);
        QueueMessage(S, 0, 0, b, sizeof b);
    }
    std::vector<uint16_t> closing;
    if (!IsMaster(S) && FindHost(S, S.masterId) != nullptr)
        closing.push_back(S.masterId);
    for (uint16_t first : S.subscribers)
        if (first != S.masterId && FindHost(S, first) != nullptr)
            closing.push_back(first);
    for (uint16_t first : closing) {
        RemoveHostEntry(S, first);
        DropMachinePlayers(S, first);
    }
    CloseLinks(S, "session lost", false);
    S.hostConn = k_HSteamNetConnection_Invalid;
    ClearSession(S);
}

// ---- the game port and the discovery port (H2), opened by HgNet_Create ---------------------------------------------

// the game port's listen socket: GNS CreateListenSocketIP (flat.h:25)
bool OpenGamePort(State &G)
{
    SteamNetworkingIPAddr addr;
    addr.Clear();
    G.gamePort = GamePort();
    addr.SetIPv4(0, G.gamePort);
    G.listen = g_sockets->CreateListenSocketIP(addr, 0, nullptr);
    if (G.listen == k_HSteamListenSocket_Invalid) {
        Log("cannot listen on UDP port %u", G.gamePort);
        return false;
    }
    return true;
}

// the discovery port (plain UDP); answered only for the sessions this machine masters (HostDiscovery)
bool OpenDiscoveryPort(State &G)
{
    G.discPort = DiscoveryPort();
    G.discListen = UdpSocket(G.discPort, false);
    if (G.discListen == kNoSock) {
        Log("cannot listen on the discovery port %u", G.discPort);
        return false;
    }
    return true;
}

// GNS ConnectByIPAddress (flat.h:26), into the poll group
HSteamNetConnection ConnectTo(State &G, uint32_t ip, uint16_t port)
{
    if (ip == 0 || port == 0)
        return k_HSteamNetConnection_Invalid;
    SteamNetworkingIPAddr addr;
    addr.Clear();
    addr.SetIPv4(ip, port);
    HSteamNetConnection c = g_sockets->ConnectByIPAddress(addr, 0, nullptr);
    if (c != k_HSteamNetConnection_Invalid)
        g_sockets->SetConnectionPollGroup(c, G.poll);
    return c;
}

// dp2.c dp_hosts_cb: for every host record created, on every machine, a
// handle to that host's address (dpio_openHdl2; commHdl4dpid keys it by the host's first id). dpio.c dpio_openHdl2
// returns the handle already associated with that address, so a machine whose link to that host exists (its hello
// came first) keeps it. Otherwise a GNS connection to the host's game port, its first frame a hello (queued by GNS
// until connected) naming this machine, as GNS does not identify the machine as an ANET address did. When both
// machines open one before either hello arrives, PendingHandle keeps one (see there).
void OpenLink(Session &S, const Host &h)
{
    if (h.firstId == S.firstId || LinkConn(S, h.firstId) != k_HSteamNetConnection_Invalid)
        return;
    HSteamNetConnection c = ConnectTo(g_state, h.ip, h.port);
    if (c == k_HSteamNetConnection_Invalid)
        return;
    Out o;
    o.u8(kFrHello);
    o.u16(static_cast<uint16_t>(S.sess.karma));
    o.u16(S.firstId);
    Send(c, o, true);
    S.machines.push_back(Machine{c, h.firstId, true});
}

// ---- host hand-over: 1.2's election (anet2.dll) ----------------------------------------------------------------------
//
// 1.2's anet2.dll (its dp2.c is an earlier version than the 2001
// source, whose quorum, vote ageing and inauguration it does not have). Every machine has a handle to every other;
// when the master's handle closes, each one starts an election and votes for the lowest live host (dpElectMaster
// 0x1000c380), reliably to every handle, counting its own vote at once (send vote 0x1000c1f0 -> dpHandleVote(-2));
// every machine tallies every vote (dpHandleVote 0x1000bc20). Here the handles are the links (Machine).

void HandleVote(Session &S, uint16_t voter, bool hasVote, uint16_t candidate);

// a host whose handle is usable: this machine, or a machine with a link (dpElectMaster's `status & 0xf8 == 0`)
bool HostAlive(const Session &S, uint16_t first)
{
    return first == S.firstId || LinkConn(S, first) != k_HSteamNetConnection_Invalid;
}

// election start 0x1000bb80 (nothing when one runs): deadline now + maxRxInterval / 2; the hosts table's size, minus
// 1 when a vote started it (hostDeleted false; the master's handle closing passes 1, its record already deleted); an
// empty votes table
void StartElection(Session &S, bool hostDeleted)
{
    if (S.electing)
        return;
    S.electionDeadline = Clock::now() + Ms(kElectionLenMs);
    S.startHosts = static_cast<int>(S.hosts.size()) - (hostDeleted ? 0 : 1);
    S.votes.clear();
    S.electing = true;
    Log("election in session %d: %d hosts at the start", S.sess.karma, S.startHosts);
}

// election end 0x1000bbe0: deadline, start count and votes cleared
void EndElection(Session &S)
{
    S.electing = false;
    S.startHosts = 0;
    S.votes.clear();
}

// this machine's own vote (votes[PLAYER_ME]), or none
const Vote *MyVote(const Session &S)
{
    for (const Vote &v : S.votes)
        if (v.voter == S.firstId)
            return &v;
    return nullptr;
}

// votes[voter] = candidate (an existing voter keeps its place in the table)
void RegisterVote(Session &S, uint16_t voter, uint16_t candidate)
{
    for (Vote &v : S.votes)
        if (v.voter == voter) {
            v.candidate = candidate;
            return;
        }
    S.votes.push_back(Vote{voter, candidate});
}

// set master 0x1000c170: hMaster becomes newMaster's handle. dptab_addPeer(new) first (for this machine: the peer
// PLAYER_ME, State::selfPeer), then dptab_changePublisher(old hMaster, new), which fails (0x12, hMaster unchanged)
// when the old hMaster has no dptab peer: PLAYER_ME on the session's original creator. A master that follows another
// machine no longer masters the session.
bool SetMaster(Session &S, uint16_t newMaster)
{
    if (newMaster == S.masterId)
        return true;
    if (newMaster == S.firstId)
        g_state.selfPeer = true;
    if (S.masterId == S.firstId && !g_state.selfPeer) {
        Log("cannot follow %u in session %d: never followed itself (set master fails)", newMaster, S.sess.karma);
        return false;
    }
    S.masterId = newMaster;
    S.hostConn = newMaster == S.firstId ? k_HSteamNetConnection_Invalid : LinkConn(S, newMaster);
    if (S.role == Session::kHost && newMaster != S.firstId) {
        S.role = Session::kClient;
        if (S.background)
            S.leave = true;   // this machine has no player in it: it leaves (closed by the pump)
    }
    return true;
}

// send vote 0x1000c1f0: 'dV' + the 2-byte id, reliable, to every broadcast handle (every link), then counted here
// (dpHandleVote(dp, PLAYER_ME, ...))
void SendVote(Session &S, uint16_t candidate)
{
    Out o;
    o.u8(kFrVote);
    o.u16(candidate);
    std::vector<Machine> links = S.machines;
    for (const Machine &m : links)
        Send(m.conn, o, true);
    HandleVote(S, S.firstId, true, candidate);
}

// dpElectMaster 0x1000c380: the lowest host id whose handle is alive (this machine counts); unless this machine's
// vote is that already: set master to it (its result not looked at) and vote for it
void ElectMaster(Session &S)
{
    if (!InSession(S))
        return;
    uint16_t lowest = kIdNone;
    for (const Host &h : S.hosts)
        if (h.firstId < lowest && HostAlive(S, h.firstId))
            lowest = h.firstId;
    if (lowest == kIdNone)
        return;   // not reached: this machine's own record is in the hosts table while it is in the session
    const Vote *mine = S.electing ? MyVote(S) : nullptr;
    if (mine != nullptr && mine->candidate == lowest)
        return;
    Log("vote for %u in session %d", lowest, S.sess.karma);
    SetMaster(S, lowest);
    SendVote(S, lowest);
}

// the winner branch of dpHandleVote 0x1000bc20 (dp_election_become_master): "d7" (tag 0x3764 only) to PLAYER_ME; for
// every host record, last first, dp_subscribe_client (0x10009480: a subscriber of players, hosts, groups and the
// group players, each sent whole; nothing for this machine; a host without a link stays, nothing sent to it); new
// machines' block = highest host id / 4 + 2; the next group id; the session record with this machine's address and
// the player count, published (0x10008560); then Victory 'dW' to every broadcast handle (0x1000c2d0).
// Fixes of 1.2 bugs:
// - 1.2 does nothing with the winner's own myplayers / grmyplayers (dp_subscribe_client(PLAYER_ME) returns at once),
//   so a player of this machine whose echo never came back (created before the self-vote, e.g. while the old master
//   was dying) stays out of players, unpublished, and its create callback stays pending: every later dpCreatePlayer
//   answers BUSY until the session closes. HgNet puts this machine's myPlayers and memberships into players / the
//   groups here and publishes them (a new one: "d1" and the pending callback, from HgNet_Receive).
// - 1.2 sets nextGId to the highest existing group id, so the next dpCreateGroup (0x1000d8b0 uses nextGId, then
//   increments) overwrites that group. HgNet takes the highest + 1.
void BecomeMaster(Session &S)
{
    Log("won the election in session %d", S.sess.karma);
    uint8_t b[2];
    PutTag(b, HGNET_NOTE_HOST);
    QueueMessage(S, 0, 0, b, sizeof b);
    S.role = Session::kHost;
    S.masterId = S.firstId;
    S.hostConn = k_HSteamNetConnection_Invalid;
    S.leave = false;
    uint16_t highest = 0;
    std::vector<Host> hosts = S.hosts;
    for (size_t i = hosts.size(); i-- > 0;) {
        const Host &h = hosts[i];
        highest = std::max(highest, h.firstId);
        if (h.firstId == S.firstId)
            continue;
        if (std::find(S.subscribers.begin(), S.subscribers.end(), h.firstId) == S.subscribers.end())
            S.subscribers.push_back(h.firstId);
        HSteamNetConnection c = LinkConn(S, h.firstId);
        if (c == k_HSteamNetConnection_Invalid)
            continue;
        for (const Player &p : S.players)
            Send(c, PlayerFrame(kFrPlayerAdd, p), true);
        for (const Host &x : S.hosts) {
            Out o;
            o.u8(kFrHostAdd);
            o.u16(x.firstId);
            o.u32(x.ip);
            o.u16(x.port);
            Send(c, o, true);
        }
        for (const Group &g : S.groups) {
            Out o;
            o.u8(kFrGroupAdd);
            o.u16(g.id);
            o.bytes(g.name, HGNET_NAME_LEN);
            Send(c, o, true);
        }
        for (const Group &g : S.groups)
            for (uint16_t id : g.members)
                Send(c, MemberFrame(g.id, id), true);
    }
    // this machine's own players and memberships (a fix of a 1.2 bug, above); unchanged ones pass nothing on (bIgnore)
    std::vector<Player> mine = S.myPlayers;
    for (const Player &p : mine)
        MasterPutPlayer(S, p, false);
    std::vector<std::pair<uint16_t, uint16_t>> myMembers = S.myMembers;
    for (const std::pair<uint16_t, uint16_t> &m : myMembers)
        MasterPutMember(S, m.first, m.second);
    S.hostBlocks = highest / kPlayersPerHost + 1;   // the next join takes block highest / 4 + 2
    // the next group id: 1.2 takes the highest existing group id (so its next dpCreateGroup overwrites that group, a
    // 1.2 bug); HgNet takes the highest + 1 (a fix of a 1.2 bug, above)
    S.nextGroup = kFirstGroupId;
    for (const Group &g : S.groups)
        S.nextGroup = std::max<uint16_t>(S.nextGroup, static_cast<uint16_t>(g.id + 1));
    Host *me = FindHost(S, S.firstId);
    if (me != nullptr && me->ip != 0)
        PutAddress(&S.sess, me->ip, g_state.gamePort, g_state.discPort);
    SendSessionDesc(S);
    Out o;
    o.u8(kFrVictory);
    std::vector<Machine> links = S.machines;
    for (const Machine &m : links)
        Send(m.conn, o, true);
}

// dpHandleVote 0x1000bc20: a vote (voter = the first id of the link it came on; this machine's own from SendVote), or
// a recount (hasVote false: PLAYER_NONE, NULL, after a machine's handle closed during an election)
void HandleVote(Session &S, uint16_t voter, bool hasVote, uint16_t candidate)
{
    if (!InSession(S))
        return;
    if (hasVote) {
        if (S.sess.flags & (kSessionIsServer | kSessionMigrateForbidden))
            return;
        if (FindHost(S, voter) == nullptr)
            return;   // a handle with no host id
        // no election and a vote for the current master (handle(candidate) == hMaster): ignored, no answer
        if (!S.electing && BlockOf(candidate) == S.masterId)
            return;
        StartElection(S, false);
        RegisterVote(S, voter, candidate);
    }
    if (!S.electing)
        return;
    // the tally: from the last vote down, the first candidate to get ahead leads
    uint16_t winner = kIdNone;
    int best = 0;
    std::vector<std::pair<uint16_t, int>> count;
    for (size_t i = S.votes.size(); i-- > 0;) {
        uint16_t cand = S.votes[i].candidate;
        auto it = std::find_if(count.begin(), count.end(),
                               [&](const std::pair<uint16_t, int> &c) { return c.first == cand; });
        int n;
        if (it == count.end()) {
            count.push_back(std::make_pair(cand, 1));
            n = 1;
        } else {
            n = ++it->second;
        }
        if (n > best) {
            best = n;
            winner = cand;
        }
    }
    int hosts = static_cast<int>(S.hosts.size());
    if (hosts < S.startHosts / 2) {
        SessionLost(S, "election: fewer than half the hosts left", true);
        return;
    }
    if (best < hosts && best < S.startHosts) {
        // not every host's vote yet
        const Vote *mine = MyVote(S);
        if (mine != nullptr && mine->candidate == winner)
            return;
        if (best <= hosts / 2) {
            if (voter != S.firstId)
                ElectMaster(S);
            return;
        }
        // more than half the hosts for another candidate: follow it and vote for it
        if (FindHost(S, winner) != nullptr) {
            if (SetMaster(S, winner))
                SendVote(S, winner);
            else
                S.pleaseClose = true;
            return;
        }
        if (Clock::now() >= S.electionDeadline)
            S.pleaseClose = true;
        return;
    }
    // every host's vote (or as many as hosts at the start): the election ends; the winner becomes the master, the
    // others already follow it (hMaster was set when they voted)
    EndElection(S);
    if (winner != kIdNone && BlockOf(winner) == S.firstId)
        BecomeMaster(S);
    else
        Log("machine %u won the election in session %d", winner, S.sess.karma);
}

// Victory 0x1000cf00: taken only when it comes from hMaster with no body; no election test, no tally (a running
// election here goes on to its end or deadline); dp_subscribe_host(hMaster) every time: the new master becomes the
// subscriber of this machine's myplayers / grmyplayers and gets them whole (0x10009fd0), players created or renamed
// and memberships added meanwhile included; it publishes them back (MasterPutPlayer / MasterPutMember), which ends a
// pending create callback here (NotifyCreated).
void HandleVictory(Session &S, HSteamNetConnection c, size_t size)
{
    if (!InSession(S) || c == k_HSteamNetConnection_Invalid || c != S.hostConn || size != 1)
        return;
    S.subscriber = S.masterId;
    SendMine(S);
}

// a link's connection closed or timed out: dp_openHdl_cb 0x10007340, on every machine. The host's record is deleted
// first (hosts callback 0x10005100: its 4 ids out of players, "d6" / "d2" from the players callback); when it was
// hMaster: a session that may not migrate (flags & 0x28) is lost ("d9"), else the election starts (hosts counted
// after the deletion) and this machine votes (dpElectMaster); then the handle stops being a dptab peer; then, during
// an election, the votes are counted again. On the master the deletion reaches every machine (its hosts and players
// tables are published; here frames 'p' / 'h').
void LinkClosed(Session &S, HSteamNetConnection c)
{
    Machine *m = FindMachine(S, c);
    if (m == nullptr)
        return;
    uint16_t first = m->firstId;
    if (S.role == Session::kHost) {
        RemoveMachine(S, c, "connection closed or timed out");
        return;
    }
    Log("link to machine %u of session %d closed", first, S.sess.karma);
    RemoveHostEntry(S, first);
    DropMachinePlayers(S, first);
    if (first == S.masterId) {
        if (S.sess.flags & (kSessionIsServer | kSessionMigrateForbidden)) {
            SessionLost(S, "the master left; the session may not migrate", true);
            return;
        }
        StartElection(S, true);
        ElectMaster(S);
        if (!InSession(S))
            return;
    }
    DropLink(S, first);
    DeletePeer(S, first);
    if (InSession(S) && S.electing)
        HandleVote(S, 0, false, 0);
}

// dpPoll 0x1000cfa0: past the election's deadline the session is lost ("d9", dpClose); a pleaseClose closes it
// without "d9"
void PumpElection(Session &S, Clock::time_point now)
{
    if (!InSession(S))
        return;
    if (S.electing && now > S.electionDeadline) {
        SessionLost(S, "election deadline", true);
        return;
    }
    if (S.pleaseClose)
        SessionLost(S, "closed by the election (pleaseClose)", false);
}

// ---- sending a game message (H8: ANET's dpSend, peer to peer) ------------------------------------------------------

// the frame of a game message: the from / to ids (the content of ANET's envelope), then the message's bytes unchanged
Out MessageFrame(uint16_t from, uint16_t to, const void *data, size_t size)
{
    Out o;
    o.u8(kFrMessage);
    o.u16(from);
    o.u16(to);
    o.bytes(data, size);
    return o;
}

// dpSend (dp2.c:10016-10060) with dp_getHdls: a message from this machine goes straight to the machines it is for,
// over this machine's links; the receiving machine hands it to its game and never sends it on.
// - to 0 (dp_ID_BROADCAST): dp_getBroadcastHdls, every handle in dpid2commHdl except PLAYER_ME (and the game server,
//   none on LAN), each once: every link, nothing delivered here.
// - to a player: dpid2commHdl maps the id's block (id & ~(dp_PLAYERS_PER_HOST - 1)) to its machine's handle, so the
//   block decides, not the player table. This machine's block: delivered here (ANET: PLAYER_ME, dpio's loopback
//   queue; inferred, the dpio_put_* bodies were not read).
// - otherwise dp_getGroupHdls: each member's machine once (by block), skipping PLAYER_ME ("Don't send to myself":
//   this machine's members get nothing) and members without a handle.
// - no handle and no group: dp_RES_PEER_CLOSED; a group with no machine to send to: OK, nothing sent (ndests 0).
int Route(Session &S, uint16_t from, uint16_t to, const void *data, size_t size, bool reliable)
{
    Out o = MessageFrame(from, to, data, size);
    if (to == HGNET_ID_ALL) {
        for (const Machine &m : S.machines)
            Send(m.conn, o, reliable);
        return HGNET_OK;
    }
    if (IsLocal(S, to)) {
        QueueGameMessage(S, from, to, data, size);
        return HGNET_OK;
    }
    HSteamNetConnection c = LinkConn(S, BlockOf(to));
    if (c != k_HSteamNetConnection_Invalid) {
        Send(c, o, reliable);
        return HGNET_OK;
    }
    if (Group *g = FindGroup(S, to)) {
        std::vector<HSteamNetConnection> sent;
        for (uint16_t id : g->members) {
            if (IsLocal(S, id))
                continue;
            HSteamNetConnection mc = LinkConn(S, BlockOf(id));
            if (mc == k_HSteamNetConnection_Invalid || std::find(sent.begin(), sent.end(), mc) != sent.end())
                continue;
            sent.push_back(mc);
            Send(mc, o, reliable);
        }
        return HGNET_OK;
    }
    return HGNET_PEER_CLOSED;   // dpSend: ndests < 0, an id with no handle that is not a group
}

// ---- frames from the other machines (H5, H6, H7) ---------------------------------------------------------------------

void SendAccept(Session &S, const Machine &m)
{
    Out o;
    o.u8(kFrAccept);
    o.u16(m.firstId);
    HgNetSession s = CurrentDesc(S);
    o.bytes(&s, sizeof s);
    o.u8(static_cast<unsigned>(S.players.size()));
    for (const Player &p : S.players) {
        o.u16(p.id);
        o.u16(static_cast<uint16_t>(p.karma));
        o.bytes(p.name, HGNET_NAME_LEN);
    }
    o.u8(static_cast<unsigned>(S.groups.size()));
    for (const Group &g : S.groups) {
        o.u16(g.id);
        o.bytes(g.name, HGNET_NAME_LEN);
        o.u8(static_cast<unsigned>(g.members.size()));
        for (uint16_t id : g.members)
            o.u16(id);
    }
    o.u8(static_cast<unsigned>(S.hosts.size()));
    for (const Host &h : S.hosts) {
        o.u16(h.firstId);
        o.u32(h.ip);
        o.u16(h.port);
    }
    o.u16(S.masterId);
    Send(m.conn, o, true);
}

// master: a frame from a joined machine
void HostHandle(Session &S, HSteamNetConnection c, uint16_t first, const uint8_t *data, size_t size)
{
    In in(data + 1, size - 1);
    uint8_t fr = data[0];
    switch (fr) {
    case kFrMessage: {
        // a game message sent to this machine (dpSend peer to peer): for this machine's game only, never sent on
        uint16_t from = static_cast<uint16_t>(in.u16());
        uint16_t to = static_cast<uint16_t>(in.u16());
        if (in.ok)
            QueueGameMessage(S, from, to, data + 5, size - 5);
        break;
    }
    case kFrVote: {
        uint16_t candidate = static_cast<uint16_t>(in.u16());
        if (in.ok && size == 3)
            HandleVote(S, first, true, candidate);   // dpHandleVote ignores a vote whose length is not 2
        break;
    }
    case kFrVictory:
        HandleVictory(S, c, size);
        break;
    case kFrPlayerAdd: {
        // a record of that machine's myplayers (created, or its whole table after a Victory): dp_subscribe_client
        // maps that machine's myplayers {4} into players; published to every subscriber, that one included
        Player p;
        p.id = static_cast<uint16_t>(in.u16());
        p.karma = static_cast<int16_t>(in.u16());
        in.bytes(p.name, HGNET_NAME_LEN);
        if (in.ok && BlockOf(p.id) == first)
            MasterPutPlayer(S, p, false);
        break;
    }
    case kFrPlayerName: {
        // that machine's dpSetPlayerName (its myplayers record changed): players changed and published, that machine
        // included
        Player p;
        p.id = static_cast<uint16_t>(in.u16());
        in.bytes(p.name, HGNET_NAME_LEN);
        Player *q = FindPlayer(S, p.id);
        if (in.ok && q != nullptr && BlockOf(p.id) == first) {
            p.karma = q->karma;
            MasterPutPlayer(S, p, false);
        }
        break;
    }
    case kFrMemberAdd: {
        // a record of that machine's grmyplayers {9}: dp_subscribe_client maps it straight into the group players
        // table {8} (0x10009480), with no test of whose player it is (a former master resends every membership it
        // added); published, that machine included. (A group this machine does not list has no member list here.)
        uint16_t gid = static_cast<uint16_t>(in.u16());
        uint16_t pid = static_cast<uint16_t>(in.u16());
        if (in.ok)
            MasterPutMember(S, gid, pid);
        break;
    }
    case kFrLeave:
        RemoveMachine(S, c, "HgNet_Close");
        break;
    default:
        break;
    }
}

// the first frame of an accepted connection: a join (H5, to a session this machine masters) or a joiner's hello
void PendingHandle(State &G, HSteamNetConnection c, const uint8_t *data, size_t size)
{
    G.pending.erase(std::remove(G.pending.begin(), G.pending.end(), c), G.pending.end());
    In in(data + 1, size - 1);
    uint8_t fr = data[0];
    if (fr == kFrJoin) {
        unsigned karma = in.u16();
        unsigned port = in.u16();
        Session *S = nullptr;
        if (G.cur.role == Session::kHost && karma == static_cast<uint16_t>(G.cur.sess.karma))
            S = &G.cur;
        else if (G.bg.role == Session::kHost && karma == static_cast<uint16_t>(G.bg.sess.karma))
            S = &G.bg;
        unsigned reason = 0;
        if (!in.ok || S == nullptr)
            reason = 1;
        // the master's join handler (0x10008eb0) answers dp_RES_FULL when its record lacks flag 0x04, when the players
        // table is at maxPlayers, or when the hosts table is at maxPlayers (+ 1 for a server-flagged session)
        else if (!(S->sess.flags & HGNET_SESSION_ENABLE_NEWPLAYERS) ||
                 S->players.size() >= static_cast<size_t>(S->sess.maxPlayers < 0 ? 0 : S->sess.maxPlayers) ||
                 static_cast<int>(S->hosts.size()) >= S->sess.maxPlayers + ((S->sess.flags & kSessionIsServer) ? 1 : 0))
            reason = 2;
        if (reason != 0) {
            Out o;
            o.u8(kFrRefuse);
            o.u8(reason);
            Send(c, o, true);
            g_sockets->CloseConnection(c, 0, reason == 2 ? "session full" : "no such session", true);
            return;
        }
        // the next block of dp_PLAYERS_PER_HOST ids (dpHandleJoinSession: firstId = dp_PLAYERS_PER_HOST * hostid++)
        unsigned block = ++S->hostBlocks;
        if (block * kPlayersPerHost + kPlayersPerHost - 1 > kMaxIds)
            block = S->hostBlocks = HGNET_FIRST_PLAYER_ID / kPlayersPerHost;
        Machine m{c, static_cast<uint16_t>(block * kPlayersPerHost)};
        Host h{m.firstId, RemoteIp(c), static_cast<uint16_t>(port)};
        S->machines.push_back(m);
        S->hosts.push_back(h);
        S->subscribers.push_back(m.firstId);   // dp_subscribe_client(joiner), 0x10008eb0 -> 0x10009480
        Log("machine on connection %u joined session %d, ids from %u", c, S->sess.karma, m.firstId);
        SendHost(*S, h, c);
        SendAccept(*S, m);
        return;
    }
    if (fr == kFrHello) {
        // another member's link to this machine (OpenLink): one of this machine's links in that session from now on
        // (the game's messages between the two machines go over it). The session is the one this machine is a member
        // of (the current one; also when it is a client of its own background lobby), or the one it is joining: a
        // member opens its link when the master announces this machine ('H', sent before the join answer).
        unsigned karma = in.u16();
        uint16_t first = static_cast<uint16_t>(in.u16());
        Session &S = G.cur;
        bool member = S.role == Session::kClient && karma == static_cast<uint16_t>(S.sess.karma);
        bool joining = S.joining && karma == static_cast<uint16_t>(S.joinRec.karma);
        if (!in.ok || !(member || joining) || first == 0 || first == S.firstId || (member && first == S.masterId)) {
            g_sockets->CloseConnection(c, 0, "not a member here", false);
            return;
        }
        Machine *old = nullptr;
        for (Machine &m : S.machines)
            if (m.firstId == first)
                old = &m;
        if (old == nullptr || !old->outgoing) {
            DropLink(S, first);   // an older link from the same machine
            S.machines.push_back(Machine{c, first, false});
            Log("link %u from machine %u in session %d", c, first, S.sess.karma);
        } else if (first < S.firstId) {
            // Both machines opened a link (OpenLink) before either hello arrived. ANET had one handle per address
            // (dpio_openHdl2 returns the existing one); GNS has two connections, and the one the lower first id
            // opened is kept on both machines. Here that is the other machine's: it becomes the link, and this
            // machine closes its own (lingering, so what was sent on it still arrives); the other machine reads
            // that one as a second connection until it closes.
            HSteamNetConnection mine = old->conn;
            old->conn = c;
            old->outgoing = false;
            if (S.hostConn == mine)
                S.hostConn = c;
            g_sockets->CloseConnection(mine, 0, "duplicate link", true);
            Log("link %u from machine %u in session %d replaces link %u", c, first, S.sess.karma, mine);
        } else {
            // the same, this machine's own link kept: the other machine's is read until that machine closes it
            DropSpare(S, first);
            S.spare.push_back(Machine{c, first, false});
            Log("second link %u from machine %u in session %d", c, first, S.sess.karma);
        }
        return;
    }
    g_sockets->CloseConnection(c, 0, "unexpected frame", false);
}

void ClientAccept(Session &S, In &in)
{
    uint16_t first = static_cast<uint16_t>(in.u16());
    HgNetSession s;
    in.bytes(&s, sizeof s);
    std::vector<Player> players;
    unsigned np = in.u8();
    for (unsigned i = 0; i < np && in.ok; i++) {
        Player p;
        p.id = static_cast<uint16_t>(in.u16());
        p.karma = static_cast<int16_t>(in.u16());
        in.bytes(p.name, HGNET_NAME_LEN);
        players.push_back(p);
    }
    std::vector<Group> groups;
    unsigned ng = in.u8();
    for (unsigned i = 0; i < ng && in.ok; i++) {
        Group g;
        g.id = static_cast<uint16_t>(in.u16());
        in.bytes(g.name, HGNET_NAME_LEN);
        unsigned nm = in.u8();
        for (unsigned k = 0; k < nm && in.ok; k++)
            g.members.push_back(static_cast<uint16_t>(in.u16()));
        groups.push_back(g);
    }
    std::vector<Host> hosts;
    unsigned nh = in.u8();
    for (unsigned i = 0; i < nh && in.ok; i++) {
        Host h;
        h.firstId = static_cast<uint16_t>(in.u16());
        h.ip = in.u32();
        h.port = static_cast<uint16_t>(in.u16());
        hosts.push_back(h);
    }
    uint16_t master = static_cast<uint16_t>(in.u16());
    if (!in.ok) {
        JoinFailed(S, "bad answer");
        return;
    }
    // the host's record, with the address of the listed one it was joined through
    std::memcpy(s.adrMaster, S.joinRec.adrMaster, sizeof s.adrMaster);
    uint32_t ip;
    uint16_t gamePort, discPort;
    GetAddress(&S.joinRec, &ip, &gamePort, &discPort);
    for (Host &h : hosts)
        if (h.firstId == master) {
            h.ip = ip;
            h.port = gamePort;
        }
    S.joining = false;
    S.role = Session::kClient;
    S.sess = s;
    S.firstId = S.nextId = first;
    S.masterId = master;
    S.subscriber = master;   // initOpenSession (a join): dp_subscribe_host(dp, dp->hMaster, pSess)
    S.players = players;
    std::sort(S.players.begin(), S.players.end(), [](const Player &a, const Player &b) { return a.id < b.id; });
    S.groups = groups;
    S.hosts = hosts;
    // the links: the master's connection, and a link to every other member (ANET's peer handles, which dp_hosts_cb
    // opened for every host record: OpenLink; a member's link that came first, opened when the master announced this
    // machine, is kept). The game's messages go over these links (Route).
    S.machines.push_back(Machine{S.hostConn, master, true});
    for (const Host &h : S.hosts)
        if (h.firstId != master)
            OpenLink(S, h);
    Log("joined session %d, ids from %u", S.sess.karma, first);
    HgNetSessionCallback cb = S.joinCb;
    void *ctx = S.joinCtx;
    HgNetSession rec = CurrentDesc(S);
    if (cb != nullptr)
        QueueCall([cb, ctx, rec]() mutable {
            long timeout = 0;
            cb(&rec, &timeout, 0, ctx);
        });
    // the session's tables arrive as ANET's table entries do: a notice for each (inferred order)
    for (const Player &p : S.players)
        NoticePlayer(S, HGNET_NOTE_ADDPLAYER, p);
    for (const Group &g : S.groups)
        NoticeGroup(S, HGNET_NOTE_ADDGROUP, g);
    for (const Group &g : S.groups)
        for (uint16_t id : g.members)
            NoticeMember(S, HGNET_NOTE_ADDMEMBER, g.id, id);
}

// client, joining: the master's answer
void JoinAnswer(Session &S, const uint8_t *data, size_t size)
{
    In in(data + 1, size - 1);
    uint8_t fr = data[0];
    if (fr == kFrAccept)
        ClientAccept(S, in);
    else if (fr == kFrRefuse)
        JoinFailed(S, in.u8() == 2 ? "session full" : "refused");
}

// client: a frame on one of its links (the machine first): game messages and votes from any machine; Victory and the
// tables only from the machine it follows as master (ANET: the tables were published by the master)
void ClientHandle(Session &S, HSteamNetConnection c, uint16_t first, const uint8_t *data, size_t size)
{
    In in(data + 1, size - 1);
    uint8_t fr = data[0];
    switch (fr) {
    case kFrMessage: {
        uint16_t from = static_cast<uint16_t>(in.u16());
        uint16_t to = static_cast<uint16_t>(in.u16());
        if (in.ok)
            QueueGameMessage(S, from, to, data + 5, size - 5);
        return;
    }
    case kFrVote: {
        uint16_t candidate = static_cast<uint16_t>(in.u16());
        if (in.ok && size == 3)
            HandleVote(S, first, true, candidate);   // dpHandleVote ignores a vote whose length is not 2
        return;
    }
    case kFrVictory:
        HandleVictory(S, c, size);
        return;
    default:
        break;
    }
    if (c != S.hostConn)
        return;
    switch (fr) {
    case kFrPlayerAdd: {
        Player p;
        p.id = static_cast<uint16_t>(in.u16());
        p.karma = static_cast<int16_t>(in.u16());
        in.bytes(p.name, HGNET_NAME_LEN);
        if (!in.ok)
            break;
        // the master's players table: a new record is dp_players_cb -> dp_player_notify ("d1"; for this machine's own
        // player, the echo of its myplayers record, the pending create callback first); a known one with another
        // name is a change (no notice), the same one nothing (dptab_set's bIgnore)
        if (Player *q = FindPlayer(S, p.id)) {
            std::memcpy(q->name, p.name, HGNET_NAME_LEN);
        } else {
            AddPlayer(S, p);
            NotifyCreated(S, p, false);
        }
        break;
    }
    case kFrPlayerDel: {
        uint16_t id = static_cast<uint16_t>(in.u16());
        if (in.ok)
            RemovePlayer(S, id);
        break;
    }
    case kFrPlayerName: {
        uint16_t id = static_cast<uint16_t>(in.u16());
        uint8_t name[HGNET_NAME_LEN];
        in.bytes(name, HGNET_NAME_LEN);
        Player *p = FindPlayer(S, id);
        if (in.ok && p != nullptr)
            std::memcpy(p->name, name, HGNET_NAME_LEN);
        break;
    }
    case kFrGroupAdd: {
        Group g;
        g.id = static_cast<uint16_t>(in.u16());
        in.bytes(g.name, HGNET_NAME_LEN);
        if (in.ok && FindGroup(S, g.id) == nullptr) {
            S.groups.push_back(g);
            NoticeGroup(S, HGNET_NOTE_ADDGROUP, g);
        }
        break;
    }
    case kFrMemberAdd: {
        uint16_t gid = static_cast<uint16_t>(in.u16());
        uint16_t pid = static_cast<uint16_t>(in.u16());
        Group *g = FindGroup(S, gid);
        if (!in.ok || g == nullptr)
            break;
        if (std::find(g->members.begin(), g->members.end(), pid) == g->members.end()) {
            g->members.push_back(pid);
            NoticeMember(S, HGNET_NOTE_ADDMEMBER, gid, pid);
        }
        break;
    }
    case kFrHostAdd: {
        Host h;
        h.firstId = static_cast<uint16_t>(in.u16());
        h.ip = in.u32();
        h.port = static_cast<uint16_t>(in.u16());
        if (in.ok && FindHost(S, h.firstId) == nullptr) {
            S.hosts.push_back(h);
            OpenLink(S, h);   // dp_hosts_cb: a handle to every new host, on every machine
        }
        break;
    }
    case kFrHostDel: {
        // the master deleted a host record (its players came as 'p' before): dp_hosts_cb on this machine closes
        // that machine's handle and deletes its players (none left by now). This machine's own record deleted: the
        // hosts callback (0x10005100, status 0x15 on its own id) queues "d9" and pleaseClose
        uint16_t gone = static_cast<uint16_t>(in.u16());
        if (!in.ok)
            break;
        if (gone == S.firstId)
            SessionLost(S, "this machine's host record deleted by the master", true);
        else
            DropHost(S, gone);
        break;
    }
    case kFrSessionDesc: {
        // the master's session record (its dpSetSessionDesc, or an election's winner re-announcing it with its own
        // address): the sessions table entry replaced on every machine. The creator's record carries no address
        // (HgNet_Open zeroes it): then the address this machine joined through is kept.
        HgNetSession s;
        in.bytes(&s, sizeof s);
        if (in.ok) {
            static const unsigned char kNoAddress[sizeof s.adrMaster] = {};
            if (std::memcmp(s.adrMaster, kNoAddress, sizeof s.adrMaster) == 0)
                std::memcpy(s.adrMaster, S.sess.adrMaster, sizeof s.adrMaster);
            S.sess = s;
        }
        break;
    }
    default:
        break;
    }
}

// ---- GNS ----------------------------------------------------------------------------------------------------

void OnGnsDebug(ESteamNetworkingSocketsDebugOutputType type, const char *msg)
{
    Log("gns %d: %s", static_cast<int>(type), msg);
}

bool IsClosedState(ESteamNetworkingConnectionState s)
{
    return s == k_ESteamNetworkingConnectionState_ClosedByPeer ||
           s == k_ESteamNetworkingConnectionState_ProblemDetectedLocally;
}

// GNS's connection status callback (from RunCallbacks inside Pump, under the lock). A connection on our listen
// socket must be accepted or closed (sockets.h:130-160).
void OnStatus(SteamNetConnectionStatusChangedCallback_t *info)
{
    State &G = g_state;
    HSteamNetConnection c = info->m_hConn;
    ESteamNetworkingConnectionState st = info->m_info.m_eState;
    if (!G.used) {
        if (st == k_ESteamNetworkingConnectionState_Connecting || IsClosedState(st))
            g_sockets->CloseConnection(c, 0, "no session", false);
        return;
    }
    if (info->m_info.m_hListenSocket != k_HSteamListenSocket_Invalid &&
        st == k_ESteamNetworkingConnectionState_Connecting) {
        if (G.listen == info->m_info.m_hListenSocket && g_sockets->AcceptConnection(c) == k_EResultOK) {
            g_sockets->SetConnectionPollGroup(c, G.poll);
            G.pending.push_back(c);
            Log("connection %u accepted (%s)", c, info->m_info.m_szConnectionDescription);
        } else {
            g_sockets->CloseConnection(c, 0, "no session", false);
        }
        return;
    }
    Session &S = G.cur;
    if (st == k_ESteamNetworkingConnectionState_Connected) {
        if (c == S.hostConn && S.joining) {
            Out o;
            o.u8(kFrJoin);
            o.u16(static_cast<uint16_t>(S.joinRec.karma));
            o.u16(G.gamePort);
            Send(c, o, true);
        }
    } else if (IsClosedState(st)) {
        Log("connection %u: %s", c, info->m_info.m_szEndDebug);
        G.closed.push_back(Closed{c, st == k_ESteamNetworkingConnectionState_ClosedByPeer});
    }
}

// 1.2's dpCreate loaded the transport; here GameNetworkingSockets_Init (gns.h:21), then the settings (GNS starts its
// own service thread; nothing of ours runs outside the game's calls)
bool GnsUp()
{
    if (g_gnsUp)
        return true;
#ifdef _WIN32
    if (!g_winsock) {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
            return false;
        g_winsock = true;
    }
#endif
    SteamNetworkingErrMsg err;
    if (!GameNetworkingSockets_Init(nullptr, err)) {
        Log("GameNetworkingSockets_Init: %s", err);
        return false;
    }
    g_sockets = SteamNetworkingSockets();
    ISteamNetworkingUtils *u = SteamNetworkingUtils();
    // H13: GNS's warnings into debug.log
    u->SetDebugOutputFunction(k_ESteamNetworkingSocketsDebugOutputType_Warning, OnGnsDebug);
    // ANET dropped a machine not heard of for dp_PLAYER_TIMEOUT_SECS (anet.h); unauthenticated (no certificates),
    // but encrypted (libsodium)
    u->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_TimeoutConnected, HGNET_TIMEOUT_SECS * 1000);
    u->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_IP_AllowWithoutAuth, 1);
    u->SetGlobalCallback_SteamNetConnectionStatusChanged(OnStatus);
    g_gnsUp = true;
    Log("network started");
    return true;
}

// ---- discovery (H3) ------------------------------------------------------------------------------------------------

Out DiscHeader(uint8_t op)
{
    Out o;
    o.bytes(kMagic, 4);
    o.u8(kDiscVersion);
    o.u8(op);
    return o;
}

bool DiscParse(In &in, uint8_t *op)
{
    uint8_t magic[4];
    in.bytes(magic, 4);
    unsigned version = in.u8();
    *op = static_cast<uint8_t>(in.u8());
    return in.ok && std::memcmp(magic, kMagic, 4) == 0 && version == kDiscVersion;
}

// a master: answers on the discovery port, for each session it masters (the current one, the background lobby)
void HostDiscovery(State &G)
{
    uint8_t buf[1500];
    int n;
    uint32_t ip;
    uint16_t port;
    while (G.discListen != kNoSock && RecvFrom(G.discListen, buf, sizeof buf, &n, &ip, &port)) {
        In in(buf, static_cast<size_t>(n));
        uint8_t op;
        if (!DiscParse(in, &op))
            continue;
        unsigned karma = op == kOpPlayersQuery ? in.u16() : 0;
        if (!in.ok)
            continue;
        for (Session *S : {&G.cur, &G.bg}) {
            if (S->role != Session::kHost)
                continue;
            if (op == kOpQuery) {
                Out o = DiscHeader(kOpSession);
                o.u16(G.gamePort);
                o.u16(G.discPort);
                HgNetSession s = CurrentDesc(*S);
                o.bytes(&s, sizeof s);
                SendTo(G.discListen, ip, port, o.b);
            } else if (op == kOpPlayersQuery && karma == static_cast<uint16_t>(S->sess.karma)) {
                Out o = DiscHeader(kOpPlayers);
                o.u16(karma);
                unsigned count = static_cast<unsigned>(std::min<size_t>(S->players.size(), HGNET_MAX_LISTED_PLAYERS));
                o.u8(count);
                for (unsigned i = 0; i < count; i++) {
                    o.u16(S->players[i].id);
                    o.bytes(S->players[i].name, HGNET_NAME_LEN);
                }
                SendTo(G.discListen, ip, port, o.b);
            }
        }
    }
}

void SendPlayersQuery(State &G, const Remote &r)
{
    Out o = DiscHeader(kOpPlayersQuery);
    o.u16(static_cast<uint16_t>(r.karma));
    SendTo(G.probe, r.ip, r.discPort, o.b);
}

// a looking machine: answers, queries every kProbeIntervalMs, the list's ageing, the due ends of session searches
void ProbeDiscovery(State &G, Clock::time_point now)
{
    if (G.probe == kNoSock)
        return;
    uint8_t buf[1500];
    int n;
    uint32_t ip;
    uint16_t port;
    while (RecvFrom(G.probe, buf, sizeof buf, &n, &ip, &port)) {
        In in(buf, static_cast<size_t>(n));
        uint8_t op;
        if (!DiscParse(in, &op))
            continue;
        if (op == kOpSession) {
            uint16_t gamePort = static_cast<uint16_t>(in.u16());
            uint16_t discPort = static_cast<uint16_t>(in.u16());
            HgNetSession s;
            in.bytes(&s, sizeof s);
            if (!in.ok || s.karma == 0)
                continue;
            PutAddress(&s, ip, gamePort, discPort);
            auto it = std::find_if(G.listed.begin(), G.listed.end(), [&](const Listed &l) {
                return l.rec.karma == s.karma && l.ip == ip && l.gamePort == gamePort;
            });
            if (it == G.listed.end()) {
                G.listed.push_back(Listed{s, ip, gamePort, now});
            } else {
                it->rec = s;
                it->seen = now;
            }
        } else if (op == kOpPlayers) {
            int16_t karma = static_cast<int16_t>(in.u16());
            unsigned count = in.u8();
            std::vector<Player> list;
            for (unsigned i = 0; i < count && i < static_cast<unsigned>(HGNET_MAX_LISTED_PLAYERS) && in.ok; i++) {
                Player p;
                p.id = static_cast<uint16_t>(in.u16());
                p.karma = 0;
                in.bytes(p.name, HGNET_NAME_LEN);
                list.push_back(p);
            }
            if (!in.ok)
                continue;
            for (Remote &r : G.remotes)
                if (r.karma == karma && r.ip == ip)
                    r.players = list;
        }
    }
    if (now >= G.nextProbe) {
        if (G.targets.empty()) {
            G.targets = BroadcastTargets();
            G.probePort = DiscoveryPort();
        }
        Out o = DiscHeader(kOpQuery);
        for (uint32_t target : G.targets)
            SendTo(G.probe, target, G.probePort, o.b);
        G.nextProbe = now + Ms(kProbeIntervalMs);
    }
    G.listed.erase(std::remove_if(G.listed.begin(), G.listed.end(),
                                  [&](const Listed &l) { return now - l.seen > Ms(kListedLifeMs); }),
                   G.listed.end());
    for (size_t e = 0; e < G.enumEnds.size();) {
        if (G.enumEnds[e].at > now) {
            e++;
            continue;
        }
        HgNetSessionCallback cb = G.enumEnds[e].cb;
        void *ctx = G.enumEnds[e].ctx;
        G.enumEnds.erase(G.enumEnds.begin() + static_cast<std::ptrdiff_t>(e));
        QueueCall([cb, ctx] {
            long timeout = 0;
            cb(nullptr, &timeout, 0, ctx);
        });
    }
}

// ---- the pump --------------------------------------------------------------------------------------------------

// a frame on any connection, to the session (and role) the connection belongs to
void Dispatch(State &G, HSteamNetConnection c, const uint8_t *d, size_t n)
{
    if (n < 1)
        return;
    for (Session *S : {&G.cur, &G.bg})
        if (InSession(*S)) {
            Machine *m = FindMachine(*S, c);
            for (Machine &x : S->spare)
                if (m == nullptr && x.conn == c)
                    m = &x;   // a second connection: read as the machine's link (not its master's)
            if (m != nullptr) {
                if (S->role == Session::kHost)
                    HostHandle(*S, c, m->firstId, d, n);
                else
                    ClientHandle(*S, c, m->firstId, d, n);
                return;
            }
        }
    if (G.cur.joining && c == G.cur.hostConn) {
        JoinAnswer(G.cur, d, n);
        return;
    }
    if (std::find(G.pending.begin(), G.pending.end(), c) != G.pending.end())
        PendingHandle(G, c, d, n);
}

void DrainConnection(State &G, HSteamNetConnection c)
{
    SteamNetworkingMessage_t *msgs[32];
    int n;
    while ((n = g_sockets->ReceiveMessagesOnConnection(c, msgs, 32)) > 0) {
        for (int i = 0; i < n; i++) {
            Dispatch(G, c, static_cast<const uint8_t *>(msgs[i]->m_pData), static_cast<size_t>(msgs[i]->m_cbSize));
            msgs[i]->Release();
        }
    }
}

void CloseBackgroundIfDone(State &G);

// a closed connection that was a second connection to a machine (Session::spare): it goes. A closed link whose
// machine has a second connection: that one becomes the link. Either way true (the machine is still linked).
bool SpareClosed(Session &S, HSteamNetConnection c)
{
    if (!InSession(S))
        return false;
    for (size_t i = 0; i < S.spare.size(); i++)
        if (S.spare[i].conn == c) {
            S.spare.erase(S.spare.begin() + static_cast<std::ptrdiff_t>(i));
            g_sockets->CloseConnection(c, 0, nullptr, false);
            return true;
        }
    Machine *m = FindMachine(S, c);
    if (m == nullptr)
        return false;
    for (size_t i = 0; i < S.spare.size(); i++)
        if (S.spare[i].firstId == m->firstId) {
            m->conn = S.spare[i].conn;
            m->outgoing = S.spare[i].outgoing;
            if (S.hostConn == c)
                S.hostConn = m->conn;
            S.spare.erase(S.spare.begin() + static_cast<std::ptrdiff_t>(i));
            g_sockets->CloseConnection(c, 0, nullptr, false);
            Log("link %u to machine %u closed; second link %u kept", c, m->firstId, m->conn);
            return true;
        }
    return false;
}

void PumpState(State &G)
{
    Clock::time_point now = Clock::now();
    HostDiscovery(G);
    ProbeDiscovery(G, now);
    // every connection is in the one poll group: GNS ReceiveMessagesOnPollGroup (flat.h:52)
    SteamNetworkingMessage_t *msgs[32];
    int n;
    while ((n = g_sockets->ReceiveMessagesOnPollGroup(G.poll, msgs, 32)) > 0) {
        for (int i = 0; i < n; i++) {
            Dispatch(G, msgs[i]->m_conn, static_cast<const uint8_t *>(msgs[i]->m_pData),
                     static_cast<size_t>(msgs[i]->m_cbSize));
            msgs[i]->Release();
        }
    }
    // closed connections: their last messages first, then the departure (so "d2" follows them)
    std::vector<Closed> closed;
    closed.swap(G.closed);
    for (const Closed &cl : closed) {
        HSteamNetConnection c = cl.conn;
        DrainConnection(G, c);
        if (std::find(G.pending.begin(), G.pending.end(), c) != G.pending.end()) {
            G.pending.erase(std::remove(G.pending.begin(), G.pending.end(), c), G.pending.end());
            g_sockets->CloseConnection(c, 0, nullptr, false);
        } else if (SpareClosed(G.cur, c) || SpareClosed(G.bg, c)) {
            // a machine's second connection closed, or its link closed while a second connection remains (that one
            // becomes the link): the machine is still reached, as ANET's one handle per address
        } else if (InSession(G.cur) && FindMachine(G.cur, c) != nullptr) {
            LinkClosed(G.cur, c);
        } else if (InSession(G.bg) && FindMachine(G.bg, c) != nullptr) {
            LinkClosed(G.bg, c);
        } else if (G.cur.joining && c == G.cur.hostConn) {
            JoinFailed(G.cur, "connection closed or failed");   // a pending dpOpen fails (dpOpenLocalResult)
        } else {
            g_sockets->CloseConnection(c, 0, nullptr, false);
        }
    }
    if (G.cur.joining && now >= G.cur.joinDeadline)
        JoinFailed(G.cur, "timed out");
    PumpElection(G.cur, now);
    PumpElection(G.bg, now);
    CloseBackgroundIfDone(G);
}

// One pass over the network: GNS callbacks (RunCallbacks, flat.h:65), discovery, receive, the deadlines. It only
// changes the state and its event queue (the game's asynchronous callbacks run from HgNet_Receive). Called from
// HgNet_Receive and HgNet_ReadyToFreeze, as ANET did this work inside dpReceive.
void Pump()
{
    if (!g_gnsUp)
        return;
    g_sockets->RunCallbacks();
    if (g_state.used)
        PumpState(g_state);
}

// ---- closing --------------------------------------------------------------------------------------------------

// The lobby this machine masters stays open in the background (differs from 1.2): it
// keeps its master's connections, its master part and discovery answers; this machine's players leave it as ANET's dpClose
// takes them out for the others ("d6" / "d2" there); nothing of it goes to the game any more.
void MoveToBackground(State &G)
{
    std::vector<Player> mine;
    for (const Player &p : G.cur.players)
        if (IsLocal(G.cur, p.id))
            mine.push_back(p);
    G.bg = std::move(G.cur);
    G.bg.background = true;
    G.cur = Session();
    for (const Player &p : mine) {
        RemovePlayer(G.bg, p.id);
        SendPlayer(G.bg, kFrPlayerDel, p, 0);
    }
    // its own tables lose them too (ANET's dpClose deletes myplayers / grmyplayers)
    G.bg.myPlayers.clear();
    Session &B = G.bg;
    B.myMembers.erase(std::remove_if(B.myMembers.begin(), B.myMembers.end(),
                                     [&](const std::pair<uint16_t, uint16_t> &m) { return IsLocal(B, m.second); }),
                      B.myMembers.end());
    Log("lobby %d kept in the background", G.bg.sess.karma);
}

// 1.2's dpClose. gameClose: the game's own close (HgNet_Close), not the machine leaving the network.
void CloseSession(State &G, Session &S, bool graceful, bool gameClose)
{
    if (S.joining) {
        JoinFailed(S, "HgNet_Close");
        if (!graceful)
            G.events.clear();
        return;
    }
    // dpClose (0x1000a090): a pending create callback is called once with dp_ID_NONE and an empty name, inside the
    // call. Only for the game's own HgNet_Close: dpDestroy (0x10007e20) calls neither dpClose nor the callback (the
    // shell closes before it destroys), and at HgNet_Shutdown 1.2 freed anet2.dll without a dpClose.
    if (gameClose)
        FailPendingCreate(S, true);
    if (S.role == Session::kHost) {
        if (gameClose && !S.background && S.sess.dwUser1 == kKindLobby && G.bg.role == Session::kNone) {
            MoveToBackground(G);
            return;
        }
        // ANET's master: its session record goes and every handle is closed (dpClose, dp2.c:6402-6510); the others
        // see the master's handle close and elect a new master (dp_openHdl_cb)
        CloseLinks(S, "session closed", graceful);
        Log("session %d closed (master)", S.sess.karma);
    } else if (S.role == Session::kClient) {
        if (graceful && S.hostConn != k_HSteamNetConnection_Invalid) {
            Out o;
            o.u8(kFrLeave);
            Send(S.hostConn, o, true);
        }
        // every link closed (the master's and the direct ones); the master tells the others ('p', 'h')
        CloseLinks(S, "left", graceful);
        Log("left session %d", S.sess.karma);
    }
    ClearSession(S);
}

// The background lobby is closed when no other machine is left in it, and left when
// it followed another machine as master in an election (SetMaster: this machine has no player in it).
void CloseBackgroundIfDone(State &G)
{
    if (G.bg.role == Session::kHost && G.bg.machines.empty()) {
        Log("background lobby %d empty: closed", G.bg.sess.karma);
        CloseSession(G, G.bg, true, false);
    } else if (G.bg.role == Session::kClient && G.bg.leave) {
        Log("background lobby %d has another master: left", G.bg.sess.karma);
        CloseSession(G, G.bg, true, false);
    }
}

// 1.2's dpDestroy: both sessions closed (the background lobby's machines elect a new master), GNS CloseListenSocket
// (flat.h:31), DestroyPollGroup (flat.h:50), the discovery sockets
void FreeState(State &G, bool graceful)
{
    CloseSession(G, G.cur, graceful, false);
    CloseSession(G, G.bg, graceful, false);
    for (HSteamNetConnection c : G.pending)
        g_sockets->CloseConnection(c, 0, nullptr, false);
    if (G.listen != k_HSteamListenSocket_Invalid)
        g_sockets->CloseListenSocket(G.listen);
    if (G.poll != k_HSteamNetPollGroup_Invalid)
        g_sockets->DestroyPollGroup(G.poll);
    if (G.discListen != kNoSock)
        CloseSock(G.discListen);
    if (G.probe != kNoSock)
        CloseSock(G.probe);
    G = State();
}

bool IsOurTransport(const char *path)
{
    const char *file = path;
    for (const char *p = path; *p != '\0'; p++)
        if (*p == '\\' || *p == '/' || *p == ':')
            file = p + 1;
    size_t n = std::strlen(kTransportFile);
    if (std::strlen(file) != n)
        return false;
    for (size_t i = 0; i < n; i++) {
        char a = file[i], b = kTransportFile[i];
        if (a >= 'A' && a <= 'Z')
            a = static_cast<char>(a - 'A' + 'a');
        if (a != b)
            return false;
    }
    return true;
}

void CallPlayer(HgNetPlayerCallback cb, void *ctx, const Player &p, long flags)
{
    char name[HGNET_NAME_LEN + 1];
    std::memcpy(name, p.name, HGNET_NAME_LEN);
    name[HGNET_NAME_LEN] = '\0';
    cb(p.id, name, flags, ctx);
}

}   // namespace

// ==== the helpers ===================================================================================================

extern "C" {

// H13. 1.2: dp_enableDebugPrint(1) (HGSHELL 0x1002a3da); GNS SetDebugOutputFunction is set in GnsUp.
void HgNet_SetLog(int on)
{
    g_log = on != 0;
}

// H1. 1.2: dpEnumTransports (HGSHELL 0x1002a583, dir "anet") listed anet\winets2.dll "Internet", wipx2.dll "IPX",
// wmodem2.dll "Modem", wserial2.dll "Null Modem". GNS has one transport (UDP over IP): one record under the name the
// shell maps to its slot 0 ("IPX", 0x1002e06e). The other slots stay empty, which screen 0x15 (0x1014a59f) skips.
#if 0 /* INTERNET (later): the Internet slot (1.2: anet\winets2.dll, slot 1), for game servers:
       std::snprintf(t.path, sizeof t.path, "%.100s\\%s", dir->path, "winets2.dll");
       std::snprintf(info.name, sizeof info.name, "%s", "Internet");
       cb(&t, &info, ctx); */
#endif
int HgNet_EnumTransports(const HgNetTransport *dir, HgNetTransportCallback cb, void *ctx)
{
    if (dir == nullptr || cb == nullptr)
        return HGNET_BAD;
    HgNetTransport t;
    std::memset(&t, 0, sizeof t);
    std::snprintf(t.path, sizeof t.path, "%.100s\\%s", dir->path, kTransportFile);
    HgNetTransportInfo info;
    std::memset(&info, 0, sizeof info);
    info.recordLen = sizeof info;
    std::snprintf(info.name, sizeof info.name, "%s", kTransportName);
    info.capabilities = HGNET_TRANSPORT_VISIBLE;
    cb(&t, &info, ctx);
    return HGNET_OK;
}

// H2. 1.2: dpCreate (HGSHELL 0x1002a843 / 8e3 / a90 / b72, all into the one field this + 4). GNS
// GameNetworkingSockets_Init on the first call, the poll group, the session search socket, the game port and the
// discovery port, and LAN discovery from now on (1.2's dpEnumSessions passes timeout 0 and lists ANET's table, filled
// in the background). A port that cannot be opened (another copy of the game on this machine) fails the create with
// HGNET_NETWORK_NOT_PRESENT and leaves nothing open, as 1.2: dpCreate -> dpio_create -> the transport's commInit;
// anet\wipx2.dll's commInit (0x10001050) binds its one IPX socket 0x52a4 (0x10001820) and on failure answers
// comm_STATUS_NETWORK_NOT_PRESENT (13, commerr.h), which dpio_create returns as dp_RES_NETWORK_NOT_PRESENT and dpCreate
// passes on; HGSHELL's 0x1002a794 stores it at +0x3c and returns it, and screen 0x3a (0x1015e872) then destroys the
// network and shows "Unable to connect to the network." (popup 0x4a, back to screen 1).
int HgNet_Create(uint32_t *token, const HgNetTransport *transport)
{
    if (token == nullptr || transport == nullptr || !IsOurTransport(transport->path))
        return HGNET_BAD;
    if (g_state.used)
        return HGNET_ALREADY;   // one state (1.2 keeps one dp_t)
    if (!GnsUp())
        return HGNET_NETWORK_NOT_PRESENT;
    State &G = g_state;
    G.probe = UdpSocket(0, true);
    if (G.probe == kNoSock) {
        Log("HgNet_Create: no UDP socket for the session search");
        return HGNET_NETWORK_NOT_PRESENT;
    }
    G.poll = g_sockets->CreatePollGroup();   // GNS CreatePollGroup (flat.h:49)
    if (!OpenGamePort(G) || !OpenDiscoveryPort(G)) {
        if (G.listen != k_HSteamListenSocket_Invalid)
            g_sockets->CloseListenSocket(G.listen);
        g_sockets->DestroyPollGroup(G.poll);
        CloseSock(G.probe);
        G = State();
        return HGNET_NETWORK_NOT_PRESENT;
    }
    G.used = true;
    G.nextProbe = Clock::now();
    *token = kToken;
    Log("HgNet_Create: token 0x%x", *token);
    return HGNET_OK;
}

// H2. 1.2: dpDestroy (HGSHELL 0x1002abd9; anet2.dll 0x10007e20). The machine leaves the network: the background lobby
// too (its machines elect a new master). A pending create callback is not called (dpDestroy has no dpClose; in 1.2's
// shell every LAN path to dpDestroy with a session open closes it first).
int HgNet_Destroy(uint32_t token)
{
    State *G = Find(token);
    if (G == nullptr)
        return HGNET_BAD;
    FreeState(*G, true);
    return HGNET_OK;
}

uint32_t HgNet_Present(void)
{
    return g_gnsUp && g_state.used && InSession(g_state.cur) ? 1 : 0;
}

// H2. Where 1.2 freed anet2.dll (HG 0x4011e0): the state destroyed, GameNetworkingSockets_Kill (gns.h:24). Not from
// inside a callback.
void HgNet_Shutdown(void)
{
    if (!g_gnsUp)
        return;
    if (g_state.used)
        FreeState(g_state, false);
    GameNetworkingSockets_Kill();
    g_sockets = nullptr;
    g_gnsUp = false;
    Log("network stopped");
}

// H3. 1.2: dpEnumSessions (HGSHELL 0x1002ba60, timeout 0). As ANET's: cb for each session of the template's type
// (type 0: all) in the table at once, inside the call (at most HGNET_MAX_SESSIONS, a fix of a 1.2 bug); then cb(NULL)
// at
// once when timeout is 0, else from HgNet_Receive once the timeout has passed.
int HgNet_EnumSessions(uint32_t token, const HgNetSession *filter, long timeout, HgNetSessionCallback cb, void *ctx)
{
    State *G = Find(token);
    if (G == nullptr || filter == nullptr || cb == nullptr)
        return HGNET_BAD;
    std::vector<HgNetSession> found;
    for (const Listed &l : G->listed)
        if ((filter->sessionType == 0 || l.rec.sessionType == filter->sessionType) &&
            found.size() < static_cast<size_t>(HGNET_MAX_SESSIONS))
            found.push_back(l.rec);
    long t = timeout;
    for (HgNetSession &s : found)
        cb(&s, &t, 0, ctx);
    if (timeout == 0) {
        cb(nullptr, &t, 0, ctx);
    } else if (Find(token) != nullptr) {
        G->enumEnds.push_back(EnumEnd{cb, ctx, Clock::now() + Ms(timeout)});
    }
    return HGNET_OK;
}

// H4 / H5. 1.2: dpOpen (HGSHELL 0x1002bffc create, 0x1002be94 join).
int HgNet_Open(uint32_t token, HgNetSession *s, HgNetSessionCallback cb, void *ctx)
{
    State *G = Find(token);
    if (G == nullptr || s == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    // ANET's dpOpen (dp2.c:6153-6167): a session already open (its players table exists, from the create or the
    // join request on) is refused with dp_RES_BUSY at once, before the callback is stored, so no callback comes.
    // (ANET's dp_RES_BUG for a hosts / groups table without a players table cannot occur here: the three exist
    // together.)
    if (InSession(S) || S.joining)
        return HGNET_BUSY;
    if (s->flags & HGNET_SESSION_CREATE) {
        // the game port and the discovery port are open since HgNet_Create
        ClearSession(S);
        S.role = Session::kHost;
        S.sess = *s;
        S.sess.karma = NewKarma();
        S.sess.currentPlayers = 0;
        // the stored flags as anet2.dll's create path (0x100098b0): 0x04 | 0x80, plus 0x40 / 0x10 when requested;
        // CREATESESSION is not stored. The caller's record gets 0x80 too.
        S.sess.flags = static_cast<int16_t>(HGNET_SESSION_ENABLE_NEWPLAYERS | HGNET_SESSION_USE_SERVER_KARMA |
                                            (s->flags & 0x40) | (s->flags & 0x10));
        s->flags = static_cast<int16_t>(s->flags | HGNET_SESSION_USE_SERVER_KARMA);
        std::memset(S.sess.adrMaster, 0, sizeof S.sess.adrMaster);
        // the creator's own block first (initOpenSession: hostid = dp_FIRST_DPID / dp_PLAYERS_PER_HOST)
        S.hostBlocks = HGNET_FIRST_PLAYER_ID / kPlayersPerHost;
        S.firstId = S.nextId = static_cast<uint16_t>(S.hostBlocks * kPlayersPerHost);
        S.masterId = S.firstId;
        S.hosts.push_back(Host{S.firstId, 0, G->gamePort});
        Log("HgNet_Open: session %d created (type 0x%x, kind 0x%lx), game port %u, discovery port %u", S.sess.karma,
            S.sess.sessionType, static_cast<unsigned long>(S.sess.dwUser1), G->gamePort, G->discPort);
        if (cb != nullptr) {
            HgNetSession rec = CurrentDesc(S);
            QueueCall([cb, ctx, rec]() mutable {
                long timeout = 0;
                cb(&rec, &timeout, 0, ctx);
            });
        }
        return HGNET_OK;
    }
    // join: anet2.dll (0x100098b0) refuses a listed session without flag 0x04 or already full (dp_RES_FULL, before
    // any packet)
    if (!(s->flags & HGNET_SESSION_ENABLE_NEWPLAYERS) || s->currentPlayers >= s->maxPlayers)
        return HGNET_FULL;
    // GNS ConnectByIPAddress to the master's address from discovery; the join frame goes out once GNS says
    // Connected (OnStatus)
    uint32_t ip;
    uint16_t gamePort, discPort;
    GetAddress(s, &ip, &gamePort, &discPort);
    if (ip == 0 || gamePort == 0)
        return HGNET_BAD;
    S.hostConn = ConnectTo(*G, ip, gamePort);
    if (S.hostConn == k_HSteamNetConnection_Invalid)
        return HGNET_NETWORK_NOT_PRESENT;
    S.joining = true;
    S.joinRec = *s;
    S.joinCb = cb;
    S.joinCtx = ctx;
    S.joinDeadline = Clock::now() + Ms(kJoinTimeoutMs);
    Log("HgNet_Open: joining session %d at %u.%u.%u.%u:%u", s->karma, ip >> 24, (ip >> 16) & 0xff, (ip >> 8) & 0xff,
        ip & 0xff, gamePort);
    return HGNET_OK;
}

// H10. 1.2: dpClose (HGSHELL 0x1002c0df). A lobby this machine masters stays open in the background (MoveToBackground).
int HgNet_Close(uint32_t token)
{
    State *G = Find(token);
    if (G == nullptr)
        return HGNET_BAD;
    CloseSession(*G, G->cur, true, true);
    CloseBackgroundIfDone(*G);
    return HGNET_OK;
}

// H4. 1.2: dpGetSessionDesc (ANET: dp_RES_CLOSED without a session).
int HgNet_GetSessionDesc(uint32_t token, HgNetSession *out, uint32_t *len)
{
    State *G = Find(token);
    if (G == nullptr || out == nullptr)
        return HGNET_BAD;
    if (!InSession(G->cur))
        return HGNET_CLOSED;
    if (len != nullptr && *len < sizeof(HgNetSession)) {
        *len = sizeof(HgNetSession);
        return HGNET_BADSIZE;
    }
    *out = CurrentDesc(G->cur);
    if (len != nullptr)
        *len = sizeof(HgNetSession);
    return HGNET_OK;
}

// H4. 1.2: dpSetSessionDesc (HGSHELL 0x1002c25b in 0x1002c212, called on every machine: 0x1002bedc, 0x100de50e,
// 0x10122fd5, Launch 0x1012e7c2 test no host role). As anet2.dll 0x10008650: only dwUser1, maxPlayers, szUserField
// and sessionName are taken; the set (0x10008560) needs hMaster == PLAYER_ME (the master, or a machine voting for
// itself), else dp_RES_BAD, also without a session (hMaster none), nothing changed or sent. The master applies it
// and publishes it to its subscribers (GNS SendMessageToConnection, reliable), as the sessions table carried it.
int HgNet_SetSessionDesc(uint32_t token, const HgNetSession *s, long flags)
{
    (void)flags;
    State *G = Find(token);
    if (G == nullptr || s == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    if (!InSession(S) || !IsMaster(S))
        return HGNET_BAD;
    S.sess.dwUser1 = s->dwUser1;
    S.sess.maxPlayers = s->maxPlayers;
    std::memcpy(S.sess.szUserField, s->szUserField, sizeof S.sess.szUserField);
    std::memcpy(S.sess.sessionName, s->sessionName, sizeof S.sess.sessionName);
    SendSessionDesc(S);
    return HGNET_OK;
}

// H6. 1.2: dpCreatePlayer (anet2.dll 0x1000ad10). Refusals in its order: a create callback still pending
// dp_RES_BUSY; no session dp_RES_CLOSED; this machine's 4-id block full, or maxPlayers <= dpNumPlayers, dp_RES_FULL.
// The record (the block's next id, karma rand() & 0x7fff non-zero) goes into this machine's myplayers (hops 2,
// PLAYER_ME), sent to its subscriber; the callback is stored. When hMaster == PLAYER_ME (the master, or a machine
// voting for itself) also into players: published to every subscriber, and the callback (id, name, LOCAL) runs
// inside this call (the players callback, 0x100058d0 -> 0x10005770), then "d1". On a client the record, the callback
// and "d1" come when the master's players table brings it back (ClientHandle 'P' -> NotifyCreated), or the callback
// gets dp_ID_NONE when the session closes first (FailPendingCreate). The shell's wrappers (0x1002c2f9, 0x1012742d)
// set their busy flag before the call and wait on it after, so a callback inside the call is what they expect.
int HgNet_CreatePlayer(uint32_t token, HgNetPlayerCallback cb, void *ctx, const char *name)
{
    State *G = Find(token);
    if (G == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    if (S.createCb != nullptr)
        return HGNET_BUSY;
    if (!InSession(S))
        return HGNET_CLOSED;
    if (S.nextId >= S.firstId + kPlayersPerHost || S.sess.maxPlayers <= static_cast<int>(S.players.size()))
        return HGNET_FULL;
    Player p;
    p.id = S.nextId++;
    p.karma = NewPlayerKarma();
    CopyName(p.name, name, kPlayerNameMax);
    S.createCb = cb;
    S.createCtx = ctx;
    S.myPlayers.push_back(p);
    SendToSubscriber(S, PlayerFrame(kFrPlayerAdd, p));
    if (IsMaster(S))
        MasterPutPlayer(S, p, true);
    return HGNET_OK;
}

// H6. 1.2: dpSetPlayerName (anet2.dll 0x1000b140). No name dp_RES_BAD; no session dp_RES_CLOSED; an id not in this
// machine's myplayers dp_RES_EMPTY. The myplayers record changed (hops 2), sent to its subscriber, and when
// hMaster == PLAYER_ME (the master, or a machine voting for itself) also the players record (hops 1), published to
// every subscriber. On a client the change reaches players when the master publishes it back. No notice for a rename
// (0x10005770); a player not yet in players enters it here ("d1", the create callback inside the call).
int HgNet_SetPlayerName(uint32_t token, uint16_t id, const char *name)
{
    State *G = Find(token);
    if (G == nullptr || name == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    if (!InSession(S))
        return HGNET_CLOSED;
    Player *mine = FindMine(S, id);
    if (mine == nullptr)
        return HGNET_EMPTY;
    CopyName(mine->name, name, kPlayerNameMax);
    SendToSubscriber(S, PlayerFrame(kFrPlayerName, *mine));
    if (IsMaster(S))
        MasterPutPlayer(S, *mine, true);
    return HGNET_OK;
}

// H6. 1.2: dpGetPlayerName.
int HgNet_GetPlayerName(uint32_t token, uint16_t id, char *buf, uint32_t len)
{
    State *G = Find(token);
    if (G == nullptr || buf == nullptr || len == 0)
        return HGNET_BAD;
    Player *p = InSession(G->cur) ? FindPlayer(G->cur, id) : nullptr;
    if (p == nullptr)
        return HGNET_EMPTY;
    uint32_t n = 0;
    while (n < HGNET_NAME_LEN && p->name[n] != 0)
        n++;
    n = std::min(n, len - 1);
    std::memcpy(buf, p->name, n);
    buf[n] = '\0';
    return HGNET_OK;
}

// H6. 1.2: dpNumPlayers.
int HgNet_NumPlayers(uint32_t token)
{
    State *G = Find(token);
    if (G == nullptr || !InSession(G->cur))
        return 0;
    return static_cast<int>(G->cur.players.size());
}

// H6 / H3. 1.2: dpEnumPlayers. The current session (s NULL or its record): cb per player then the end, inside the call
// (the sim's Net_EnumPlayerCallback relies on it). Another (listed) session, as ANET's dpRemoteEnumPlayers: the first
// call asks its host for the players (ANET subscribed to its table) and gives only the end call; a later call lists
// what has arrived (at most HGNET_MAX_LISTED_PLAYERS, a fix of a 1.2 bug), then the end, and asks again. The timeout is
// not
// used (as ANET's remote path).
int HgNet_EnumPlayers(uint32_t token, const HgNetSession *s, HgNetPlayerCallback cb, void *ctx, long timeout)
{
    (void)timeout;
    State *G = Find(token);
    if (G == nullptr || cb == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    bool current = s == nullptr || (InSession(S) && s->karma == S.sess.karma);
    if (current) {
        std::vector<Player> copy = InSession(S) ? S.players : std::vector<Player>();
        uint16_t first = S.firstId;
        for (const Player &p : copy)
            CallPlayer(cb, ctx, p, first != 0 && BlockOf(p.id) == first ? HGNET_PLAYER_LOCAL : HGNET_PLAYER_REMOTE);
        cb(HGNET_ID_END, nullptr, 0, ctx);
        return HGNET_OK;
    }
    uint32_t ip;
    uint16_t gamePort, discPort;
    GetAddress(s, &ip, &gamePort, &discPort);
    if (ip == 0 || discPort == 0)
        return HGNET_BAD;
    Remote *r = nullptr;
    for (Remote &x : G->remotes)
        if (x.karma == s->karma && x.ip == ip)
            r = &x;
    if (r == nullptr) {
        G->remotes.push_back(Remote{s->karma, ip, discPort, std::vector<Player>()});
        SendPlayersQuery(*G, G->remotes.back());
        cb(HGNET_ID_END, nullptr, 0, ctx);
        return HGNET_OK;
    }
    std::vector<Player> copy = r->players;
    SendPlayersQuery(*G, *r);
    for (const Player &p : copy)
        CallPlayer(cb, ctx, p, HGNET_PLAYER_REMOTE);
    cb(HGNET_ID_END, nullptr, 0, ctx);
    return HGNET_OK;
}

// H7. 1.2: dpCreateGroup (anet2.dll 0x1000d8b0): no name dp_RES_BAD; hMaster != PLAYER_ME (not the master nor a
// machine voting for itself, or no session) dp_RES_BAD; the 4 group ids 8..11 used up dp_RES_FULL; the id at once,
// the record (the name) published to every subscriber, "d3" here.
int HgNet_CreateGroup(uint32_t token, uint16_t *id, const char *name)
{
    State *G = Find(token);
    if (G == nullptr || id == nullptr || name == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    if (!InSession(S) || !IsMaster(S))
        return HGNET_BAD;
    if (S.nextGroup >= kEndGroupId)
        return HGNET_FULL;
    Group g;
    g.id = S.nextGroup++;
    CopyName(g.name, name, kGroupNameMax);
    S.groups.push_back(g);
    Out o;
    o.u8(kFrGroupAdd);
    o.u16(g.id);
    o.bytes(g.name, HGNET_NAME_LEN);
    Broadcast(S, o, 0);
    NoticeGroup(S, HGNET_NOTE_ADDGROUP, g);
    *id = g.id;
    return HGNET_OK;
}

// H7. 1.2: dpAddPlayerToGroup ("d5"; anet2.dll 0x1000db20). Its checks in order: no session dp_RES_CLOSED; no
// grmyplayers table for the id (outside 8..11) dp_RES_CLOSED; the group not in groups dp_RES_BUG; no handle for the
// player's machine (its id block not a host of the session) dp_RES_BUG; the player not in players (dpGetPlayerName)
// dp_RES_BUG; unless hMaster == PLAYER_ME, the player not in this machine's myplayers dp_RES_BUG; already in the
// group's players dp_RES_ALREADY. The record goes into this machine's grmyplayers (hops 2), sent to its subscriber,
// and when hMaster == PLAYER_ME (the master, or a machine voting for itself) also into the group's players ("d5"
// here, published to every subscriber). On a client the master's dp_subscribe_client maps it into its group players
// table and publishes it back: "d5" here then.
int HgNet_AddPlayerToGroup(uint32_t token, uint16_t group, uint16_t player)
{
    State *G = Find(token);
    if (G == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    if (!InSession(S))
        return HGNET_CLOSED;
    if (group < kFirstGroupId || group >= kEndGroupId)
        return HGNET_CLOSED;
    Group *g = FindGroup(S, group);
    if (g == nullptr)
        return HGNET_BUG;
    if (FindHost(S, BlockOf(player)) == nullptr)
        return HGNET_BUG;
    if (FindPlayer(S, player) == nullptr)
        return HGNET_BUG;
    if (!IsMaster(S) && FindMine(S, player) == nullptr)
        return HGNET_BUG;
    if (std::find(g->members.begin(), g->members.end(), player) != g->members.end())
        return HGNET_ALREADY;
    std::pair<uint16_t, uint16_t> rec(group, player);
    if (std::find(S.myMembers.begin(), S.myMembers.end(), rec) == S.myMembers.end())
        S.myMembers.push_back(rec);
    SendToSubscriber(S, MemberFrame(group, player));
    if (IsMaster(S))
        MasterPutMember(S, group, player);
    return HGNET_OK;
}

// H7. 1.2: dpEnumGroups (HGSHELL 0x1002c4b9 passes s = 0). ANET: a session record given, dp_RES_BAD ("can't enum
// remote sessions yet"); no session, the end call and dp_RES_CLOSED; else each group, then the end, inside the call.
int HgNet_EnumGroups(uint32_t token, const HgNetSession *s, HgNetPlayerCallback cb, void *ctx, long timeout)
{
    (void)timeout;
    State *G = Find(token);
    if (G == nullptr || cb == nullptr || s != nullptr)
        return HGNET_BAD;
    if (!InSession(G->cur)) {
        cb(HGNET_ID_END, nullptr, 0, ctx);
        return HGNET_CLOSED;
    }
    std::vector<Group> copy = G->cur.groups;
    for (const Group &g : copy) {
        char name[HGNET_NAME_LEN + 1];
        std::memcpy(name, g.name, HGNET_NAME_LEN);
        name[HGNET_NAME_LEN] = '\0';
        cb(g.id, name, 0, ctx);
    }
    cb(HGNET_ID_END, nullptr, 0, ctx);
    return HGNET_OK;
}

// H7. 1.2: dpEnumGroupPlayers. ANET: as dpEnumGroups; an unknown group dp_RES_BUG (no call).
int HgNet_EnumGroupPlayers(uint32_t token, uint16_t group, const HgNetSession *s, HgNetPlayerCallback cb, void *ctx,
                           long timeout)
{
    (void)timeout;
    State *G = Find(token);
    if (G == nullptr || cb == nullptr || s != nullptr)
        return HGNET_BAD;
    if (!InSession(G->cur)) {
        cb(HGNET_ID_END, nullptr, 0, ctx);
        return HGNET_CLOSED;
    }
    Session &S = G->cur;
    Group *g = FindGroup(S, group);
    if (g == nullptr)
        return HGNET_BUG;
    std::vector<uint16_t> members = g->members;
    std::vector<Player> list;
    for (uint16_t id : members)
        if (Player *p = FindPlayer(S, id))
            list.push_back(*p);
    uint16_t first = S.firstId;
    for (const Player &p : list)
        CallPlayer(cb, ctx, p, first != 0 && BlockOf(p.id) == first ? HGNET_PLAYER_LOCAL : HGNET_PLAYER_REMOTE);
    cb(HGNET_ID_END, nullptr, 0, ctx);
    return HGNET_OK;
}

// H8. 1.2: dpSend (dp2.c:10016-10060). Peer to peer on every machine, master or not, inside or outside an election:
// GNS SendMessageToConnection on the link of each machine the
// message is for (Route). The caller's buffer is only read (ANET wrote its envelope after it).
int HgNet_Send(uint32_t token, NetPlayerId from, NetPlayerId to, int flags, const void *buf, uint32_t size)
{
    State *G = Find(token);
    if (G == nullptr || (buf == nullptr && size != 0))
        return HGNET_BAD;
    Session &S = G->cur;
    if (!InSession(S))
        return HGNET_CLOSED;   // dpSend: no dpid2commHdl table / sess_karma 0
    bool reliable = (flags & HGNET_SEND_RELIABLE) != 0;
    if (size > static_cast<uint32_t>(reliable ? HGNET_MAXLEN_RELIABLE : HGNET_MAXLEN_UNRELIABLE))
        return HGNET_BADSIZE;
    return Route(S, from, to, buf, size, reliable);
}

// H9 / H10 / H11. 1.2: dpReceive. Runs the network once, then the queue: pending callbacks run here (as ANET ran them
// from dpReceive), then one message or notice, or HGNET_EMPTY. (16 is not handed out on LAN: ANET's dpReceive gives
// dp_RES_HOST_NOT_RESPONDING only for the game server's handle, dp2.c:8922.)
int HgNet_Receive(uint32_t token, uint16_t *from, uint16_t *to, int flags, void *buf, uint32_t *size)
{
    (void)flags;
    if (Find(token) == nullptr || size == nullptr || (buf == nullptr && *size != 0))
        return HGNET_BAD;
    Pump();
    for (;;) {
        State *G = Find(token);   // a callback may have destroyed it
        if (G == nullptr || G->events.empty())
            return HGNET_EMPTY;
        Event e = std::move(G->events.front());
        G->events.pop_front();
        if (e.kind == Event::kCall) {
            e.call();
            continue;
        }
        if (e.data.size() > *size) {
            Log("HgNet_Receive: a %u-byte message does not fit %u bytes; dropped", static_cast<unsigned>(e.data.size()),
                static_cast<unsigned>(*size));
            return HGNET_BADSIZE;
        }
        if (!e.data.empty())
            std::memcpy(buf, e.data.data(), e.data.size());
        *size = static_cast<uint32_t>(e.data.size());
        if (from != nullptr)
            *from = e.from;
        if (to != nullptr)
            *to = e.to;
        return HGNET_OK;
    }
}

// H12. 1.2: dpReadyToFreeze. As dpio.c dpio_ReadyToFreeze, which looks at every open handle's send window (PLAYER_ME
// skipped) and answers dp_RES_BUSY at the first with unacknowledged reliable data: GNS GetConnectionRealTimeStatus
// (flat.h:41) on every link of the current session: busy while m_cbPendingReliable + m_cbSentUnackedReliable > 0.
int HgNet_ReadyToFreeze(uint32_t token)
{
    if (Find(token) == nullptr)
        return HGNET_BAD;
    Pump();
    State *G = Find(token);
    if (G == nullptr)
        return HGNET_BAD;
    Session &S = G->cur;
    for (const Machine &m : S.machines) {
        SteamNetConnectionRealTimeStatus_t st;
        if (g_sockets->GetConnectionRealTimeStatus(m.conn, &st, 0, nullptr) == k_EResultOK &&
            st.m_cbPendingReliable + st.m_cbSentUnackedReliable > 0)
            return HGNET_BUSY;
    }
    return HGNET_OK;
}

#if 0 /* INTERNET (later): Activision-style game servers and services. Converted to the GNS calls a
         server-based version would use; not compiled: there is no server yet. Missing: a server, its
         list file, and the server's side of each request. The COOKIE.INI stats service (Winsock TCP to
         port 3333, HGSHELL 0x101199c0 / 0x10119c6f / 0x10119d41 / 0x10119aca) is not here: GNS cannot speak plain TCP; to be tackled with the server side. */

// 1.2: dpEnumServers (HGSHELL 0x1002b865 in 0x1002b786, timeout 2000; ANET enumsrv2.c). For each server name of the
// list file (SERVERS.DAT / bootserv.txt in 1.2): connect, take the round trip once Connected, close; then cb(NULL).
int HgNet_EnumServers(uint32_t token, long timeout, HgNetServerCallback cb, void *ctx)
{
    State *S = Find(token);
    if (S == nullptr)
        return HGNET_BAD;
    for (const std::string &name : ServerList()) {            // missing: the list file reader
        SteamNetworkingIPAddr addr;
        if (!addr.ParseString(name.c_str()))                  // flat.h:120
            continue;
        HSteamNetConnection c = g_sockets->ConnectByIPAddress(addr, 0, nullptr);   // flat.h:26
        S->serverPings.push_back(ServerPing{name, c, Clock::now() + Ms(timeout)}); // missing: the state field
    }
    // from the pump, once a ping's connection is Connected:
    //   SteamNetConnectionRealTimeStatus_t st; g_sockets->GetConnectionRealTimeStatus(c, &st, 0, nullptr);
    //   QueueCall(cb(name, st.m_nPing, &timeout, 0, ctx)); g_sockets->CloseConnection(c, 0, "ping", false);
    // and after the timeout: QueueCall(cb(NULL, 0, &timeout, 0, ctx)).
    S->serverCb = cb;
    S->serverCtx = ctx;
    return HGNET_OK;
}

// 1.2: dpSetGameServer (HGSHELL 0x1002b98a in 0x1002b943). The server then plays the host's part of H4-H8 for the
// sessions it holds (inferred design, as Activision's servers did).
int HgNet_SetGameServer(uint32_t token, const char *host)
{
    State *S = Find(token);
    if (S == nullptr)
        return HGNET_BAD;
    SteamNetworkingIPAddr addr;
    if (host == nullptr || !addr.ParseString(host))
        return HGNET_BAD;
    S->serverConn = g_sockets->ConnectByIPAddress(addr, 0, nullptr);   // missing: the state field; Connected in OnStatus
    return S->serverConn != k_HSteamNetConnection_Invalid ? HGNET_OK : HGNET_NETWORK_NOT_PRESENT;
}

// 1.2: dpGetAppVersion (HGSHELL 0x1002a9b1, result ignored; 0x1002bf25, == 0 -> "update available"). A request to
// the server and its answer; no GNS feature for it. Until then: HGNET_EMPTY, no update. dpDownloadUpdate
// (0x1002bf6c, anet\dkupddll.dll's patcher) has no conversion: updates come from the distributor.
int HgNet_GetAppVersion(uint32_t token, void *app)
{
    State *S = Find(token);
    if (S == nullptr)
        return HGNET_BAD;
    Out o;
    o.u8('V');                                                        // missing: the server's request format
    Send(S->serverConn, o, true);
    (void)app;                                                        // filled from the answer (missing)
    return HGNET_EMPTY;
}

// 1.2: dpReportScore (HGSIM12 0x1003523a; ANET dpscore.c:222): the player's rating to the server's score tables.
int HgNet_ReportScore(uint32_t token, uint16_t id, long score)
{
    State *S = Find(token);
    if (S == nullptr)
        return HGNET_BAD;
    Out o;
    o.u8('S');                                                        // missing: the server's request format
    o.u16(id);
    o.u32(static_cast<uint32_t>(score));
    Send(S->serverConn, o, true);
    return HGNET_OK;
}
#endif

}   // extern "C"

#endif // HGNET_HAVE_GNS
