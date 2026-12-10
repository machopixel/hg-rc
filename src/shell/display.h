/*
 * The shell's display manager (HGSHELL 1.2, 0x1002fb63, 0x2fc bytes, kept in [0x1024774c]): the 640x480 picture
 * (8-bit in 1.2, 32-bit here) and the screen's palette, the mouse pointer, the keyboard, the resource tables, the
 * preloaded fonts, the menu
 * sounds and the menu animations (Smacker files, smacker.h).
 */
#ifndef HG_SHELL_DISPLAY_H
#define HG_SHELL_DISPLAY_H

#include <cstdint>

#include "gfx.h"
#include "hgstring.h"
#include "res_tables.h"

struct AudioVoice;
class ShellApp;
class SmackPlayer;
struct ShellRect;

/* the keyboard (0x10026710, 4 bytes): the state of the 256 Windows key codes, high bit set while held */
class ShellKeyboard {
public:
    ShellKeyboard();                     // 0x10026710
    ~ShellKeyboard();                    // 0x10034fd0 (deleting form)
    void Update();                       // 0x10026751: GetKeyboardState
    int IsDown(int key) const;           // 0x10026768

private:
    uint8_t *m_keys;                     // +0x00
};

/* the mouse pointer (0x10027180, 0x53 bytes) */
class ShellCursor {
public:
    ShellCursor(void *instance, void *window); // 0x10027180
    void Update();                       // 0x10027396
    int Inside(int x, int y) const;      // 0x100274dd
    void Show();                         // 0x10027534

    int X() const { return m_x; }
    int Y() const { return m_y; }
    int Left() const { return m_left; }
    int Right() const { return m_right; }
    int Middle() const { return m_middle; }

private:
    int32_t m_x, m_y;                    // +0x00, +0x04 (picture coordinates, see display.cpp)
    int32_t m_left, m_right, m_middle;   // +0x08, +0x0c, +0x10: held
    int32_t m_field14;                   // +0x14
    int32_t m_shown;                     // +0x18
    void *m_window;                      // +0x1c
    void *m_instance;                    // +0x20
    int32_t m_rect[4];                   // +0x24: the window's rectangle when made
    int32_t m_cursor;                    // +0x34: the cursor resource 0x65 (loaded once, display.cpp)
    int32_t m_leftPressed, m_rightPressed, m_middlePressed; // +0x38, +0x3c, +0x40: pressed since the last update
    uint8_t m_byte44, m_byte45, m_byte46; // +0x44 .. +0x46
    int32_t m_field47, m_field4b, m_field4f; // +0x47 .. +0x52
};

/* a Smacker animation of the display (0x24 bytes, ten of them at ShellDisplay +0x18) */
struct ShellAnimation {
    SmackPlayer *smk;                    // +0x00: SMACKW32's handle (smacker.h)
    uint8_t *buffer;                     // +0x04: its own buffer, or null when decoded straight into the picture
    int32_t left, top;                   // +0x08, +0x0c: its rectangle in the picture (the resource record's)
    int32_t width, height;               // +0x10, +0x14
    int32_t mode;                        // +0x18: 0 once, 1 a loop, 2 a loop with pauses, 3 once and then done, 4 held
    int32_t state;                       // +0x1c: 0 playing, 1 waiting, 2 stopped
    int32_t pausedAt;                    // +0x20: when a mode 2 animation began waiting (time(), seconds)
};

class ShellDisplay {
public:
    /* 0x1002fb63 */
    ShellDisplay(void *instance, ShellApp *app, const char *name, int width, int height,
                 const ShellResRecord *resTable, const ShellResRecord *fontTable, const ShellResRecord *soundTable,
                 int fontCount, const HgString &smkFolder, const char *packName, const char *cacheFile);
    /* 0x1002ff8e (deleting form 0x10029fd0) */
    ~ShellDisplay();

    ShellApp *App() const { return m_app; }               // 0x10034a52
    ShellCursor *Cursor() const { return m_cursor; }
    ShellKeyboard *Keyboard() const { return m_keyboard; } // 0x10034fbc
    ShellSurface *Surface() const { return m_surface; }   // 0x10032deb
    int Left() const { return m_left; }                   // 0x10034a8e: the picture's place in the screen
    int Top() const { return m_top; }                     // 0x10034aa2
    int Quit() const { return m_quit; }                   // 0x10032e4b
    int HasFocus() const { return m_hasFocus; }           // 0x100306f7
    void SetFocus(int focus) { m_hasFocus = focus; }
    void SetPaletteDirty() { m_paletteDirty = 1; }

    int Ready();                                          // 0x10030607
    void Present();                                       // 0x100318fa
    void LoadPicture(const char *name, const char *ext);  // 0x100307f0
    void DrawBackground(int resource);                    // 0x100307b5
    void DrawResource(int resource, const ShellRect *rect); // 0x10030af3
    void Update();                                        // 0x100305ce
    uint32_t PicturePoint(uint32_t lParam);               // 0x10034ab6
    void SetMoviePath(const HgString &path);              // 0x1003198f
    void PlayMovie(int resource);                         // 0x100319ae
    int PlayMovieRecord(const ShellResRecord *record);    // 0x100319d5
    void PlayAnimations();                                // 0x10032469
    void CloseAnimations();                               // 0x10032866
    void PlayLoop(int sound);                             // 0x1003293b
    void StopLoop();                                      // 0x10032b3b
    void StopSound();                                     // 0x10032d84
    void StopMovie();                                     // 0x10032912
    void DrawResourceAt(int resource, const int32_t *point); // 0x1003118d
    void DrawPictureAt(const char *name, const char *ext, const int32_t *point); // 0x1003167f: a picture by name
    /* 0x10030d8e: a picture held in memory drawn into rect (the territory map's): 1.2 took PCX bytes, here the
       composed 32-bit picture (width x height colours) */
    void DrawPictureData(const uint32_t *pixels, int width, int height, const ShellRect *rect);
    void PlaySound(const char *name, const char *ext);    // 0x10032bb2: a WAV resource played once
    void PictureSize(const char *name, const char *ext, int *width, int *height); // 0x10034d31: a picture by name
    void ResourceSize(int resource, int *width, int *height); // 0x10034b4f: a picture resource's
    /* the Smacker animations (smacker.h): */
    void StartAnimations(const int32_t *specs, int count); // 0x10031e3d: count records of (resource, mode, 0)
    void SetAnimationMode(int index, int mode);           // 0x100323c3
    void FinishAnimations();                              // 0x1003236d: plays them until they are done

    /* text in the preloaded fonts (0x10032e5f .. 0x10034a3d): the words go through the text table first */
    void SetTextColor(uint8_t color) { m_remap[0xe] = color; }  // 0x10034a24: font colour 0xe drawn in color
    void ResetTextColor() { m_remap[0xe] = 9; }                 // 0x10034a3d
    int FontHeight(int font) const;                              // 0x10034620
    int TextHeight(int font, const HgString *text, int width);   // 0x10034645: wrapped in width
    int TextWidth(int font, const HgString *text);               // 0x10034898: on one line
    void DrawTextInRect(const HgString *text, const ShellRect *rect, int font);          // 0x10032e5f
    void DrawTextRight(const HgString *text, const ShellRect *rect, int font);           // 0x10033284
    void DrawTextCentered(const HgString *text, const ShellRect *rect, int font);        // 0x10033a59
    void DrawText(const HgString *text, const int32_t *point, const ShellRect *clip, int font); // 0x10033e32
    void DrawTextCenteredAt(const HgString *text, const ShellRect *rect, const ShellRect *clip, int font); // 0x1003420a

private:
    void PumpMessage();                                   // 0x1003055d
    void InitRemap();                                     // 0x10030099
    void InitKeyboard();                                  // 0x100300dc
    void InitScreen();                                    // 0x100301d7
    void InitCursor();                                    // 0x1003014f
    void InitSound();                                     // 0x10030294
    void InitFonts();                                     // 0x10030439
    void CloseKeyboard();                                 // 0x100302f9
    void CloseCursor();                                   // 0x10030334
    void CloseScreen();                                   // 0x10030376
    void CloseSound();                                    // 0x100303e1
    void CloseFonts();                                    // 0x100304c9

    ShellCursor *m_cursor;               // +0x000
    void *m_window;                      // +0x004
    void *m_instance;                    // +0x008
    int m_soundOpen;                     // +0x00c: DirectSound in 1.2
    AudioVoice *m_sound;                 // +0x010: the one-shot sound
    AudioVoice *m_loop;                  // +0x014: the screen's sound loop
    ShellAnimation m_animations[10];      // +0x018: the screen's Smacker animations
    int m_animationCount;                // +0x180
    int m_width, m_height;               // +0x184, +0x188
    int m_left, m_top;                   // +0x18c, +0x190: the 640x480 picture's place in the screen
    void **m_fonts;                      // +0x194
    int m_fontCount;                     // +0x198
    int m_loopSound;                     // +0x19c
    const ShellResRecord *m_resTable;    // +0x1a0
    const ShellResRecord *m_fontTable;   // +0x1a4
    const ShellResRecord *m_soundTable;  // +0x1a8
    HgString m_smkFolder;                // +0x1ac
    HgString m_moviePath;                // +0x1bc
    int m_field1cc;                      // +0x1cc
    ShellSurface *m_surface;             // +0x1d4
    uint8_t *m_palette;                  // +0x1d8: 6-bit, the screen's (the background PCX's)
    int m_paletteDirty;                  // +0x1dc
    int m_needsPresent;                  // +0x1e0
    ShellKeyboard *m_keyboard;           // +0x1e4
    int m_quit;                          // +0x1e8
    HgString *m_name;                    // +0x1ec
    HgString *m_movieName;               // +0x1f0: "Movie" + name
    ShellApp *m_app;                     // +0x1f4
    int m_hasFocus;                      // +0x1f8
    uint8_t m_remap[256];                // +0x1fc: identity, [0xe] = 9
    uint32_t *m_colours;                 // the port's: m_palette as 32-bit colours (the surface's colours)
};

extern ShellDisplay *g_shellDisplay;     // 0x1024774c
extern int g_shellScreenWidth;           // 0x10247718
extern int g_shellScreenHeight;          // 0x10247714

/* 1.2's SetTimer / KillTimer on the shell's window (the lists' repeat timer 0x15): events of type id every ms
 * milliseconds while the window has the focus (winproc.cpp) */
void Shell_SetTimer(int id, uint32_t ms);
void Shell_KillTimer(int id);
void Shell_RunTimers();
void Shell_ResetTimers();

/* 0x10034e0c: drops up to 9 waiting left-button-down messages */
void Shell_FlushClicks();
/* the waiting key messages dropped (1.2's PeekMessage loop over WM_KEYFIRST .. WM_KEYLAST, 0x100f1516) */
void Shell_FlushKeys();

#endif
