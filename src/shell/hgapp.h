/*
 * Heavy Gear's shell application (HGSHELL 1.2: class 0x1012b1e8, 0x19442 bytes, method table 0x101dda00): the
 * settings files, the screens of the game's menus (built when first shown) and the hand-over to the sim.
 */
#ifndef HG_SHELL_HGAPP_H
#define HG_SHELL_HGAPP_H

#include <cstdint>
#include <cstring>

#include "cfgfiles.h"
#include "framework.h"

class ShellPilot;
struct ShellOdf;
struct ShellVdf;
class ShellGearModel;

class HGApp : public ShellApp {
public:
    HGApp(void *instance, const char *name, int width, int height);   // 0x1012b1e8
    ~HGApp() override;

    void LeaveScreen() override;          // slot 0x08, 0x10138034
    void Launch() override;               // slot 0x0c, 0x1012e7c2
    void Start() override;                // slot 0x10, 0x10137ffe
    void Goto(int screen) override;       // slot 0x14, 0x10137bf1
    void Push(int screen) override;       // the port's (1.2: ShellApp's 0x10029b36): a popup not ported is not shown
    ShellNet *Net() override { return m_net; } // slot 0x20

    int MissionAsked() const { return m_missionAsked; }
    int QuitAsked() const { return m_quitAsked; }
    void AskQuit() { m_quitAsked = 1; }   // 0x1012e4c8
#if 0 /* INTERNET (later) (screens_net.cpp) */
    void CookieStats();                   // 0x1012e6ca: 'Q', the pilot's results and territory from the stats server
#endif
    void SelectModePilot(int mode);       // 0x10136f6d

    /* the input devices (controls.h) */
    uint8_t *Device(int index) { return m_devices + index * 0x2ae; } // 0x101368c0
    int DeviceCount() const { return m_deviceCount; }                // 0x10136c78
    void GetDifficulty(uint8_t *out) const;                          // 0x1012e5ef: hgdif.cfg's 0x17 bytes
    void SetDifficulty(const uint8_t *in);                           // 0x1012e65b
    void GetDisplaySettings(uint8_t *out) const;                     // 0x1012e637: hgsnd.cfg's 0x6c bytes
    void SetDisplaySettings(const uint8_t *in);                      // 0x1012e6a5
    void WriteInputMap();                                            // 0x1012d4af: inputw.map

    /* the pilots (pilot.h; CHARINFO.HG1) */
    ShellList *Pilots() { return &m_pilots; }                        // 0x101368ad
    ShellPilot *Pilot() const { return m_pilot; }                    // 0x10136fd0: the pilot chosen
    void SelectPilotRecord(ShellPilot *pilot);                       // 0x10136c8c
    ShellPilot *AddPilot(const HgString *name, int mode, int side, int data); // 0x1013702e
    void DeletePilot(ShellPilot *pilot);                             // 0x1013775e
    int WritePilots();                                               // 0x101373bf: CHARINFO.HG1
    uint8_t *Briefing() { return m_briefing; }                       // 0x1012e5dc: the briefing record (missions.h)
    const uint8_t *Missions() const { return m_missions; }           // 0x1012e519 copies them out: hgmsn.cfg's record
    void SetMissions(const uint8_t *in) { memcpy(m_missions, in, CFG_MISSIONS_SIZE); } // 0x1012e540
    const uint8_t *Career() const { return m_career; }               // 0x1012e5b7 copies it out: HGCAR.CFG's record
    void GetParams(uint8_t *out) const;                              // 0x1012e590: hgprm.cfg's 0x344 bytes
    void SetParams(const uint8_t *in);                               // 0x1012e568

    /* the gear models' data (gearmodel.h) */
    ShellOdf *LoadOdf(const char *name);                             // 0x101326e9: the part object name.ODF, or null
    ShellOdf *Pof(int index) const { return m_pofs[index]; }         // 0x1013904d: the nine weapon mount objects

    /* the gear models (model3d.h, hgapp_models.cpp) */
    ShellGearModel *PartModel(int type);                             // 0x1013804f: made when first asked
    void SetPartModel(int type, ShellGearModel *model) { m_partModels[type] = model; } // 0x10139030
    int GearKind(const ShellVdf *vdf) const;                         // 0x10139067: 1 gear, 2 mammoth, 3 naga, else 0

private:
    void ReadSettings();                  // 0x1012f1d8
    void SetStartValues();                // 0x1012d45e
    void SetSideNames();                  // 0x1012e49f
    void SelectPilot(int index);          // 0x10136e50
    int ReadPilots();                     // 0x101371a2: CHARINFO.HG1
    void BuildScreens();                  // 0x101390d9
    void BuildEarlyScreens();             // 0x101390b5
    int BuildScreen(int screen);          // the switch of 0x10137bf1: 1 when screen has a ported builder

    /* the screen builders (one per screen, in screens_*.cpp) */
    void BuildCdScreen();                 // 0x101619ae: screen 0x49
    void BuildIntroScreen();              // 0x10139137: screen 0x33
    void BuildTitleScreen();              // 0x101391b8: screen 0
    void BuildOptionsScreen();            // 0x10163311: screen 0x3f
    void BuildCombatScreen();             // 0x10163a91: screen 0x40
    void BuildCreditsScreen();            // 0x10169569: screen 0x43
    void BuildOverrideScreen();           // 0x10169812: screen 0x44
    void BuildControlsScreen();           // 0x10166899: screen 0x41
    void BuildControlsEditScreen();       // 0x101690f9: screen 0x42
    void BuildMessageScreen();            // 0x1016a8a9: screen 0x47
    void BuildQuestionScreen();           // 0x1016aae2: screen 0x48
    void BuildTransportScreen();          // 0x1014a59f: screen 0x15 (screens_net.cpp)
    void BuildLanConnectScreen();         // 0x1015e872: screen 0x3a (screens_net.cpp)
    void BuildLanLobbyScreen();           // 0x1015118b: screen 0x24 (screens_net.cpp)
    void BuildChannelsScreen();           // 0x10162415: screen 0x3c (screens_net.cpp)
    void BuildNewChannelScreen();         // 0x10162ab5: screen 0x3d (screens_net.cpp)
    void BuildNewHostScreen();            // 0x1016a747: screen 0x46 (screens_net.cpp)
    void BuildNetMessageScreen();         // 0x1016aebf: screen 0x4a (screens_net.cpp)
    void BuildKilledScreen();             // 0x1016b0fa: screen 0x4b (screens_net.cpp)
    void BuildNewGameScreen();            // 0x1015d831: screen 0x31 (screens_net.cpp)
    void BuildHostRoomScreen();           // 0x101581dd: screen 0x2e (screens_net.cpp)
    void BuildGuestRoomScreen();          // 0x1015af7c: screen 0x2f (screens_net.cpp)
    void BuildPasswordScreen();           // 0x10169974: screen 0x45 (screens_net.cpp)
    void BuildAfterActionScreen();        // 0x10152777: screen 0x27 (screens_net.cpp)
#if 0 /* INTERNET (later) (screens_net.cpp) */
    void BuildInternetConnectScreen();    // 0x1015e34f: screen 0x32
    void BuildServersScreen();            // 0x10161c82: screen 0x3b
    void BuildInternetLobbyScreen();      // 0x1015540d: screen 0x2d
#endif
#if 0 /* MODEM/SERIAL (screens_net.cpp) */
    void BuildModemScreen();              // 0x1014ab94: screen 0x17
    void BuildSerialScreen();             // 0x101501fd: screen 0x1c
    void BuildModemHostRoomScreen();      // 0x1014c40b: screen 0x18
    void BuildModemGuestRoomScreen();     // 0x1014e974: screen 0x19
#endif
    void BuildNewPilotScreen();           // 0x101490b5: screen 0x13
    void BuildPilotsScreen();             // 0x10149529: screen 0x14
    void BuildTourPilotsScreen();         // 0x101398eb: screen 1
    void BuildTourNewPilotScreen();       // 0x10145504: screen 8
    void BuildSquadScreenNorth();         // 0x1013a75a: screen 2
    void BuildSquadScreenSouth();         // 0x10145eff: screen 9
    void BuildTrainingScreen();           // 0x10147d38: screen 0x10
    void BuildMissionStartScreen();       // 0x10147527: screen 0xe
    void BuildFieldBriefingScreen();      // 0x101466d1: screen 0xc
    void BuildBaseScreen();               // 0x1014765e: screen 0xf
    void BuildSquadBriefingScreen();      // 0x1013c185: screen 5
    void BuildTerritoryScreen();          // 0x10162f23: screen 0x3e
    void BuildGearEditorScreen();         // 0x1013fa9f: screen 7 (screens_editor.cpp)
    void BuildBodyPopup();                // 0x1015ef8b: screen 0x34 (editor_popups.cpp)
    void BuildClass2Popup();              // 0x1016041a: screen 0x35 (editor_popups.cpp)
    void BuildSystemPopup();              // 0x1015f97f: screen 0x37 (editor_popups.cpp)
    void BuildClass3Popup();              // 0x10160ee4: screen 0x38 (editor_popups.cpp)
    void BuildDebriefScreen();            // 0x1013ee54: screen 6
    void BuildBarracksScreen();           // 0x1013ae22: screen 3
    void BuildTourMissionScreen();        // 0x1013b3e7: screen 4
    void BuildTrainingDebriefScreen();    // 0x10148c3b: screen 0x11
    void InitDevices();                   // 0x1012e114
    void LoadPofs();                      // 0x101366b1
    void LoadLooks();                     // 0x1012b93c: the 3D library's look lists
    void LoadTemplates();                 // 0x1013614e: the gear templates and the chassis' models
    void LoadChassisModel(ShellVdf *vdf, int type);       // 0x1013281e
    void LoadHeadModel(int type);         // 0x10132da5: kind 2
    void LoadEngineModel(int type);       // 0x1013319a: kind 1
    void LoadArmsModel(int type);         // 0x10133416: kind 3
    void LoadLegsModel(int type);         // 0x10133d1d: kind 4
    void LoadWeaponModel(int type);       // 0x10134291: kinds 5 .. 10
    void LoadTwinModel(int type, int a, int b);           // 0x101348aa: a twin weapon from types a and b
    void LoadMammothModel(ShellVdf *vdf); // 0x101349fe: type 7
    void LoadNagaModel(ShellVdf *vdf);    // 0x101358c4: type 0xf

    ShellNet *m_net;                                // +0x44
    uint8_t m_career[CFG_CAREER_SIZE];              // +0x48: hgcar.cfg
    uint8_t m_missions[CFG_MISSIONS_SIZE];          // +0x264: hgmsn.cfg
    uint8_t m_briefing[0x23f0];                     // +0x15278
    uint8_t *m_devices;                             // +0x17668: the input devices' records (controls.h)
    int m_deviceCount;                              // +0x1766c
    uint8_t m_difficulty[CFG_DIFFICULTY_SIZE];      // +0x17670: hgdif.cfg
    uint8_t m_netSettings[CFG_NET_SIZE];            // +0x17687: hgnet.cfg
    uint8_t m_displaySettings[CFG_DISPLAY_SIZE];    // +0x1769e: hgsnd.cfg
    uint8_t m_params[CFG_PARAMS_SIZE];              // +0x1770a: hgprm.cfg
    int m_missionAsked;                             // +0x17a4e
    int m_quitAsked;                                // +0x17a52
    ShellGearModel *m_partModels[0x1d6];            // +0x17a56: each part type's model (PartModel)
    int m_pluginCount;                              // +0x1941e: the 3D-card plugins (none)
    ShellList m_pilots;                             // +0x19422: CHARINFO.HG1's pilots (records of 0x101371a2)
    ShellPilot *m_pilot;                            // +0x19432: the pilot chosen
    int32_t m_tourPilot, m_multiPilot, m_storyPilot; // +0x19436 .. +0x1943e: the pilot last chosen in each mode (value 0x29: 0 story, 1 tour, 2 multiplayer)
    ShellOdf *m_pofs[9];                            // +0x181ae: POF_AWLA .. POF_TWRU (0x101366b1)
    ShellVdf *m_vdfGear;                            // +0x181d2: GEAR.VDF (0x1013614e)
    ShellVdf *m_vdfMammoth;                         // +0x181d6: MAMMOTH.VDF
    ShellVdf *m_vdfNaga;                            // +0x181da: NAGA.VDF
    int m_pilotsRead;                               // the port's: CHARINFO.HG1 was read (or is not there) in this run
};

#endif
