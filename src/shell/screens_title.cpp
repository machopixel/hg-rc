/*
 * The title screen (screen 0) and its actions (screens_title.h), ported from HGSHELL 1.2.
 */
#include "display.h"
#include "hgapp.h"
#include "items.h"
#include "res_tables.h"
#include "screens_title.h"

/* FUNCTION: HGSHELL 0x100df62f */
QuitAction::QuitAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100df675 */
void QuitAction::Run()
{
    if (m_enabled != 0)
        m_app->AskQuit();
}

/* FUNCTION: HGSHELL 0x100eabb6 */
SelectModePilotAction::SelectModePilotAction(HGApp *app, int value) : m_app(app), m_value(value) {}

/* FUNCTION: HGSHELL 0x100eac05 */
void SelectModePilotAction::Run()
{
    if (m_enabled != 0)
        m_app->SelectModePilot(m_app->Value(m_value));
}

ShellRect Shell_PictureRect(int resource)
{
    const int32_t *w = g_shellResTable[resource].words;

    return ShellRect{w[3], w[4], w[5], w[6]};
}

/* FUNCTION: HGSHELL 0x101391b8: screen 0, the title: background B00UNDER, sound loop 6, the buttons story, tour,
 * training, multiplayer and exit. Value 0x29 holds the mode picked (0 story, 1 tour, 2 multiplayer). */
void HGApp::BuildTitleScreen()
{
    ItemScreen *screen;
    ShellButton *button;
    ShellRect rect;

    screen = new ItemScreen(this, 0, 6, 5, 1);
    m_screens[0] = screen;

    rect = Shell_PictureRect(2);
    button = new ShellButton(2, &rect, m_display, 1, 2, 3, 4, 1);   /* story */
    button->SetBinding(0, 8, new SetValueAction(this, 0x29, 0), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 0x14), 0);
    screen->SetItem(0, button);

    rect = Shell_PictureRect(6);
    button = new ShellButton(2, &rect, m_display, 5, 6, 7, 8, 1);   /* tour */
    button->SetBinding(0, 8, new SetValueAction(this, 0x29, 1), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(1, button);

    rect = Shell_PictureRect(10);
    button = new ShellButton(1, &rect, m_display, 9, 10, 0xb, 0xc, 1);   /* training */
    button->SetBinding(0, 8, new GotoScreenAction(this, 0x10), 0);
    screen->SetItem(2, button);

    rect = Shell_PictureRect(14);
    button = new ShellButton(3, &rect, m_display, 0xd, 0xe, 0xf, 0x10, 1);   /* multiplayer */
    button->SetBinding(0, 8, new SetValueAction(this, 0x29, 2), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 0x1a, 0x22), 0);
    button->SetBinding(2, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(3, button);

    rect = Shell_PictureRect(18);
    button = new ShellButton(1, &rect, m_display, 0x11, 0x12, 0x13, 0x14, 1);   /* exit */
    button->SetBinding(0, 8, new QuitAction(this), 0);
    screen->SetItem(4, button);

    screen->SetBinding(0, 1, new SelectModePilotAction(this, 0x29), 0);
}
