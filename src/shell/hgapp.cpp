/*
 * Heavy Gear's shell application (hgapp.h), ported from 1.2 hgshell.dll. Deviations:
 *   - the movies' folder is the game's VIDEO folder (the 1.2 shell looked for "<drive>:\video\" on the CD drives;
 *     wavmap.ini's DVDMoviePath still comes first);
 *   - no 3D-card plugins (0x1003a3ac; the shell's 3D-card flag is never set in 1.2); the shell's 3D engine is
 *     src/sim's library;
 *   - screens are ported one by one in game order: a screen whose builder is not ported yet is not shown (the
 *     request to show it is ignored); screen 7 is built at start, as in 1.2; when the screen
 *     hgprm.cfg names at start (the one a mission comes back to) is not ported, the title screen is shown;
 *   - Launch leaves out dllfile.ini (no plugins; nothing reads it any more); its gear model item is freed once
 *     USERGEAR.GDF is written (1.2 kept it); in a session the game's password goes into hgprm.cfg's 0x16 bytes at
 *     +0x32a cut to 0x15 characters (1.2 copied the whole string: the password screen 0x45 takes up to 50); a
 *     gear record's model data is read whole (its record is sized to it, shellnet.cpp);
 *   - CHARINFO.HG1 (the pilots) and hgprm.cfg are written only when CHARINFO.HG1 was read in this run, or is not
 *     in the game's folder (ReadPilots sets m_pilotsRead): a pilot file is never written from a list that was not
 *     read. CHARINFO.HG1 is packed with zlib's compress at the default level, as 1.2 did (zlib 1.3.2 here, 1.2 had
 *     its own built-in zlib), and its packed bytes are written whole (1.2 wrote as many bytes as the unpacked data
 *     had); a failed compress leaves the old file in place (1.2 wrote whatever the buffer held);
 *   - an unreadable CHARINFO.HG1 (not a zlib stream, shorter than its header) gives an empty list (1.2 read
 *     whatever the buffer held); hgprm.cfg's mission number reads a briefing only inside the mission table.
 */
#include <cstdio>
#include <cstring>
#include <ctime>

#include "zlib.h"

#include "display.h"
#include "engine.h"
#include "gearmodel.h"
#include "hgapp.h"
#include "missions.h"
#include "shellnet.h"
#include "pilot.h"
#include "res_tables.h"
#include "rescache.h"
#include "shell.h"
#include "text.h"
#include "view3d.h"

extern "C" {
#include "../platform/plat.h"
}

/* static strings of 1.2 (0x10136d72 .. 0x10136e4f), made with the language as it was at start (0) */
static HgString g_textCncsForces("CNCS Forces", 0);    // 0x10257f48
static HgString g_textAstForces("AST Forces", 0);      // 0x10258008
static HgString g_videoFolder("video", 0);             // 0x10258708

/* 0x100fc5b4 / 0x100fc59c: wavmap.ini's DVD movie folder, read once ("\" added at the end); null without one */
static char g_wavmapPath[0x100];       // 0x10254c60
static const char *g_wavmapMovies;     // 0x102553c4
static int g_wavmapRead;               // 0x102553c0

static void Wavmap_Read()
{
    char drive[4];
    char path[0x100];
    const char *ini = ".\\wavmap.ini";

    if (g_wavmapRead != 0)
        return;
    Plat_IniString(ini, "WAVMap", "DVDDrive", "", drive, 2);
    if (strcmp(drive, "") != 0) {
        Plat_IniString(ini, "WAVMap", "DVDMoviePath", "", path, 0xfe);
        if (strcmp(path, "") != 0) {
            size_t n;

            if (path[1] == ':')
                path[0] = drive[0];
            n = strlen(path);
            if (path[n - 1] != '\\') {
                path[n] = '\\';
                path[n + 1] = 0;
            }
            strcpy(g_wavmapPath, path);
            g_wavmapMovies = g_wavmapPath;
        }
    }
    g_wavmapRead = 1;
}

void Shell_ResetWavmap()
{
    g_wavmapRead = 0;
    g_wavmapMovies = nullptr;
    g_wavmapPath[0] = '\0';
}

const char *Shell_WavmapMovies()
{
    if (g_wavmapRead == 0)
        Wavmap_Read();
    return g_wavmapMovies;
}

/* 0x1012b869: the CD drive holding "video\" (see the top): the game's own folder */
static int FindMovieDrive()
{
    return 1;
}

HGApp::HGApp(void *instance, const char *name, int width, int height)
{
    HgString moviePath;
    const char *wavmap;

    m_missionAsked = 0;
    m_pilotsRead = 0;
    for (int i = 0; i < 9; i++)
        m_pofs[i] = nullptr;
    m_devices = nullptr;
    m_deviceCount = 0;
    Setup(instance, (int)(intptr_t)name, width, height, 0x2c, 0, 0x14);
    m_pilot = nullptr;
    m_quitAsked = 0;
    memset(m_briefing, 0, sizeof(m_briefing));
    for (int i = 0; i < 0x1d6; i++)
        m_partModels[i] = nullptr;
    m_vdfGear = nullptr;
    m_vdfMammoth = nullptr;
    m_vdfNaga = nullptr;
    m_net = new ShellNet();
    wavmap = Shell_WavmapMovies();
    if (wavmap == nullptr) {
        if (FindMovieDrive())
            moviePath = g_videoFolder + HgString('\\');    /* 1.2: drive + ":\" + "video" + "\" */
    } else {
        moviePath = HgString(wavmap, 0);    /* 1.2 also leaked a copy here */
    }
    m_net->Pump();
    m_display = new ShellDisplay(m_instance, this, name, width, height, g_shellResTable, g_shellFontTable,
                                 g_shellSoundTable, 10, HgString("smk\\", g_shellLanguage), "heavyg.prj",
                                 "cache.ini");
    m_display->SetMoviePath(moviePath);
    m_net->Pump();
    LoadLooks();
    m_net->Pump();
    m_tourPilot = -1;
    m_multiPilot = -1;
    m_storyPilot = -1;
    m_net->Pump();
    m_pluginCount = 0;  /* 0x1003a3ac (see the top) */
    m_net->Pump();
    ReadSettings();
    m_net->Pump();
    SetStartValues();
    /* 0x1012d4a4: nothing */
    SetSideNames();
    InitDevices();
    m_net->Pump();
    LoadTemplates();
    m_net->Pump();
    LoadPofs();
    {
        /* the current camera's light: off, its direction (0, 10000, -3000), the light level 0x2d */
        uint8_t *camera = static_cast<uint8_t *>(ShellEngine_Camera());
        const uint16_t lightOn = 0, level = 0x2d;
        const float light[3] = {0.0f, 10000.0f, -3000.0f};

        memcpy(camera + 0x28, &lightOn, 2);
        memcpy(camera + 0x1c, &light[0], 4);
        memcpy(camera + 0x20, &light[1], 4);
        memcpy(camera + 0x24, &light[2], 4);
        memcpy(camera + 0x2a, &level, 2);
    }
    m_net->Pump();
    m_screens = new ShellScreen *[0x4c];
    for (int i = 0; i < 0x4c; i++)
        m_screens[i] = nullptr;
    BuildScreens();
}

HGApp::~HGApp()
{
    int more;

    delete[] m_devices;     /* 1.2 left the device records to the process's end */
    for (int i = 0; i < 9; i++)
        Odf_Free(m_pofs[i]);    /* and the weapon mount objects */
    more = m_pilots.First(); /* and the pilots */
    while (more != 0) {
        delete static_cast<ShellPilot *>(m_pilots.Get());
        more = m_pilots.Next();
    }
}

/* FUNCTION: HGSHELL 0x1012f1d8: the pilots and the settings files; when hgprm.cfg was there (a mission was
 * launched), the briefing, the pilot, the mission (values 0x1a and 0x17), its scene (string 2), the game's name
 * (string 0xf) and the session's players as the launch left them */
void HGApp::ReadSettings()
{
    int32_t mission;
    int32_t pilot;
    int32_t a, b;
    uint16_t flag;
    int count;
    int i;

    ReadPilots();
    Cfg_ReadAll("hgdif.cfg", "hgnet.cfg", "hgsnd.cfg", m_difficulty, m_netSettings, m_displaySettings);
    /* when a file was missing, 1.2 chose the "3dfx" plugin's driver for hgsnd.cfg: no plugins (see the top) */
    Cfg_ReadCareer("hgcar.cfg", m_career);
    Cfg_ReadMissions("hgmsn.cfg", m_missions);
    if (Cfg_ReadParams("hgprm.cfg", m_params) != 0) {
        memcpy(&mission, m_params + 0x238, 4);   /* +0x17942 */
        memcpy(&pilot, m_params + 0x23c, 4);     /* +0x17946 */
        if (mission >= 0 && mission < SHELL_MISSION_COUNT)   /* see the top */
            Briefing_Read(g_shellMissions[mission].briefing, m_briefing);   /* 1.2: the table's copy 0x101c6800 */
        SelectPilot(pilot);
        SetValue(0x1a, mission);
        SetValue(0x17, mission);
        SetString(2, HgString(reinterpret_cast<const char *>(m_params + 0x240), 0).Left(8));
        SetString(0xf, HgString(reinterpret_cast<const char *>(m_params + 0x32a), g_shellLanguage));
        memcpy(&flag, m_params + 0x328, 2);
        if (flag != 0) {
            /* 0x1011ee52: reconnect to the COOKIE.INI stats server (+0x328 is its "connected" flag; the network step) */
        }
        m_net->SetPassword(String(0xf));
        count = 0;
        for (i = 0; i < 4 && (int8_t)m_params[0x340 + i] != -1; i++) {
            m_net->SetPlayerSide(i, m_params[0x340 + i]);
            count++;
        }
        m_net->SetPlayerCount(count);
        memcpy(&a, m_params + 0xc, 4);
        memcpy(&b, m_params + 8, 4);
        m_net->SetParamWords(a, b);
    }
}

/* 0x1012d45e */
void HGApp::SetStartValues()
{
    int32_t start;

    memcpy(&start, m_params, 4);
    SetValue(0, start);
    SetValue(0xc, 0x44e);
    SetValue(0xe, 8);
    SetValue(7, 1);
}

/* 0x1012e49f */
void HGApp::SetSideNames()
{
    SetString(9, g_textAstForces);
    SetString(10, g_textCncsForces);
}

/* FUNCTION: HGSHELL 0x1012e5ef */
void HGApp::GetDifficulty(uint8_t *out) const
{
    memcpy(out, m_difficulty, CFG_DIFFICULTY_SIZE);
}

/* FUNCTION: HGSHELL 0x1012e65b */
void HGApp::SetDifficulty(const uint8_t *in)
{
    memcpy(m_difficulty, in, CFG_DIFFICULTY_SIZE);
}

/* 0x101390d9 */
void HGApp::BuildScreens()
{
    for (int i = 0; i < 0x4c; i++)
        m_screens[i] = nullptr;
    if (g_shellCdCheck == 0)
        m_startId = 0x33;
    else
        m_startId = 0x49;
    BuildEarlyScreens();
}

/* 0x101390b5: screen 7, the gear editor (0x1013fa9f), then the session's pump */
void HGApp::BuildEarlyScreens()
{
    BuildGearEditorScreen();
    m_net->Pump();
}

/* FUNCTION: HGSHELL 0x10138034: the screen left, then 0x1012f17b: the settings files, the pilots (0x101373bf) and
 * hgprm.cfg (0x1011e3da); the last two only when the pilots were read (see the top) */
void HGApp::LeaveScreen()
{
    ShellApp::LeaveScreen();
    Cfg_WriteAll("hgdif.cfg", "hgnet.cfg", "hgsnd.cfg", m_difficulty, m_netSettings, m_displaySettings);
    WritePilots();
    if (m_pilotsRead != 0)
        Cfg_WriteParams("hgprm.cfg", m_params);
}

/*
 * FUNCTION: HGSHELL 0x1012e7c2: the mission asked of the sim (ShellMain then ends with 0 and the launcher starts the
 * sim with hgprm.cfg, written when the shell ends). Outside training (missions 0x23 .. 0x26) the chosen pilot's
 * field 9 gets its combat priority (0x1011238e with 0) and, outside a session, the session flag word (+0x328) is
 * cleared; then hgprm.cfg's record gets the screen to come back to (value 0, +0), the mission (value 0x1a, +0x238)
 * and the sim's command line (+0x240): string 2, the mission's scene, then " /high" for every display driver but
 * -2 and -1 (hgsnd.cfg +0x58; 1.2 adds " /high /d3d" for -3 and " /high /3dfx" for the others: the two renderer
 * words are gone). Mission 0x22 (the random mission) also
 * writes the briefing record to RANDBRF1.BRF.
 *   Outside a session the pilot's gear is written as USERGEAR.GDF: a gear model item (0x100c6faf, view3d.h) loads
 * the pilot's gear file (slot 0x4c, the GDF named by the pilot's +0x14) and writes it (slot 0x58: 0x100c72ba with
 * the pilot's skill bits 0x10111ec1 and side 0x10111766); the item is then freed (1.2 kept it).
 *   In a session (the session's "launch asked" flag 0x10129ff6) instead: the players' sides (up to 4, 0xff after
 * them) to hgprm.cfg +0x340, the stats server's flag word to +0x328, string 0xf (the game's password) to +0x32a, the
 * time to +8 and +0xc (1.2 first offered it to the COOKIE.INI stats server, 'G' 0x10119b0d: Internet, a comment);
 * a guest takes the room's briefing (0x23f0 bytes); hgnet.cfg +0xa = 0 for mission type 0xd, else 1; the pilot's
 * field 0xc the mission type and field 0xf 1 when it is on the room's host's side; dpSetSessionDesc dwUser1 = 0x10
 * (0x1002c212); string 2 the session's scene; then each player's "H1" record (0x10123021) loaded into the gear model
 * item (0x100c7161) and written as GEAR%04d.GDF with its id (skill bits from the record, side 1 for the CNCS group),
 * the item freed, the pump run until reliable messages are acknowledged (dpReadyToFreeze, 0x1002dcd1) and for 1 s
 * (0x1002b714); the command line gets " -N=" and the transport's path (0x1002dbb5).
 *   Left out: dllfile.ini (1.2: the 3D-card plugin record's DLL name for the driver above) is not written: there are no
 * plugins, and neither the launcher nor the sim uses the file any more.
 */
void HGApp::Launch()
{
    HgString command;
    int32_t mission;
    int32_t start;
    int32_t driver;

    mission = Value(0x1a);
    if (mission < 0x23 || mission > 0x26) {
        if (m_pilot != nullptr)     /* 1.2 read through a null chosen pilot */
            m_pilot->SetField(9, m_pilot->CombatPriority(0));
        if (m_net->LaunchAsked() == 0) {
            if (m_pilot != nullptr) {   /* 1.2 read through a null chosen pilot */
                ShellGearModelItem *item = new ShellGearModelItem(this);
                HgString path = HgString("USERGEAR", g_shellLanguage) + HgString(".GDF", 0);

                item->Load(m_pilot->Name2());
                item->WriteGear(&path, m_pilot->SkillBits(), m_pilot->Faction());
                delete item;
            }
            memset(m_params + 0x328, 0, 2);     /* +0x17a32 */
        } else {
            ShellGearModelItem *item = new ShellGearModelItem(this);
            int count = m_net->PlayerSideCount();
            int16_t flag;
            int32_t now;
            int32_t stamp;

            for (int i = 0; i < 4; i++)                 /* +0x17a4a */
                m_params[0x340 + i] = i < count ? m_net->PlayerSide(i) : 0xff;
            flag = (int16_t)m_net->CookieConnected();
            memcpy(m_params + 0x328, &flag, 2);         /* +0x17a32 */
            memset(m_params + 0x32a, 0, 0x16);          /* +0x17a34 */
            if (HasString(0xf) != 0)                    /* see the top */
                strncpy(reinterpret_cast<char *>(m_params + 0x32a), String(0xf)->ToBytes(), 0x15);
            now = (int32_t)time(nullptr);
            stamp = now;
            /* 0x10119b0d: 'G' with the region (+0x1073) and the time to the COOKIE.INI stats server, which may give
             * another time back (Internet, a comment); without that server it answers 10 and leaves the time */
            memcpy(m_params + 8, &stamp, 4);            /* +0x17712 */
            memcpy(m_params + 0xc, &now, 4);            /* +0x17716 */
            if (m_net->IsRoomHost() == 0)
                memcpy(m_briefing, m_net->Briefing(), sizeof(m_briefing));
            m_netSettings[0xa] = m_net->Type() == 0xd ? 0 : 1;     /* +0x17691 */
            if (m_pilot != nullptr)     /* 1.2 read through a null chosen pilot */
                m_pilot->SetField(0xc, m_net->Type());
            m_net->SetSessionKind(0x10);                /* dpSetSessionDesc dwUser1 = 0x10 (0x1002c212) */
            SetString(2, *m_net->Scene());
            if (m_pilot != nullptr) {
                int faction = m_pilot->Faction();
                int hostCncs = m_net->RoomHostCncs();

                m_pilot->SetField(0xf, (hostCncs == 1 && faction == 1) || (hostCncs == 0 && faction == 0) ? 1 : 0);
            }
            count = m_net->PlayerCount();
            for (int i = 0; i < count; i++) {
                const uint8_t *record = m_net->GearRecord(i);

                if (record != nullptr) {
                    uint16_t id;
                    uint32_t skills;
                    int32_t length;
                    char name[0x14];
                    HgString path;

                    memcpy(&id, record, 2);
                    memcpy(&skills, record + 2, 4);
                    memcpy(&length, record + 6, 4);
                    item->LoadData(length, record + 10);
                    snprintf(name, sizeof(name), "GEAR%04d.GDF", id);
                    path = HgString(name, g_shellLanguage);
                    item->WriteGear(&path, skills, m_net->InGroup(&g_textCncsForces, id) != 0);
                }
            }
            delete item;
            m_net->WaitReadyToFreeze();                 /* dpReadyToFreeze (0x1002dcd1) */
            m_net->PumpFor(1000);
        }
    }
    m_missionAsked = 1;
    start = Value(0);
    memcpy(m_params, &start, 4);                /* +0x1770a */
    memcpy(m_params + 0x238, &mission, 4);      /* +0x17942 */
    command = *String(2);
    memcpy(&driver, m_displaySettings + 0x58, 4);   /* +0x176f6 */
    if (driver <= -3 || driver >= 0)
        command += HgString(" /high", g_shellLanguage);
    if (m_net->LaunchAsked() != 0) {
        command += HgString(" -N=", g_shellLanguage);
        command += m_net->TransportPath();      /* 0x1002dbb5 */
    }
    command.ToBytes(reinterpret_cast<char *>(m_params + 0x240));   /* +0x1794a */
    if (mission == 0x22)
        Briefing_Write("RANDBRF1", m_briefing);
}

/* FUNCTION: HGSHELL 0x1012e590 */
void HGApp::GetParams(uint8_t *out) const
{
    memcpy(out, m_params, CFG_PARAMS_SIZE);
}

/* FUNCTION: HGSHELL 0x1012e568 */
void HGApp::SetParams(const uint8_t *in)
{
    memcpy(m_params, in, CFG_PARAMS_SIZE);
}

/* FUNCTION: HGSHELL 0x10137ffe: the screen hgprm.cfg names (+0: the one a mission comes back to, the debriefings 6
 * and 0x11), else the first screen. A screen not ported yet gives the title screen (see the top). */
void HGApp::Start()
{
    int32_t start;

    memcpy(&start, m_params, 4);
    if (start == -1) {
        ShellApp::Start();
    } else {
        Goto(start);
        if (m_current == nullptr)
            Goto(0);
    }
}

int HGApp::BuildScreen(int screen)
{
    switch (screen) {
    case 0x00:
        BuildTitleScreen();
        return 1;
    case 0x01:
        BuildTourPilotsScreen();
        return 1;
    case 0x02:
        BuildSquadScreenNorth();
        return 1;
    case 0x03:
        BuildBarracksScreen();
        return 1;
    case 0x04:
        BuildTourMissionScreen();
        return 1;
    case 0x05:
        BuildSquadBriefingScreen();
        return 1;
    case 0x06:
        BuildDebriefScreen();
        return 1;
    case 0x07:
        BuildGearEditorScreen();
        return 1;
    case 0x08:
        BuildTourNewPilotScreen();
        return 1;
    case 0x09:
        BuildSquadScreenSouth();
        return 1;
    case 0x0c:
        BuildFieldBriefingScreen();
        return 1;
    case 0x0e:
        BuildMissionStartScreen();
        return 1;
    case 0x0f:
        BuildBaseScreen();
        return 1;
    case 0x10:
        BuildTrainingScreen();
        return 1;
    case 0x11:
        BuildTrainingDebriefScreen();
        return 1;
    case 0x13:
        BuildNewPilotScreen();
        return 1;
    case 0x14:
        BuildPilotsScreen();
        return 1;
    case 0x15:
        BuildTransportScreen();
        return 1;
#if 0 /* MODEM/SERIAL */
    case 0x17:
        BuildModemScreen();
        return 1;
    case 0x18:
        BuildModemHostRoomScreen();
        return 1;
    case 0x19:
        BuildModemGuestRoomScreen();
        return 1;
    case 0x1c:
        BuildSerialScreen();
        return 1;
#endif
    case 0x24:
        BuildLanLobbyScreen();
        return 1;
    case 0x27:
        BuildAfterActionScreen();
        return 1;
#if 0 /* INTERNET (later) */
    case 0x2d:
        BuildInternetLobbyScreen();
        return 1;
#endif
    case 0x2e:
        BuildHostRoomScreen();
        return 1;
    case 0x2f:
        BuildGuestRoomScreen();
        return 1;
    case 0x31:
        BuildNewGameScreen();
        return 1;
#if 0 /* INTERNET (later) */
    case 0x32:
        BuildInternetConnectScreen();
        return 1;
#endif
    case 0x33:
        BuildIntroScreen();
        return 1;
    case 0x34:
        BuildBodyPopup();
        return 1;
    case 0x35:
        BuildClass2Popup();
        return 1;
    case 0x37:
        BuildSystemPopup();
        return 1;
    case 0x38:
        BuildClass3Popup();
        return 1;
    case 0x3a:
        BuildLanConnectScreen();
        return 1;
#if 0 /* INTERNET (later) */
    case 0x3b:
        BuildServersScreen();
        return 1;
#endif
    case 0x3c:
        BuildChannelsScreen();
        return 1;
    case 0x3d:
        BuildNewChannelScreen();
        return 1;
    case 0x3e:
        BuildTerritoryScreen();
        return 1;
    case 0x3f:
        BuildOptionsScreen();
        return 1;
    case 0x40:
        BuildCombatScreen();
        return 1;
    case 0x41:
        BuildControlsScreen();
        return 1;
    case 0x42:
        BuildControlsEditScreen();
        return 1;
    case 0x43:
        BuildCreditsScreen();
        return 1;
    case 0x44:
        BuildOverrideScreen();
        return 1;
    case 0x45:
        BuildPasswordScreen();
        return 1;
    case 0x46:
        BuildNewHostScreen();
        return 1;
    case 0x47:
        BuildMessageScreen();
        return 1;
    case 0x48:
        BuildQuestionScreen();
        return 1;
    case 0x49:
        BuildCdScreen();
        return 1;
    case 0x4a:
        BuildNetMessageScreen();
        return 1;
    case 0x4b:
        BuildKilledScreen();
        return 1;
    default:
        return 0;   /* not ported yet (see the top) */
    }
}

/* 0x10137bf1 */
void HGApp::Goto(int screen)
{
    if (m_screens[screen] == nullptr && (unsigned)screen <= 0x4b)
        BuildScreen(screen);
    if (m_screens[screen] == nullptr)
        return;     /* see the top */
    ShellApp::Goto(screen);
}

/* the port's: as Goto, a popup whose builder is not ported yet is not shown (the request is ignored); 1.2's slot 0x18
 * is ShellApp's 0x10029b36 */
void HGApp::Push(int screen)
{
    if ((unsigned)screen > 0x4b)
        return;
    if (m_screens[screen] == nullptr)
        BuildScreen(screen);
    if (m_screens[screen] == nullptr)
        return;
    ShellApp::Push(screen);
}

/* 0x10136e50: makes pilot `index` of the list the chosen one, and the one last chosen in its mode */
void HGApp::SelectPilot(int index)
{
    int i;
    int more;
    int32_t chosen;

    if (m_pilots.First() == 0)
        return;
    i = 0;
    more = 1;
    while (i < index && (more = m_pilots.Next()) == 1)
        i++;
    if (more != 1)
        return;
    m_pilot = static_cast<ShellPilot *>(m_pilots.Get());
    chosen = i;
    memcpy(m_params + 0x23c, &chosen, 4);   /* +0x17946: hgprm's pilot number */
    switch (m_pilot->Mode()) {
    case 0:
        m_storyPilot = i;
        break;
    case 1:
        m_tourPilot = i;
        break;
    case 2:
        m_multiPilot = i;
        break;
    }
}

/* 0x10136f6d: makes the pilot last chosen in `mode` (value 0x29) the chosen one */
void HGApp::SelectModePilot(int mode)
{
    if (mode == 0)
        SelectPilot(m_storyPilot);
    else if (mode == 1)
        SelectPilot(m_tourPilot);
    else if (mode == 2)
        SelectPilot(m_multiPilot);
}

/* FUNCTION: HGSHELL 0x10136c8c: makes `pilot` the chosen one and the one last chosen in its mode (null: no pilot
 * chosen; a pilot not in the list: nothing) */
void HGApp::SelectPilotRecord(ShellPilot *pilot)
{
    int i;
    int more;
    int32_t chosen;

    if (pilot == nullptr) {
        m_pilot = nullptr;
        return;
    }
    if (m_pilots.First() == 0)
        return;
    i = 0;
    more = 1;
    while (m_pilots.Get() != pilot && (more = m_pilots.Next()) == 1)
        i++;
    if (more != 1)
        return;
    m_pilot = pilot;
    chosen = i;
    memcpy(m_params + 0x23c, &chosen, 4);   /* +0x17946: hgprm's pilot number */
    switch (pilot->Mode()) {
    case 0:
        m_storyPilot = i;
        break;
    case 1:
        m_tourPilot = i;
        break;
    case 2:
        m_multiPilot = i;
        break;
    }
}

/* FUNCTION: HGSHELL 0x1013702e: a new pilot named `name` for game mode `mode` (value 0x29) put in the list after
 * the cursor, then the pilots written (WritePilots). Its kind: 2 in the story; in tour 0, or 1 for a side other
 * than 1; in multiplayer 3 for side 1, else 4. `data` goes to the pilot's side word (ShellPilot). */
ShellPilot *HGApp::AddPilot(const HgString *name, int mode, int side, int data)
{
    ShellPilot *pilot;
    int kind;

    if (mode == 0)
        kind = 2;
    else if (mode == 1)
        kind = side != 1;
    else if (side == 1)
        kind = 3;
    else
        kind = 4;
    pilot = new ShellPilot(*name, kind, data, 1);
    m_pilots.InsertAfter(pilot);
    WritePilots();
    return pilot;
}

/* FUNCTION: HGSHELL 0x1013775e: `pilot` taken out of the list and freed. As in 1.2 the pilot chosen is left as it
 * is: the screen that deletes chooses again from its list right after (0x100eaa3f). */
void HGApp::DeletePilot(ShellPilot *pilot)
{
    int more = m_pilots.First();

    while (more != 0) {
        if (pilot == m_pilots.Get()) {
            ShellPilot *removed = static_cast<ShellPilot *>(m_pilots.Remove());

            if (removed != nullptr)
                delete removed;
            pilot = nullptr;
        }
        if (pilot == nullptr)
            break;
        more = m_pilots.Next();
    }
}

/*
 * FUNCTION: HGSHELL 0x101371a2: CHARINFO.HG1 through the resource cache: the pilot count, the pilots last chosen
 * in tour, multiplayer and story, the unpacked size, then the pilots packed with zlib; the resource is dropped from
 * the cache after. m_pilotsRead (the port's, see the top) is set when the file was read, or when there is none in
 * the game's folder (a new player: the empty list is the truth).
 */
int HGApp::ReadPilots()
{
    char name[] = "CHARINFO";
    char ext[] = "HG1";
    uint8_t *file;
    uint32_t size = 0;

    file = static_cast<uint8_t *>(ShellRes_Load(name, ext, &size));
    m_pilots.Clear();
    if (file == nullptr) {
        FILE *probe = fopen("CHARINFO.HG1", "rb");

        if (probe != nullptr)
            fclose(probe);      /* there but not readable: never written over (see the top) */
        else
            m_pilotsRead = 1;
        return 1;
    }
    if (size >= 0x14) {
        int32_t count;
        uint32_t unpacked;
        uLongf unpackedSize;
        uint8_t *data;

        memcpy(&count, file, 4);
        memcpy(&m_tourPilot, file + 4, 4);
        memcpy(&m_multiPilot, file + 8, 4);
        memcpy(&m_storyPilot, file + 0xc, 4);
        memcpy(&unpacked, file + 0x10, 4);
        data = static_cast<uint8_t *>(operator new(unpacked));
        unpackedSize = unpacked;
        if (count <= 0 || uncompress(data, &unpackedSize, file + 0x14, size - 0x14) == Z_OK) {
            const uint8_t *p = data;
            int i;

            for (i = 0; i < count; i++) {
                int used = 0;
                ShellPilot *pilot = new ShellPilot(p, &used);

                m_pilots.InsertAfter(pilot);
                p += used;
            }
            m_pilotsRead = 1;
        }
        operator delete(data);
    }
    strcpy(name, "CHARINFO");
    strcpy(ext, "HG1");
    ShellRes_Release(name, ext);
    strcpy(name, "CHARINFO");
    strcpy(ext, "HG1");
    ShellRes_Drop(name, ext);
    return 1;
}

/*
 * FUNCTION: HGSHELL 0x101373bf: CHARINFO.TMP written (the count, the pilots last chosen in tour, multiplayer and
 * story, the unpacked size, the packed pilots), then CHARINFO.HG1 renamed CHARINFO.BAK, CHARINFO.TMP renamed
 * CHARINFO.HG1 and CHARINFO.BAK deleted. Only when the pilots were read in this run (see the top). 0, as in 1.2.
 */
int HGApp::WritePilots()
{
    int32_t count;
    uint32_t total = 0;
    uLongf packedSize = 0;
    uint8_t *data = nullptr;
    uint8_t *packed = nullptr;
    FILE *file;

    if (m_pilotsRead == 0)
        return 0;
    count = m_pilots.Count();
    if (count != 0) {
        uint8_t *p;
        int more;

        m_pilots.First();
        do {
            total += static_cast<ShellPilot *>(m_pilots.Get())->SavedSize();
            more = m_pilots.Next();
        } while (more != 0);
        data = static_cast<uint8_t *>(operator new(total));
        /* 1.2: the unpacked size + 1000; the port's: at least zlib's bound, so compress always has room */
        packedSize = total + 1000;
        if (packedSize < compressBound(total))
            packedSize = compressBound(total);
        packed = static_cast<uint8_t *>(operator new(packedSize));
        p = data;
        m_pilots.First();
        do {
            p += static_cast<ShellPilot *>(m_pilots.Get())->Save(p);
            more = m_pilots.Next();
        } while (more != 0);
        /* 0x1018cb70: zlib's compress (the default level, 6) */
        if (compress(packed, &packedSize, data, (uLong)(p - data)) != Z_OK) {
            /* the port's: the pilot file is not replaced by one that cannot be read back (1.2 wrote it anyway) */
            operator delete(data);
            operator delete(packed);
            return 0;
        }
    }
    file = fopen("CHARINFO.TMP", "wb");
    if (file != nullptr) {
        fwrite(&count, 4, 1, file);
        fwrite(&m_tourPilot, 4, 1, file);
        fwrite(&m_multiPilot, 4, 1, file);
        fwrite(&m_storyPilot, 4, 1, file);
        fwrite(&total, 4, 1, file);
        if (packed != nullptr)
            fwrite(packed, 1, (size_t)packedSize, file);
        fclose(file);
    }
    if (data != nullptr) {
        operator delete(data);
        operator delete(packed);
    }
    rename("CHARINFO.HG1", "CHARINFO.BAK");
    rename("CHARINFO.TMP", "CHARINFO.HG1");
    Plat_FileDelete("CHARINFO.BAK");
    return 0;
}

/* FUNCTION: HGSHELL 0x101326e9: the part object of the ODF resource name (through the resource cache), named with
 * the upper-cased name (cut to the object's 9 bytes; 1.2 copied the whole name); null when there is none */
ShellOdf *HGApp::LoadOdf(const char *name)
{
    char own[20];
    char ext[8] = "ODF";
    uint32_t size = 0;
    ShellOdf *odf = nullptr;
    void *data;

    memset(own, 0, sizeof(own));
    strncpy(own, name, sizeof(own) - 1);    /* 1.2: strcpy */
    m_net->Pump();
    data = ShellRes_Load(own, ext, &size);
    if (data != nullptr) {
        odf = Odf_Read(static_cast<const uint8_t *>(data), &size);
        if (odf != nullptr) {
            memcpy(odf->rec, own, 8);
            odf->rec[8] = 0;
        }
    }
    ShellRes_Release(own, ext);
    return odf;
}

/* FUNCTION: HGSHELL 0x101366b1: the nine weapon mount objects POF_AWLA .. POF_TWRU (0x101c5698), each with its own
 * name in the first four of its six names (+0x15, +0x35, +0x55, +0x75) */
void HGApp::LoadPofs()
{
    static const char kNames[9][9] = {
        "POF_AWLA", "POF_AWRA", "POF_EWEN", "POF_HWLH", "POF_HWRH", "POF_TWLL", "POF_TWLU", "POF_TWRL", "POF_TWRU",
    };

    for (int i = 0; i < 9; i++) {
        char name[12];

        m_net->Pump();
        HgString(kNames[i], g_shellLanguage).ToBytes(name);
        m_pofs[i] = LoadOdf(name);
        if (m_pofs[i] != nullptr) {
            strcpy(reinterpret_cast<char *>(m_pofs[i]->rec + 0x15), name);
            strcpy(reinterpret_cast<char *>(m_pofs[i]->rec + 0x35), name);
            strcpy(reinterpret_cast<char *>(m_pofs[i]->rec + 0x55), name);
            strcpy(reinterpret_cast<char *>(m_pofs[i]->rec + 0x75), name);
        }
    }
}
