/*
 * The story's pilot screens and their actions (screens_story.h), ported from HGSHELL 1.2. The title's Story button
 * sets value 0x29 to 0 and goes to screen 0x14.
 *
 * Values used: 0x29 the game mode (0 story); 0x2a the delete question's answer (1 yes, popup 0x48); 0x1a the
 * mission chosen, with string 2 its scene; 1, 2 and 0x19 set by Accept (0x14, 0xf, -1) before the mission start
 * (screen 0xe, screens_briefing.cpp).
 */
#include "controls.h"
#include "display.h"
#include "hgapp.h"
#include "items.h"
#include "lists.h"
#include "missions.h"
#include "pilot.h"
#include "screens_story.h"
#include "screens_title.h"
#include "text.h"
#include "texts.h"

/* ---------------------------------------------------------------- list and text field actions */

/* FUNCTION: HGSHELL 0x100175ef */
ScrollListAction::ScrollListAction(ShellListBox *list, int up) : m_list(list), m_up(up) {}

/* FUNCTION: HGSHELL 0x1001763e */
void ScrollListAction::Run()
{
    if (m_enabled != 0)
        m_list->Scroll(m_up);
}

/* FUNCTION: HGSHELL 0x1001766a */
void ScrollListAction::Reset()
{
    if (m_armed != 0)
        m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100176ae */
ClearListAction::ClearListAction(ShellListBox *list) : m_list(list) {}

/* FUNCTION: HGSHELL 0x100176f4 */
void ClearListAction::Run()
{
    if (m_enabled != 0) {
        m_list->Clear();
        m_list->Draw();
    }
}

/* FUNCTION: HGSHELL 0x10017bce */
EnableIfSelectedAction::EnableIfSelectedAction(ShellListBox *list, ShellBoundItem *item) : m_list(list), m_item(item)
{
}

/* FUNCTION: HGSHELL 0x10017c1d */
void EnableIfSelectedAction::Run()
{
    if (m_enabled != 0) {
        if (m_list->Selected() == -1)
            m_item->Disable(-1);
        else
            m_item->Enable(-1);
    }
}

/* FUNCTION: HGSHELL 0x1001814a */
DetachListAction::DetachListAction(ShellPairList *list) : m_list(list) {}

/* FUNCTION: HGSHELL 0x10018190 */
void DetachListAction::Run()
{
    m_list->DetachData();
}

/* FUNCTION: HGSHELL 0x1002273b */
ClearEditAction::ClearEditAction(ShellEditText *edit) : m_edit(edit) {}

/* FUNCTION: HGSHELL 0x10022781 */
void ClearEditAction::Run()
{
    if (m_enabled != 0)
        m_edit->SetText(HgString());
}

/* FUNCTION: HGSHELL 0x1010872f */
EnableIfTextAction::EnableIfTextAction(ShellEditText *edit, ShellBoundItem *item) : m_edit(edit), m_item(item) {}

/* FUNCTION: HGSHELL 0x1010877e: the text without its leading spaces decides */
void EnableIfTextAction::Run()
{
    HgString text;

    if (m_enabled != 0) {
        text = *m_edit->Text();
        while (*text.CharAt(0) == ' ')
            text = text.Right(text.Length() - 1);
        if (text.Length() == 0)
            m_item->Disable(-1);
        else
            m_item->Enable(-1);
    }
}

/* ---------------------------------------------------------------- pilot and mission actions */

/* FUNCTION: HGSHELL 0x100e2504 */
MissionSceneAction::MissionSceneAction(HGApp *app, ShellPairList *list, int index)
    : m_app(app), m_list(list), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x100e255c: the scene through the text table (1.2 read through the null pointer without a
 * selected mission; then nothing changes, as for the value from a list) */
void MissionSceneAction::Run()
{
    int *mission;

    if (m_enabled == 0)
        return;
    mission = m_list->SelectedData();
    if (mission == nullptr || *mission < 0 || *mission >= SHELL_MISSION_COUNT)
        return;
    m_app->SetString(m_index, HgString(g_shellMissions[*mission].scene, g_shellLanguage));
}

/* FUNCTION: HGSHELL 0x100ea114 */
FillPilotsAction::FillPilotsAction(HGApp *app, ShellPairList *list, int value)
    : m_list(list), m_app(app), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100ea1b2: the list's numbers given back (so that emptying it keeps the pilots), the list
 * emptied, then each pilot of the mode added under its name, the chosen one selected (else the first) */
void FillPilotsAction::Run()
{
    ShellList *pilots;
    ShellPilot *chosen;
    int mode;
    int index;
    int selected;

    if (m_enabled == 0)
        return;
    m_list->DetachData();
    m_list->Clear();
    mode = m_app->Value(m_value);
    pilots = m_app->Pilots();
    chosen = m_app->Pilot();
    if (pilots->First() != 0) {
        index = 0;
        selected = 0;
        do {
            ShellPilot *pilot = static_cast<ShellPilot *>(pilots->Get());

            if (pilot->Mode() == mode) {
                m_list->AddItem(new HgString(*pilot->Name()), reinterpret_cast<int *>(pilot));
                if (chosen == pilot)
                    selected = index;
                index++;
            }
        } while (pilots->Next() != 0);
        m_list->Select(selected);
    }
}

/* FUNCTION: HGSHELL 0x100ea492 */
AddPilotAction::AddPilotAction(HGApp *app, ShellEditText *edit, ShellSpin *side, ShellSpin *other, int value)
    : m_app(app), m_edit(edit), m_side(side), m_other(other), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100ea4fc: a story pilot starts on side 1 at mission 1 */
void AddPilotAction::Run()
{
    ShellPilot *pilot;
    int mode;

    if (m_enabled == 0)
        return;
    mode = m_app->Value(m_value);
    if (mode == 0) {
        pilot = m_app->AddPilot(m_edit->Text(), mode, 1, 1);
    } else {
        int data = m_other->CurrentEntryData();
        int side = m_side->CurrentData();

        pilot = m_app->AddPilot(m_edit->Text(), mode, side, data);
    }
    m_app->SelectPilotRecord(pilot);
}

/* FUNCTION: HGSHELL 0x100ea5b9 */
SelectListPilotAction::SelectListPilotAction(HGApp *app, ShellPairList *list) : m_app(app), m_list(list) {}

/* FUNCTION: HGSHELL 0x100ea608 */
void SelectListPilotAction::Run()
{
    if (m_enabled != 0)
        m_app->SelectPilotRecord(reinterpret_cast<ShellPilot *>(m_list->DataAt(m_list->Selected())));
}

/* FUNCTION: HGSHELL 0x100eaa3f */
SelectedPilotAction::SelectedPilotAction(HGApp *app, ShellPairList *list) : m_app(app), m_list(list) {}

/* FUNCTION: HGSHELL 0x100eaad8 */
void SelectedPilotAction::Run()
{
    if (m_enabled != 0)
        m_app->SelectPilotRecord(reinterpret_cast<ShellPilot *>(m_list->SelectedData()));
}

/* FUNCTION: HGSHELL 0x100eac56 */
DeletePilotAction::DeletePilotAction(HGApp *app, ShellPairList *list) : m_list(list), m_app(app) {}

/* FUNCTION: HGSHELL 0x100eacef: the selected entry's name freed, its pilot deleted, the list redrawn (the file is
 * written when the shell ends) */
void DeletePilotAction::Run()
{
    int *data = nullptr;    /* 1.2: unset when there was no entry to take */
    HgString *name;

    if (m_enabled == 0)
        return;
    name = static_cast<HgString *>(m_list->RemoveItem(m_list->Selected(), &data));
    if (name != nullptr)
        delete name;
    m_app->DeletePilot(reinterpret_cast<ShellPilot *>(data));
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100f09e8 */
FillMissionsAction::FillMissionsAction(HGApp *app, ShellPairList *pilots, ShellPairList *missions)
    : m_app(app), m_pilots(pilots), m_missions(missions), m_last(nullptr)
{
}

/* FUNCTION: HGSHELL 0x100f0a5f: missions 1 .. the pilot's field 10 (the missions open; the table's names through
 * the text table), the one before field 12 (its current mission) selected. Only for a story pilot, and only once
 * per pilot chosen; the table's 39 records bound the list (1.2 read past them for a larger field). */
void FillMissionsAction::Run()
{
    ShellPilot *pilot;
    int open;
    int current;
    int i;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    if (pilot->Mode() == 0 && m_last != pilot) {
        m_last = pilot;
        m_missions->Clear();
        open = pilot->Field(10);
        current = pilot->Field(0xc);
        for (i = 1; i <= open && i < SHELL_MISSION_COUNT; i++)
            m_missions->AddItem(new HgString(g_shellMissions[i].title, g_shellLanguage), new int(i));
        m_missions->Select(current - 1);
        m_missions->Draw();
    }
}

/* FUNCTION: HGSHELL 0x100f0c0f */
ForgetMissionsAction::ForgetMissionsAction(FillMissionsAction *fill) : m_fill(fill) {}

/* FUNCTION: HGSHELL 0x100f0c55 */
void ForgetMissionsAction::Run()
{
    m_fill->Forget();
}

/* FUNCTION: HGSHELL 0x100f4bf8 */
LoadModelsAction::LoadModelsAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100f4c3e: 1.2 loaded the gear models (0x1013804f) of the chosen pilot's faction (models 2,
 * 0x12, 0x22, 0x32, 0x42 for faction 1, else 10, 0x1a, 0x2a, 0x3a, 0x4a) and 0x89, 0x8a, 0x50, 0x8b, 0x8c, 0x79; the
 * gear models are left out */
void LoadModelsAction::Run()
{
    (void)m_app;
}

/* FUNCTION: HGSHELL 0x100ffc4d */
ReadBriefingAction::ReadBriefingAction(HGApp *app, int value) : m_app(app), m_value(value) {}

/* FUNCTION: HGSHELL 0x100ffc9c (a mission number outside the table reads nothing) */
void ReadBriefingAction::Run()
{
    int mission;

    if (m_enabled == 0)
        return;
    mission = m_app->Value(m_value);
    if (mission >= 0 && mission < SHELL_MISSION_COUNT)
        Briefing_Read(g_shellMissions[mission].briefing, m_app->Briefing());
}

/* ---------------------------------------------------------------- the screens */

/*
 * FUNCTION: HGSHELL 0x101490b5: screen 0x13, the new pilot popup: B19UNDER in B19LOCXY's rectangle, keeping the
 * sound loop, with the name field (B19_TEXT, up to 16 bytes, emptied on entering), Accept (the pilot made, written
 * and chosen, back to 0x14; enabled while the name holds more than spaces) and Cancel (back to 0x14).
 */
void HGApp::BuildNewPilotScreen()
{
    PopupScreen *screen;
    ShellEditText *edit;
    ShellButton *accept;
    ShellButton *cancel;
    ShellRect rect;
    ShellRect textRect;

    rect = Shell_PictureRect(0x273);
    screen = new PopupScreen(this, &rect, 0x272, -1, 3, 2);
    m_screens[0x13] = screen;

    rect = Shell_PictureRect(0x274);
    textRect = Shell_PictureRect(0x275);
    edit = new ShellEditText(m_display, &rect, &textRect, 0x274, 0x274, 9, 0xfe, HgString(), 0x10);
    screen->SetItem(0, edit);

    rect = Shell_PictureRect(0x277);
    accept = new ShellButton(2, &rect, m_display, 0x276, 0x277, 0x278, 0x279, 1);
    accept->SetBinding(0, 8, new AddPilotAction(this, edit, nullptr, nullptr, 0x29), 0);
    accept->SetBinding(1, 8, new GotoScreenAction(this, 0x14), 0);
    screen->SetItem(1, accept);

    rect = Shell_PictureRect(0x27b);
    cancel = new ShellButton(1, &rect, m_display, 0x27a, 0x27b, 0x27c, 0x27d, 1);
    cancel->SetBinding(0, 8, new GotoScreenAction(this, 0x14), 0);
    screen->SetItem(2, cancel);

    screen->SetBinding(0, 0, new ClearEditAction(edit), 0);
    screen->SetBinding(1, 0x21, new EnableIfTextAction(edit, accept), 0);
    screen->SetDefaultFocus(edit);
}

/*
 * FUNCTION: HGSHELL 0x10149529: screen 0x14, the story's pilots (B20UNDER, sound loop 6): the pilot list (the
 * story pilots, the chosen one selected; Up / Down move in it), the mission list (the missions open to the selected
 * pilot), then Delete (the question popup 0x48; on yes the pilot is deleted when the screen comes back), New (the
 * new pilot popup 0x13), Accept (the pilot and mission chosen, the briefing read, values 1 / 2 / 0x19 set, then
 * the briefing screen 0xe) and Cancel (back to the title). Accept and Delete are enabled while a pilot is
 * selected. Leaving the screen gives the pilots back from the list.
 */
void HGApp::BuildPilotsScreen()
{
    ItemScreen *screen;
    ShellTextList *pilots;
    ShellTextList *missions;
    ShellButton *remove;
    ShellButton *add;
    ShellButton *accept;
    ShellButton *cancel;
    FillMissionsAction *fill;
    ShellRect rect, inner, up, down, window;

    screen = new ItemScreen(this, 0x27e, 6, 6, 0xb);
    m_screens[0x14] = screen;

    rect = Shell_PictureRect(0x27f);
    inner = Shell_PictureRect(0x286);
    up = Shell_PictureRect(0x280);
    down = Shell_PictureRect(0x283);
    window = Shell_PictureRect(0x287);
    pilots = new ShellTextList(m_display, 0x27f, 0x27f, 0x280, 0x281, 0x282, 0x283, 0x284, 0x285, &rect, &inner, &up,
                               &down, 9, 0xfe, &window);
    screen->SetItem(0, pilots);
    pilots->Select(0);

    rect = Shell_PictureRect(0x288);
    inner = Shell_PictureRect(0x28f);
    up = Shell_PictureRect(0x289);
    down = Shell_PictureRect(0x28c);
    window = Shell_PictureRect(0x290);
    missions = new ShellTextList(m_display, 0x288, 0x288, 0x289, 0x28a, 0x28b, 0x28c, 0x28d, 0x28e, &rect, &inner,
                                 &up, &down, 9, 0xfe, &window);
    screen->SetItem(1, missions);
    missions->Select(0);

    rect = Shell_PictureRect(0x296);
    remove = new ShellButton(2, &rect, m_display, 0x295, 0x296, 0x297, 0x298, 1);
    remove->SetBinding(0, 8, new SetStringAction(this, 0x13, g_textAreYouSureYouWantToDeleteThisGame), 0);
    remove->SetBinding(1, 8, new PushScreenAction(this, 0x48), 0);
    screen->SetItem(2, remove);

    rect = Shell_PictureRect(0x292);
    add = new ShellButton(1, &rect, m_display, 0x291, 0x292, 0x293, 0x294, 1);
    add->SetBinding(0, 8, new GotoScreenAction(this, 0x13), 0);
    screen->SetItem(3, add);

    rect = Shell_PictureRect(0x29a);
    accept = new ShellButton(9, &rect, m_display, 0x299, 0x29a, 0x29b, 0x29c, 1);
    accept->SetBinding(0, 8, new SelectListPilotAction(this, pilots), 0);
    accept->SetBinding(1, 8, new ValueFromListAction(this, missions, 0x1a), 0);
    accept->SetBinding(2, 8, new MissionSceneAction(this, missions, 2), 0);
    accept->SetBinding(3, 8, new ReadBriefingAction(this, 0x1a), 0);
    accept->SetBinding(4, 8, new LoadModelsAction(this), 0);
    accept->SetBinding(5, 8, new SetValueAction(this, 2, 0xf), 0);
    accept->SetBinding(6, 8, new SetValueAction(this, 0x19, -1), 0);
    accept->SetBinding(7, 8, new SetValueAction(this, 1, 0x14), 0);
    accept->SetBinding(8, 8, new GotoScreenAction(this, 0xe), 0);
    screen->SetItem(4, accept);

    rect = Shell_PictureRect(0x29e);
    cancel = new ShellButton(1, &rect, m_display, 0x29d, 0x29e, 0x29f, 0x2a0, 1);
    cancel->SetBinding(0, 8, new GotoScreenAction(this, 0), 0);
    screen->SetItem(5, cancel);

    fill = new FillMissionsAction(this, pilots, missions);
    screen->SetBinding(0, 0, new FillPilotsAction(this, pilots, 0x29), 0);
    screen->SetBinding(1, 0x13, new ScrollListAction(pilots, 1), 0x26);
    screen->SetBinding(2, 0x13, new ScrollListAction(pilots, 0), 0x28);
    screen->SetBinding(3, 2, new IfValueAction(this, 0x2a, 1, new ClearListAction(missions)), 0);
    screen->SetBinding(4, 2, new IfValueAction(this, 0x2a, 1, new DeletePilotAction(this, pilots)), 0);
    screen->SetBinding(5, 2, new IfValueAction(this, 0x2a, 1, new ForgetMissionsAction(fill)), 0);
    screen->SetBinding(6, 0x21, new EnableIfSelectedAction(pilots, accept), 0);
    screen->SetBinding(7, 0x21, new EnableIfSelectedAction(pilots, remove), 0);
    screen->SetBinding(8, 0x21, new SelectedPilotAction(this, pilots), 0);
    screen->SetBinding(9, 0x21, fill, 0);
    screen->SetBinding(10, 1, new DetachListAction(pilots), 0);
    screen->SetDefaultFocus(pilots);
}
