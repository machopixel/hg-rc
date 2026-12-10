/*
 * The Esc popup's other two screens, ported from HGSHELL 1.2: screen 0x40 (Combat Variables, B64), reached from the
 * popup's "environment" button (which sets value 0x1e to 0 first), with the popup it opens, 0x44 (B68, over it,
 * when the switch lets the player change the detail settings), and screen 0x43 (the credits, B67), reached from
 * the popup's "credits" button. Both go back to the screen in value 3 (the one Esc was pressed on).
 *
 * Values used by screen 0x40: 0x1e 0 on coming from the Esc popup (the spinners are read from the settings and the
 * switch turned on), 1 once the screen was entered (coming back from popup 0x44); 0x2b 1 while the switch is off
 * (the detail spinners' arrows shown), and on Accept 1 when the graphics type changed (the restart warning, popup
 * 0x47, then back).
 */
#include "controls.h"
#include "display.h"
#include "environment.h"
#include "hgapp.h"
#include "items.h"
#include "screens_title.h"
#include "text.h"
#include "texts.h"

/* 1.2 0x102583f8: a new line, made at load (0x1012afd0) */
static const HgString g_textNewLine('\n');

/* one of the screen's spinners: its pictures and rectangles are the ten resources from base (the spinner, its text,
 * then the left and right arrows: their normal, under-the-pointer and pressed pictures) */
static ShellSpin *MakeSpin(ShellDisplay *display, int base)
{
    ShellRect rect = Shell_PictureRect(base);
    ShellRect text = Shell_PictureRect(base + 1);
    ShellRect left = Shell_PictureRect(base + 3);
    ShellRect right = Shell_PictureRect(base + 7);

    return new ShellSpin(&rect, display, base, base, base + 3, base + 4, base + 5, base + 7, base + 8, base + 9,
                         &text, &left, &right, HgString(), HgString(), 9, 0xfe);
}

/* an "Off" / "On" spinner with the numbers off and off + 1 */
static ShellSpin *MakeOffOnSpin(ShellDisplay *display, int base, int off)
{
    ShellSpin *spin = MakeSpin(display, base);

    spin->Add(HgString("Off", g_shellLanguage), off);
    spin->Add(HgString("On", g_shellLanguage), off + 1);
    return spin;
}

/*
 * FUNCTION: HGSHELL 0x10163a91: screen 0x40 over B64UNDER, keeping the sound loop. Its items: the eleven spinners
 * (environment.h: the graphics type, filled from the renderer plugins found at start; the difficulty and two
 * switches stored in hgdif.cfg; the seven detail settings and the speakers stored in hgsnd.cfg), the switch B64OVER
 * with the item laid over it that holds what follows its clicks (value 0x2b from it, the detail spinners' arrows
 * from 0x2b, popup 0x44 when it was turned off), then the buttons Default (the detail spinners by the processor's
 * speed), Accept (the settings stored; the restart warning when the graphics type changed, else back to the screen
 * in value 3) and Cancel (the spinners read back, back).
 */
void HGApp::BuildCombatScreen()
{
    ItemScreen *screen;
    CombatSpins spins;
    ShellToggle *toggle;
    ShellProxyItem *proxy;
    ShellButton *button;
    ShellRect rect;
    int i;

    screen = new ItemScreen(this, 0x570, -1, 0x10, 0xb);
    m_screens[0x40] = screen;

    spins.spin[0] = MakeSpin(m_display, 0x571);     /* graphics type */
    /* 1.2 added one entry per renderer plugin found at start (m_pluginCount, records of 0x124 bytes from +0x181de:
     * the name, the kind at +0x120): "Software 640" (-2) for kind 0, the name with -3 for kind 1, the name with the
     * plugin's number for kind 2. There are none in this port, so the spinner stays empty. */
    screen->SetItem(0, spins.spin[0]);

    spins.spin[1] = MakeSpin(m_display, 0x57b);     /* difficulty */
    spins.spin[1]->Add(HgString("Low", g_shellLanguage), 0);
    spins.spin[1]->Add(HgString("Normal", g_shellLanguage), 1);
    spins.spin[1]->Add(HgString("High", g_shellLanguage), 2);
    screen->SetItem(1, spins.spin[1]);

    spins.spin[2] = MakeOffOnSpin(m_display, 0x585, 3);
    screen->SetItem(2, spins.spin[2]);
    spins.spin[3] = MakeOffOnSpin(m_display, 0x58f, 5);
    screen->SetItem(3, spins.spin[3]);
    spins.spin[4] = MakeOffOnSpin(m_display, 0x599, 7);
    screen->SetItem(4, spins.spin[4]);
    spins.spin[5] = MakeOffOnSpin(m_display, 0x5a3, 9);
    screen->SetItem(5, spins.spin[5]);
    spins.spin[6] = MakeOffOnSpin(m_display, 0x5ad, 0xb);
    screen->SetItem(6, spins.spin[6]);
    spins.spin[7] = MakeOffOnSpin(m_display, 0x5b7, 0xd);
    screen->SetItem(7, spins.spin[7]);
    spins.spin[8] = MakeOffOnSpin(m_display, 0x5c1, 0x13);
    screen->SetItem(8, spins.spin[8]);
    spins.spin[9] = MakeOffOnSpin(m_display, 0x5cb, 0x15);
    screen->SetItem(9, spins.spin[9]);

    spins.spin[10] = MakeSpin(m_display, 0x5d5);    /* speakers */
    spins.spin[10]->Add(HgString("Off", g_shellLanguage), 0x17);
    spins.spin[10]->Add(HgString("Headphones", g_shellLanguage), 0x18);
    spins.spin[10]->Add(HgString("Mono Speakers", g_shellLanguage), 0x19);
    spins.spin[10]->Add(HgString("Quad Speakers", g_shellLanguage), 0x1a);
    spins.spin[10]->Add(HgString("Stereo Speakers", g_shellLanguage), 0x1b);
    spins.spin[10]->Add(HgString("Surround Speakers", g_shellLanguage), 0x1c);
    screen->SetItem(10, spins.spin[10]);

    rect = Shell_PictureRect(0x5e4);
    toggle = new ShellToggle(m_display, 0x5e4, 0x5e5, 0x5e6, 0x5e6, &rect);
    proxy = new ShellProxyItem(toggle, 9, &rect, 0);
    proxy->SetBinding(0, 8, new ValueFromToggleAction(this, 0x2b, toggle), 0);
    for (i = 0; i < 7; i++)
        proxy->SetBinding(1 + i, 8, new SpinArrowsAction(spins.spin[4 + i], this, 0x2b), 0);
    proxy->SetBinding(8, 8, new IfNonzeroAction(this, 0x2b, new GotoScreenAction(this, 0x44)), 0);
    screen->SetItem(11, proxy);
    screen->SetItem(12, toggle);

    rect = Shell_PictureRect(0x5e0);
    button = new ShellButton(1, &rect, m_display, 0x5df, 0x5e0, 0x5e1, 0x5e2, 1);     /* default */
    button->SetBinding(0, 8, new DetailDefaultsAction(spins.spin[4], spins.spin[5], spins.spin[6], spins.spin[7],
                                                      spins.spin[8], spins.spin[9], spins.spin[10]), 0);
    screen->SetItem(13, button);

    rect = Shell_PictureRect(0x5e8);
    button = new ShellButton(5, &rect, m_display, 0x5e7, 0x5e8, 0x5e9, 0x5ea, 1);     /* accept */
    button->SetBinding(0, 8, new GraphicsChangedAction(this, 0x2b, spins.spin[0]), 0);
    button->SetBinding(1, 8, new StoreCombatAction(this, spins), 0);
    button->SetBinding(2, 8, new IfValueAction(this, 0x2b, 1, new SetStringAction(this, 0x13,
                                               g_textWARNINGYouShouldExitHeavyGearAndRestartT)), 0);
    button->SetBinding(3, 8, new IfValueAction(this, 0x2b, 1, new PushScreenAction(this, 0x47)), 0);
    button->SetBinding(4, 8, new IfValueAction(this, 0x2b, 0, new GotoValueAction(this, 3)), 0);
    screen->SetItem(14, button);

    rect = Shell_PictureRect(0x5ec);
    button = new ShellButton(2, &rect, m_display, 0x5eb, 0x5ec, 0x5ed, 0x5ee, 1);     /* cancel */
    button->SetBinding(0, 8, new LoadCombatAction(this, spins), 0);
    button->SetBinding(1, 8, new GotoValueAction(this, 3), 0);
    screen->SetItem(15, button);

    for (i = 0; i < 7; i++)
        screen->SetBinding(i, 0, new SpinArrowsAction(spins.spin[4 + i], this, 0x1e), 0);
    screen->SetBinding(7, 0, new IfValueAction(this, 0x1e, 0, new LoadCombatAction(this, spins)), 0);
    screen->SetBinding(8, 0, new IfValueAction(this, 0x1e, 0, new SetToggleAction(toggle, 1)), 0);
    screen->SetBinding(9, 0, new SetValueAction(this, 0x1e, 1), 0);
    screen->SetBinding(10, 2, new GotoValueAction(this, 3), 0);
}

/* FUNCTION: HGSHELL 0x10169812: screen 0x44, B68UNDER in B68_LOC_'s rectangle over screen 0x40, and a button that
 * goes back to it */
void HGApp::BuildOverrideScreen()
{
    PopupScreen *screen;
    ShellButton *button;
    ShellRect rect;

    rect = Shell_PictureRect(0x668);
    screen = new PopupScreen(this, &rect, 0x667, -1, 1, 0);
    m_screens[0x44] = screen;

    rect = Shell_PictureRect(0x66a);
    button = new ShellButton(1, &rect, m_display, 0x669, 0x66a, 0x66b, 0x66c, 1);     /* continue */
    button->SetBinding(0, 8, new GotoScreenAction(this, 0x40), 0);
    screen->SetItem(0, button);
}

/* FUNCTION: HGSHELL 0x10169569: screen 0x43 over B67UNDER, keeping the sound loop: the credits (each line through
 * the text table, a new line after each) scrolling up through B67_TEXT, 2 pixels every 20 ms (timer 0x16), and a
 * button back to the screen in value 3 */
void HGApp::BuildCreditsScreen()
{
    ItemScreen *screen;
    ShellButton *button;
    ShellScrollText *credits;
    HgString text;
    ShellRect rect;
    ShellRect textRect;

    screen = new ItemScreen(this, 0x660, -1, 2, 0);
    m_screens[0x43] = screen;

    rect = Shell_PictureRect(0x664);
    button = new ShellButton(1, &rect, m_display, 0x663, 0x664, 0x665, 0x666, 1);     /* cancel */
    button->SetBinding(0, 8, new GotoValueAction(this, 3), 0);
    screen->SetItem(0, button);

    /* each line through the text table (0x1018c0e5, the same lookup as 0x1018c099) */
    for (int i = 0; g_shellCredits[i][0] != '|'; i++)
        text += HgString(Text_Lookup(g_shellText, g_shellCredits[i]), g_shellLanguage) + g_textNewLine;
    rect = Shell_PictureRect(0x661);
    textRect = Shell_PictureRect(0x662);
    credits = new ShellScrollText(m_display, 0x661, &rect, &textRect, 9, 0xfe, text, 0x16, 0x14, 0, -2);
    screen->SetItem(1, credits);
}
