/*
 * A pilot of CHARINFO.HG1 (pilot.h), ported from HGSHELL 1.2.
 */
#include <cstdlib>
#include <cstring>

#include "gear.h"
#include "pilot.h"

/* 0x101af048: a new pilot's words +0x8c (all 0) */
static const int32_t g_pilotStart8c[8] = {0, 0, 0, 0, 0, 0, 0, 0};

/* 0x101aef80: a new pilot's 200 bytes at +0x25c: ten groups of five words, each group's first 1 */
static const int32_t g_pilotStart25c[50] = {
    1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0,
};

/* 0x101af0a0: a story pilot's skills (all 0) */
static const float g_pilotStorySkills[0x13] = {0};

/* 0x1008f240 */
static int MaxOf(int a, int b)
{
    return a > b ? a : b;
}

/* FUNCTION: HGSHELL 0x10110eaa: a new pilot of `kind` named `name`; a story pilot starts at mission startMission
 * with one mission open, the others on side `side` */
ShellPilot::ShellPilot(const HgString &name, int kind, int side, int startMission)
{
    int i;

    m_name = name;
    m_kind = kind;
    for (i = 0; i < 0x1a; i++)
        m_fields[i] = 0;
    for (i = 0; i < 8; i++)
        m_block8c[i] = g_pilotStart8c[i];
    for (i = 0; i < 0xe; i++)
        m_blockAc[i] = 0;
    for (i = 0; i < 0x16; i++)
        m_blockE4[i] = 0;
    memcpy(m_block25c, g_pilotStart25c, 200);
    if (m_kind == 2) {
        m_fields[7] = 1;
        m_fields[10] = startMission;
        m_fields[11] = 0;
        m_fields[12] = 1;
        m_fields[16] = 1;
    } else {
        m_fields[7] = side;
        m_fields[11] = -1;
    }
    m_fields[8] = 1 << (m_fields[7] & 0x1f);
    memset(m_block13c, 0, 0x80);
    UpdateRank();
    InitSkills(m_skills, m_kind);
}

/* FUNCTION: HGSHELL 0x101111ca */
ShellPilot::ShellPilot(const uint8_t *data, int *size)
{
    *size = Load(data);
}

/* FUNCTION: HGSHELL 0x1011178a */
int ShellPilot::Mode() const
{
    if (m_kind == 0 || m_kind == 1)
        return 1;
    if (m_kind == 2)
        return 0;
    return 2;
}

/* FUNCTION: HGSHELL 0x10111766 */
int ShellPilot::Faction() const
{
    if (m_kind == 1 || m_kind == 4)
        return 0;
    return 1;
}

/*
 * FUNCTION: HGSHELL 0x101112bb: the rank (field 2) raised to the one the average score per mission (field 0 over
 * field 3, as a float; 0 without missions) and the missions flown give: tour and multiplayer kinds 0 / 3 ranks 0 ..
 * 10, kinds 1 / 4 ranks 0xb .. 0x16; a story pilot's rank is 3. (1.2 divided on the x87 at double precision and
 * stored a float, as the double division rounded to float here.)
 */
void ShellPilot::UpdateRank()
{
    static const float limitsA[10] = {350.0f, 340.0f, 330.0f, 315.0f, 300.0f, 275.0f, 250.0f, 225.0f, 200.0f, 100.0f};
    static const int missionsA[10] = {0x28, 0x23, 0x1e, 0x19, 0x14, 0xf, 0xa, 7, 3, 1};
    static const float limitsB[11] = {360.0f, 350.0f, 340.0f, 330.0f, 315.0f, 300.0f, 275.0f, 250.0f, 225.0f,
                                      200.0f, 100.0f};
    static const int missionsB[11] = {0x2d, 0x28, 0x23, 0x1e, 0x19, 0x14, 0xf, 0xa, 7, 5, 2};
    int missions = m_fields[3];
    float average;
    int i;

    if (missions > 0)
        average = (float)((double)m_fields[0] / missions);
    else
        average = 0.0f;
    switch (m_kind) {
    case 2:
        m_fields[2] = 3;
        break;
    case 0:
    case 3:
        for (i = 0; i < 10; i++)
            if (average >= limitsA[i] && missions >= missionsA[i])
                break;
        m_fields[2] = MaxOf(m_fields[2], 10 - i);
        break;
    case 1:
    case 4:
        for (i = 0; i < 11; i++)
            if (average >= limitsB[i] && missions >= missionsB[i])
                break;
        m_fields[2] = MaxOf(m_fields[2], 0x16 - i);
        break;
    default:
        break;
    }
}

/* FUNCTION: HGSHELL 0x1011109f: a story pilot's 19 skills from 0x101af0a0 (0); the others' each 0.5 plus
 * (rand() % 1000) / 50000 (the x87 at double precision, stored as a float) */
void ShellPilot::InitSkills(float *skills, int kind)
{
    int i;

    if (kind == 2) {
        memcpy(skills, g_pilotStorySkills, 0x4c);
        return;
    }
    for (i = 0; i < 0x13; i++)
        skills[i] = (float)((double)(rand() % 1000) / 50000.0 + 0.5);
}

/* FUNCTION: HGSHELL 0x101117bd */
int ShellPilot::SavedSize() const
{
    int size = m_name.SavedSize();
    int i;

    size = size + 0x2b0 + m_name2.SavedSize();
    for (i = 0; i < 10; i++)
        size += m_texts[i].SavedSize();
    return size;
}

/* FUNCTION: HGSHELL 0x10111996: the two names, the kind, the blocks +0x24, +0x8c, +0xac, +0xe4, +0x25c, +0x324,
 * +0x13c (in that order), the ten texts */
int ShellPilot::Save(uint8_t *out) const
{
    uint8_t *p = out;
    int i;

    p += m_name.Save(p);
    p += m_name2.Save(p);
    memcpy(p, &m_kind, 4);
    memcpy(p + 4, m_fields, 0x68);
    memcpy(p + 0x6c, m_block8c, 0x20);
    memcpy(p + 0x8c, m_blockAc, 0x38);
    memcpy(p + 0xc4, m_blockE4, 0x58);
    memcpy(p + 0x11c, m_block25c, 200);
    memcpy(p + 0x1e4, m_skills, 0x4c);
    memcpy(p + 0x230, m_block13c, 0x80);
    p += 0x2b0;
    for (i = 0; i < 10; i++)
        p += m_texts[i].Save(p);
    return (int)(p - out);
}

/* FUNCTION: HGSHELL 0x10111ce0: the reverse of Save */
int ShellPilot::Load(const uint8_t *in)
{
    const uint8_t *p = in;
    int i;

    p += m_name.Load(p);
    p += m_name2.Load(p);
    memcpy(&m_kind, p, 4);
    memcpy(m_fields, p + 4, 0x68);
    memcpy(m_block8c, p + 0x6c, 0x20);
    memcpy(m_blockAc, p + 0x8c, 0x38);
    memcpy(m_blockE4, p + 0xc4, 0x58);
    memcpy(m_block25c, p + 0x11c, 200);
    memcpy(m_skills, p + 0x1e4, 0x4c);
    memcpy(m_block13c, p + 0x230, 0x80);
    p += 0x2b0;
    for (i = 0; i < 10; i++)
        p += m_texts[i].Load(p);
    return (int)(p - in);
}

/* FUNCTION: HGSHELL 0x101120c6: field `index` set; field 1 makes the rank again, field 4 also its fifth into the
 * word at +0xe0 first */
void ShellPilot::SetField(int index, int value)
{
    m_fields[index] = value;
    if (index == 1) {
        UpdateRank();
    } else if (index == 4) {
        m_blockAc[0xd] = m_fields[4] / 5;   /* +0xe0 */
        UpdateRank();
    }
}

/* FUNCTION: HGSHELL 0x10112146: the score (field 0; a third of it outside the story's kind 2) as a level, 0 under
 * 200 .. 0x1a from 12000 */
int ShellPilot::ScoreLevel() const
{
    static const int limits[0x1a] = {200, 500, 800, 0x44c, 0x578, 0x6a4, 2000, 0x8fc, 0xa8c, 0xc1c, 0xdac, 0xf3c,
                                     0x1130, 0x1324, 0x1518, 0x170c, 0x1900, 7000, 0x1db0, 0x2008, 0x2260, 0x251c,
                                     0x2904, 11000, 0x2cec, 12000};
    int score;
    int level = 0;

    if (m_kind == 2)
        score = m_fields[0];
    else
        score = m_fields[0] / 3;
    while (level < 0x1a && score >= limits[level])
        level++;
    return level;
}

/*
 * FUNCTION: HGSHELL 0x10111ec1: the pilot's skills (0x10112695) as bits: skills 0x11, 0x12, 0, 1, 2, 4, 0xe, 0xf,
 * then 0x13 .. 0x15 at bits 9 .. 11, all moved up 8; then skills 9 .. 0xd at bits 0 .. 4, all moved up 4; then
 * skills 5 .. 8 at bits 0 .. 3. Launch passes them to the gear model that writes USERGEAR.GDF.
 */
uint32_t ShellPilot::SkillBits() const
{
    uint32_t bits = 0;

    if (Skill(0) != 0)
        bits = 4;
    if (Skill(1) != 0)
        bits |= 8;
    if (Skill(2) != 0)
        bits |= 0x10;
    if (Skill(4) != 0)
        bits |= 0x20;
    if (Skill(0xe) != 0)
        bits |= 0x40;
    if (Skill(0xf) != 0)
        bits |= 0x80;
    if (Skill(0x11) != 0)
        bits |= 1;
    if (Skill(0x12) != 0)
        bits |= 2;
    if (Skill(0x13) != 0)
        bits |= 0x200;
    if (Skill(0x14) != 0)
        bits |= 0x400;
    if (Skill(0x15) != 0)
        bits |= 0x800;
    bits <<= 8;
    if (Skill(9) != 0)
        bits |= 1;
    if (Skill(10) != 0)
        bits |= 2;
    if (Skill(0xb) != 0)
        bits |= 4;
    if (Skill(0xc) != 0)
        bits |= 8;
    if (Skill(0xd) != 0)
        bits |= 0x10;
    bits <<= 4;
    if (Skill(5) != 0)
        bits |= 1;
    if (Skill(6) != 0)
        bits |= 2;
    if (Skill(7) != 0)
        bits |= 4;
    if (Skill(8) != 0)
        bits |= 8;
    return bits;
}

/*
 * FUNCTION: HGSHELL 0x1011238e: the score level (ScoreLevel) moved by the last mission's result, the word at +0x94
 * for faction 1, else +0xa4 (kinds 0 and 3: down 2 up to -0xc9, down 1 up to -0x65, up 1 over 100, 2 over 400, 3 over
 * 800; kinds 1 and 2 the same at -0x15, -0xb, 10, 0x28, 0x50; never under 0 nor over 0x1a), then bounded by the
 * unit (field 7): at most 0x11 for units 0, 10 and 0xb; at least 4 for 4, 0xd for 7, 9 and 0x12, 2 for 0xd, 8 for
 * 0xe and 0x11 for 0x11. A kind outside 0 .. 3 compares with unset limits in 1.2; here with kind 0's.
 */
int ShellPilot::CombatPriority(int kind) const
{
    int level = ScoreLevel();
    int down2, down1, up1, up2, up3;
    int result;

    if (kind == 1 || kind == 2) {
        down2 = -0x15;
        down1 = -0xb;
        up1 = 10;
        up2 = 0x28;
        up3 = 0x50;
    } else {
        down2 = -0xc9;
        down1 = -0x65;
        up1 = 100;
        up2 = 400;
        up3 = 800;
    }
    result = m_block8c[Faction() != 1 ? 6 : 2];    /* +0x94 / +0xa4 */
    if (result <= down2) {
        level = level < 2 ? 0 : level - 2;
    } else if (result <= down1) {
        level = level < 1 ? 0 : level - 1;
    } else if (result > up1) {
        if (result > up3)
            level = level < 0x18 ? level + 3 : 0x1a;
        else if (result > up2)
            level = level < 0x19 ? level + 2 : 0x1a;
        else if (level < 0x1a)
            level++;
    }
    switch (m_fields[7]) {
    case 0:
    case 10:
    case 0xb:
        level = level < 0x11 ? level : 0x11;   /* 0x10003a50: the smaller */
        break;
    case 4:
        level = level > 4 ? level : 4;         /* 0x1008f240: the larger */
        break;
    case 7:
    case 9:
    case 0x12:
        level = level > 0xd ? level : 0xd;
        break;
    case 0xd:
        level = level > 2 ? level : 2;
        break;
    case 0xe:
        level = level > 8 ? level : 8;
        break;
    case 0x11:
        level = level > 0x11 ? level : 0x11;
        break;
    }
    return level;
}

/* FUNCTION: HGSHELL 0x10112731: squadmate mate's 0x14-byte record (+0x25c) */
void ShellPilot::MateRecord(int mate, int32_t *out) const
{
    memcpy(out, m_block25c + mate * 0x14, 0x14);
}

/* FUNCTION: HGSHELL 0x10112935 (without the map, see pilot.h): a story pilot (kind 2) takes the story's territory at
 * the mission; a mission outside the table changes nothing (1.2 read past it) */
const float *ShellPilot::Territory(int mission)
{
    if (m_kind == 2 && mission >= 0 && mission < SHELL_TERRITORY_MISSIONS)
        memcpy(m_skills, g_shellTerritory[mission], 0x4c);
    return m_skills;
}

/* FUNCTION: HGSHELL 0x1011275d: medal `index` counted once more; five of medal 2 make one of medal 3, five of
 * medal 8 one of medal 9, four of medal 9 one of medal 10; medal 6 is had once at most */
void ShellPilot::AddMedal(int index)
{
    m_blockAc[index]++;
    switch (index) {
    case 2:
        if (m_blockAc[2] == 5) {
            m_blockAc[2] = 0;
            m_blockAc[3]++;
        }
        break;
    case 6:
        m_blockAc[6] = 1;
        break;
    case 8:
        if (m_blockAc[8] == 5) {
            m_blockAc[8] = 0;
            m_blockAc[9]++;
        }
        /* fall through: 1.2 goes on to medal 9's check */
    case 9:
        if (m_blockAc[9] == 4) {
            m_blockAc[9] = 0;
            m_blockAc[10]++;
        }
        break;
    default:
        break;
    }
}

/* FUNCTION: HGSHELL 0x101129bf: the word at +0x138 + mission * 4 (the last word of +0xe4's block, then +0x13c's);
 * a mission outside 0 .. 0x20 gives 0 (1.2 read on into the strings at +0x1bc) */
int ShellPilot::MissionKills(int mission) const
{
    int32_t value;

    if (mission == 0)
        return m_blockE4[0x15];
    if (mission < 0 || mission > 0x20)
        return 0;
    memcpy(&value, m_block13c + (mission - 1) * 4, 4);
    return value;
}

/* FUNCTION: HGSHELL 0x101129d9 (a mission outside 0 .. 0x20 changes nothing, see MissionKills) */
void ShellPilot::SetMissionKills(int mission, int kills)
{
    int32_t value = kills;

    if (mission == 0)
        m_blockE4[0x15] = kills;
    else if (mission > 0 && mission <= 0x20)
        memcpy(m_block13c + (mission - 1) * 4, &value, 4);
}

/* FUNCTION: HGSHELL 0x10112657 */
void ShellPilot::ResetResults()
{
    for (int i = 0; i < 8; i++)
        m_block8c[i] = g_pilotStart8c[i];
}
