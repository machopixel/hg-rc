/*
 * The shell's start screens (1.2): the movie screen class (0x100292f6), the action-list screen class (0x10028c0c)
 * and the CD check's action (0x100fc721).
 */
#ifndef HG_SHELL_SCREENS_START_H
#define HG_SHELL_SCREENS_START_H

#include "framework.h"

/* A screen that plays one movie, then goes to another screen (0x100292f6, method table 0x101a7d80, 0x18 bytes). */
class MovieScreen : public ShellScreen {
public:
    MovieScreen(ShellApp *app, int movie, int next);   // 0x100292f6
    ~MovieScreen() override;                           // 0x10029490
    void Enter() override;                             // 0x10029362
    void Leave() override;                             // 0x10029386: nothing
    void Event(ShellEvent *event) override;            // 0x10029391
    void Redraw() override;                            // 0x100293e6: nothing

private:
    int m_movie;   // +0x10 resource number
    int m_next;    // +0x14 screen after the movie
};

/* A screen that only runs its actions when shown (0x10028c0c, method table 0x101a7d20, 0x18 bytes). */
class ActionScreen : public ShellScreen {
public:
    ActionScreen(ShellApp *app, int count);            // 0x10028c0c
    ~ActionScreen() override;                          // 0x10028cd5
    void Enter() override;                             // 0x10028d9f
    void Leave() override;                             // 0x10028e00: nothing
    void Event(ShellEvent *event) override;            // 0x10028e16: nothing
    void Redraw() override;                            // 0x10028e0b: nothing
    int Ready() override;                              // 0x10028e83
    virtual void SetAction(int index, ShellAction *action); // slot 0x24, 0x10028e23

private:
    int m_count;               // +0x10
    ShellAction **m_actions;   // +0x14
};

/* The CD check (0x100fc721, method table 0x101ae8a8, 0x1c bytes): finds the movies' folder and goes to one screen,
 * or to another when there is none. */
class FindMoviesAction : public ShellAction {
public:
    FindMoviesAction(ShellApp *app, ShellDisplay *display, int found, int missing); // 0x100fc721
    void Run() override;                               // 0x100fc782

private:
    ShellApp *m_app;           // +0x0c
    ShellDisplay *m_display;   // +0x10
    int m_found;               // +0x14
    int m_missing;             // +0x18
};

/* 0x100fc59c: wavmap.ini's DVD movie folder (hgapp.cpp), null without one */
const char *Shell_WavmapMovies();
/* wavmap.ini unread again, as at load (the new shell stays in HG.EXE: shellmain.cpp) */
void Shell_ResetWavmap();

#endif
