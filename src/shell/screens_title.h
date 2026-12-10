/*
 * The title screen's own actions (HGSHELL 1.2): leaving the game, and choosing the pilot of the mode picked.
 */
#ifndef HG_SHELL_SCREENS_TITLE_H
#define HG_SHELL_SCREENS_TITLE_H

#include "framework.h"

class HGApp;

/* the rectangle a picture resource is drawn in: its words 3 .. 6 (1.2 passed their address in the table) */
ShellRect Shell_PictureRect(int resource);

/* Asks the shell to end (0x100df62f, method table 0x101ae1e8, 0x10 bytes). */
class QuitAction : public ShellAction {
public:
    explicit QuitAction(HGApp *app);   // 0x100df62f
    void Run() override;               // 0x100df675

private:
    HGApp *m_app;   // +0x0c
};

/* Chooses the pilot last chosen in the mode held in one of the app's values (0x100eabb6, method table 0x101ae3a8,
 * 0x14 bytes). */
class SelectModePilotAction : public ShellAction {
public:
    SelectModePilotAction(HGApp *app, int value);   // 0x100eabb6
    void Run() override;                            // 0x100eac05

private:
    HGApp *m_app;   // +0x0c
    int m_value;    // +0x10
};

#endif
