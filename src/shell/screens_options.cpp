/*
 * The Esc popup (screen 0x3f), ported from HGSHELL 1.2. Esc on most screens opens it (ShellMain's Esc table: the
 * screen left is kept in value 3); its "controls" button is the way to the cockpit controls (screen 0x41).
 */
#include "display.h"
#include "hgapp.h"
#include "items.h"
#include "screens_title.h"

/* FUNCTION: HGSHELL 0x10163311: screen 0x3f, B63 in B63_LOC_'s rectangle (192, 78) - (447, 400), keeping the sound
 * loop. Its buttons: credits (screen 0x43), environment (value 0x1e = 0, screen 0x40, combat variables), controls
 * (value 0x1e = 1, screen 0x41, cockpit controls), return (the session ended, then the title), quit, and cancel
 * (back to the screen in value 3). The buttons' rectangles are from the popup's corner (PopupScreen::SetItem). */
void HGApp::BuildOptionsScreen()
{
    PopupScreen *screen;
    ShellButton *button;
    ShellRect rect;

    rect = Shell_PictureRect(0x557);
    screen = new PopupScreen(this, &rect, 0x556, -1, 6, 0);
    m_screens[0x3f] = screen;

    rect = Shell_PictureRect(0x559);
    button = new ShellButton(1, &rect, m_display, 0x558, 0x559, 0x55a, 0x55b, 1);   /* credits */
    button->SetBinding(0, 8, new GotoScreenAction(this, 0x43), 0);
    screen->SetItem(0, button);

    rect = Shell_PictureRect(0x55d);
    button = new ShellButton(2, &rect, m_display, 0x55c, 0x55d, 0x55e, 0x55f, 1);   /* environment */
    button->SetBinding(0, 8, new SetValueAction(this, 0x1e, 0), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 0x40), 0);
    screen->SetItem(1, button);

    rect = Shell_PictureRect(0x561);
    button = new ShellButton(2, &rect, m_display, 0x560, 0x561, 0x562, 0x563, 1);   /* controls */
    button->SetBinding(0, 8, new SetValueAction(this, 0x1e, 1), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 0x41), 0);
    screen->SetItem(2, button);

    rect = Shell_PictureRect(0x565);
    button = new ShellButton(2, &rect, m_display, 0x564, 0x565, 0x566, 0x567, 1);   /* return */
    button->SetBinding(0, 8, new EndSessionAction(m_net), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 0), 0);
    screen->SetItem(3, button);

    rect = Shell_PictureRect(0x569);
    button = new ShellButton(1, &rect, m_display, 0x568, 0x569, 0x56a, 0x56b, 1);   /* quit */
    button->SetBinding(0, 8, new QuitAction(this), 0);
    screen->SetItem(4, button);

    rect = Shell_PictureRect(0x56d);
    button = new ShellButton(1, &rect, m_display, 0x56c, 0x56d, 0x56e, 0x56f, 1);   /* cancel */
    button->SetBinding(0, 8, new GotoValueAction(this, 3), 0);
    screen->SetItem(5, button);
}
