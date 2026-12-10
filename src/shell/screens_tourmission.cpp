/*
 * The tour's next mission, screen 4 (screens_tourmission.h), ported from HGSHELL 1.2. Deviations: a null chosen pilot
 * (not reachable: screens 2, 9 and 6 need one) makes the actions do nothing
 * (1.2 read through it); the old text an entry's text replaces is freed (1.2 kept it).
 */
#include <cstdlib>

#include "controls.h"
#include "display.h"
#include "hgapp.h"
#include "items.h"
#include "lists.h"
#include "pilot.h"
#include "rmg.h"
#include "screens_squad.h"
#include "screens_story.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "screens_tourmission.h"
#include "text.h"

const char *const g_shellMissionTypeNames[14] = {
    "Strike", "Battle", "Search and Destroy", "Pursue", "Capture", "Supply Raid", "Rear Area Raid",
    "Reconnaissance", "Rear Area Strike", "Duel", "Ambush", "Garrison", "Hold the Line", "Free for All",
};

/* the pilot's "first mission" flag of 0x100fcc3f / 0x101091c0: its field 5 over 0, or no missions (field 3) */
static int FirstMissionFlag(ShellPilot *pilot)
{
    if (pilot->Field(5) < 1 && pilot->Field(3) != 0)
        return 0;
    return 1;
}

/* FUNCTION: HGSHELL 0x100fcf6c */
FillMissionTypesAction::FillMissionTypesAction(HGApp *app, ShellPairList *list)
    : m_app(app), m_list(list), m_pilot(nullptr), m_unit(-1)
{
}

void FillMissionTypesAction::Add(int type)
{
    m_list->AddItem(new HgString(HgString(g_shellMissionTypeNames[type], g_shellLanguage)), new int(type));
}

/*
 * FUNCTION: HGSHELL 0x100fcfcf: when the chosen pilot or its unit (field 7) changed, the list emptied and filled,
 * its first entry selected. A pilot with no missions or its field 5 over 0 gets by its war state (field 11):
 *   0: 4 1 7 2; 1: 0 3 4 (+9 at combat priority level 0x1a); 2: 1 7 (+9); 3: 0 4 5 6 8 1; 4: 0 1 2 7; 5 and 6: 2 7;
 *   7: 0 4 1 5 (+9); 8: 2 7; 9: 0 1 4 5 9; -1 and the others: 2 7;
 * then 3 for unit 8 (not in state 1), 6 for units 5, 6, 8, 9, 15, 16 and 8 for units 6, 9, 18 (not in state 3).
 * Another pilot gets one type drawn (rand() % 2 picks the state's first type, else rand() % n among the others).
 */
void FillMissionTypesAction::Run()
{
    static const int fixed[10][6] = {
        {4, 1, 7, 2, -1}, {0, 3, 4, -1}, {1, 7, -1}, {0, 4, 5, 6, 8, 1}, {0, 1, 2, 7, -1},
        {2, 7, -1}, {2, 7, -1}, {0, 4, 1, 5, -1}, {2, 7, -1}, {0, 1, 4, 5, 9, -1},
    };
    ShellPilot *pilot;
    int unit;
    int state;
    int type = 0;
    int r;
    int top;
    int i;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)   /* 1.2 read through a null chosen pilot */
        return;
    unit = pilot->Field(7);
    if (pilot == m_pilot && unit == m_unit)
        return;
    m_list->Clear();
    m_unit = unit;
    m_pilot = pilot;
    if (pilot->Field(3) == 0 || pilot->Field(5) > 0) {
        int noCapture = 1;     /* !bVar1: state 1 gives 3 */
        int noRaid = 1;        /* !bVar2: state 3 gives 6 */
        int noDuel = 1;        /* !bVar3: state 3 gives 8 */

        state = pilot->Field(0xb);
        top = pilot->CombatPriority(0) == 0x1a;
        if (state >= 0 && state <= 9) {
            for (i = 0; i < 6 && fixed[state][i] != -1; i++)
                Add(fixed[state][i]);
            if ((state == 1 || state == 2 || state == 7) && top)
                Add(9);
            if (state == 1)
                noCapture = 0;
            if (state == 3) {
                noRaid = 0;
                noDuel = 0;
            }
        } else {
            Add(2);
            Add(7);
        }
        if (noCapture && unit == 8)
            Add(3);
        if (noRaid && (unit == 5 || unit == 6 || unit == 8 || unit == 9 || unit == 0xf || unit == 0x10))
            Add(6);
        if (noDuel && (unit == 6 || unit == 9 || unit == 0x12))
            Add(8);
    } else {
        r = rand() % 2;     /* 0x10034fab */
        state = pilot->Field(0xb);
        top = 0;
        switch (state) {
        case 0:
            if (r == 0) {
                type = 0;
            } else {
                switch (rand() % 4) {
                case 0: type = 1; break;
                case 1: type = 7; break;
                case 2: type = 2; break;
                case 3: type = pilot->CombatPriority(0) == 0x1a ? 9 : 0; break;
                }
            }
            break;
        case 1:
            if (r == 0) {
                type = 3;
            } else {
                switch (rand() % 3) {
                case 0: type = 0; break;
                case 1: type = 4; break;
                case 2: type = pilot->CombatPriority(0) == 0x1a ? 9 : 3; break;
                }
            }
            break;
        case 2:
            if (r == 0)
                type = 1;
            else if (rand() % 2 == 0)
                type = 7;
            else
                type = pilot->CombatPriority(0) == 0x1a ? 9 : 7;
            break;
        case 3:
            if (r == 0) {
                type = 1;
            } else {
                switch (rand() % 3) {
                case 0: type = 0; break;
                case 1: type = 4; break;
                case 2: type = 5; break;
                }
            }
            break;
        case 4:
            if (r == 0) {
                type = 0;
            } else {
                switch (rand() % 5) {
                case 0: type = 4; break;
                case 1: type = 7; break;
                case 2: type = 2; break;
                case 3: type = 1; break;
                case 4: type = pilot->CombatPriority(0) == 0x1a ? 9 : 0; break;
                }
            }
            break;
        case 5:
            if (r == 0) {
                type = 5;
            } else {
                switch (rand() % 3) {
                case 0: type = 1; break;
                case 1: type = 2; break;
                case 2: type = 7; break;
                }
            }
            break;
        case 6:
        case 8:
            if (r == 0)
                type = 1;
            else
                type = rand() % 2 == 0 ? 7 : 2;
            break;
        case 7:
            if (r == 0) {
                type = 7;
            } else {
                switch (rand() % 3) {
                case 0: type = 2; break;
                case 1: type = 1; break;
                case 2: type = pilot->CombatPriority(0) == 0x1a ? 9 : 7; break;
                }
            }
            break;
        case 9:
            type = r == 0 ? 1 : 7;
            break;
        default:
            switch (rand() % 3) {
            case 0: type = 2; break;
            case 1: type = 1; break;
            case 2: type = 7; break;
            }
            break;
        }
        (void)top;
        Add(type);
    }
    m_list->Select(0);
}

/* FUNCTION: HGSHELL 0x100fcbc3 */
RandomMissionAction::RandomMissionAction(HGApp *app, int seedValue, int kindValue, int typeValue, int regionValue,
                                         int sceneString, int typeString)
    : m_app(app), m_seedValue(seedValue), m_kindValue(kindValue), m_typeValue(typeValue),
      m_regionValue(regionValue), m_sceneString(sceneString), m_typeString(typeString)
{
}

/*
 * FUNCTION: HGSHELL 0x100fcc3f: the generator made with the kind and type values, the table half 1 for a pilot
 * whose "first mission" flag is 0, the side (0 for faction 1, else 1), the combat priority, results 5 .. 7 (faction
 * 1) or 1 .. 3 and the territory (0x10112881 with 0x22: a story pilot's is the table's), seeded with the seed value;
 * the mission made into the application's briefing record (its files written, rmg.cpp), then string sceneString =
 * the scene file's first 8 characters (RAN?SCN1), string typeString = the type's name, the region into the region
 * value and the pilot's field 14, the flag into field 15. A scene of no type names nothing (1.2 took the string
 * before the table).
 */
void RandomMissionAction::Run()
{
    ShellRandomMission *mission;
    ShellPilot *pilot;
    const float *territory;
    int flag;
    int region = 0;     /* 1.2: an unset word, written by the generator */
    int type;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)   /* 1.2 read through a null chosen pilot */
        return;
    flag = FirstMissionFlag(pilot);
    territory = pilot->Territory(0x22);
    if (pilot->Faction() == 1)
        mission = new ShellRandomMission(m_app->Value(m_kindValue), m_app->Value(m_typeValue), flag == 0, 0,
                                         pilot->CombatPriority(0), pilot->Result(5), pilot->Result(6),
                                         pilot->Result(7), territory);
    else
        mission = new ShellRandomMission(m_app->Value(m_kindValue), m_app->Value(m_typeValue), flag == 0, 1,
                                         pilot->CombatPriority(0), pilot->Result(1), pilot->Result(2),
                                         pilot->Result(3), territory);
    mission->Seed(m_app->Value(m_seedValue));
    (void)mission->Generate(&region, 1, m_app->Briefing());
    m_app->SetString(m_sceneString, mission->SceneFile()->Left(8));
    type = mission->MissionType();
    if (type >= 0 && type < 14)
        m_app->SetString(m_typeString, HgString(g_shellMissionTypeNames[type], g_shellLanguage));
    else
        m_app->SetString(m_typeString, HgString());
    m_app->SetValue(m_regionValue, region);
    pilot->SetField(0xe, region);
    pilot->SetField(0xf, flag);
    delete mission;
}

/* FUNCTION: HGSHELL 0x1010900f */
FirstMissionGateAction::FirstMissionGateAction(HGApp *app, int want, ShellAction *action)
    : m_app(app), m_action(action), m_want(want)
{
}

/* FUNCTION: HGSHELL 0x101090df */
FirstMissionGateAction::~FirstMissionGateAction()
{
    delete m_action;
}

/* FUNCTION: HGSHELL 0x101091c0 (nothing without a chosen pilot; 1.2 read through it) */
void FirstMissionGateAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    if (FirstMissionFlag(pilot) == m_want)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x1001803b */
ListTextFromStringAction::ListTextFromStringAction(ShellApp *app, ShellPairList *list, int string)
    : m_list(list), m_string(string), m_app(app)
{
}

/* FUNCTION: HGSHELL 0x10018093: a copy of the string set as the selected entry's text (slot 0x54); the old text is
 * freed (1.2 kept it), and the copy too when there is no selected entry */
void ListTextFromStringAction::Run()
{
    HgString *text;
    void *old;

    if (m_enabled == 0)
        return;
    text = new HgString(m_app->String(m_string));
    old = m_list->SetSelectedEntry(text);
    if (old != nullptr)
        delete static_cast<HgString *>(old);
    else if (m_list->EntryAt(m_list->Selected()) != text)
        delete text;
}

/* FUNCTION: HGSHELL 0x100ec5b3 */
WarFiguresAction::WarFiguresAction(HGApp *app, const int *pictures, const ShellRect *rects, int font, uint8_t color)
    : m_app(app), m_font(font), m_color(color)
{
    int i;

    for (i = 0; i < 8; i++) {
        m_pictures[i] = pictures[i];
        m_rects[i] = rects[i];
    }
}

/* FUNCTION: HGSHELL 0x100ec76e: each result's picture (none here: -1) and its number in its rectangle, in the colour
 * (nothing without a chosen pilot; 1.2 read through it) */
void WarFiguresAction::Run()
{
    ShellPilot *pilot;
    ShellDisplay *display;
    int i;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    display = m_app->Display();
    display->SetTextColor(m_color);
    for (i = 0; i < 8; i++) {
        HgString number = HgString::Number(pilot->Result(i));

        display->DrawResource(m_pictures[i], &m_rects[i]);
        display->DrawTextInRect(&number, &m_rects[i], m_font);
    }
    display->ResetTextColor();
}

/*
 * FUNCTION: HGSHELL 0x1013b3e7: screen 4, the tour's next mission (B04UNDER, no sound loop): the mission type list,
 * Accept (for a pilot whose "first mission" flag is 1: the list's type into value 0x17 and a random mission made;
 * then the squad briefing 5), Back (the squad screen of the pilot's faction, 2 or 9) and the territory map (B04_BASE,
 * B04NORTH, B04SOUTH, overlay B04MAPOV). Entering it: the up / down keys scroll the list, value 0x16 (the kind) = 0,
 * value 0x1a (the mission) = 0x22, the list filled; for a pilot whose flag is 0 the mission is made at once (the
 * list's one type into 0x17, the mission, the map's marker at the region, the entry's text the type's name); then the
 * pilot's territory at mission 0x22 on the map and the war figures drawn.
 */
void HGApp::BuildTourMissionScreen()
{
    static const int pictures[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
    static const ShellRect figures[8] = {
        {0xd6, 0x17e, 0x100, 0x18b}, {0xd6, 0x18e, 0x100, 0x19b}, {0xd6, 0x19e, 0x100, 0x1ab},
        {0xd6, 0x1ae, 0x100, 0x1bb}, {0x117, 0x17e, 0x144, 0x18b}, {0x117, 0x18e, 0x144, 0x19b},
        {0x117, 0x19e, 0x144, 0x1ab}, {0x117, 0x1ae, 0x144, 0x1bb},
    };
    ItemScreen *screen;
    ShellTextList *missions;
    ShellButton *accept;
    ShellButton *back;
    ShellTerritoryMap *map;
    ShellRect rect, inner, up, down, window;

    screen = new ItemScreen(this, 0xb5, -1, 4, 0xb);
    m_screens[4] = screen;

    rect = Shell_PictureRect(0xc6);
    inner = Shell_PictureRect(0xcd);
    up = Shell_PictureRect(0xc7);
    down = Shell_PictureRect(0xca);
    window = Shell_PictureRect(0xce);
    missions = new ShellTextList(m_display, 0xc6, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, &rect, &inner, &up, &down,
                                 9, 0xfe, &window);
    screen->SetItem(0, missions);

    rect = Shell_PictureRect(0xbf);
    accept = new ShellButton(3, &rect, m_display, 0xbe, 0xbf, 0xc0, 0xc1, 1);
    accept->SetBinding(0, 8, new FirstMissionGateAction(this, 1, new ValueFromListAction(this, missions, 0x17)), 0);
    accept->SetBinding(1, 8,
                       new FirstMissionGateAction(this, 1, new RandomMissionAction(this, 0x15, 0x16, 0x17, 0x19, 2, 3)),
                       0);
    accept->SetBinding(2, 8, new GotoScreenAction(this, 5), 0);
    screen->SetItem(1, accept);

    rect = Shell_PictureRect(0xc3);
    back = new ShellButton(1, &rect, m_display, 0xc2, 0xc3, 0xc4, 0xc5, 1);
    back->SetBinding(0, 8, new GotoByPilotAction(this, 2, 9, -1, -1, -1), 0);
    screen->SetItem(2, back);

    rect = Shell_PictureRect(0xcf);
    map = new ShellTerritoryMap(m_display, &rect, "B04_BASE", "B04NORTH", "B04SOUTH", 0xd0);
    screen->SetItem(3, map);

    screen->SetBinding(0, 0x13, new ScrollListAction(missions, 1), 0x26);
    screen->SetBinding(1, 0x13, new ScrollListAction(missions, 0), 0x28);
    screen->SetBinding(2, 0, new SetValueAction(this, 0x16, 0), 0);
    screen->SetBinding(3, 0, new SetValueAction(this, 0x1a, 0x22), 0);
    screen->SetBinding(4, 0, new FillMissionTypesAction(this, missions), 0);
    screen->SetBinding(5, 0, new FirstMissionGateAction(this, 0, new ValueFromListAction(this, missions, 0x17)), 0);
    screen->SetBinding(6, 0,
                       new FirstMissionGateAction(this, 0, new RandomMissionAction(this, 0x15, 0x16, 0x17, 0x19, 2, 3)),
                       0);
    screen->SetBinding(7, 0, new FirstMissionGateAction(this, 0, new MarkerAction(this, 0x19, map)), 0);
    screen->SetBinding(8, 0, new FirstMissionGateAction(this, 0, new ListTextFromStringAction(this, missions, 3)), 0);
    screen->SetBinding(9, 0, new TerritoryAction(this, map, 0x1a), 0);
    screen->SetBinding(10, 0, new WarFiguresAction(this, pictures, figures, 9, 0xfe), 0);
}
