/*
 * The cockpit controls screens, ported from HGSHELL 1.2: screen 0x41 (Cockpit Controls, B65), reached from the Esc
 * popup's "controls" button (which sets value 0x1e to 1 first), its edit popup 0x42 (B66), and the two message
 * popups it opens over itself: 0x47 (a message with OK, B71) and 0x48 (a yes / no question, B72), whose text is
 * application string 0x13.
 *
 * Values used: 0x1e 1 when the screen is entered from the Esc popup (the devices, the configurations and the
 * actions are read afresh), 0 when it comes back from its edit popup; 0x1f / 0x20 / 0x21 the device, category and
 * action being edited; 0x22 / 0x23 hgsnd.cfg's +0x64 / +0x68 as they were on entering (put back by Cancel); 0x2a
 * the question popup's answer (1 yes); 0x2b 1 when a click changed the current configuration.
 */
#include "controls.h"
#include "display.h"
#include "hgapp.h"
#include "items.h"
#include "screens_title.h"
#include "text.h"
#include "texts.h"

/*
 * FUNCTION: HGSHELL 0x10166899: screen 0x41 over B65UNDER, keeping the sound loop. Its items: the category list
 * (View, Movement, Targeting, Weapons), the device list, the action list (action, modifiers, key), the force
 * feedback and B65AC spinners (On / Off, hgsnd.cfg +0x68 / +0x64), the configuration spinner, then the buttons
 * Save (and the "saved" message), Delete (after the question), Restore (the default keys), Edit (popup 0x42),
 * Accept (inputw.map and CURRENT.CCT written, back to the screen in value 3) and Cancel (the two switches put back,
 * back). The items laid over the spinners and the Save / Delete buttons hold the bindings that follow their clicks
 * (and the buttons' state as the pointer comes over them).
 */
void HGApp::BuildControlsScreen()
{
    ItemScreen *screen;
    ShellTextList *categories;
    ShellTextList *devices;
    ShellColumnList *actions;
    ShellSpin *feedback;
    ShellSpin *centering;
    ShellConfigSpin *config;
    ShellProxyItem *proxy;
    ShellButton *save;
    ShellButton *remove;
    ShellButton *restore;
    ShellButton *edit;
    ShellButton *accept;
    ShellButton *cancel;
    ShellRect rect, inner, up, down, window, column0, column1, column2;

    screen = new ItemScreen(this, 0x5ef, -1, 0x11, 0x10);
    m_screens[0x41] = screen;

    rect = Shell_PictureRect(0x5fc);
    inner = Shell_PictureRect(0x604);
    up = Shell_PictureRect(0x5fd);
    down = Shell_PictureRect(0x600);
    window = Shell_PictureRect(0x603);
    categories = new ShellTextList(m_display, 0x5fc, 0x5fc, 0x5fd, 0x5fe, 0x5ff, 0x600, 0x601, 0x602, &rect, &inner,
                                   &up, &down, 9, 0xfe, &window);
    categories->AddItem(new HgString("View", g_shellLanguage), new int(1));
    categories->AddItem(new HgString("Movement", g_shellLanguage), new int(2));
    categories->AddItem(new HgString("Targeting", g_shellLanguage), new int(3));
    categories->AddItem(new HgString("Weapons", g_shellLanguage), new int(4));
    screen->SetItem(0, categories);

    rect = Shell_PictureRect(0x605);
    inner = Shell_PictureRect(0x60d);
    up = Shell_PictureRect(0x606);
    down = Shell_PictureRect(0x609);
    window = Shell_PictureRect(0x60c);
    devices = new ShellTextList(m_display, 0x605, 0x605, 0x606, 0x607, 0x608, 0x609, 0x60a, 0x60b, &rect, &inner, &up,
                                &down, 9, 0xfe, &window);
    screen->SetItem(1, devices);

    rect = Shell_PictureRect(0x5f0);
    inner = Shell_PictureRect(0x5f8);
    up = Shell_PictureRect(0x5f1);
    down = Shell_PictureRect(0x5f4);
    window = Shell_PictureRect(0x5f7);
    column0 = Shell_PictureRect(0x5f9);
    column1 = Shell_PictureRect(0x5fa);
    column2 = Shell_PictureRect(0x5fb);
    actions = new ShellColumnList(m_display, 0x5f0, 0x5f0, 0x5f1, 0x5f2, 0x5f3, 0x5f4, 0x5f5, 0x5f6, &rect, &inner,
                                  &up, &down, 9, 0xfe, &window, &column0, &column1, &column2, 1);
    screen->SetItem(2, actions);

    {
        ShellRect text = Shell_PictureRect(0x60f);
        ShellRect left = Shell_PictureRect(0x611);
        ShellRect right = Shell_PictureRect(0x615);

        rect = Shell_PictureRect(0x60e);
        feedback = new ShellSpin(&rect, m_display, 0x60e, 0x60e, 0x611, 0x612, 0x613, 0x615, 0x616, 0x617, &text,
                                 &left, &right, HgString(), HgString(), 9, 0xfe);
    }
    feedback->Add(HgString("On", g_shellLanguage), 1);
    feedback->Add(HgString("Off", g_shellLanguage), 0);
    proxy = new ShellProxyItem(feedback, 1, &rect, 0);
    proxy->SetBinding(0, 8, new FeedbackFromSpinAction(this, feedback), 0);
    screen->SetItem(3, proxy);
    screen->SetItem(4, feedback);

    {
        ShellRect text = Shell_PictureRect(0x619);
        ShellRect left = Shell_PictureRect(0x61b);
        ShellRect right = Shell_PictureRect(0x61f);

        rect = Shell_PictureRect(0x618);
        centering = new ShellSpin(&rect, m_display, 0x618, 0x618, 0x61b, 0x61c, 0x61d, 0x61f, 0x620, 0x621, &text,
                                  &left, &right, HgString(), HgString(), 9, 0xfe);
    }
    centering->Add(HgString("On", g_shellLanguage), 1);
    centering->Add(HgString("Off", g_shellLanguage), 0);
    proxy = new ShellProxyItem(centering, 1, &rect, 0);
    proxy->SetBinding(0, 8, new CenteringFromSpinAction(this, centering), 0);
    screen->SetItem(5, proxy);
    screen->SetItem(6, centering);

    {
        ShellRect text = Shell_PictureRect(0x623);
        ShellRect left = Shell_PictureRect(0x625);
        ShellRect right = Shell_PictureRect(0x629);

        rect = Shell_PictureRect(0x622);
        config = new ShellConfigSpin(&rect, this, 0x622, 0x622, 0x625, 0x626, 0x627, 0x629, 0x62a, 0x62b, &text,
                                     &left, &right, 9, 0xfe);
    }
    proxy = new ShellProxyItem(config, 4, &rect, 0);
    proxy->SetBinding(0, 8, new ConfigChangedAction(this, config, 0x2b), 0);
    proxy->SetBinding(1, 8, new IfValueAction(this, 0x2b, 1, new ConfigLoadChangedAction(config)), 0);
    proxy->SetBinding(2, 8, new IfValueAction(this, 0x2b, 1, new FillActionsAction(this, devices, categories, actions)), 0);
    proxy->SetBinding(3, 8, new SpinsFromSettingsAction(this, feedback, centering), 0);
    screen->SetItem(7, proxy);
    screen->SetItem(8, config);

    rect = Shell_PictureRect(0x62d);
    save = new ShellButton(3, &rect, m_display, 0x62c, 0x62d, 0x62e, 0x62f, 1);
    save->SetBinding(0, 8, new ConfigSaveAction(config), 0);
    save->SetBinding(1, 8, new SetStringAction(this, 0x13, g_textTheNewCockpitConfigurationHasBeenSaved), 0);
    save->SetBinding(2, 8, new PushScreenAction(this, 0x47), 0);
    proxy = new ShellProxyItem(save, 1, &rect, 1);
    proxy->SetBinding(0, 5, new ConfigButtonAction(config, save, 0), 0);
    screen->SetItem(9, proxy);
    screen->SetItem(10, save);

    rect = Shell_PictureRect(0x631);
    remove = new ShellButton(2, &rect, m_display, 0x630, 0x631, 0x632, 0x633, 1);
    remove->SetBinding(0, 8, new SetStringAction(this, 0x13, g_textAreYouSureYouWantToDeleteThisConfigurati), 0);
    remove->SetBinding(1, 8, new PushScreenAction(this, 0x48), 0);
    proxy = new ShellProxyItem(remove, 1, &rect, 1);
    proxy->SetBinding(0, 5, new ConfigButtonAction(config, remove, 1), 0);
    screen->SetItem(11, proxy);
    screen->SetItem(12, remove);

    rect = Shell_PictureRect(0x635);
    restore = new ShellButton(2, &rect, m_display, 0x634, 0x635, 0x636, 0x637, 1);
    restore->SetBinding(0, 8, new ResetControlsAction(this), 0);
    restore->SetBinding(1, 8, new FillActionsAction(this, devices, categories, actions), 0);
    screen->SetItem(13, restore);

    rect = Shell_PictureRect(0x639);
    edit = new ShellButton(4, &rect, m_display, 0x638, 0x639, 0x63a, 0x63b, 1);
    edit->SetBinding(0, 8, new ValueFromListAction(this, devices, 0x1f), 0);
    edit->SetBinding(1, 8, new ValueFromListAction(this, categories, 0x20), 0);
    edit->SetBinding(2, 8, new ValueFromListAction(this, actions, 0x21), 0);
    edit->SetBinding(3, 8, new GotoScreenAction(this, 0x42), 0);
    screen->SetItem(14, edit);

    rect = Shell_PictureRect(0x63d);
    accept = new ShellButton(3, &rect, m_display, 0x63c, 0x63d, 0x63e, 0x63f, 1);
    accept->SetBinding(0, 8, new WriteInputMapAction(this), 0);
    accept->SetBinding(1, 8, new ConfigSaveCurrentAction(config), 0);
    accept->SetBinding(2, 8, new GotoValueAction(this, 3), 0);
    screen->SetItem(15, accept);

    rect = Shell_PictureRect(0x641);
    cancel = new ShellButton(2, &rect, m_display, 0x640, 0x641, 0x642, 0x643, 1);
    cancel->SetBinding(0, 8, new RestoreSettingsAction(this, 0x23, 0x22), 0);
    cancel->SetBinding(1, 8, new GotoValueAction(this, 3), 0);
    screen->SetItem(16, cancel);

    screen->SetBinding(0, 0, new SetValueAction(this, 0x2a, 0), 0);
    screen->SetBinding(1, 0, new IfValueAction(this, 0x1e, 1, new KeepSettingsAction(this, 0x23, 0x22)), 0);
    screen->SetBinding(2, 0, new IfValueAction(this, 0x1e, 1, new FillDevicesAction(this, devices)), 0);
    screen->SetBinding(3, 0, new IfValueAction(this, 0x1e, 1, new ConfigListAction(config)), 0);
    screen->SetBinding(4, 0, new IfValueAction(this, 0x1e, 1, new ConfigLoadAction(config)), 0);
    screen->SetBinding(5, 0, new IfValueAction(this, 0x1e, 1, new FillActionsAction(this, devices, categories, actions)), 0);
    screen->SetBinding(6, 0, new IfValueAction(this, 0x1e, 0, new UpdateActionRowAction(this, devices, categories, actions)), 0);
    screen->SetBinding(7, 0, new IfValueAction(this, 0x1e, 0, new ConfigProtectAction(config)), 0);
    screen->SetBinding(8, 0, new SetValueAction(this, 0x1e, 0), 0);
    screen->SetBinding(9, 0x21, new RefreshActionsAction(this, devices, categories, actions), 0);
    screen->SetBinding(10, 0x21, new EditButtonAction(this, devices, categories, actions, edit), 0);
    screen->SetBinding(11, 0, new SpinsFromSettingsAction(this, feedback, centering), 0);
    screen->SetBinding(12, 2, new IfValueAction(this, 0x2a, 1, new ConfigDeleteAction(config)), 0);
    screen->SetBinding(13, 2, new IfValueAction(this, 0x2a, 1, new FillActionsAction(this, devices, categories, actions)), 0);
    screen->SetBinding(14, 2, new IfValueAction(this, 0x2a, 1, new SpinsFromSettingsAction(this, feedback, centering)), 0);
    screen->SetBinding(15, 2, new SetValueAction(this, 0x2a, 0), 0);
}

/*
 * FUNCTION: HGSHELL 0x101690f9: screen 0x42, B66UNDER in B66_LOC_'s rectangle over screen 0x41: the modifier list
 * and the key (button, axis) list of the action being edited (values 0x1f / 0x20 / 0x21), filled on entering; OK
 * stores the choice in the device record, OK and Cancel go back to screen 0x41.
 */
void HGApp::BuildControlsEditScreen()
{
    PopupScreen *screen;
    ShellTextList *modifiers;
    ShellTextList *keys;
    ShellButton *button;
    ShellRect rect, inner, up, down, window;

    rect = Shell_PictureRect(0x645);
    screen = new PopupScreen(this, &rect, 0x644, -1, 4, 1);
    m_screens[0x42] = screen;

    rect = Shell_PictureRect(0x646);
    inner = Shell_PictureRect(0x64e);
    up = Shell_PictureRect(0x647);
    down = Shell_PictureRect(0x64a);
    window = Shell_PictureRect(0x64d);
    modifiers = new ShellTextList(m_display, 0x646, 0x646, 0x647, 0x648, 0x649, 0x64a, 0x64b, 0x64c, &rect, &inner,
                                  &up, &down, 9, 0xfe, &window);
    screen->SetItem(0, modifiers);

    rect = Shell_PictureRect(0x64f);
    inner = Shell_PictureRect(0x657);
    up = Shell_PictureRect(0x650);
    down = Shell_PictureRect(0x653);
    window = Shell_PictureRect(0x656);
    keys = new ShellTextList(m_display, 0x64f, 0x64f, 0x650, 0x651, 0x652, 0x653, 0x654, 0x655, &rect, &inner, &up,
                             &down, 9, 0xfe, &window);
    screen->SetItem(1, keys);

    rect = Shell_PictureRect(0x659);
    button = new ShellButton(2, &rect, m_display, 0x658, 0x659, 0x65a, 0x65b, 1);     /* OK */
    button->SetBinding(0, 8, new StoreKeyChoiceAction(this, keys, modifiers, 0x1f, 0x20, 0x21), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 0x41), 0);
    screen->SetItem(2, button);

    rect = Shell_PictureRect(0x65d);
    button = new ShellButton(1, &rect, m_display, 0x65c, 0x65d, 0x65e, 0x65f, 1);     /* cancel */
    button->SetBinding(0, 8, new GotoScreenAction(this, 0x41), 0);
    screen->SetItem(3, button);

    screen->SetBinding(0, 0, new FillKeyChoicesAction(this, keys, modifiers, 0x1f, 0x20, 0x21), 0);
}

/* FUNCTION: HGSHELL 0x1016a8a9: screen 0x47, B71UNDER in B71_LOC_'s rectangle: string 0x13 centred over B71_TEXT,
 * and a button that closes the popup */
void HGApp::BuildMessageScreen()
{
    PopupScreen *screen;
    ShellTextItem *text;
    ShellButton *button;
    ShellRect rect;
    ShellRect textRect;

    rect = Shell_PictureRect(0x680);
    screen = new PopupScreen(this, &rect, 0x67f, -1, 2, 1);
    m_screens[0x47] = screen;

    rect = Shell_PictureRect(0x681);
    textRect = Shell_PictureRect(0x682);
    text = new ShellTextItem(m_display, 0x681, &rect, &textRect, 9, 0xfe);
    text->SetCentered(1);
    screen->SetItem(0, text);

    rect = Shell_PictureRect(0x684);
    button = new ShellButton(1, &rect, m_display, 0x683, 0x684, 0x685, 0x686, 1);
    button->SetBinding(0, 8, new PopScreenAction(this), 0);
    screen->SetItem(1, button);

    screen->SetBinding(0, 0, new TextFromStringAction(text, this, 0x13), 0);
}

/* FUNCTION: HGSHELL 0x1016aae2: screen 0x48, B72UNDER in B72_LOC_'s rectangle: string 0x13 centred over B72_TEXT;
 * Accept sets value 0x2a to 1, Abort to 0, and both close the popup */
void HGApp::BuildQuestionScreen()
{
    PopupScreen *screen;
    ShellTextItem *text;
    ShellButton *button;
    ShellRect rect;
    ShellRect textRect;

    rect = Shell_PictureRect(0x688);
    screen = new PopupScreen(this, &rect, 0x687, -1, 3, 1);
    m_screens[0x48] = screen;

    rect = Shell_PictureRect(0x689);
    textRect = Shell_PictureRect(0x68a);
    text = new ShellTextItem(m_display, 0x689, &rect, &textRect, 9, 0xfe);
    text->SetCentered(1);
    screen->SetItem(0, text);

    rect = Shell_PictureRect(0x68c);
    button = new ShellButton(2, &rect, m_display, 0x68b, 0x68c, 0x68d, 0x68e, 1);     /* accept */
    button->SetBinding(0, 8, new SetValueAction(this, 0x2a, 1), 0);
    button->SetBinding(1, 8, new PopScreenAction(this), 0);
    screen->SetItem(1, button);

    rect = Shell_PictureRect(0x690);
    button = new ShellButton(2, &rect, m_display, 0x68f, 0x690, 0x691, 0x692, 1);     /* abort */
    button->SetBinding(0, 8, new SetValueAction(this, 0x2a, 0), 0);
    button->SetBinding(1, 8, new PopScreenAction(this), 0);
    screen->SetItem(2, button);

    screen->SetBinding(0, 0, new TextFromStringAction(text, this, 0x13), 0);
}
