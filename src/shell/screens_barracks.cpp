/*
 * The barracks (screens_barracks.h), ported from HGSHELL 1.2. Deviations: a
 * null chosen pilot (not reachable: the base and squad screens need one) makes the actions do nothing (1.2 read
 * through the null pointer); a rank or unit outside the tables draws no insignia and names nothing.
 */
#include <cstring>

#include "display.h"
#include "hgapp.h"
#include "items.h"
#include "lists.h"
#include "pilot.h"
#include "screens_barracks.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "text.h"
#include "texts.h"

/* 0x10254f90: "\n" (made at start) */
static const HgString g_textNewLine('\n');

/* 0x101acda0: the combat priority levels' names (5 bytes each) */
static const char g_levelNames[0x1b][5] = {
    "C9", "C8", "C7", "C6", "C5", "C4", "C3", "C2", "C1", "B9", "B8", "B7", "B6", "B5",
    "B4", "B3", "B2", "B1", "A9", "A8", "A7", "A6", "A5", "A4", "A3", "A2", "A1",
};

/* 0x1018c0e5: an English text through the text table */
static HgString Translated(const char *english)
{
    return HgString(Text_Lookup(g_shellText, english), g_shellLanguage);
}

/* FUNCTION: HGSHELL 0x100efccb */
UnitFromSpinAction::UnitFromSpinAction(HGApp *app, ShellPicSpin *units) : m_app(app), m_units(units) {}

/* FUNCTION: HGSHELL 0x100efd1a (0x1000efef: the spinner's number) */
void UnitFromSpinAction::Run()
{
    if (m_enabled != 0 && m_app->Pilot() != nullptr)
        m_app->Pilot()->SetField(7, m_units->CurrentData());
}

/* FUNCTION: HGSHELL 0x100eb6d3 */
RankInsigniaAction::RankInsigniaAction(HGApp *app, const ShellRect *rect) : m_app(app), m_rect(*rect) {}

/* FUNCTION: HGSHELL 0x100eb738: rank 0 .. 10 picture 0x7b down to 0x71, ranks 0xb .. 0x16 0x87 down to 0x7c */
void RankInsigniaAction::Run()
{
    int rank;

    if (m_enabled == 0 || m_app->Pilot() == nullptr)
        return;
    rank = m_app->Pilot()->Field(2);
    if (rank >= 0 && rank <= 10)
        m_app->Display()->DrawResource(0x7b - rank, &m_rect);
    else if (rank >= 0xb && rank <= 0x16)
        m_app->Display()->DrawResource(0x87 - (rank - 0xb), &m_rect);
}

/* FUNCTION: HGSHELL 0x100eadd4 */
MedalsAction::MedalsAction(HGApp *app, const ShellRect *rect, const ShellRect *rect2, int picture, int font,
                           uint8_t color)
    : m_app(app), m_rect(*rect), m_rect2(*rect2), m_picture(picture), m_font(font), m_color(color)
{
}

/*
 * FUNCTION: HGSHELL 0x100eaebd
 * The background picture, then each medal the pilot has (a count over 0): its picture in the picture's own
 * rectangle and its count in the next picture's rectangle. Faction 0 shows medals 6 .. 13, faction 1 medals 0 .. 5
 * and 13, each with its own picture.
 */
void MedalsAction::Run()
{
    static const int medals0[8][2] = {{6, 0xa9}, {7, 0xaf}, {8, 0x9d}, {9, 0xa0},
                                      {10, 0xa3}, {0xb, 0xb2}, {0xc, 0xac}, {0xd, 0xa6}};
    static const int medals1[7][2] = {{0, 0x8e}, {1, 0x91}, {2, 0x94}, {3, 0x97}, {4, 0x8b}, {5, 0x88}, {0xd, 0x9a}};
    ShellDisplay *display;
    ShellPilot *pilot;
    int faction;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    display = m_app->Display();
    display->SetTextColor(m_color);
    display->DrawResource(m_picture, &m_rect);
    faction = pilot->Faction();
    if (faction == 0 || faction == 1) {
        const int (*table)[2] = faction == 0 ? medals0 : medals1;
        int count = faction == 0 ? 8 : 7;

        for (int i = 0; i < count; i++) {
            int medals = pilot->Medals(table[i][0]);

            if (medals > 0) {
                ShellRect pictureRect = Shell_PictureRect(table[i][1] + 1);
                ShellRect numberRect = Shell_PictureRect(table[i][1] + 2);
                HgString number = HgString::Number(medals);

                display->DrawResource(table[i][1], &pictureRect);
                display->DrawTextInRect(&number, &numberRect, m_font);
            }
        }
    }
    display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x100ecc65 */
SkillsAction::SkillsAction(HGApp *app, int picture, const ShellRect *pictureRect, const ShellRect *textRect, int font,
                           uint8_t color)
    : m_app(app), m_picture(picture), m_pictureRect(*pictureRect), m_textRect(*textRect), m_font(font),
      m_color(color)
{
}

/*
 * FUNCTION: HGSHELL 0x100ecd04
 * The skills the pilot's gear has, one a line (of Speed Increase 1 .. 3, Recoil Control 1 .. 3 and Armor Bonus
 * 1 / 2 only the highest), or "<NONE>", over the picture.
 */
void SkillsAction::Run()
{
    static const int order[] = {3, 4, 5, 6, 7, 8, 9};
    static const int order2[] = {0xd, 0xe, 0xf, 0x10};
    static const int order3[] = {0x13, 0x14, 0x15};
    static const HgString *const names[0x16] = {
        &g_textSpeedIncrease1, &g_textSpeedIncrease2, &g_textSpeedIncrease3, &g_textControlIncrease, &g_textSkater,
        &g_textAutoTarget, &g_textMissileWarning, &g_textAutoTargetMissile, &g_textLandMineDetection,
        &g_textFasterReload, &g_textRecoilControl1, &g_textRecoilControl2, &g_textRecoilControl3,
        &g_textPrecisionFiring, &g_textCleverSensors, &g_textCleverECM, &g_textSmartRadar, &g_textArmorBonus1,
        &g_textArmorBonus2, &g_textDamageControl, &g_textSecondarySensors, &g_textPose,
    };
    ShellPilot *pilot;
    ShellDisplay *display;
    HgString text;
    int count = 0;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    display = m_app->Display();
    auto add = [&](int skill) {
        text += *names[skill] + g_textNewLine;
        count++;
    };
    auto highest = [&](int a, int b, int c) {
        if (pilot->Skill(a) != 0)
            add(a);
        else if (pilot->Skill(b) != 0)
            add(b);
        else if (c >= 0 && pilot->Skill(c) != 0)
            add(c);
    };
    highest(2, 1, 0);
    for (int skill : order)
        if (pilot->Skill(skill) != 0)
            add(skill);
    highest(0xc, 0xb, 0xa);
    for (int skill : order2)
        if (pilot->Skill(skill) != 0)
            add(skill);
    highest(0x12, 0x11, -1);
    for (int skill : order3)
        if (pilot->Skill(skill) != 0)
            add(skill);
    if (count == 0)
        text += g_textNONE;
    display->DrawResource(m_picture, &m_pictureRect);
    display->SetTextColor(m_color);
    display->DrawTextInRect(&text, &m_textRect, m_font);
    display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x100efd6d */
PilotRecordAction::PilotRecordAction(HGApp *app, const ShellRect *rect, int font, uint8_t color)
    : m_app(app), m_rect(*rect), m_font(font), m_color(color)
{
}

/*
 * FUNCTION: HGSHELL 0x100efde4
 * "Name:", "Score:", "Missions Won/Lost:" (field 4 / field 3 less field 4), "Enemy Kills:" (field 6), "Rank:" and
 * "Combat Priority:" (CombatPriority's level), one a line; a story pilot's name is "Edward Scott".
 */
void PilotRecordAction::Run()
{
    ShellPilot *pilot;
    ShellDisplay *display;
    HgString name;
    HgString text;
    int missions;
    int won;
    int rank;
    int level;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    display = m_app->Display();
    if (pilot->Mode() == 0)
        name = g_textEdwardScott;
    else
        name = *pilot->Name();
    missions = pilot->Field(3);
    won = pilot->Field(4);
    rank = pilot->Field(2);
    level = pilot->CombatPriority(0);
    text = Translated("Name:  ") + name + g_textNewLine + Translated("Score:  ") + HgString::Number(pilot->Field(0)) +
           g_textNewLine + Translated("Missions Won/Lost:  ") + HgString::Number(won) + HgString('/') +
           HgString::Number(missions - won) + g_textNewLine + Translated("Enemy Kills:  ") +
           HgString::Number(pilot->Field(6)) + g_textNewLine + Translated("Rank:  ") +
           (rank >= 0 && rank < 23 ? g_shellRankNames[rank] : HgString()) + g_textNewLine +
           Translated("Combat Priority:  ") +
           (level >= 0 && level < 0x1b ? HgString(g_levelNames[level], g_shellLanguage) : HgString());
    display->SetTextColor(m_color);
    display->DrawTextInRect(&text, &m_rect, m_font);
    display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x100edfa4 */
FillOffersAction::FillOffersAction(HGApp *app, ShellPicSpin *units) : m_app(app), m_units(units) {}

/* FUNCTION: HGSHELL 0x100ee8e2: a unit's spinner text: its name, a blank line, "Perks", ":  " and its perks */
static HgString UnitText(int unit)
{
    static const HgString colon(":  ", g_shellLanguage);    /* 0x10254a10, made at the first call */

    return *g_shellUnitNames[unit] + g_textNewLine + g_textNewLine + Translated("Perks") + colon +
           Translated(g_shellUnitPerks[unit]);
}

/*
 * FUNCTION: HGSHELL 0x100edff3
 * The spinner emptied, then for faction 1 the 67th Harvest Wind alone in the story, else each of units 0 .. 9 whose
 * bit (1 << unit) is in field 8; for faction 0 each of units 10 .. 18 likewise; each with its insignia (0x5e +
 * unit). The pilot's unit (field 7) is selected.
 */
void FillOffersAction::Run()
{
    ShellPilot *pilot;
    int faction;
    uint32_t offered;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    (void)pilot->CombatPriority(0);     /* 1.2 kept it and did not use it */
    faction = pilot->Faction();
    m_units->Clear();
    if (faction == 1) {
        if (pilot->Mode() == 0) {
            m_units->AddPicture(UnitText(1), 1, 0x5f);
        } else {
            offered = (uint32_t)pilot->Field(8);
            for (int unit = 0; unit < 10; unit++)
                if ((offered & (1u << unit)) != 0)
                    m_units->AddPicture(UnitText(unit), unit, 0x5e + unit);
        }
    } else if (faction == 0) {
        offered = (uint32_t)pilot->Field(8);
        for (int unit = 10; unit < 0x13; unit++)
            if ((offered & (1u << unit)) != 0)
                m_units->AddPicture(UnitText(unit), unit, 0x5e + unit);
    }
    m_units->SelectData(pilot->Field(7));
}

/*
 * FUNCTION: HGSHELL 0x1013ae22: screen 3, the barracks (B03UNDER, sound loop 1): the unit spinner (the units that
 * offered the pilot a post) and the Exit button (the pilot's unit set to the spinner's, then back to the screen in
 * value 1). Entering it: the rank insignia (in B03_RANK's rectangle), the medals (B03MEDAL), the AI skills (B03AIINF)
 * and the record (in B03STATS's rectangle) drawn, the spinner filled.
 */
void HGApp::BuildBarracksScreen()
{
    ItemScreen *screen;
    ShellPicSpin *units;
    ShellButton *exitButton;
    ShellRect rect;
    ShellRect textRect;
    ShellRect left;
    ShellRect right;
    ShellRect picture;
    ShellRect rect2;

    screen = new ItemScreen(this, 0x4a, 1, 2, 5);
    m_screens[3] = screen;

    rect = Shell_PictureRect(0x53);
    textRect = Shell_PictureRect(0x55);
    left = Shell_PictureRect(0x57);
    right = Shell_PictureRect(0x5b);
    picture = Shell_PictureRect(0x54);
    units = new ShellPicSpin(&rect, m_display, 0x53, 0x53, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, &textRect,
                             &left, &right, HgString(), HgString(), 7, 0xfe, picture.left, picture.top, picture.right,
                             picture.bottom);
    screen->SetItem(0, units);

    rect = Shell_PictureRect(0x50);
    exitButton = new ShellButton(2, &rect, m_display, 0x4f, 0x50, 0x51, 0x52, 1);
    exitButton->SetBinding(0, 8, new UnitFromSpinAction(this, units), 0);
    exitButton->SetBinding(1, 8, new GotoValueAction(this, 1), 0);
    screen->SetItem(1, exitButton);

    rect = Shell_PictureRect(0x4c);
    screen->SetBinding(0, 0, new RankInsigniaAction(this, &rect), 0);
    rect = Shell_PictureRect(0x4b);
    screen->SetBinding(1, 0, new MedalsAction(this, &rect, &rect, 0x4b, 9, 0xfe), 0);
    rect = Shell_PictureRect(0x4d);
    rect2 = Shell_PictureRect(0x4d);
    screen->SetBinding(2, 0, new SkillsAction(this, 0x4d, &rect, &rect2, 9, 0xfe), 0);
    rect = Shell_PictureRect(0x4e);
    screen->SetBinding(3, 0, new PilotRecordAction(this, &rect, 9, 0xfe), 0);
    screen->SetBinding(4, 0, new FillOffersAction(this, units), 0);
}
