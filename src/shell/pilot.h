/*
 * A pilot of CHARINFO.HG1 (HGSHELL 1.2: 0x370-byte records, 0x10110eaa .. 0x10112100): the kind of game it plays,
 * its name, its career numbers and texts. The application keeps them in its pilot list (hgapp.h); the file holds
 * them as Save writes them (0x2b0 bytes and twelve strings each), packed with zlib (HGApp::ReadPilots / WritePilots).
 */
#ifndef HG_SHELL_PILOT_H
#define HG_SHELL_PILOT_H

#include <cstdint>
#include <cstring>

#include "hgstring.h"

class ShellPilot {
public:
    /* 0x10110eaa: a new pilot. kind: 0 / 1 tour, 2 story, 3 / 4 multiplayer; side and startMission as
     * HGApp::AddPilot passes them */
    ShellPilot(const HgString &name, int kind, int side, int startMission);
    /* 0x101111ca: a pilot read from the file's unpacked data; *size the bytes it took */
    ShellPilot(const uint8_t *data, int *size);
    ~ShellPilot() {}                      // 0x10111252 (the strings' destructors), 0x1016b910 with delete

    int Mode() const;                     // 0x1011178a: 0 story, 1 tour, 2 multiplayer (value 0x29's numbers)
    int Faction() const;                  // 0x10111766: 0 for kinds 1 and 4, else 1
    int Field(int index) const { return m_fields[index]; } // 0x101120af: the word at +0x24 + index * 4
    void SetField(int index, int value);  // 0x101120c6
    void AddField(int index, int delta) { SetField(index, m_fields[index] + delta); } // 0x1011211f
    /* the last results (+0x8c, 8 words: the tour's war and supply figures, 0x1010f690) */
    int Result(int index) const { return m_block8c[index]; }               // 0x10112620
    void SetResult(int index, int value) { m_block8c[index] = value; }     // 0x1011263a
    void ResetResults();                                                   // 0x10112657: the 8 results to a new pilot's
    /* the medals (+0xac, 14 counters, the debriefing's names 0x10256258) */
    int Medals(int index) const { return m_blockAc[index]; }               // 0x10112867
    void AddMedal(int index);                                              // 0x1011275d
    /* the gear's AI skills (+0xe4, 22 flags, the debriefing's names 0x102564b8) */
    int Skill(int index) const { return m_blockE4[index]; }                // 0x10112695
    void SetSkill(int index) { m_blockE4[index] = 1; }                     // 0x101126af
    /* a story mission's best kill count (the word at +0x138 + mission * 4; missions 0 .. 0x20) */
    int MissionKills(int mission) const;                                   // 0x101129bf
    void SetMissionKills(int mission, int kills);                          // 0x101129d9
    void SetTerritory(const float *territory) { memcpy(m_skills, territory, 0x4c); } // 0x10112910
    int ScoreLevel() const;               // 0x10112146: 0 .. 0x1a from the score (field 0)
    uint32_t SkillBits() const;           // 0x10111ec1: the skills as bits (a gear file's tail +0x30 .. +0x38)
    int CombatPriority(int kind) const;   // 0x1011238e: the score level moved by the last result, bounded by unit
    HgString *Name() { return &m_name; }  // 0x10111e83
    HgString *Name2() { return &m_name2; } // 0x10111eb0: the pilot's gear file
    void SetName2(const HgString &gear) { m_name2 = gear; }  // 0x10111e94
    /* the squadmates (0 .. 9; the caller keeps the number inside): each one's gear file and its 0x14-byte record
       (its first word nonzero: the squadmate can be chosen) */
    HgString *MateGear(int mate) { return &m_texts[mate]; }  // 0x1011297c
    void SetMateGear(int mate, const HgString &gear) { m_texts[mate] = gear; } // 0x10112999
    void MateRecord(int mate, int32_t *out) const;          // 0x10112731
    void SetMateRecord(int mate, const int32_t *in) { memcpy(m_block25c + mate * 0x14, in, 0x14); } // 0x10112705
    /* 0x10112935 (the map's part in the caller): a story pilot's territory set to the story's at the mission
       (0x101af0a0); the territory (19 fractions, +0x324) returned */
    const float *Territory(int mission);
    int SavedSize() const;                // 0x101117bd: the bytes Save writes
    int Save(uint8_t *out) const;         // 0x10111996: the bytes written
    int Load(const uint8_t *in);          // 0x10111ce0: the bytes read

private:
    void UpdateRank();                    // 0x101112bb: the rank (field 2) from the score (0) and missions (3)
    static void InitSkills(float *skills, int kind); // 0x1011109f

    int32_t m_kind;                       // +0x000
    HgString m_name;                      // +0x004
    HgString m_name2;                     // +0x014
    int32_t m_fields[0x1a];               // +0x024: 2 rank, 7 side, 8 1 << side, 10 missions open, 12 the mission
    int32_t m_block8c[8];                 // +0x08c
    int32_t m_blockAc[0xe];               // +0x0ac
    int32_t m_blockE4[0x16];              // +0x0e4
    uint8_t m_block13c[0x80];             // +0x13c
    HgString m_texts[10];                 // +0x1bc
    uint8_t m_block25c[200];              // +0x25c
    float m_skills[0x13];                 // +0x324: the territory map's 19 fractions (Territory)
};

#endif
