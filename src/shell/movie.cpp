/*
 * The shell's movie player (movie.h), ported from HGSHELL 1.2 0x10022be0 .. 0x1002300a with the DirectShow graph
 * replaced by the WebM player of platform/movie.h.
 */
#include "movie.h"

#include <cstdio>
#include <cstring>

extern "C" {
#include "../platform/movie.h"
#include "../platform/plat.h"
}

/* FUNCTION: HGSHELL 0x10022be0 */
ShellMovie::ShellMovie() : m_movie(nullptr), m_playing(0) {}

/* FUNCTION: HGSHELL 0x10035030 */
ShellMovie::~ShellMovie()
{
    Close();
}

/* FUNCTION: HGSHELL 0x10022c0c: 1.2 started COM here (CoInitialize); nothing to start now */
int ShellMovie::Init()
{
    return 1;
}

/* FUNCTION: HGSHELL 0x10022d53: "<folder>\NAME.AVI" opens "<folder>\NAME.webm" */
int ShellMovie::Open(const char *path)
{
    char file[300];
    const char *name;
    const char *dot;
    size_t folder;

    Close();
    name = strrchr(path, '\\');
    name = name != nullptr ? name + 1 : path;
    folder = (size_t)(name - path);
    dot = strrchr(name, '.');
    snprintf(file, sizeof(file), "%.*s%.*s.webm", (int)folder, path,
             (int)(dot != nullptr ? (size_t)(dot - name) : strlen(name)), name);
    m_movie = Movie_Open(file);
    if (m_movie == nullptr)
        return 0;
    m_playing = 1;
    return 1;
}

/* the loop of 0x10022dce between pictures: a key, a left click or a quit message ends the movie (1.2 took the
 * message from the queue, the quit message too); the others go to their windows */
int ShellMovie::KeepGoing(void *self)
{
    ShellMovie *movie = static_cast<ShellMovie *>(self);
    PlatMessage msg;

    while (movie->m_playing != 0 && Plat_PeekMessage(&msg, 0, 0)) {
        if (msg.message == 0x12 || msg.message == 0x100 || msg.message == 0x201)
            return 0;
        Plat_DispatchMessage(&msg);
    }
    return movie->m_playing;
}

/* FUNCTION: HGSHELL 0x10022dce: plays to the end, or until a key, a click or Stop. 1.2 showed the movie in a
 * child window of the shell's, 640 x 480, the picture doubled at (0, 240 - height): Movie_Play draws it so. */
void ShellMovie::Play(void *window)
{
    (void)window;
    if (m_movie != nullptr && m_playing != 0)
        Movie_Play(m_movie, KeepGoing, this);
}

/* FUNCTION: HGSHELL 0x1002300a */
void ShellMovie::Stop()
{
    m_playing = 0;
}

/* FUNCTION: HGSHELL 0x10022cc9 */
void ShellMovie::Close()
{
    if (m_movie != nullptr) {
        Movie_Close(m_movie);
        m_movie = nullptr;
    }
    m_playing = 0;
}
