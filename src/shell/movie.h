/*
 * The shell's movie player (1.2: an 8-byte object, 0x10022be0, playing the CD's .AVI files through Windows' media
 * calls in a popup window). The movies are the game's VIDEO\*.webm files (AV1 video, Opus sound): a request for
 * "<folder>\NAME.AVI" plays "<folder>\NAME.webm", drawn in the game's window
 * through the Vulkan renderer.
 */
#ifndef HG_SHELL_MOVIE_H
#define HG_SHELL_MOVIE_H

class ShellMovie {
public:
    ShellMovie();                         // 0x10022be0
    ~ShellMovie();                        // 0x10035030
    int Init();                           // 0x10022c0c: nonzero when movies can play
    int Open(const char *path);           // 0x10022d53: nonzero when the movie opened
    void Play(void *window);              // 0x10022dce: plays to the end, or until Stop
    void Stop();                          // 0x1002300a
    void Close();                         // 0x10022cc9

private:
    static int KeepGoing(void *self);     // the message loop of 0x10022dce

    struct Movie *m_movie;                // +0x00: 1.2's DirectShow graph; here the player of platform/movie.h
    int m_playing;                        // +0x04: 1.2's "movie running" event handle
};

#endif
