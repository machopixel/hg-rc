/*
 * The shell's start screens (screens_start.h) and their builders (hgapp.h), ported from 1.2 hgshell.dll.
 * Deviation: the CD check finds the movies in the game's VIDEO folder.
 */
#include <cstdio>

#include "display.h"
#include "hgapp.h"
#include "screens_start.h"
#include "shell.h"
#include "text.h"

/* ---- MovieScreen ---- */

MovieScreen::MovieScreen(ShellApp *app, int movie, int next) : ShellScreen(app)
{
    m_app = app;
    m_movie = movie;
    m_next = next;
    m_kind = 1;
    m_sound = -2;
}

MovieScreen::~MovieScreen() {}

void MovieScreen::Enter()
{
    m_app->Display()->PlayMovie(m_movie);
}

void MovieScreen::Leave() {}

void MovieScreen::Event(ShellEvent *event)
{
    int type = event->type;

    if (type == 8 || type == 0xe || type == 0x13) {
        m_app->Display()->StopMovie();
        m_app->Goto(m_next);
    }
}

void MovieScreen::Redraw() {}

/* ---- ActionScreen ---- */

ActionScreen::ActionScreen(ShellApp *app, int count) : ShellScreen(app)
{
    m_count = count;
    if (m_count == 0) {
        m_actions = nullptr;
    } else {
        m_actions = new ShellAction *[m_count];
        for (int i = 0; i < m_count; i++)
            m_actions[i] = nullptr;
    }
    m_kind = 2;
    m_sound = -1;   /* 1.2 leaves the application unset here (+0x04 = 0): the screen does not use it */
}

ActionScreen::~ActionScreen()
{
    for (int i = 0; i < m_count; i++)
        delete m_actions[i];
    delete[] m_actions;
}

void ActionScreen::Enter()
{
    if (m_actions == nullptr)
        return;
    for (int i = 0; i < m_count; i++) {
        if (m_actions[i] != nullptr)
            m_actions[i]->Run();
    }
}

void ActionScreen::Leave() {}

void ActionScreen::Event(ShellEvent *event)
{
    (void)event;
}

void ActionScreen::Redraw() {}

int ActionScreen::Ready()
{
    int ready = 1;

    for (int i = 0; i < m_count; i++) {
        if (m_actions[i] == nullptr)
            ready = 0;
    }
    return ready;
}

void ActionScreen::SetAction(int index, ShellAction *action)
{
    if (m_actions[index] != nullptr)
        delete m_actions[index];
    m_actions[index] = action;
}

/* ---- FindMoviesAction ---- */

FindMoviesAction::FindMoviesAction(ShellApp *app, ShellDisplay *display, int found, int missing)
{
    m_app = app;
    m_display = display;
    m_found = found;
    m_missing = missing;
}

/*
 * 1.2: without wavmap.ini, the first CD drive (GetDriveType 5) holding "<drive>:\video\" became the movies' folder,
 * else the screen for a missing CD; with wavmap.ini, its folder (or, with the CD check on, the root of the first CD
 * drive holding "video\") was taken. Here the game's own VIDEO folder takes the CD drive's place (see the top).
 */
void FindMoviesAction::Run()
{
    const char *wavmap;

    if (!m_enabled)
        return;
    wavmap = Shell_WavmapMovies();
    if (wavmap == nullptr) {
        char path[20];

        snprintf(path, sizeof(path), "%s\\", HgString("video", 0).ToBytes());   /* "%c:\%s\" without the drive */
        m_display->SetMoviePath(HgString(path, g_shellLanguage));
        m_app->Goto(m_found);
    } else {
        m_display->SetMoviePath(HgString(wavmap, g_shellLanguage));
        m_app->Goto(m_found);
    }
}

/* ---- the builders ---- */

/* 0x101619ae: screen 0x49, the CD check: the movies found go to the intro (0x33), else to screen 0x39 */
void HGApp::BuildCdScreen()
{
    ActionScreen *screen = new ActionScreen(this, 1);

    m_screens[0x49] = screen;
    screen->SetAction(0, new FindMoviesAction(this, m_display, 0x33, 0x39));
}

/* 0x10139137: screen 0x33, the intro movie (resource 0x440, B51MOVIE), then the title screen */
void HGApp::BuildIntroScreen()
{
    m_screens[0x33] = new MovieScreen(this, 0x440, 0);
}
