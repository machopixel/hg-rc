/*
 * The debriefings (screens_debrief.h), ported from HGSHELL 1.2. Deviations:
 *   - a null chosen pilot (not reachable: the screens are only reached with one) makes the pilot actions do
 *     nothing; 1.2 read through the null pointer;
 *   - indexes 1.2 took from the files unchecked are bounded: the objectives count (0x400 entries), the squadmate
 *     numbers of hgprm.cfg (+0x33e / +0x33f: a number outside 0 .. 19 names nobody), the war figures' territory index
 *     (the pilot's field 14; outside the 19 fractions nothing changes), the rank and level names, the mission tables;
 *   - the tour's war record byte 0 bit 3 (left unset on 1.2's stack) is 0.
 */
#include <cstdlib>
#include <cstring>

#include "controls.h"
#include "display.h"
#include "gear.h"
#include "hgapp.h"
#include "items.h"
#include "missions.h"
#include "pilot.h"
#include "screens_briefing.h"
#include "screens_debrief.h"
#include "screens_squad.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "text.h"
#include "texts.h"

/* 0x10254f90, 0x102549f0: "\n" and "." (made at start) */
static const HgString g_textNewLine('\n');
static const HgString g_textDot('.');

/* 0x10256258 + i * 0x10: the 14 medals' names (texts.h); 1.2's last one is never given a text */
static const HgString g_textNoMedal;
static const HgString *const g_medalNames[14] = {
    &g_textAirborneDivisionBadge, &g_textProphetSBlessing, &g_textEbonStoneGrave, &g_textEbonGraveCoffin,
    &g_textNorthernStar, &g_textOrderOfTheGriffin, &g_textBlackArmband, &g_textRubyTear,
    &g_textOrderOfCharonBlack, &g_textOrderOfCharonWhite, &g_textOrderOfCharonRed, &g_textCrimsonSun,
    &g_textLegionDHonneur, &g_textNoMedal,
};

/* 0x10255f58 + i * 0x10: the same with their article */
static const HgString *const g_medalNamesA[14] = {
    &g_textAnAirborneDivisionBadge, &g_textTheProphetSBlessing, &g_textAnEbonStoneGrave, &g_textAnEbonGraveCoffin,
    &g_textTheNorthernStar, &g_textTheOrderOfTheGriffin, &g_textTheBlackArmband, &g_textARubyTear,
    &g_textTheOrderOfCharonBlack, &g_textTheOrderOfCharonWhite, &g_textTheOrderOfCharonRed, &g_textTheCrimsonSun,
    &g_textTheLegionDHonneur, &g_textAServiceRibbon,
};

/* 0x102564b8 + i * 0x10: the gear's 22 AI skills */
static const HgString *const g_skillNames[0x16] = {
    &g_textSpeedIncrease1, &g_textSpeedIncrease2, &g_textSpeedIncrease3, &g_textControlIncrease, &g_textSkater,
    &g_textAutoTarget, &g_textMissileWarning, &g_textAutoTargetMissile, &g_textLandMineDetection,
    &g_textFasterReload, &g_textRecoilControl1, &g_textRecoilControl2, &g_textRecoilControl3,
    &g_textPrecisionFiring, &g_textCleverSensors, &g_textCleverECM, &g_textSmartRadar, &g_textArmorBonus1,
    &g_textArmorBonus2, &g_textDamageControl, &g_textSecondarySensors, &g_textPose,
};

/* 0x101acda0: the combat priority levels' names (5 bytes each) */
static const char g_levelNames[0x1b][5] = {
    "C9", "C8", "C7", "C6", "C5", "C4", "C3", "C2", "C1", "B9", "B8", "B7", "B6", "B5",
    "B4", "B3", "B2", "B1", "A9", "A8", "A7", "A6", "A5", "A4", "A3", "A2", "A1",
};

/* 0x101aec98: the tour's war figures by mission (rows 0 .. 15) and, from row 13 (0x101aed68), by bit of the
 * record's two masks (rows 0 .. 27): four words each */
static const int32_t g_warFigures[41][4] = {
    {2, 1, 0, 7}, {0, 0, 0, 5}, {4, 0, 0, 3}, {3, 3, 2, 8}, {3, 4, 3, 5}, {1, 10, 5, 2}, {7, 2, 2, 9},
    {10, 0, 0, 2}, {5, 0, 0, 8}, {0, 0, 0, 10}, {0, 0, 2, 10}, {0, 4, 2, 5}, {0, 6, 4, 8}, {5, 1, 1, 3},
    {5, 1, 1, 3}, {1, 1, 2, 1}, {1, 1, 2, 1}, {3, 5, 5, 1}, {3, 5, 5, 1}, {0, 8, 3, 1}, {3, 3, 1, 5},
    {3, 3, 1, 5}, {3, 3, 1, 5}, {0, 3, 5, 5}, {0, 0, 0, 12}, {0, 0, 0, 5}, {1, 10, 5, 5}, {1, 10, 5, 5},
    {5, 5, 8, 8}, {5, 5, 8, 8}, {3, 2, 2, 8}, {1, 1, 0, 10}, {5, 0, 0, 1}, {8, 0, 0, 1}, {1, 1, 0, 1},
    {0, 2, 3, 0}, {0, 5, 1, 2}, {0, 5, 1, 2}, {0, 4, 0, 1}, {0, 5, 1, 1}, {1, 5, 2, 2},
};

/* the records' little-endian words (HGCAR.CFG's counters are 16-bit, most at odd offsets) */
static int Word16(const uint8_t *p, int offset)
{
    return p[offset] | p[offset + 1] << 8;
}

static int32_t Word32(const uint8_t *p, int offset)
{
    int32_t value;

    memcpy(&value, p + offset, 4);
    return value;
}

/* 0x1018c099 / 0x1018c0e5: an English text through the text table */
static HgString Translated(const char *english)
{
    return HgString(Text_Lookup(g_shellText, english), g_shellLanguage);
}

/* the kills of the player's 7 counted vehicle classes (HGCAR.CFG +0x48 .. +0x5a) */
static int VehicleKills(const uint8_t *career)
{
    return Word16(career, 0x48) + Word16(career, 0x4a) + Word16(career, 0x4c) + Word16(career, 0x4e) +
           Word16(career, 0x50) + Word16(career, 0x56) + Word16(career, 0x5a);
}

/* ---------------------------------------------------------------- the objectives list */

/* an entry of the list (0x10 bytes): the objective's number, its text, its points and its state */
struct ShellObjective {
    int index;          // +0x00
    HgString *text;     // +0x04
    int points;         // +0x08
    int state;          // +0x0c: 0 in progress, 1 incomplete, 2 complete
};

/* 0x10002f40 */
static void Offset(ShellRect *rect, int dx, int dy)
{
    rect->left += dx;
    rect->right += dx;
    rect->top += dy;
    rect->bottom += dy;
}

static int Min(int a, int b) { return a < b ? a : b; }   // 0x10003a50

/* FUNCTION: HGSHELL 0x100b9a09 */
ShellObjectiveList::ShellObjectiveList(ShellDisplay *display, int background, int backgroundHover,
                                       const ShellRect *rect, const ShellRect *inner, int font, uint8_t color,
                                       const ShellRect *column0, const ShellRect *column1, const ShellRect *column2)
{
    ShellRect none = {0, 0, 0, 0};

    m_font = font;
    Setup(display, background, backgroundHover, -1, -1, -1, -1, -1, -1, -1, -1, -1, rect, inner, &none, &none, &none,
          0);
    m_columnCount = 3;
    m_columns = new ShellRect[m_columnCount];
    m_columns[0] = *column0;
    m_columns[1] = *column1;
    m_columns[2] = *column2;
    m_complete = 1;
    m_paidKills = 0;
    m_showPoints = 1;
    m_missionTotal = m_careerTotal = m_kills = m_deaths = m_missionBonus = 0;
    for (int i = 0; i < m_columnCount; i++)
        Offset(&m_columns[i], m_rect.left, m_rect.top);
    m_color = color;
    m_lineHeight = display->FontHeight(m_font);
}

/* FUNCTION: HGSHELL 0x100b9bef */
ShellObjectiveList::~ShellObjectiveList()
{
    Clear();
    delete[] m_columns;
}

/* FUNCTION: HGSHELL 0x100b9c5a */
void ShellObjectiveList::Enter()
{
    ShellItem::Enter();
    m_missionTotal = 0;
    m_careerTotal = 0;
    m_kills = 0;
    m_deaths = 0;
    m_missionBonus = 0;
}

/* FUNCTION: HGSHELL 0x100b9f8f */
int ShellObjectiveList::Event(ShellEvent *)
{
    return 0;
}

/* FUNCTION: HGSHELL 0x100b9f9e */
int ShellObjectiveList::HitTest(int, int)
{
    return 0;
}

/* FUNCTION: HGSHELL 0x100b9d07 */
void ShellObjectiveList::Move(int dx, int dy)
{
    for (int i = 0; i < m_columnCount; i++)
        Offset(&m_columns[i], dx, dy);
    ShellListBox::Move(dx, dy);
}

/* FUNCTION: HGSHELL 0x100b9f0c: the entries and their texts freed */
void ShellObjectiveList::Clear()
{
    if (m_list.First() == 0)
        return;
    do {
        ShellObjective *entry = static_cast<ShellObjective *>(m_list.Swap(nullptr));

        delete entry->text;
        delete entry;
    } while (m_list.Next() != 0);
    m_list.Clear();
}

/* FUNCTION: HGSHELL 0x100b9d6a: the text's height wrapped in the middle column */
int ShellObjectiveList::EntryHeight(void *entry, int)
{
    ShellObjective *objective = static_cast<ShellObjective *>(entry);

    return m_display->TextHeight(m_font, objective->text, m_columns[1].right - m_columns[1].left);
}

/* FUNCTION: HGSHELL 0x100b9db4: a dash, the text, the points right-aligned, each in its column at the line's rows */
void ShellObjectiveList::DrawEntry(void *entry, const ShellRect *rect, int)
{
    ShellObjective *objective = static_cast<ShellObjective *>(entry);
    static const HgString dash("-", 0);    /* 0x10251850, made at start */
    ShellRect cell;

    cell = {m_columns[0].left, rect->top, m_columns[0].right, rect->bottom};    /* 0x10003a20 */
    m_display->DrawTextInRect(&dash, &cell, m_font);
    cell = {m_columns[1].left, rect->top, m_columns[1].right, rect->bottom};
    m_display->DrawTextInRect(objective->text, &cell, m_font);
    cell = {m_columns[2].left, rect->top, m_columns[2].right, rect->bottom};
    {
        HgString points = HgString::Number(objective->points);

        m_display->DrawTextRight(&points, &cell, m_font);
    }
}

/* FUNCTION: HGSHELL 0x100b9cbb */
void ShellObjectiveList::AddObjective(int index, HgString *text, int state)
{
    ShellObjective *entry = new ShellObjective;

    entry->index = index;
    entry->text = text;
    entry->points = 0;
    entry->state = state;
    Append(entry);
}

/*
 * FUNCTION: HGSHELL 0x100b9fad
 * The background, then the entries of each state (in progress, complete, incomplete) under a heading, each group
 * followed by half a line; the heading takes the height of the group's first entry. A complete objective is worth
 * 100 when the list counts them complete and shows its points, the others 0. Then, when there are entries, the
 * bonus lines: mission bonus, kill bonus (the kills not paid before, 50 each), death penalty (50 each), mission
 * total and career total, their labels across the first two columns and their numbers in the third (0 while the
 * points are not shown, the career total always).
 */
void ShellObjectiveList::Draw()
{
    static const int states[3] = {0, 2, 1};
    static const char *const headings[3] = {"In Progress", "Complete", "Incomplete"};   /* 0x10224bb0 .. */
    ShellRect rect;
    ShellRect number = {0, 0, 0, 0};
    int bottom;

    m_display->SetTextColor(m_color);
    m_display->DrawResource(m_part == 0 ? m_background : m_backgroundHover, &m_rect);
    rect.left = m_inner.left;
    rect.right = m_inner.right;
    rect.top = m_inner.top;
    rect.bottom = 0;
    m_missionTotal = 0;
    if (m_list.First() != 0) {
        for (int group = 0; group < 3; group++) {
            int first = 1;

            if (group > 0)
                m_list.First();
            do {
                ShellObjective *entry = static_cast<ShellObjective *>(m_list.Get());

                if (entry->state != states[group])
                    continue;
                if (first != 0) {
                    HgString heading(headings[group], g_shellLanguage);

                    bottom = Min(rect.top + EntryHeight(entry, 0), m_inner.bottom + 1);
                    rect.bottom = bottom;
                    m_display->DrawTextInRect(&heading, &rect, m_font);
                    rect.top = bottom;
                    first = 0;
                }
                bottom = Min(rect.top + EntryHeight(entry, 0), m_inner.bottom + 1);
                rect.bottom = bottom;
                if (group == 1 && m_complete != 0 && m_showPoints != 0)
                    entry->points = 100;
                else
                    entry->points = 0;
                m_missionTotal += entry->points;
                DrawEntry(entry, &rect, 0);
                rect.top = bottom;
            } while (m_list.Next() != 0);
            if (first == 0)
                rect.top += m_lineHeight / 2;
        }
    }
    if (m_list.Count() > 0) {
        struct Line {
            const char *label;
            int value;
        };
        const Line lines[5] = {
            {"Mission Bonus", m_showPoints != 0 ? m_missionBonus : 0},
            {"Kill Bonus", m_showPoints != 0 ? (m_kills - m_paidKills) * 0x32 : 0},
            {"Death Penalty", m_showPoints != 0 ? m_deaths * -0x32 : 0},
            {"Mission Total", 0},
            {"Career Total", m_careerTotal},
        };

        number.left = m_columns[2].left;
        number.right = m_columns[2].right;
        rect.left = m_columns[0].left;
        rect.right = m_columns[1].right;
        for (int i = 0; i < 5; i++) {
            HgString label(lines[i].label, g_shellLanguage);
            int value = lines[i].value;

            if (i > 0) {
                number.top += m_lineHeight;
                number.bottom += m_lineHeight;
                rect.top = number.top;
                rect.bottom = number.bottom;
            } else {
                number.top = rect.top;
                number.bottom = rect.top + m_lineHeight;
                rect.bottom = number.bottom;
            }
            if (i == 3)
                value = m_showPoints != 0 ? m_missionTotal : 0;
            m_display->DrawTextInRect(&label, &rect, m_font);
            {
                HgString text = HgString::Number(value);

                m_display->DrawTextRight(&text, &number, m_font);
            }
            if (i == 0)
                m_missionTotal += m_missionBonus;
            else if (i == 1)
                m_missionTotal += (m_kills - m_paidKills) * 0x32;
            else if (i == 2)
                m_missionTotal += m_deaths * -0x32;
        }
        m_display->ResetTextColor();
    }
}

/* ---------------------------------------------------------------- actions */

/* FUNCTION: HGSHELL 0x100eba05 */
PilotModeValueAction::PilotModeValueAction(HGApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x100eba54 (a null chosen pilot: nothing, see the top) */
void PilotModeValueAction::Run()
{
    if (m_enabled != 0 && m_app->Pilot() != nullptr)
        m_app->SetValue(m_index, m_app->Pilot()->Mode());
}

/* FUNCTION: HGSHELL 0x100df883 */
DebriefAction::DebriefAction(HGApp *app, int stringIndex, ShellObjectiveList *list, int valueIndex)
    : m_app(app), m_stringIndex(stringIndex), m_list(list), m_valueIndex(valueIndex)
{
}

/*
 * FUNCTION: HGSHELL 0x1010f690: the tour's war figures (the pilot's 8 results and its territory's 19 fractions,
 * one array in 1.2's frame) moved by the mission's record: byte 0 its flags (bit 1 the pilot's side held its
 * ground, bit 2 the mission went the pilot's side's way, bits 4 .. 7 the mission), byte 1 the territory fraction
 * moved, +2 / +6 two masks of bits (0 here), byte 10 the unit's bit, bytes 11 .. 15 and 16 .. 20 the losses of each
 * side (HGCAR.CFG's killed-by counters).
 */
static void WarFigures(uint8_t *record, int32_t *results, float *territory)
{
    uint32_t mask1;
    uint32_t mask2;
    int mission = record[0] >> 4;
    int lossesA;
    int lossesB;
    int i;

    memcpy(&mask1, record + 2, 4);
    memcpy(&mask2, record + 6, 4);
    if ((record[0] & 1) != 0) {
        record[0xf] = 0;
        record[0x14] = 0;
    }
    lossesA = record[0xb] + record[0xc] + record[0xd];
    lossesB = record[0x10] + record[0x11] + record[0x12];
    results[0] += lossesB;
    results[0] += record[0x13] * 2;
    results[0] += record[0x14] * 3;
    results[1] -= record[0xb];
    results[3] -= lossesA;
    results[3] += record[0xe] * -4;
    results[3] += record[0xf] * -6;
    results[4] += lossesA;
    results[4] += record[0xe] * 2;
    results[4] += record[0xf] * 3;
    results[5] -= record[0x10];
    results[7] -= lossesB;
    results[7] += record[0x13] * -4;
    results[7] += record[0x14] * -6;
    if (((record[0] >> 1) & 1) == 0) {
        if (((record[0] >> 2) & 1) != 0) {
            results[0] += g_warFigures[mission][3];
            results[3] += g_warFigures[mission][2];
            results[2] += g_warFigures[mission][1];
            results[7] += 5;
            results[3] += 10;
            if (mission == 0xb && (record[10] & 1) != 0)
                results[0] += 10;
        } else if (((record[0] >> 3) & 1) != 0) {
            results[4] += g_warFigures[mission][3];
            results[5] += g_warFigures[mission][0];
            results[7] += g_warFigures[mission][2];
            results[6] += g_warFigures[mission][1];
            results[7] += 10;
            results[3] += 5;
            if (mission == 7 && (record[10] & 4) != 0)
                results[5] += 1;
            else if (mission == 8 && (record[10] & 8) != 0)
                results[4] += 10;
        }
        for (i = 0; i < 0x1c; i++) {
            const int32_t *row = g_warFigures[13 + i];
            uint32_t bit = 1u << ((i - 1) & 0x1f);

            if ((mask2 & bit) != 0) {
                results[4] += row[3];
                results[5] += row[0];
                results[6] += row[1];
                results[7] += row[2];
                results[0] -= row[3];
                results[1] -= row[0];
                results[2] -= row[1];
                results[3] -= row[2];
            } else if ((mask1 & bit) != 0) {
                results[0] -= row[3];
                results[1] -= row[0];
                results[2] -= row[1];
                results[3] -= row[2];
            }
        }
    } else {
        if (((record[0] >> 2) & 1) != 0) {
            results[0] += g_warFigures[mission][3];
            results[1] += g_warFigures[mission][0];
            results[3] += g_warFigures[mission][2];
            results[2] += g_warFigures[mission][1];
            results[3] += 10;
            results[7] += 5;
            if (mission == 5 && (record[10] & 2) != 0)
                results[2] += 10;
        } else if (((record[0] >> 3) & 1) != 0) {
            results[4] += g_warFigures[mission][3];
            results[7] += g_warFigures[mission][2];
            results[6] += g_warFigures[mission][1];
            results[7] += 10;
            results[3] += 5;
        }
        for (i = 0; i < 0x1c; i++) {
            const int32_t *row = g_warFigures[13 + i];
            uint32_t bit = 1u << ((i - 1) & 0x1f);

            if ((mask2 & bit) != 0) {
                results[0] += row[3];
                results[1] += row[0];
                results[2] += row[1];
                results[3] += row[2];
                results[4] -= row[3];
                results[5] -= row[0];
                results[6] -= row[1];
                results[7] -= row[2];
            } else if ((mask1 & bit) != 0) {
                results[4] -= row[3];
                results[5] -= row[0];
                results[6] -= row[1];
                results[7] -= row[2];
            }
        }
    }
    /* the territory fraction of byte 1 (1.2: the array's word 8 + byte 1, unchecked; see the top) */
    if (record[1] < 0x13) {
        float *fraction = &territory[record[1]];

        if ((record[0] & 1) == 0) {
            if (((record[0] >> 2) & 1) != 0)
                *fraction = *fraction + 0.01f;
            else if (((record[0] >> 3) & 1) != 0)
                *fraction = *fraction - 0.01f;
        } else if (((record[0] >> 2) & 1) != 0) {
            *fraction = *fraction + 0.001f;
        } else if (((record[0] >> 3) & 1) != 0) {
            *fraction = *fraction - 0.001f;
        }
    }
}

/* the name of the squadmate numbered `mate` (hgprm.cfg +0x33e / +0x33f): North's 0 .. 9, then (from 10, which 1.2
 * read from South's table at the number itself, past its ten) nobody */
static HgString MateName(int mate)
{
    if (mate >= 0 && mate < 10)
        return g_shellMatesNorth[mate];
    return HgString();
}

/* a combat priority level's name (0x101acda0), empty outside the 27 */
static HgString LevelName(int level)
{
    if (level < 0 || level >= 0x1b)
        return HgString();
    return HgString(g_levelNames[level], g_shellLanguage);
}

/*
 * FUNCTION: HGSHELL 0x100df8e4
 * The chosen pilot after the mission, from hgmsn.cfg (outcome +0x10: 2 won; the objectives) and HGCAR.CFG (the
 * match statistics):
 *   - the list's paid kills cleared; field 11 (the mission flown) = field 12 (the mission chosen); a story mission
 *     won is new progress when it is the pilot's field 10 (the last mission open), which then moves on (up to 0x20)
 *     and field 12 with it; the list counts complete objectives only then (outside the story always);
 *   - a mission with cheats (HGCAR.CFG +0x218), or mission 0xd outside the story, changes nothing: no points shown;
 *   - in tour, the war figures (WarFigures) moved and kept in the pilot;
 *   - won: the string (the messages) from the string kept; outside the story missions 6, 8 and 7 give 200, 150
 *     and 50 points; then (in the story only for new progress) fields 4, 5, 16, 17 and 3 one more, 100 points,
 *     field 25 the kills (6 bits a mission), outside the story fields 21 / 22, 24, 20 or 23 by mission; field 18
 *     counts the missions without damage (HGCAR.CFG +0x138), field 19 those with a gear rating over 5; medals
 *     (side 1: medal 2 per kill, medal 0 for missions 6 and 8; side 0: medal 8 per kill, medal 6 once in unit
 *     0x12) and the gear's new AI skills, each with its message;
 *   - lost: field 16 one more when it is the mission, fields 17, 5, 18, 19 and 23 cleared, outside the story
 *     field 3 one more and fields 21 / 22, 24 or 20 by mission cleared; field 25 moved on with no kills;
 *   - the objectives done counted (category 1 and 2: 100 points each) outside the story or for new progress;
 *     the kill points: in the story the kills over the mission's best (50 each, the best raised, field 6 counts
 *     them), else every kill (50 each) less 50 per death; all points added to the score (field 0);
 *   - outside multiplayer the squadmates killed (HGCAR.CFG +0x142 / +0x144) named; the combat priority level's
 *     change, the supplies' change (CombatPriority against ScoreLevel) and a promotion (field 2) told;
 *   - outside the story field 6 the kills; CHARINFO.HG1 written (HGApp::WritePilots, under the pilot-file rule),
 *     the messages into the string; the mission's points (objectives' bonus and base) into the value.
 */
void DebriefAction::Run()
{
    ShellPilot *pilot;
    const uint8_t *missions;
    const uint8_t *career;
    uint8_t params[CFG_PARAMS_SIZE];
    HgString medalList;
    HgString messages;
    HgString skillList;
    int faction;
    int mode;
    int32_t outcome;
    int count;
    int missionPoints = 0;      /* -0x156d8 */
    int basePoints = 0;         /* -0x15128 */
    int objectivesA = 0;        /* -0x156dc */
    int objectivesB = 0;        /* -0x156a8 */
    int objectivesDone = 0;     /* -0x15044 */
    int killPoints = 0;         /* -0x10 */
    int deathPoints = 0;        /* -0x156c0 */
    int progress = 0;           /* -0x156bc */
    int oldOpen;
    int mission;
    int oldRank;
    int oldMedals[0xe];
    int oldLevel;
    int kills;
    int i;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)       /* see the top */
        return;
    faction = pilot->Faction();
    mode = pilot->Mode();
    missions = m_app->Missions();
    career = m_app->Career();
    m_app->GetParams(params);
    outcome = Word32(missions, 0x10);
    count = Word32(missions, 4);
    if (count > 0x400)          /* see the top */
        count = 0x400;
    m_list->SetPaidKills(0);
    oldOpen = pilot->Field(10);
    pilot->SetField(0xb, pilot->Field(0xc));
    mission = pilot->Field(0xb);
    oldRank = pilot->Field(2);
    for (i = 0; i < 0xe; i++)
        oldMedals[i] = pilot->Medals(i);
    oldLevel = pilot->ScoreLevel();
    (void)pilot->CombatPriority(0);    /* 1.2 kept it (-0x18) and did not use it */
    kills = VehicleKills(career);
    if (mode == 0 && outcome == 2) {
        progress = oldOpen == mission;
        m_list->SetComplete(progress);
        if (oldOpen == mission && oldOpen < 0x20)
            pilot->AddField(10, 1);
        if (pilot->Field(0xc) < pilot->Field(10))
            pilot->AddField(0xc, 1);
    } else {
        m_list->SetComplete(1);
    }
    if (Word32(career, 0x218) != 0 || (mode != 0 && mission == 0xd)) {
        m_list->SetShowPoints(0);
        m_app->SetValue(m_valueIndex, missionPoints + basePoints);
        return;
    }
    {
        int32_t results[8];
        float territory[0x13];

        for (i = 0; i < 8; i++)
            results[i] = pilot->Result(i);
        memcpy(territory, pilot->Territory(mission), 0x4c);
        if (mode == 1) {
            uint8_t record[0x15];
            int side = pilot->Field(0xf);
            int unit;

            memset(record, 0, sizeof(record));
            if ((faction == 1 && side != 0) || (faction == 0 && side == 0))
                record[0] |= 2;
            if ((faction == 1 && outcome == 2) || (faction == 0 && outcome != 2))
                record[0] |= 4;
            record[0] = (uint8_t)((record[0] & 0xf) | (mission & 0xf) << 4);
            record[0xb] = career[0x126];
            record[0xc] = (uint8_t)(Word16(career, 0x12a) + Word16(career, 0x128));
            record[0xd] = career[0x12c];
            record[0xe] = career[0x12e];
            record[0xf] = career[0x130];
            record[0x10] = career[0x118];
            record[0x11] = (uint8_t)(Word16(career, 0x11c) + Word16(career, 0x11a));
            record[0x12] = career[0x11e];
            record[0x13] = career[0x120];
            record[0x14] = career[0x122];
            record[1] = (uint8_t)pilot->Field(0xe);
            unit = pilot->Field(7);
            record[10] = unit == 0 ? 1 : unit == 5 ? 2 : unit == 0xf ? 4 : unit == 0x12 ? 8 : 0;
            WarFigures(record, results, territory);
            for (i = 0; i < 8; i++)
                pilot->SetResult(i, results[i]);
            pilot->SetTerritory(territory);
        }
    }
    if (outcome == 2) {
        if (m_app->HasString(m_stringIndex))
            messages = *m_app->String(m_stringIndex);
        if (mode != 0) {
            if (mission == 6)
                missionPoints += 200;
            else if (mission == 8)
                missionPoints += 0x96;
            else if (mission == 7)
                missionPoints += 0x32;
        }
        if (mode != 0 || progress != 0) {
            ShellGdf *gear;
            int rating;

            pilot->AddField(4, 1);
            pilot->AddField(5, 1);
            basePoints += 100;
            pilot->AddField(0x10, 1);
            pilot->AddField(0x11, 1);
            pilot->AddField(3, 1);
            pilot->SetField(0x19, pilot->Field(0x19) << 6 | (kills & 0x3f));
            if (mode != 0) {
                switch (mission) {
                case 0:
                    pilot->AddField(0x15, 1);
                    pilot->AddField(0x16, kills);
                    break;
                case 5:
                    pilot->AddField(0x18, 1);
                    break;
                case 7:
                    pilot->AddField(0x14, 1);
                    break;
                case 0xc:
                    pilot->SetField(0x17, kills);
                    break;
                }
            }
            if (Word16(career, 0x138) > 0)
                pilot->AddField(0x12, 1);
            else
                pilot->SetField(0x12, 0);
            {
                char *name = new char[(size_t)pilot->Name2()->Bytes() + 1];

                pilot->Name2()->ToBytes(name);   /* 1.2: into 20 bytes */
                gear = Gdf_Load(name);
                delete[] name;
            }
            if (gear != nullptr) {
                rating = 0;
                for (i = 0; i < gear->PartCount(); i++) {
                    int type = gear->PartType(i);

                    switch (Gdf_PartClass(type)) {
                    case 0:
                        rating += Gdf_BodyRating(type, gear->PartWord(i), gear->PartAmount(i));
                        break;
                    case 1:
                        rating += Gdf_EngineRating(gear->PartWord(i));
                        break;
                    case 4:
                        rating += Gdf_SystemRating(type, gear->PartWord(i));
                        break;
                    }
                }
                if (rating > 5)
                    pilot->AddField(0x13, 1);
                else
                    pilot->SetField(0x13, 0);
                Gdf_Free(gear);
            } else {
                pilot->SetField(0x13, 0);
            }
            {
                int awarded = 0;
                int last = 0;

                if (faction == 1) {
                    for (i = 0; i < kills; i++)
                        pilot->AddMedal(2);
                    if (mission == 6 || mission == 8)
                        pilot->AddMedal(0);
                } else {
                    for (i = 0; i < kills; i++)
                        pilot->AddMedal(8);
                    if (pilot->Field(7) == 0x12 && pilot->Medals(6) == 0)
                        pilot->AddMedal(6);
                }
                for (i = 0; i < 0xe; i++) {
                    if (pilot->Medals(i) > oldMedals[i]) {
                        if (awarded != 0)
                            medalList += g_textNewLine;
                        medalList += *g_medalNames[i];
                        awarded++;
                        last = i;
                    }
                }
                if (awarded == 1) {
                    messages += g_textYouHaveBeenAwarded;
                    messages += *g_medalNamesA[last];
                    messages += g_textDot;
                    messages += g_textNewLine;
                    messages += g_textNewLine;
                } else if (awarded > 1) {
                    messages += g_textYouHaveBeenAwardedTheFollowingMedals;
                    messages += g_textNewLine;
                    messages += medalList;
                    messages += g_textNewLine;
                    messages += g_textNewLine;
                }
            }
            {
                int learned = 0;
                int shots = Word16(career, 0x13);
                int hits = Word16(career, 0x15);
                int taken = Word16(career, 0x1b);
                int fights = Word16(career, 0x112);
                auto learn = [&](int skill) {
                    pilot->SetSkill(skill);
                    skillList += *g_skillNames[skill];
                    skillList += g_textNewLine;
                    learned++;
                };

                if (pilot->Skill(2) == 0 && pilot->Skill(1) != 0 && taken == 0)
                    learn(2);
                else if (pilot->Skill(1) == 0 && pilot->Skill(0) != 0 && fights > 0 &&
                         (double)(taken / fights) < 0.1)
                    learn(1);
                else if (pilot->Skill(0) == 0 && fights > 0 && (double)(taken / fights) < 0.25)
                    learn(0);
                if (pilot->Skill(3) == 0 && objectivesDone > 1 && rand() % 100 < 5)    /* counted below: never */
                    learn(3);
                if (pilot->Skill(4) == 0 && Word16(career, 0x110) >= 10 && rand() % 100 < 0x14)
                    learn(4);
                if (pilot->Skill(5) == 0 && rand() % 100 < 5)
                    learn(5);
                if (pilot->Skill(6) == 0 && Word16(career, 0x10e) > 1)
                    learn(6);
                if (pilot->Skill(7) == 0 && Word16(career, 0x10c) > 0)
                    learn(7);
                /* skills 8 and 9: never (1.2's conditions are 0) */
                if (pilot->Skill(0xc) == 0 && pilot->Skill(0xb) != 0 && shots > 0 && (double)(hits / shots) > 0.5) {
                    pilot->SetSkill(0xc);
                    skillList += g_textNewLine;     /* 1.2: the line end first for this one */
                    skillList += *g_skillNames[0xc];
                    learned++;
                } else if (pilot->Skill(0xb) == 0 && pilot->Skill(0xa) != 0 && shots > 0 &&
                           (double)(hits / shots) > 0.75) {
                    learn(0xb);
                } else if (pilot->Skill(0xa) == 0 && shots > 0 && (double)(hits / shots) > 0.5) {
                    learn(0xa);
                }
                /* skill 0xd: never */
                if (pilot->Skill(0xe) == 0 && Word32(career, 0x132) != 0 && rand() % 100 < 0x14)
                    learn(0xe);
                if (pilot->Skill(0xf) == 0 && pilot->Field(0x13) >= 3)
                    learn(0xf);
                /* skill 0x10: never */
                if (pilot->Skill(0x12) == 0 && pilot->Skill(0x11) != 0 && Word16(career, 0x138) > 0)
                    learn(0x12);
                else if (pilot->Skill(0x11) == 0 && Word16(career, 0x136) > 0x14)
                    learn(0x11);
                if (pilot->Skill(0x13) == 0 && pilot->Field(0x12) >= 3)
                    learn(0x13);
                if (pilot->Skill(0x14) == 0 && Word32(career, 0x13a) != 0 && kills > 4)
                    learn(0x14);
                /* skill 0x15: never (1.2 read field 17 in the story, field 5 else, for it) */
                if (learned == 1)
                    messages += g_textYourGearHasDevelopedANewAISkill + skillList + g_textNewLine;
                else if (learned > 1)
                    messages += g_textYourGearHasDevelopedNewAISkills + g_textNewLine + skillList + g_textNewLine;
            }
        }
    } else if (outcome == 0 || outcome == 1 || outcome == 3 || outcome == 4) {
        if (pilot->Field(0x10) == mission)
            pilot->AddField(0x10, 1);
        pilot->SetField(0x11, 0);
        pilot->SetField(5, 0);
        pilot->SetField(0x12, 0);
        pilot->SetField(0x13, 0);
        pilot->SetField(0x17, 0);
        if (mode != 0)
            pilot->AddField(3, 1);
        pilot->SetField(0x19, pilot->Field(0x19) << 6);
        if (mode != 0) {
            switch (mission) {
            case 0:
                pilot->SetField(0x15, 0);
                pilot->SetField(0x16, 0);
                break;
            case 5:
                pilot->SetField(0x18, 0);
                break;
            case 7:
                pilot->SetField(0x14, 0);
                break;
            }
        }
    }
    if (mode != 0 || (progress != 0 && outcome == 2)) {
        const uint8_t *entry = missions + 0x14;

        for (i = 0; i < count; i++, entry += 0x54) {
            if (Word32(entry, 0) == 0)
                continue;
            objectivesDone++;
            if (Word32(entry, 4) == 1)
                objectivesA += 100;
            else if (Word32(entry, 4) == 2)
                objectivesB += 100;
        }
    }
    if (mode != 0 || outcome == 2) {
        if (mode == 0) {
            int best = pilot->MissionKills(mission);

            if (kills > best) {
                m_list->SetPaidKills(best);
                killPoints = (kills - best) * 0x32;
                pilot->AddField(6, kills - best);
                pilot->SetMissionKills(mission, kills);
            } else {
                m_list->SetPaidKills(kills);
            }
            deathPoints = 0;
        } else {
            killPoints = kills * 0x32;
            deathPoints = Word16(career, 0x1e) * -0x32;
        }
    }
    pilot->AddField(0, basePoints + killPoints + deathPoints + missionPoints + objectivesA + objectivesB);
    {
        int newLevel = pilot->ScoreLevel();
        int newPriority = pilot->CombatPriority(0);
        int newRank = pilot->Field(2);
        int told;

        if (mode != 2) {
            static const int deaths[2] = {0x142, 0x144};
            static const int numbers[2] = {0x33e, 0x33f};

            told = 0;
            for (i = 0; i < 2; i++) {
                if (Word16(career, deaths[i]) > 0) {
                    int mate = (int8_t)params[numbers[i]];

                    messages += MateName(mate) + Translated(" was killed in battle.") + g_textNewLine;
                    told = 1;
                }
            }
            if (told != 0)
                messages += g_textNewLine;
        }
        told = 0;
        if (newLevel > oldLevel) {
            messages += Translated("Your base combat priority has increased to ") + LevelName(newLevel) + g_textDot +
                        g_textNewLine;
            told = 1;
        } else if (newLevel < oldLevel) {
            messages += Translated("Your base combat priority has gone down to ") + LevelName(newLevel) + g_textDot +
                        g_textNewLine;
            told = 1;
        }
        if (newLevel < newPriority) {
            messages += Translated("Due to increased supplies, your combat priority has been temporarily increased "
                                   "to ") +
                        LevelName(newPriority) + g_textDot + g_textNewLine;
            told = 1;
        } else if (newLevel > newPriority) {
            messages += Translated("Due to a lack of supplies, your combat priority has been temporarily lowered to ") +
                        LevelName(newPriority) + g_textDot + g_textNewLine;
            told = 1;
        }
        if (told != 0)
            messages += g_textNewLine;
        if (newRank > oldRank) {
            messages += g_textYouHaveBeenPromotedTo +
                        (newRank >= 0 && newRank < 23 ? g_shellRankNames[newRank] : HgString()) + g_textDot +
                        g_textNewLine + g_textNewLine;
        }
    }
    if (mode != 0)
        pilot->AddField(6, kills);
    m_app->WritePilots();
    m_app->SetString(m_stringIndex, messages);
    m_list->SetShowPoints(1);
    m_app->SetValue(m_valueIndex, missionPoints + basePoints);
}

/* FUNCTION: HGSHELL 0x100e356b */
ObjectivesAction::ObjectivesAction(HGApp *app, ShellObjectiveList *list, int bonusValue, int careerTotal)
    : m_app(app), m_list(list), m_bonusValue(bonusValue), m_careerTotal(careerTotal)
{
}

/*
 * FUNCTION: HGSHELL 0x100e35cc
 * The list emptied, then every objective of hgmsn.cfg with a text and of category 1 or 2 added (complete when done,
 * else incomplete; its text through the text table); the kills (the 7 vehicle classes), the deaths (HGCAR.CFG
 * +0x1e) and the bonus in the value given to the list, and the chosen pilot's score as its career total when asked.
 */
void ObjectivesAction::Run()
{
    const uint8_t *missions;
    const uint8_t *career;
    const uint8_t *entry;
    int count;

    if (m_enabled == 0)
        return;
    missions = m_app->Missions();
    career = m_app->Career();
    m_list->Clear();
    count = Word32(missions, 4);
    if (count > 0x400)      /* see the top */
        count = 0x400;
    entry = missions + 0x14;
    for (int i = 0; i < count; i++, entry += 0x54) {
        int category = Word32(entry, 4);

        if (entry[0x14] == 0 || (category != 1 && category != 2))
            continue;
        {
            char text[0x41];

            memcpy(text, entry + 0x14, 0x40);
            text[0x40] = 0;
            m_list->AddObjective(i, new HgString(Text_Lookup(g_shellText, text), g_shellLanguage),
                                 Word32(entry, 0) != 0 ? 2 : 1);
        }
    }
    m_list->SetKills(VehicleKills(career));
    m_list->SetDeaths(Word16(career, 0x1e));
    m_list->SetMissionBonus(m_app->Value(m_bonusValue));
    if (m_careerTotal != 0 && m_app->Pilot() != nullptr)    /* see the top */
        m_list->SetCareerTotal(m_app->Pilot()->Field(0));
}

/* FUNCTION: HGSHELL 0x100eeb02 */
UnitOffersAction::UnitOffersAction(HGApp *app, int stringIndex) : m_app(app), m_stringIndex(stringIndex) {}

/*
 * FUNCTION: HGSHELL 0x100eeb51
 * For a pilot with field 5 (missions won in a row) over 0: the units of the pilot's faction that offer it a post
 * now (each once: the bits of field 8), by the score level (ScoreLevel) and the pilot's fields 5 and 20 .. 25
 * (the mission counts and kills), added to the string kept: one unit as "You have been offered a post in the ...",
 * more as a list. A story pilot of faction 1 is offered nothing and its field 8 becomes 2.
 */
void UnitOffersAction::Run()
{
    ShellPilot *pilot;
    HgString text;
    HgString units;
    uint32_t offered;
    int level;
    int faction;
    int count = 0;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)       /* see the top */
        return;
    level = pilot->ScoreLevel();
    faction = pilot->Faction();
    if (m_app->HasString(m_stringIndex))
        text = *m_app->String(m_stringIndex);
    if (pilot->Field(5) <= 0)
        return;
    /* 1.2 counts first and so puts a line end before every unit, the first too */
    auto offer = [&](uint32_t bit, const HgString &unit) {
        offered |= bit;
        count++;
        if (count != 0)
            units += g_textNewLine;
        units += unit;
    };
    auto kills5 = [&](int fields) {
        int32_t k = pilot->Field(0x19);
        int sum = 0;

        for (int i = 0; i < fields; i++)
            sum += (k >> (6 * i)) & 0x3f;
        return sum;
    };
    if (faction == 1) {
        if (pilot->Mode() == 0) {
            offered = 2;
        } else {
            offered = (uint32_t)pilot->Field(8);
            if ((offered & 2) == 0)
                offer(2, g_text67thHarvestWind);
            if ((offered & 4) == 0)
                offer(4, g_text11thProphetSWish);
            if ((offered & 8) == 0)
                offer(8, g_text29thNorthernStar);
            if ((offered & 1) == 0 && level < 0x12)
                offer(1, g_text21stBlackJackals);
            if ((offered & 0x10) == 0 && level > 8)
                offer(0x10, g_text81stTemplars);
            if ((offered & 0x20) == 0 && pilot->Field(0x14) > 1)
                offer(0x20, g_text31stGrassrunners);
            if ((offered & 0x40) == 0 && pilot->Field(0x15) > 1 && pilot->Field(0x16) > 2)
                offer(0x40, g_text55thStormRiders);
            if ((offered & 0x80) == 0 && pilot->Field(0x17) > 2)
                offer(0x80, g_text74thNovaRedriders);
            if ((offered & 0x100) == 0 && (pilot->Field(0x15) > 1 || pilot->Field(0x18) > 1))
                offer(0x100, g_text33rdRovingGuns);
            if ((offered & 0x200) == 0 && level > 0xc && kills5(5) > 9)
                offer(0x200, g_text7thCatSPaws);
        }
    } else {
        offered = (uint32_t)pilot->Field(8);
        if ((offered & 0x1000) == 0)
            offer(0x1000, g_text5thTinMen);
        if ((offered & 0x400) == 0 && level < 0x12)
            offer(0x400, g_text17thSandDemons);
        if ((offered & 0x800) == 0 && level < 0x12)
            offer(0x800, g_text21stGreenHell);
        if ((offered & 0x2000) == 0 && level > 1)
            offer(0x2000, g_text12thIgnusLegionaires);
        if ((offered & 0x4000) == 0 && level > 7)
            offer(0x4000, g_text49thSilverVipersMILICIA);
        if ((offered & 0x8000) == 0 && pilot->Field(0x14) > 2)
            offer(0x8000, g_text12thAzureDevilsMILICIA);
        if ((offered & 0x10000) == 0 && pilot->Field(5) > 2 && kills5(3) > 3)
            offer(0x10000, g_text99thSkyhawks);
        if ((offered & 0x20000) == 0 && level > 0x15)
            offer(0x20000, g_text1stPrideOfTheRepublic);
        if ((offered & 0x40000) == 0 && level > 0xc && kills5(5) > 9)
            offer(0x40000, g_text2ndLegionNoireTheDamned);
    }
    if (count == 1)
        text += g_textYouHaveBeenOfferedAPostInThe + units + g_textDot + g_textNewLine + g_textNewLine;
    else if (count > 1)
        text += g_textTheFollowingUnitsAreOfferingYouAPost + g_textNewLine + units + g_textNewLine + g_textNewLine;
    m_app->SetString(m_stringIndex, text);
    pilot->SetField(8, (int)offered);
}

/* FUNCTION: HGSHELL 0x100e2610 */
DebriefTextAction::DebriefTextAction(HGApp *app, const ShellRect *title, const ShellRect *stats,
                                     const ShellRect *text, int stringIndex, int titleFont, int textFont,
                                     uint8_t color, int training)
    : m_app(app), m_title(*title), m_stats(*stats), m_text(*text), m_stringIndex(stringIndex),
      m_titleFont(titleFont), m_textFont(textFont), m_color(color), m_titleItem(nullptr), m_training(training)
{
}

/* FUNCTION: HGSHELL 0x100e26ce (the title's rectangle 0: 1.2 left it unset; it is not read with a title item) */
DebriefTextAction::DebriefTextAction(HGApp *app, ShellTextItem *titleItem, const ShellRect *stats,
                                     const ShellRect *text, int stringIndex, int titleFont, int textFont,
                                     uint8_t color, int training)
    : m_app(app), m_title{0, 0, 0, 0}, m_stats(*stats), m_text(*text), m_stringIndex(stringIndex),
      m_titleFont(titleFont), m_textFont(textFont), m_color(color), m_titleItem(titleItem), m_training(training)
{
}

/* FUNCTION: HGSHELL 0x100e27aa */
void DebriefTextAction::Run()
{
    if (m_enabled != 0)
        Reset();
}

/*
 * FUNCTION: HGSHELL 0x100e27c9
 * By hgmsn.cfg's outcome: won (2), the briefing's win title and text (+0x43e, +0x4be); 0 in multiplayer (outside
 * training) "MISSION IN PROGRESS" and no text; otherwise the loss title and text (+0x8de, +0x95e). The text gets a
 * line end and the string kept (the debriefing's messages). The statistics: vehicle kills, hit rate (HGCAR.CFG +0x15
 * hits per +0x13 shots, in percent, at most 100), hits taken (+0x1b), squad-mate kills (their 14 counters) and
 * squad-mates killed (+0x142, +0x144). The title is drawn centred, the statistics and the text wrapped.
 */
void DebriefTextAction::Reset()
{
    const uint8_t *briefing;
    const uint8_t *missions;
    const uint8_t *career;
    ShellPilot *pilot;
    ShellDisplay *display;
    HgString title;
    HgString text;
    HgString stats;
    int shots;
    int rate;
    int mateKills;

    if (m_armed == 0)
        return;
    briefing = m_app->Briefing();
    missions = m_app->Missions();
    career = m_app->Career();
    pilot = m_app->Pilot();
    switch (Word32(missions, 0x10)) {
    case 2:
        title = HgString(reinterpret_cast<const char *>(briefing + 0x43e), g_shellLanguage);
        text = HgString(reinterpret_cast<const char *>(briefing + 0x4be), g_shellLanguage);
        break;
    case 0:
        if (m_training == 0 && pilot != nullptr && pilot->Mode() == 2) {   /* 1.2 read a null pilot: see the top */
            title = HgString("MISSION IN PROGRESS", g_shellLanguage);
            text = HgString();
            break;
        }
        /* fall through */
    case 1:
    case 3:
    case 4:
        title = HgString(reinterpret_cast<const char *>(briefing + 0x8de), g_shellLanguage);
        text = HgString(reinterpret_cast<const char *>(briefing + 0x95e), g_shellLanguage);
        break;
    default:
        break;
    }
    text += g_textNewLine;
    text += *m_app->String(m_stringIndex);
    shots = Word16(career, 0x13) > 0 ? Word16(career, 0x13) : 1;
    rate = Word16(career, 0x15) * 100 / shots;
    if (rate > 100)
        rate = 100;
    /* 1.2 also read the pilot's side's killed-by counter (+0x116 or +0x124) and did not use it */
    mateKills = Word16(career, 0x8a) + Word16(career, 0xa0) + Word16(career, 0x8c) + Word16(career, 0xa2) +
                Word16(career, 0x8e) + Word16(career, 0xa4) + Word16(career, 0x90) + Word16(career, 0xa6) +
                Word16(career, 0x92) + Word16(career, 0xa8) + Word16(career, 0x98) + Word16(career, 0xae) +
                Word16(career, 0x9c) + Word16(career, 0xb2);
    stats = Translated("Vehicle Kills: ") + HgString::Number(VehicleKills(career)) + g_textNewLine +
            Translated("Hit Rate: ") + HgString::Number(rate) + HgString("%", g_shellLanguage) + g_textNewLine +
            Translated("Hits Taken: ") + HgString::Number(Word16(career, 0x1b)) + g_textNewLine +
            Translated("Squad-mate Kills: ") + HgString::Number(mateKills) + g_textNewLine +
            Translated("Squad-mates Killed: ") + HgString::Number(Word16(career, 0x142) + Word16(career, 0x144));
    display = m_app->Display();
    if (m_titleItem != nullptr) {
        m_titleItem->SetText(title);    /* 0x10014414 */
        m_titleItem->Draw();
    } else {
        display->SetTextColor(m_color);
        display->DrawTextCentered(&title, &m_title, m_titleFont);
    }
    display->SetTextColor(m_color);
    display->DrawTextInRect(&stats, &m_stats, m_titleFont);
    display->DrawTextInRect(&text, &m_text, m_textFont);
    display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x100e232e */
DebriefButtonsAction::DebriefButtonsAction(HGApp *app, ShellButton *lost, ShellButton *next)
    : m_app(app), m_lost(lost), m_next(next)
{
}

/* FUNCTION: HGSHELL 0x100e2386 (a null chosen pilot: nothing, see the top) */
void DebriefButtonsAction::Run()
{
    if (m_enabled == 0 || m_app->Pilot() == nullptr)
        return;
    if (m_app->Pilot()->Mode() == 0 && Word32(m_app->Missions(), 0x10) != 2)
        m_lost->SetVisible(1);
    else
        m_next->SetVisible(1);
}

/* FUNCTION: HGSHELL 0x100df73d */
DeadMatesAction::DeadMatesAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100df783: each squadmate killed (HGCAR.CFG +0x142 / +0x144), numbered in hgprm.cfg +0x33e /
 * +0x33f, gets its record's first word 0 (no longer available); a number outside 0 .. 9 is skipped (1.2 wrote
 * outside the ten records) */
void DeadMatesAction::Run()
{
    const uint8_t *career;
    uint8_t params[CFG_PARAMS_SIZE];
    ShellPilot *pilot;
    int32_t record[5];

    if (m_enabled == 0)
        return;
    career = m_app->Career();
    m_app->GetParams(params);
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    for (int i = 0; i < 2; i++) {
        int mate = (int8_t)params[0x33e + i];

        if (Word16(career, 0x142 + i * 2) == 0 || mate < 0 || mate > 9)
            continue;
        pilot->MateRecord(mate, record);
        record[0] = 0;
        pilot->SetMateRecord(mate, record);
    }
}

/* FUNCTION: HGSHELL 0x100f0739 */
PilotMissionValueAction::PilotMissionValueAction(HGApp *app, int valueIndex, int stringIndex)
    : m_app(app), m_valueIndex(valueIndex), m_stringIndex(stringIndex)
{
}

/* FUNCTION: HGSHELL 0x100f0791 (the scene with language 0, as 1.2; a mission outside the table leaves the string) */
void PilotMissionValueAction::Run()
{
    ShellPilot *pilot;
    int mission;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    mission = pilot->Field(0xc);
    m_app->SetValue(m_valueIndex, mission);
    if (pilot->Mode() == 0 && mission >= 0 && mission < SHELL_MISSION_COUNT)
        m_app->SetString(m_stringIndex, HgString(g_shellMissions[mission].scene, 0));
}

/* FUNCTION: HGSHELL 0x100e7fe4 */
NextMissionAction::NextMissionAction(HGApp *app, int tourScreen, int plainScreen, int pictureScreen)
    : m_app(app), m_tourScreen(tourScreen), m_plainScreen(plainScreen), m_pictureScreen(pictureScreen)
{
}

/* FUNCTION: HGSHELL 0x100e815b (a mission outside the table reads no briefing) */
void NextMissionAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    if (pilot->Mode() == 0) {
        uint8_t *briefing = m_app->Briefing();
        int mission = pilot->Field(0xc);

        if (mission >= 0 && mission < SHELL_MISSION_COUNT)
            Briefing_Read(g_shellMissions[mission].briefing, briefing);
        if (briefing[0xd] == '\0')
            m_app->Goto(m_plainScreen);
        else
            m_app->Goto(m_pictureScreen);
    } else {
        m_app->Goto(m_tourScreen);
    }
}

/* ---------------------------------------------------------------- the screens */

/*
 * FUNCTION: HGSHELL 0x1013ee54: screen 6, the debriefing after a story or tour mission (B06UNDER, sound loop 3):
 * the objectives list, Replay (value 0 = 6, the pilot's mission, Launch: the mission again), and one of two
 * buttons by the result: after a story mission not won, the one back to the pilots (0x14); else the one on (the
 * squadmates killed made unavailable, value 0x1a the pilot's mission and string 2 its scene, values 2 = 5 and 1 = 6,
 * then the story's next briefing screen, 0xe, or the tour's screen 4). Entering it: value 0x29 the pilot's mode;
 * once per shell run (value 7 = 1) the pilot updated (DebriefAction) and the units' offers; the objectives listed;
 * the title, statistics and messages drawn; value 7 = 0, the buttons shown, value 0x19 = -1.
 */
void HGApp::BuildDebriefScreen()
{
    ItemScreen *screen;
    ShellButton *replay;
    ShellButton *lost;
    ShellButton *next;
    ShellObjectiveList *list;
    ShellRect rect;
    ShellRect inner;
    ShellRect column0;
    ShellRect column1;
    ShellRect column2;
    ShellRect title;
    ShellRect stats;
    ShellRect text;

    screen = new ItemScreen(this, 0x150, 3, 4, 8);
    m_screens[6] = screen;

    rect = Shell_PictureRect(0x15d);
    replay = new ShellButton(3, &rect, m_display, 0x15c, 0x15d, 0x15e, 0x15f, 1);
    replay->SetBinding(0, 8, new SetValueAction(this, 0, 6), 0);
    replay->SetBinding(1, 8, new PilotMissionAction(this, 0x1a, 0x17), 0);
    replay->SetBinding(2, 8, new LaunchAction(this), 0);
    screen->SetItem(0, replay);

    rect = Shell_PictureRect(0x165);
    lost = new ShellButton(2, &rect, m_display, 0x164, 0x165, 0x166, 0x167, 1);
    lost->SetVisible(0);
    lost->SetBinding(0, 8, new RandomValueAction(this, 0x15), 0);
    lost->SetBinding(1, 8, new GotoScreenAction(this, 0x14), 0);
    screen->SetItem(1, lost);

    rect = Shell_PictureRect(0x161);
    next = new ShellButton(6, &rect, m_display, 0x160, 0x161, 0x162, 0x163, 1);
    next->SetVisible(0);
    next->SetBinding(0, 8, new RandomValueAction(this, 0x15), 0);
    next->SetBinding(1, 8, new DeadMatesAction(this), 0);
    next->SetBinding(2, 8, new PilotMissionValueAction(this, 0x1a, 2), 0);
    next->SetBinding(3, 8, new SetValueAction(this, 2, 5), 0);
    next->SetBinding(4, 8, new SetValueAction(this, 1, 6), 0);
    next->SetBinding(5, 8, new NextMissionAction(this, 4, 0xe, 0xe), 0);
    screen->SetItem(2, next);

    rect = Shell_PictureRect(0x153);
    inner = Shell_PictureRect(0x154);
    column0 = Shell_PictureRect(0x155);
    column1 = Shell_PictureRect(0x156);
    column2 = Shell_PictureRect(0x157);
    list = new ShellObjectiveList(m_display, 0x153, 0x153, &rect, &inner, 9, 0xfe, &column0, &column1, &column2);
    screen->SetItem(3, list);

    title = Shell_PictureRect(0x151);
    stats = Shell_PictureRect(0x158);
    text = Shell_PictureRect(0x15a);
    screen->SetBinding(0, 0, new PilotModeValueAction(this, 0x29), 0);
    screen->SetBinding(1, 0, new IfValueAction(this, 7, 1, new DebriefAction(this, 4, list, 0x1d)), 0);
    screen->SetBinding(2, 0, new ObjectivesAction(this, list, 0x1d, 1), 0);
    screen->SetBinding(3, 0, new IfValueAction(this, 7, 1, new UnitOffersAction(this, 4)), 0);
    screen->SetBinding(4, 0, new DebriefTextAction(this, &title, &stats, &text, 4, 9, 9, 0xfe, 0), 0);
    screen->SetBinding(5, 0, new SetValueAction(this, 7, 0), 0);
    screen->SetBinding(6, 0, new DebriefButtonsAction(this, lost, next), 0);
    screen->SetBinding(7, 0, new SetValueAction(this, 0x19, -1), 0);
}

/*
 * FUNCTION: HGSHELL 0x10148c3b: screen 0x11, the debriefing after a training mission (B17UNDER, sound loop 3): the
 * objectives list (no career total), Replay (value 0 = 0x11, Launch: the mission again) and a button back to the
 * training screen 0x10. Entering it: the title, statistics and messages drawn (training's), value 0x1d (the bonus)
 * = 0, the objectives listed. The pilot is not changed.
 */
void HGApp::BuildTrainingDebriefScreen()
{
    ItemScreen *screen;
    ShellButton *replay;
    ShellButton *back;
    ShellObjectiveList *list;
    ShellRect rect;
    ShellRect inner;
    ShellRect column0;
    ShellRect column1;
    ShellRect column2;
    ShellRect title;
    ShellRect stats;
    ShellRect text;

    screen = new ItemScreen(this, 0x261, 3, 3, 3);
    m_screens[0x11] = screen;

    rect = Shell_PictureRect(0x265);
    inner = Shell_PictureRect(0x266);
    column0 = Shell_PictureRect(0x267);
    column1 = Shell_PictureRect(0x268);
    column2 = Shell_PictureRect(0x269);
    list = new ShellObjectiveList(m_display, 0x265, 0x265, &rect, &inner, 9, 0xfe, &column0, &column1, &column2);
    screen->SetItem(0, list);

    rect = Shell_PictureRect(0x26b);
    replay = new ShellButton(2, &rect, m_display, 0x26a, 0x26b, 0x26c, 0x26d, 1);
    replay->SetBinding(0, 8, new SetValueAction(this, 0, 0x11), 0);
    replay->SetBinding(1, 8, new LaunchAction(this), 0);
    screen->SetItem(1, replay);

    rect = Shell_PictureRect(0x26f);
    back = new ShellButton(1, &rect, m_display, 0x26e, 0x26f, 0x270, 0x271, 1);
    back->SetBinding(0, 8, new GotoScreenAction(this, 0x10), 0);
    screen->SetItem(2, back);

    title = Shell_PictureRect(0x262);
    stats = Shell_PictureRect(0x263);
    text = Shell_PictureRect(0x264);
    screen->SetBinding(0, 0, new DebriefTextAction(this, &title, &stats, &text, 4, 9, 9, 0xfe, 1), 0);
    screen->SetBinding(1, 0, new SetValueAction(this, 0x1d, 0), 0);
    screen->SetBinding(2, 0, new ObjectivesAction(this, list, 0x1d, 0), 0);
}
