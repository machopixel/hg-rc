/*
 * The tour's random mission generator (HGSHELL 1.2, 0x10064190 .. 0x10071b00, "RMG"): from the mission type, the
 * pilot's combat priority, results and territory it picks a scene, its ground mesh, art map, objects, location,
 * waypoints, enemy units, region and rocks with the C library's rand() (seeded with srand, as 1.2), fills the
 * application's briefing record from the scene's briefing with the names it made, and writes the scene's files into
 * the game's folder (RAN?SCN1.BWD, RANDMESH / RANDART1 / RANDLOC1 / RANDWAY1 / RANDROCK.BWD, OBJECT0?.BWD,
 * COMPUT01 / 02.BWD, RANDOBJ?.BRF, GEAROBJ1.BRF; with kind 0 also the records meshrcrd.rmg and artrecrd.rmg), which
 * the sim's mission 0x22 reads. Launch then writes the briefing record as RANDBRF1.BRF.
 */
#ifndef HG_SHELL_RMG_H
#define HG_SHELL_RMG_H

#include <cstdint>

#include "hgstring.h"

/* The generator's random numbers (0x10064190 / 0x100642c9, method tables 0x101a9af8 / 0x101a9afc, 8 bytes). */
class RmgRandom {
public:
    RmgRandom();                     // 0x100642c9 (0x10064190: the seed 0, srand(0))
    void Seed(int seed);             // 0x10064211: srand(seed)
    int Random(int n);               // slot 0x00, 0x10064329 (0x10064248): see rmg.cpp

private:
    int m_seed;                      // +0x04
};

class ShellRandomMission {
public:
    /*
     * 0x1006504e: kind (+4: 0 "S", 1 "C", 2 "M"; -1 none), the mission type (+0x18: 0 .. 9, 0xd the fixed mission
     * M99), the scene table's half (+0x1c), the player's side (+0x6c: 0 North, 1 South; -1 none), the combat priority
     * (+0xa8), three results (+0x9c / +0xa0 / +0xa4) and the territory's 19 fractions (+0xd0). Then RMG.INI is read.
     */
    ShellRandomMission(int kind, int type, int half, int side, int priority, int result0, int result1, int result2,
                       const float *territory);
    /*
     * 0x1006540f (the multiplayer rooms, shellnet.cpp's "H2"): kind 2, the mission type, the scene table's half, the
     * player's side (+0x6c, the enemy +0x70 the other), the side choice (+0x74, +0x78 its opposite), the two squad
     * names (+0x7c, +0x8c), the combat priority (+0xa8, also the level +0xac), the territory. Then RMG.INI is read.
     */
    ShellRandomMission(int type, int half, int side, int sideChoice, const HgString &squad0, const HgString &squad1,
                       int priority, const float *territory);
    ~ShellRandomMission();           // 0x10065817 (0x100df250 with delete)
    void Seed(int seed) { m_random.Seed(seed); }            // 0x10065fd8
    /* 0x1006f69d: the mission made into briefing (SHELL_BRIEFING_SIZE bytes, cleared first) and its files written;
     * the region picked to *region (when randomRegion, else *region's is taken). 1 when every step went well. */
    int Generate(int *region, int randomRegion, uint8_t *briefing);
    const HgString *SceneFile() const { return &m_sceneFile; } // 0x1006f664: RAN?SCN1.BWD (+0x1dc)
    int MissionType() const;         // 0x10065af2: the scene's type (the list names 0x10254d80), -1 none
    int SceneTypeBySide() const;     // 0x10065bc4: the scene table's second or third column by +0x74, -1 none
    int SideValue0() const;          // 0x1006f47e: the scene's side values by +0x74 (0x1020f748)
    int SideValue1() const;          // 0x1006f536: the other one
    int RawObjectCount() const { return m_objectCount; }    // 0x1006f61a: +0x3c
    int Object(int index) const { return index < 0 || index > 2 ? -1 : m_objects[index]; } // 0x1006f63c

private:
    void SetKind(int kind);          // 0x10065a3f
    int PerceivedLevel() const;      // 0x10065f6a
    int ResultLevel() const;         // 0x10065e57
    int ResultBonus() const;         // 0x10065eea
    static int ClampLevel(int level); // 0x10065f3e
    int IsDuel() const { return m_scene == 0x44; }           // 0x10067277
    int IsFixed() const { return m_scene == 99; }            // 0x100672af
    int ReadIni();                   // 0x10066740: RMG.INI
    int DeleteLog();                 // 0x1006f677
    int DeleteFiles();               // 0x10066572
    int PickScene();                 // 0x10066e2e
    int PickMesh();                  // 0x10067752
    int PickArtMap();                // 0x10067a10
    int PickArt();                   // 0x10067a69
    int PickObjectCount();           // 0x1006aef0
    int PickObjects();               // 0x1006b292
    int PickLocation();              // 0x1006b765
    int PickWaypoints();             // 0x1006b9a8
    int PickEnemies();               // 0x10067436
    int DuelEnemies();               // 0x100672e7
    int PickRegion(int *region, int random); // 0x1006bc26
    int PickRocks();                 // 0x1006bca9
    int MakeBriefing();              // 0x10071989
    int BriefingName();              // 0x1006fc9f
    int ReadBriefing();              // 0x10070321
    int EnemyArmy();                 // 0x100703e2
    int ObjectiveNames();            // 0x10070430
    int OperationName();             // 0x10070502
    int MissionTime();               // 0x10070855
    int SquadNames();                // 0x100709af
    int TerrainName();               // 0x10070aa4
    int RegionName();                // 0x10070cdd
    int WriteObjectBriefings();      // 0x10070ae7
    int WriteGearObjective();        // 0x10070c65
    int FillTexts();                 // 0x10071946
    int FillMainText();              // 0x10071869
    int FillStepTexts();             // 0x100718ad
    int ExpandText(char *text, int size); // 0x10071785
    int ExpandToken(char *out, const char *token, char **next, char *end); // 0x10070fa3
    int WriteScene();                // 0x100660ef
    int EditScene(uint8_t *data, uint32_t size); // 0x10070edd
    int CopyResource(const HgString &name, const HgString &ext, const HgString &file); // 0x10065ff7
    int WriteEnemies();              // 0x1006630b
    int ObjectCount() const;         // the object count with -1 as 1 and -3 as 3 (repeated in 1.2's steps)
    static int ReadRecord(const HgString &file, int32_t *out, int max);   // 0x10066d04
    static void WriteRecord(const HgString &file, const int32_t *in, int count); // 0x10066da3
    static int Contains(const int32_t *values, int count, int value);     // 0x1006bdd0

    int32_t m_field00;           // +0x000: 0
    int m_kind;                  // +0x004
    HgString m_kindLetter;       // +0x008: "S", "C" or "M"
    int m_type;                  // +0x018
    int m_half;                  // +0x01c
    int m_scene;                 // +0x020: 0x33 .. 0x53, or 99
    int m_meshGroup;             // +0x024: 0 .. 2
    int m_mesh;                  // +0x028: 51 .. 71
    int m_artIndex;              // +0x02c: 0 .. 3, -1 none
    int m_artMap;                // +0x030: 51 .. 54
    int m_art;                   // +0x034: 1 .. 20
    int m_rocks;                 // +0x038: 1 .. 30
    int m_objectCount;           // +0x03c: 0 .. 3, -1 (one) or -3 (three)
    int32_t m_objects[3];        // +0x040: the objects' geometry numbers
    HgString m_location;         // +0x04c: the location suffix
    HgString m_waypoints;        // +0x05c: the waypoint suffix
    int m_side;                  // +0x06c
    int m_enemy;                 // +0x070
    int m_sideChoice;            // +0x074: 0 (+0x6c is the side used)
    int m_squadChoice;           // +0x078: 1
    HgString m_squad0;           // +0x07c: kind 2's squad name (never set)
    HgString m_squad1;           // +0x08c
    int m_results[3];            // +0x09c
    int m_priority;              // +0x0a8
    int m_level;                 // +0x0ac: the perceived combat priority level, 0 .. 0x1a
    int m_enemyCount;            // +0x0b0: 2
    int32_t m_enemyKinds[2];     // +0x0b4
    uint8_t *m_briefing;         // +0x0bc
    HgString m_briefingName;     // +0x0c0
    float m_territory[0x13];     // +0x0d0
    int m_region;                // +0x11c: 0 .. 16
    int m_regionStep;            // +0x120
    RmgRandom m_random;          // +0x124
    HgString m_sceneName;        // +0x12c
    HgString m_artName;          // +0x13c
    HgString m_locationName;     // +0x14c
    HgString m_waypointName;     // +0x15c
    HgString m_meshName;         // +0x16c
    HgString m_rockName;         // +0x17c
    HgString m_objectNames[3];   // +0x18c
    HgString m_enemyNames[2];    // +0x1bc
    HgString m_sceneFile;        // +0x1dc
    int m_seedFromImage;         // +0x1ec: RMG.INI's init_from_seed_image (read, not used)
    int m_writeLog;              // +0x1f0: RMG.INI's write_rmglog
    HgString m_seedImage;        // +0x1f4: RMG.INI's seed_image= (read, not used)
    int m_field204;              // +0x204: -1
    int m_meshCount;             // +0x208: meshrcrd.rmg's count
    int32_t m_meshRecord[2];     // +0x20c (its second word is also +0x210, see PickArt)
    int m_artCount;              // +0x214: artrecrd.rmg's count
    int32_t m_artRecord[2];      // +0x218
    char m_text[0x400];          // +0x220: a briefing text being expanded
    HgString m_army;             // +0x620: /ea
    HgString m_objectiveNames[3]; // +0x630: /o1 .. /o3
    HgString m_operation;        // +0x660: /mn
    HgString m_time;             // +0x670: /tm
    HgString m_squads[2];        // +0x680: /u1, /u2
    HgString m_terrain;          // +0x6a0: /tr
    HgString m_regionName;       // +0x6b0: /ct
    HgString m_objectBriefings[3]; // +0x6c0
    HgString m_gearObjective;    // +0x6f0
    char m_resName[0x10];        // +0x700
    char m_resExt[4];            // +0x710
    char m_line[0x100];          // +0x714: RMG.INI's line
};

#endif
