/*
 * The screens between the story's pilot screen and the sim, their actions and the units file (screens_briefing.h),
 * ported from HGSHELL 1.2. The story pilot screen's Accept (0x14) sets values 2 = 0xf, 0x19 = -1, 1 = 0x14, value
 * 0x1a and string 2 to the mission and its scene, and goes to screen 0xe, which plays the mission's movie and goes
 * to the field briefing 0xc when the mission's briefing names a picture (missions 3, 11, 12, 16, 20, 23, 24, 25),
 * else to the screen in value 2, the base 0xf.
 *
 * Values used: 0x1a the mission; 1 the screen the mission start came from (6 the debriefing); 2 the screen for a
 * briefing without a picture; 3 (0 for the credits at the story's end); 0 the screen to come back to after the
 * mission (6, set by Launch on 0xc); 0x13 / 0x14 the squadmates (-2 / -1 none); 0x17 the random mission's number.
 *
 * Deviations: the base screen's Barracks (screen 3) is not ported yet
 * (ignored). Its Briefing goes to the squad briefing, screen 5 (screens_squad.cpp), whose Launch writes USERSTAR.BWD
 * with the squadmates through WriteUnitsAction below.
 */
#include <cstdio>
#include <cstring>

#include "display.h"
#include "hgapp.h"
#include "items.h"
#include "missions.h"
#include "pilot.h"
#include "res_tables.h"
#include "screens_briefing.h"
#include "screens_squad.h"
#include "screens_start.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "shell.h"
#include "text.h"

/* ---------------------------------------------------------------- the units file */

static uint8_t g_unitBuffer[0x800];   // 0x1025ca00
static int g_unitUsed;                // 0x10248dc8
static int g_unitLargest;             // 0x10248dcc
static int g_unitOpen;                // 0x10248dc0
static ShellUnitFile *g_unitOwner;    // 0x10248dc4

/* FUNCTION: HGSHELL 0x1005cd40: a chunk copied in when it fits, its size rounded up to 4; the largest one kept in
 * the header's +8 */
static void Units_Append(const void *chunk, int size)
{
    int rounded;

    if (g_unitUsed + size > (int)sizeof(g_unitBuffer))
        return;
    memcpy(g_unitBuffer + g_unitUsed, chunk, (size_t)size);
    rounded = (size + 3) & ~3;
    g_unitUsed += rounded;
    if (g_unitLargest < rounded) {
        g_unitLargest = rounded;
        memcpy(g_unitBuffer + 8, &rounded, 4);
    }
}

/* FUNCTION: HGSHELL 0x1005cdb6: the buffer emptied, then the "BWD", "REV" ("1.22") and "DTBL" chunks */
static void Units_Reset()
{
    uint8_t head[0xc] = {'B', 'W', 'D', 0, 0, 0, 0, 0, 0, 0, 0, 0};
    uint8_t rev[0xc] = {'R', 'E', 'V', 0, 0xc, 0, 0, 0, '1', '.', '2', '2'};
    uint8_t table[0x1c] = {'D', 'T', 'B', 'L', 0x1c, 0, 0, 0};

    memset(g_unitBuffer, 0, sizeof(g_unitBuffer));
    g_unitUsed = 0;
    g_unitLargest = 0;
    Units_Append(head, sizeof(head));
    Units_Append(rev, sizeof(rev));
    Units_Append(table, sizeof(table));
}

/* FUNCTION: HGSHELL 0x1005ca12 (0x1005c4c0) */
ShellUnitFile::ShellUnitFile()
{
    m_table = g_unitBuffer + 0x18;
    m_field04 = 0;
    memset(m_field0a, 0, sizeof(m_field0a));
}

/* FUNCTION: HGSHELL 0x1005ca28 (0x1005c52b). The buffer is also given up when this writer still holds it (1.2 kept
 * it held by a writer gone after a failed write, and no units file was written again in that shell run). */
ShellUnitFile::~ShellUnitFile()
{
    m_field04 = 0;
    memset(m_field0a, 0, sizeof(m_field0a));
    if (g_unitOwner == this) {
        g_unitOpen = 0;
        g_unitOwner = nullptr;
    }
}

/* FUNCTION: HGSHELL 0x1005ca85 (0x1005c936) */
int ShellUnitFile::Begin()
{
    int wasFree = g_unitOpen != 1;

    if (wasFree) {
        g_unitOpen = 1;
        g_unitOwner = this;
        Units_Reset();
    }
    return wasFree;
}

/* FUNCTION: HGSHELL 0x1005c96a */
int ShellUnitFile::AddChunk(const void *chunk, int size)
{
    int before = g_unitUsed;

    if (g_unitOwner != this)
        return 0;
    Units_Append(chunk, size);
    return before < g_unitUsed;
}

/* FUNCTION: HGSHELL 0x1005caa7: the "GPS" chunk (size 100) of the unit; the table's two unit counts go up */
int ShellUnitFile::AddUnit(const uint8_t *unit)
{
    uint8_t chunk[0x64];
    int result;
    uint16_t count;

    memset(chunk, 0, sizeof(chunk));
    memcpy(chunk, "GPS", 4);
    chunk[4] = 100;
    memcpy(chunk + 8, unit, 0x5a);
    result = AddChunk(chunk, 0x62);
    memcpy(&count, m_table + 8, 2);
    count++;
    memcpy(m_table + 8, &count, 2);
    memcpy(&count, m_table + 0xa, 2);
    count++;
    memcpy(m_table + 0xa, &count, 2);
    return result;
}

/* FUNCTION: HGSHELL 0x1005cb68 (0x1005c9bc, 0x1005ce68): the header's sizes set and the bytes used written; the
 * buffer is free again once written (the file is closed after a short write too; 1.2 left it open) */
int ShellUnitFile::Write(const HgString &name)
{
    FILE *file;
    int written;

    if (g_unitOwner != this)
        return 0;
    memcpy(g_unitBuffer + 8, &g_unitLargest, 4);
    memcpy(g_unitBuffer + 4, &g_unitUsed, 4);
    file = fopen(name.ToBytes(), "wb");
    if (file == nullptr)
        return 0;
    written = fwrite(g_unitBuffer, 1, (size_t)g_unitUsed, file) == (size_t)g_unitUsed;
    fclose(file);
    if (!written)
        return 0;
    g_unitOpen = 0;
    g_unitOwner = nullptr;
    return 1;
}

/* ---------------------------------------------------------------- actions */

/* 0x1012e519's copy of hgmsn.cfg: its word +0x10 is 2 once the story is won */
static int StoryWon(HGApp *app, int screenValue)
{
    ShellPilot *pilot = app->Pilot();
    int32_t state;

    if (pilot == nullptr || pilot->Field(0xb) != 0x20 || app->Value(screenValue) != 6)
        return 0;
    memcpy(&state, app->Missions() + 0x10, 4);
    return state == 2;
}

/* FUNCTION: HGSHELL 0x100ffcfe */
MissionMovieAction::MissionMovieAction(HGApp *app, int missionValue, int screenValue)
    : m_app(app), m_missionValue(missionValue), m_screenValue(screenValue)
{
}

/* FUNCTION: HGSHELL 0x100ffd56: the movie of the mission's record (+0x12) played when it has one (1.2 handed the
 * display the name as a resource record; a mission outside the table plays nothing, 1.2 read past it; a null
 * chosen pilot, which 1.2 read through, counts as not the end) */
void MissionMovieAction::Run()
{
    int mission;
    ShellResRecord record;

    if (m_enabled == 0)
        return;
    mission = m_app->Value(m_missionValue);
    if (mission == 0x20 && StoryWon(m_app, m_screenValue))
        mission = 0x21;
    if (mission < 0 || mission >= SHELL_MISSION_COUNT || g_shellMissions[mission].movie[0] == '\0')
        return;
    memset(&record, 0, sizeof(record));
    memcpy(record.name, g_shellMissions[mission].movie, sizeof(record.name));
    m_app->Display()->PlayMovieRecord(&record);
}

/* FUNCTION: HGSHELL 0x100e8355 */
MissionRouteAction::MissionRouteAction(HGApp *app, int plainValue, int pictureScreen, int missionValue,
                                       int screenValue)
    : m_app(app), m_plainValue(plainValue), m_pictureScreen(pictureScreen), m_missionValue(missionValue),
      m_screenValue(screenValue)
{
}

/* FUNCTION: HGSHELL 0x100e844b (a mission outside the table reads no briefing, 1.2 read past it) */
void MissionRouteAction::Run()
{
    uint8_t *briefing;
    int mission;

    if (m_enabled == 0)
        return;
    briefing = m_app->Briefing();
    mission = m_app->Value(m_missionValue);
    if (StoryWon(m_app, m_screenValue)) {
        m_app->SetValue(3, 0);
        m_app->Goto(0x43);
        return;
    }
    if (mission >= 0 && mission < SHELL_MISSION_COUNT)
        Briefing_Read(g_shellMissions[mission].briefing, briefing);
    if (briefing[0xd] == '\0')
        m_app->Goto(m_app->Value(m_plainValue));
    else
        m_app->Goto(m_pictureScreen);
}

/* FUNCTION: HGSHELL 0x100e873b */
BriefingPictureAction::BriefingPictureAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100e87f2 */
void BriefingPictureAction::Run()
{
    int32_t point[2] = {0, 0};

    if (m_enabled != 0)
        m_app->Display()->DrawPictureAt(reinterpret_cast<const char *>(m_app->Briefing() + 0xd), "PCX", point);
}

/* FUNCTION: HGSHELL 0x100e9d7d */
BriefingAreaTextAction::BriefingAreaTextAction(HGApp *app, int font, uint8_t color)
    : m_app(app), m_font(font), m_color(color)
{
}

/* FUNCTION: HGSHELL 0x100e9e8c */
void BriefingAreaTextAction::Run()
{
    if (m_enabled != 0)
        Reset();
}

/* FUNCTION: HGSHELL 0x100e9eab: the rectangle's corners are the record's fractions times 640 (x) and 480 (y),
 * truncated (1.2: on the x87, then _ftol) */
void BriefingAreaTextAction::Reset()
{
    ShellDisplay *display;
    const uint8_t *briefing;
    float left, top, right, bottom;
    ShellRect rect;

    if (m_armed == 0)
        return;
    display = m_app->Display();
    briefing = m_app->Briefing();
    memcpy(&left, briefing + 0x1f06, 4);
    memcpy(&top, briefing + 0x1f0a, 4);
    memcpy(&right, briefing + 0x1f0e, 4);
    memcpy(&bottom, briefing + 0x1f12, 4);
    rect.left = (int32_t)(left * 640.0f);
    rect.top = (int32_t)(top * 480.0f);
    rect.right = (int32_t)(right * 640.0f);
    rect.bottom = (int32_t)(bottom * 480.0f);
    display->SetTextColor(m_color);
    {
        HgString text(reinterpret_cast<const char *>(briefing + 0x1a), g_shellLanguage);

        display->DrawTextInRect(&text, &rect, m_font);
    }
    display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x10016345 */
PresentAction::PresentAction(ShellDisplay *display) : m_display(display) {}

/* FUNCTION: HGSHELL 0x1001638b */
void PresentAction::Run()
{
    if (m_enabled != 0)
        m_display->Present();
}

/* FUNCTION: HGSHELL 0x100ffe5c */
BriefingVoiceAction::BriefingVoiceAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100ffea2 */
void BriefingVoiceAction::Run()
{
    if (m_enabled != 0)
        m_app->Display()->PlaySound(reinterpret_cast<const char *>(m_app->Briefing() + 0x2326), "WAV");
}

/* FUNCTION: HGSHELL 0x100ff17c */
WriteUnitsAction::WriteUnitsAction(HGApp *app, int mateValue1, int mateValue2, ShellGearList *gears1,
                                   ShellGearList *gears2)
    : m_app(app), m_mateValue1(mateValue1), m_mateValue2(mateValue2), m_gears1(gears1), m_gears2(gears2)
{
}

/* a squadmate's unit record (0x5a bytes): +5 0, +6 2, the words 0x4006 / 0x480 at +0x18, its number less 1
 * (faction 1) or plus 9 at +0x16, the first `length` characters of its gear list's file at +0x1c, its name of the
 * pilot's side at +0x2e and +0x44 (the part of 0x100ff1e6 for each squadmate). A number outside the ten names writes
 * no name and a missing list no gear (1.2 read past the names and through the list). */
static void Units_AddMate(ShellUnitFile *units, int mate, int faction, ShellGearList *gears, int length)
{
    uint8_t unit[0x5a];
    int16_t number;
    char bytes[0x40];

    memset(unit, 0, sizeof(unit));
    unit[5] = 0;
    unit[6] = 2;
    unit[0x18] = 0x06;      /* 0x4006 */
    unit[0x19] = 0x40;
    unit[0x1a] = 0x80;      /* 0x480 */
    unit[0x1b] = 0x04;
    if (gears != nullptr) {
        HgString gear = gears->File().Left(length);
        const char *text = gear.ToBytes();

        memset(bytes, 0, sizeof(bytes));
        strncpy(bytes, text, sizeof(bytes) - 1);
        memcpy(unit + 0x1c, bytes, 0x12);       /* 1.2: the whole string from +0x1c (18 bytes to the name) */
    }
    number = (int16_t)(faction == 1 ? mate - 1 : mate + 9);
    memcpy(unit + 0x16, &number, 2);
    if (mate >= 0 && mate < 10) {
        const HgString &name = faction == 1 ? g_shellMatesNorth[mate] : g_shellMatesSouth[mate];

        memset(bytes, 0, sizeof(bytes));
        name.ToBytes(bytes);
        memcpy(unit + 0x2e, bytes, 0x16);
        memcpy(unit + 0x44, bytes, 0x16);
    }
    units->AddUnit(unit);
}

/*
 * FUNCTION: HGSHELL 0x100ff1e6: USERSTAR.BWD with the player's unit record (0x5a bytes: +5 1, +6 0, the words
 * 0x4006 / 0x400 at +0x18, the gear "USERGEAR" at +0x1c, the pilot's name at +0x2e and +0x44), then the squadmate
 * in the first value (unless -2) and the one in the second (unless -1), each with the gear its list shows cut to as
 * many characters as the pilot's gear file has before its '.' (as in 1.2, so a pilot's "NAME.GDF" gear cuts the
 * squadmates' gear names to the length of NAME); hgprm.cfg's +0x33e / +0x33f get the squadmates' numbers (less 10
 * from 10), 0xff for none. A null chosen pilot (1.2 read through it) counts as faction 1 with an empty gear file.
 */
void WriteUnitsAction::Run()
{
    ShellUnitFile units;
    uint8_t unit[0x5a];
    uint8_t params[CFG_PARAMS_SIZE];
    ShellPilot *pilot;
    HgString gearFile;
    int faction = 1;
    int length;
    int dot;
    int mate;
    int8_t side1;
    int8_t side2;

    if (m_enabled == 0)
        return;
    units.Begin();
    memset(unit, 0, sizeof(unit));
    unit[5] = 1;
    unit[6] = 0;
    unit[0x18] = 0x06;      /* 0x4006 */
    unit[0x19] = 0x40;
    unit[0x1a] = 0x00;      /* 0x400 */
    unit[0x1b] = 0x04;
    pilot = m_app->Pilot();
    if (pilot != nullptr) {
        faction = pilot->Faction();
        gearFile = *pilot->Name2();
    }
    length = gearFile.Length();
    for (dot = 0; dot < length && *gearFile.CharAt(dot) != '.'; dot++)
        ;
    memcpy(unit + 0x1c, "USERGEAR", 8);
    if (pilot != nullptr) {
        char name[0x40];

        memset(name, 0, sizeof(name));
        pilot->Name()->ToBytes(name);
        memcpy(unit + 0x2e, name, 0x16);   /* 1.2: the whole string into each 0x16-byte field */
        memcpy(unit + 0x44, name, 0x16);
    }
    units.AddUnit(unit);
    m_app->GetParams(params);
    side2 = -1;
    side1 = -1;
    mate = m_app->Value(m_mateValue1);
    if (mate != -2) {
        side1 = (int8_t)mate;
        if (side1 > 9)
            side1 = (int8_t)(side1 - 10);
        Units_AddMate(&units, mate, faction, m_gears1, dot);
    }
    mate = m_app->Value(m_mateValue2);
    if (mate != -1) {
        int8_t side = (int8_t)mate;

        if (side > 9)
            side = (int8_t)(side - 10);
        if (side1 == -1)
            side1 = side;
        else
            side2 = side;
        Units_AddMate(&units, mate, faction, m_gears2, dot);
    }
    params[0x33e] = (uint8_t)side1;
    params[0x33f] = (uint8_t)side2;
    m_app->SetParams(params);
    units.Write(HgString("USERSTAR.BWD", 0));
}

/* FUNCTION: HGSHELL 0x100e2421 */
PilotMissionAction::PilotMissionAction(HGApp *app, int missionValue, int randomValue)
    : m_app(app), m_missionValue(missionValue), m_randomValue(randomValue)
{
}

/* FUNCTION: HGSHELL 0x100e2479 (1.2 read through a null chosen pilot; then nothing changes) */
void PilotMissionAction::Run()
{
    ShellPilot *pilot;
    int mission;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    mission = m_app->Value(m_missionValue);
    if (mission == 0x22)
        pilot->SetField(0xc, m_app->Value(m_randomValue));
    else
        pilot->SetField(0xc, mission);
}

/* ---------------------------------------------------------------- the screens */

/*
 * FUNCTION: HGSHELL 0x10147527: screen 0xe, the mission start: an action screen that, when shown, plays the movie
 * of the mission in value 0x1a, then reads its briefing and goes to the field briefing 0xc when the briefing names
 * a picture, else to the screen in value 2 (the base 0xf from the story); after the last mission, the credits.
 */
void HGApp::BuildMissionStartScreen()
{
    ActionScreen *screen = new ActionScreen(this, 2);

    m_screens[0xe] = screen;
    screen->SetAction(0, new MissionMovieAction(this, 0x1a, 1));
    screen->SetAction(1, new MissionRouteAction(this, 2, 0xc, 0x1a, 1));
}

/*
 * FUNCTION: HGSHELL 0x101466d1: screen 0xc, the field briefing (B12UNDER, sound loop 2): the briefing's picture and
 * its text in the record's rectangle (drawn on entering and by each button), Abort (back to the pilots 0x14),
 * Briefing (its voice played again) and Launch (value 0 = 6, no squadmates (0x13 = -2, 0x14 = -1), USERSTAR.BWD
 * written, the pilot's mission set, then the mission asked of the sim).
 */
void HGApp::BuildFieldBriefingScreen()
{
    ItemScreen *screen;
    ShellButton *abort;
    ShellButton *voice;
    ShellButton *launch;
    ShellRect rect;

    screen = new ItemScreen(this, 0x224, 2, 3, 2);
    m_screens[0xc] = screen;

    rect = Shell_PictureRect(0x226);
    abort = new ShellButton(7, &rect, m_display, 0x225, 0x226, 0x227, 0x228, 0);
    rect = Shell_PictureRect(0x22a);
    voice = new ShellButton(7, &rect, m_display, 0x229, 0x22a, 0x22b, 0x22c, 0);
    rect = Shell_PictureRect(0x22e);
    launch = new ShellButton(0xc, &rect, m_display, 0x22d, 0x22e, 0x22f, 0x230, 0);

    abort->SetBinding(0, 8, new BriefingPictureAction(this), 0);
    abort->SetBinding(1, 8, new BriefingAreaTextAction(this, 9, 0xfe), 0);
    abort->SetBinding(2, 8, new DrawItemAction(abort), 0);
    abort->SetBinding(3, 8, new DrawItemAction(voice), 0);
    abort->SetBinding(4, 8, new DrawItemAction(launch), 0);
    abort->SetBinding(5, 8, new PresentAction(m_display), 0);
    abort->SetBinding(6, 8, new GotoScreenAction(this, 0x14), 0);
    screen->SetItem(0, abort);

    launch->SetBinding(0, 8, new BriefingPictureAction(this), 0);
    launch->SetBinding(1, 8, new BriefingAreaTextAction(this, 9, 0xfe), 0);
    launch->SetBinding(2, 8, new DrawItemAction(abort), 0);
    launch->SetBinding(3, 8, new DrawItemAction(voice), 0);
    launch->SetBinding(4, 8, new DrawItemAction(launch), 0);
    launch->SetBinding(5, 8, new PresentAction(m_display), 0);
    launch->SetBinding(6, 8, new SetValueAction(this, 0, 6), 0);
    launch->SetBinding(7, 8, new SetValueAction(this, 0x13, -2), 0);
    launch->SetBinding(8, 8, new SetValueAction(this, 0x14, -1), 0);
    launch->SetBinding(9, 8, new WriteUnitsAction(this, 0x13, 0x14, nullptr, nullptr), 0);
    launch->SetBinding(10, 8, new PilotMissionAction(this, 0x1a, 0x17), 0);
    launch->SetBinding(0xb, 8, new LaunchAction(this), 0);
    screen->SetItem(1, launch);

    voice->SetBinding(0, 8, new BriefingPictureAction(this), 0);
    voice->SetBinding(1, 8, new BriefingAreaTextAction(this, 9, 0xfe), 0);
    voice->SetBinding(2, 8, new DrawItemAction(abort), 0);
    voice->SetBinding(3, 8, new DrawItemAction(launch), 0);
    voice->SetBinding(4, 8, new DrawItemAction(voice), 0);
    voice->SetBinding(5, 8, new PresentAction(m_display), 0);
    voice->SetBinding(6, 8, new BriefingVoiceAction(this), 0);
    screen->SetItem(2, voice);

    screen->SetBinding(0, 0, new BriefingPictureAction(this), 0);
    screen->SetBinding(1, 0, new BriefingAreaTextAction(this, 9, 0xfe), 0);
}

/*
 * FUNCTION: HGSHELL 0x1014765e: screen 0xf, the base (B15UNDER, sound loop 6), with its Smacker animations
 * (B15WDSMK, B15WISMK, B15UCSMK, B15D1SMK, B15D2SMK; display.cpp): Briefing (screen 5), Barracks (value 1
 * = 0xf, screen 3) and Exit (back to the pilots 0x14), each setting its animation going and going to its screen
 * once the animations are done.
 */
void HGApp::BuildBaseScreen()
{
    static const int32_t animations[15] = {0x241, 1, 0, 0x242, 1, 0, 0x23e, 4, 1, 0x23f, 4, 0, 0x240, 4, 0};
    ItemScreen *screen;
    ShellButton *button;

    screen = new ItemScreen(this, 0x231, 6, 3, 1);
    m_screens[0xf] = screen;

    button = NewSquadButton(m_display, 2, 0x236);
    button->SetBinding(0, 8, new AnimationModeAction(m_display, 2, 3), 0);
    button->SetBinding(1, 8, new FinishAnimationsGotoAction(this, 5), 0);
    screen->SetItem(0, button);

    button = NewSquadButton(m_display, 3, 0x23a);
    button->SetBinding(0, 8, new SetValueAction(this, 1, 0xf), 0);
    button->SetBinding(1, 8, new AnimationModeAction(m_display, 3, 3), 0);
    button->SetBinding(2, 8, new FinishAnimationsGotoAction(this, 3), 0);
    screen->SetItem(1, button);

    button = NewSquadButton(m_display, 2, 0x232);
    button->SetBinding(0, 8, new AnimationModeAction(m_display, 4, 3), 0);
    button->SetBinding(1, 8, new FinishAnimationsGotoAction(this, 0x14), 0);
    screen->SetItem(2, button);

    screen->SetBinding(0, 0, new StartAnimationsAction(m_display, animations, 5), 0);
}
