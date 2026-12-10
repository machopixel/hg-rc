/*
 * The shell's display manager (display.h), ported from 1.2 hgshell.dll. The graphics library's display driver
 * (0x101797cb: a DirectDraw 640x480 8-bit full-screen mode and its own window) is replaced by a 32-bit picture of
 * the same size shown through the Vulkan renderer (picture.h: Pic_ShowRgba) in the game's window; the Windows calls
 * by the platform layer:
 *   - 1.2's 8-bit pictures keep 1.2's colours: each index is turned into its colour through the screen's palette (the
 *     background PCX's, LoadPicture) as it is drawn (gfx.h), where 1.2's driver coloured the indices when the
 *     picture was shown; the same picture, since the palette changes only in LoadPicture, which draws the whole
 *     background with it at once;
 *   - the driver is always ready (0x10030607 asked it whether its surface was lost);
 *   - the window is the game's window (g_shellWindow); 0x420 is sent to it as 1.2 did (the launcher's route to the
 *     shell), but WM_ACTIVATEAPP and the ten PeekMessage calls after them are not made;
 *   - the pointer's place is mapped from the window to the 640x480 picture (Pic_ClientToPicture), as the picture is
 *     scaled to the window; its "window rectangle" is the picture's (0, 0, 640, 480), which is what 1.2's full-screen
 *     640x480 window had;
 *   - the sounds play through audio.h, one call for each DirectSound call;
 *   - the GIF and IFF branches of LoadPicture are not ported: every caller and every table entry gives PCX;
 *   - fixed 1.2 bug: a missing picture drew BZZMSSNG.PCX without checking that it loaded.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <vector>

#include "diag3d.h"
#include "display.h"
#include "framework.h"
#include "movie.h"
#include "rescache.h"
#include "smacker.h"
#include "shell.h"
#include "text.h"

extern "C" {
#include "../platform/audio.h"
#include "../platform/picture.h"
#include "../platform/plat.h"
}

ShellDisplay *g_shellDisplay;   // 0x1024774c
ShellMovie *g_shellMovie;        // 0x10247750: the movie being played
int g_shellScreenWidth;         // 0x10247718
int g_shellScreenHeight;        // 0x10247714

/* 0x10203cbc */
static const char kMovie[] = "Movie";

/* ---- the keyboard ---- */

ShellKeyboard::ShellKeyboard()
{
    m_keys = new uint8_t[0x100];
}

ShellKeyboard::~ShellKeyboard()
{
    delete[] m_keys;
}

void ShellKeyboard::Update()
{
    Plat_KeyboardState(m_keys);
}

int ShellKeyboard::IsDown(int key) const
{
    return (m_keys[key] & 0x80) != 0;
}

/* ---- the pointer ---- */

/* hgshell.dll's cursor resource 0x65 (group 101, cursor 1: 32x32, 1 bit, hot spot 0, 0), cursor_image.cpp */
extern const uint8_t g_shellCursorXor[128];
extern const uint8_t g_shellCursorAnd[128];

/* LoadCursorA(instance, 0x65) + SetCursor: the resource's masks, rows turned top first as CreateCursor takes them */
static void SetShellCursor(void *window)
{
    static uint8_t andMask[128], xorMask[128];
    static int made;

    if (!made) {
        for (int row = 0; row < 32; row++) {
            memcpy(andMask + row * 4, g_shellCursorAnd + (31 - row) * 4, 4);
            memcpy(xorMask + row * 4, g_shellCursorXor + (31 - row) * 4, 4);
        }
        made = 1;
    }
    Plat_CursorImage(window, andMask, xorMask, 32, 32, 0, 0);
}

ShellCursor::ShellCursor(void *instance, void *window)
{
    m_window = window;
    m_instance = instance;
    m_leftPressed = 0;
    m_left = 0;
    m_rightPressed = 0;
    m_right = 0;
    m_middlePressed = 0;
    m_middle = 0;
    m_byte46 = 0;
    m_byte45 = 0;
    m_byte44 = 0;
    m_field4f = 0;
    m_field4b = 0;
    m_field47 = 0;
    m_field14 = 0;
    m_x = 0;
    m_y = 0;
    /* GetWindowRect: 1.2's full-screen 640x480 window (see the top) */
    m_rect[0] = 0;
    m_rect[1] = 0;
    m_rect[2] = 640;
    m_rect[3] = 480;
    m_shown = 0;
    m_cursor = 0x65;
    Show();
}

void ShellCursor::Update()
{
    int32_t left = m_left, right = m_right, middle = m_middle;
    int32_t x, y;
    uint32_t buttons;

    /* GetCursorPos + ScreenToClient, then the picture's place (see the top); GetAsyncKeyState 1, 2, 4 */
    buttons = Plat_MouseState(g_shellWindow, &x, &y);
    {
        int px = x, py = y;

        Pic_ClientToPicture(&px, &py);
        x = px;
        y = py;
    }
    if (Inside(x, y)) {
        m_x = x;
        m_y = y;
        m_left = (buttons & PLAT_MOUSE_LEFT) != 0;
        m_right = (buttons & PLAT_MOUSE_RIGHT) != 0;
        m_middle = (buttons & PLAT_MOUSE_MIDDLE) != 0;
    }
    m_leftPressed = m_left == 1 && left == 0 ? 1 : 0;
    m_rightPressed = m_right == 1 && right == 0 ? 1 : 0;
    m_middlePressed = m_middle == 1 && middle == 0 ? 1 : 0;
    m_byte44 = 0;
}

int ShellCursor::Inside(int x, int y) const
{
    if (x < m_rect[0] || m_rect[2] <= x)
        return 0;
    if (y < m_rect[1] || m_rect[3] <= y)
        return 0;
    return 1;
}

void ShellCursor::Show()
{
    m_shown = 1;
    SetShellCursor(m_window);
    Plat_CursorVisible(1);  /* ShowCursor(1) until the count is 0 or more */
}

/* ---- the display ---- */

ShellDisplay::ShellDisplay(void *instance, ShellApp *app, const char *name, int width, int height,
                           const ShellResRecord *resTable, const ShellResRecord *fontTable,
                           const ShellResRecord *soundTable, int fontCount, const HgString &smkFolder,
                           const char *packName, const char *cacheFile)
    : m_smkFolder(smkFolder), m_moviePath()
{
    m_window = nullptr;
    m_instance = instance;
    m_width = width;
    m_height = height;
    m_fonts = nullptr;
    m_fontCount = fontCount;
    m_resTable = resTable;
    m_fontTable = fontTable;
    m_soundTable = soundTable;
    m_field1cc = 0;
    m_palette = nullptr;
    m_colours = nullptr;
    m_keyboard = nullptr;
    m_quit = 0;
    m_name = nullptr;
    m_movieName = nullptr;
    m_app = nullptr;
    g_shellDisplay = nullptr;
    g_shellMovie = nullptr;
    g_shellPopupMovie = 0;
    m_loopSound = -1;
    m_needsPresent = 0;
    m_left = (m_width - 640) / 2;
    m_top = (m_height - 480) / 2;
    Plat_ScreenSize(&g_shellScreenWidth, &g_shellScreenHeight);   /* GetSystemMetrics 0, 1 */
    m_name = new HgString(name, g_shellLanguage);
    m_movieName = new HgString(HgString(kMovie, g_shellLanguage) + *m_name);
    /* 0x1002fed2 registered the window classes (the shell's and the movie's); the window is the game's here */
    ShellRes_Start(packName, cacheFile);
    InitRemap();
    InitKeyboard();
    /* 0x100301cc: nothing */
    InitScreen();
    InitCursor();
    InitSound();
    /* 0x100302ee: nothing */
    InitFonts();
    g_shellDisplay = this;
    m_app = app;
    m_paletteDirty = 0;
    m_animationCount = 0;
    memset(m_animations, 0, sizeof(m_animations));  /* 1.2 left them as allocated (see CloseAnimations) */
    m_hasFocus = 1;     /* GetFocus() == the window: the game's window has the focus when the shell starts */
    srand((unsigned)time(nullptr));
}

/*
 * The display's end, in 1.2's order: the names, the keyboard, the pointer, (0x1003036b: nothing), the screen, the
 * sounds, the animations, the fonts and the resource cache; the two folder strings go last, as members.
 */
ShellDisplay::~ShellDisplay()
{
    delete m_name;
    delete m_movieName;
    CloseKeyboard();
    CloseCursor();
    CloseScreen();
    CloseSound();
    CloseAnimations();  /* 0x10030426 */
    CloseFonts();
    ShellRes_End();
}

void ShellDisplay::CloseKeyboard()
{
    delete m_keyboard;
}

/* the pointer's own end (0x1002729f) does nothing: the window keeps the shell's pointer, as in 1.2 */
void ShellDisplay::CloseCursor()
{
    delete m_cursor;
}

/* the driver closed (0x10179adc: the picture here, see the top), the surface and palette freed, and 0x41e
   (WM_USER + 30) sent to the window: the launcher's window procedure then routes its messages nowhere (launcher/
   main.c, ROUTE_DEFAULT), until the sim's 0x41f */
void ShellDisplay::CloseScreen()
{
    Pic_Close();
    delete[] m_surface->bits;   /* the driver's 8-bit surface in 1.2 */
    delete m_surface;
    delete[] m_palette;
    delete[] m_colours;
    Plat_WindowSend(m_window, 0x41e, 0, 0);
}

/* the loop and the one-shot sound stopped and freed, and DirectSound released (the audio closed here) */
void ShellDisplay::CloseSound()
{
    if (!m_soundOpen)
        return;
    StopLoop();
    StopSound();
    Audio_Close();
    m_soundOpen = 0;
}

/* each font's resource given back and dropped from the cache, then the font list freed */
void ShellDisplay::CloseFonts()
{
    for (int i = 0; i < m_fontCount; i++) {
        ShellResRecord record;

        memcpy(&record, &m_fontTable[i], sizeof(record));
        ShellRes_Release(record.name, record.ext);
        ShellRes_Drop(record.name, record.ext);
    }
    delete[] m_fonts;
    m_fonts = nullptr;
}

void ShellDisplay::InitRemap()
{
    for (int i = 0; i < 0x100; i++)
        m_remap[i] = (uint8_t)i;
    m_remap[0xe] = 9;
}

void ShellDisplay::InitKeyboard()
{
    m_keyboard = new ShellKeyboard();
}

void ShellDisplay::InitScreen()
{
    m_palette = new uint8_t[0x300];
    /* the port's: the screen palette's colours, black until the first background sets them (see the top) */
    m_colours = new uint32_t[0x100];
    for (int i = 0; i < 0x100; i++)
        m_colours[i] = 0xff000000u;
    m_surface = new ShellSurface;
    /* 0x101797cb(3, 0, surface, width, height, 0): the driver's 8-bit surface, 32-bit here (see the top); black */
    m_surface->bits = new uint32_t[(size_t)m_width * (size_t)m_height];
    for (size_t i = 0; i < (size_t)m_width * (size_t)m_height; i++)
        m_surface->bits[i] = 0xff000000u;
    m_surface->maxX = m_width - 1;
    m_surface->maxY = m_height - 1;
    m_surface->unknownC = 0;
    m_surface->unknown10 = 0;
    m_surface->colours = m_colours;
    m_window = g_shellWindow;
    Pic_Open(m_window);
    /* 1.2's display start (0x100301d7) sent 0x420 (WM_USER + 32) to the window when the
       display opened: the launcher passes the window's messages to the shell only after it (launcher/main.c) */
    Plat_WindowSend(m_window, 0x420, 0, 0);
}

void ShellDisplay::InitCursor()
{
    m_cursor = new ShellCursor(m_instance, m_window);
}

void ShellDisplay::InitSound()
{
    m_loop = nullptr;
    m_sound = nullptr;
    m_soundOpen = Audio_IsOpen() || Audio_Open() ? 1 : 0;   /* DirectSoundCreate + SetCooperativeLevel(window, 3) */
}

void ShellDisplay::InitFonts()
{
    m_fonts = new void *[m_fontCount];
    for (int i = 0; i < m_fontCount; i++) {
        ShellResRecord record;
        uint32_t size;

        memcpy(&record, &m_fontTable[i], sizeof(record));
        m_fonts[i] = ShellRes_Load(record.name, record.ext, &size);
    }
}

int ShellDisplay::Ready()
{
    m_needsPresent = 1;
    return 1;   /* see the top */
}

void ShellDisplay::Present()
{
    if (!m_hasFocus)
        return;
    if (m_paletteDirty && Ready()) {
        /* the driver's SetPalette(0, 256, palette, 1): the colours are in the picture already (see the top); shown
           again, as after 1.2's palette (the focus coming back sets it, winproc.cpp) */
        m_paletteDirty = 0;
        m_needsPresent = 1;
    }
    if (m_needsPresent) {
        /* the driver's flip */
        Diag3d_BeforeShow(m_surface);     /* the port's: diag3d.h */
        Pic_ShowRgba(m_surface->bits, m_width, m_height);
        m_needsPresent = 0;
    }
}

/* 0x1003070b: the picture kind of an extension: 0 PCX, 3 SHP, 1 GIF, else 4 (nothing drawn); 2 (IFF) is never given */
static int PictureKind(const char *ext)
{
    if (ext[0] == 'P' && ext[1] == 'C' && ext[2] == 'X')
        return 0;
    if (ext[0] == 'S' && ext[1] == 'H' && ext[2] == 'P')
        return 3;
    if (ext[0] == 'G' && ext[1] == 'I' && ext[2] == 'F')
        return 1;
    return 4;
}

void ShellDisplay::LoadPicture(const char *name, const char *ext)
{
    ShellView view;
    char ownName[9];
    char ownExt[8];
    uint32_t size;
    uint8_t *data;
    int kind;

    if (!Ready() || name == nullptr || ext == nullptr)
        return;
    view.surface = m_surface;
    view.x0 = m_left;
    view.y0 = m_top;
    view.x1 = m_left + m_surface->maxX;
    view.y1 = m_top + m_surface->maxY;
    snprintf(ownName, sizeof(ownName), "%s", name);   /* strcpy into 1.2's 9-byte buffer */
    snprintf(ownExt, sizeof(ownExt), "%s", ext);
    data = (uint8_t *)ShellRes_Load(ownName, ownExt, &size);
    kind = PictureKind(ownExt);       /* 0x100307a1 / 0x1003070b */
    if (data == nullptr) {
        char missingName[] = "BZZMSSNG";
        char missingExt[] = "PCX";
        char missingName2[] = "BZZMSSNG";
        char missingExt2[] = "PCX";
        char text[0x40];

        snprintf(text, sizeof(text), "%s.%s", ownName, ownExt);
        data = (uint8_t *)ShellRes_Load(missingName, missingExt, &size);
        if (data != nullptr)    /* 1.2 drew from a null pointer without BZZMSSNG.PCX (see the top) */
            Gfx_PcxDraw(&view, data, size);
        {
            /* 0x10032e5f: the name written over it in font 0 */
            HgString missing(text, 0);
            ShellRect whole = {0, 0, 639, 479};

            DrawTextInRect(&missing, &whole, 0);
        }
        ShellRes_Release(missingName2, missingExt2);
        return;
    }
    if (kind == 0) {
        Gfx_PcxPalette(data, size, m_palette);
        Gfx_PaletteColours(m_palette, m_colours);   /* the port's: the screen's colours, before the background */
        m_paletteDirty = 1;
        Gfx_PcxDraw(&view, data, size);
    }
    ShellRes_Release(ownName, ownExt);
}

void ShellDisplay::DrawBackground(int resource)
{
    LoadPicture(m_resTable[resource].name, m_resTable[resource].ext);
}

/* FUNCTION: HGSHELL 0x10030af3: draws picture resource `resource` into rect (of the 640x480 picture), without
 * touching the palette: PCX, and SHP (0x1017f858, from the Esc popup on). Kind 1 GIF (0x10183b29) comes with the
 * first screen that draws one; 2 IFF (0x101836c6) is never given (PictureKind). */
void ShellDisplay::DrawResource(int resource, const ShellRect *rect)
{
    ShellView view;
    ShellResRecord record;
    uint32_t size;
    uint8_t *data;
    int kind;

    if (!Ready() || resource < 0 || resource == -1)
        return;
    view.surface = m_surface;
    view.x0 = m_left + rect->left;
    view.y0 = m_top + rect->top;
    view.x1 = m_left + rect->right;
    view.y1 = m_top + rect->bottom;
    memcpy(&record, &m_resTable[resource], sizeof(record));
    data = (uint8_t *)ShellRes_Load(record.name, record.ext, &size);
    kind = PictureKind(record.ext);    /* 0x100307a1 */
    if (data == nullptr) {
        char missingName[] = "BZZMSSNG";
        char missingExt[] = "PCX";
        char missingName2[] = "BZZMSSNG";
        char missingExt2[] = "PCX";
        char text[16];

        snprintf(text, sizeof(text), "%s.%s", record.name, record.ext);
        data = (uint8_t *)ShellRes_Load(missingName, missingExt, &size);
        if (data != nullptr)    /* as LoadPicture: 1.2 drew from a null pointer */
            Gfx_PcxDraw(&view, data, size);
        {
            /* 0x10032e5f: the name written over it in font 9, in rect */
            HgString name(text, 0);

            DrawTextInRect(&name, rect, 9);
        }
        ShellRes_Release(missingName2, missingExt2);
        return;
    }
    if (kind == 0)
        Gfx_PcxDraw(&view, data, size);
    else if (kind == 3)
        Gfx_ShpDraw(&view, data, size, 0, 0, 0);    /* its first picture at the view's corner */
    ShellRes_Release(record.name, record.ext);
}

void ShellDisplay::PumpMessage()
{
    PlatMessage msg;

    if (m_quit != 0)
        return;
    if (Plat_PeekMessage(&msg, 0, 0)) {
        if (g_shellMovieMode == 0)
            m_cursor->Show();
        if (msg.window == nullptr || msg.message != 0x12)   /* WM_QUIT */
            Plat_DispatchMessage(&msg);
        else
            m_quit = 1;
    }
}

void ShellDisplay::Update()
{
    PumpMessage();
    Shell_RunTimers();      /* the window timers' WM_TIMER (see Shell_SetTimer) */
    m_cursor->Update();
    m_keyboard->Update();
    m_quit = g_shellQuit;
}

uint32_t ShellDisplay::PicturePoint(uint32_t lParam)
{
    int x = (int16_t)(lParam & 0xffff), y = (int16_t)(lParam >> 16);
    uint32_t px, py;

    Pic_ClientToPicture(&x, &y);   /* the window to the 640x480 picture (see the top) */
    px = (uint32_t)(x & 0xffff) - (uint32_t)m_left;
    if ((int32_t)px < 0)
        px = 0xffff;
    py = (uint32_t)(y & 0xffff) - (uint32_t)m_top;
    if ((int32_t)py < 0)
        py = 0xffff;
    return py << 16 | px;
}

void ShellDisplay::SetMoviePath(const HgString &path)
{
    m_moviePath = path;
}

/*
 * SMACKW32 SmackOpen's file open (CreateFileA and the reads, here the whole file at once into memory): the
 * animation file, nullptr when it is missing or not a Smacker file.
 */
static SmackPlayer *OpenAnimationFile(const char *path)
{
    uint32_t file, size, done;
    std::vector<uint8_t> data;
    int ok;

    file = Plat_FileCreate(path, 0x80000000u, 1, nullptr, 3, 0x8000080, 0);
    if (file == PLAT_FILE_INVALID)
        return nullptr;
    size = Plat_FileSeek(file, 0, nullptr, 2);
    ok = size != PLAT_FILE_INVALID && Plat_FileSeek(file, 0, nullptr, 0) == 0;
    if (ok) {
        data.resize(size);
        ok = size == 0 || (Plat_FileRead(file, data.data(), size, &done, nullptr) && done == size);
    }
    Plat_FileClose(file);
    return ok ? SmackPlayer::Open(data.data(), data.size()) : nullptr;
}

/*
 * FUNCTION: HGSHELL 0x10032469: the animations played, one step. The animations at their last frame first: mode 0
 * stops (state 2), mode 1 goes back to the first frame (a loop), mode 2 goes back to the first frame and waits
 * (state 1, the time noted), mode 3 stops and marks the animations done (g_shellStopMovie, 0x10247710); mode 4
 * stays. A waiting mode 2 animation plays again once more than 5 seconds have gone and rand & 0xfffff is 0
 * (0x10034fab: rand). Then every playing animation (state 0), while they are not done: one drawn straight into the
 * picture is decoded when its time has come (SmackWait, then SmackDoFrame and SmackToBufferRect / SmackToBuffer)
 * and, before its last frame, the next frame made ready (SmackNextFrame); one with its own buffer is decoded into it
 * on every step (on to the next frame only when its time has come) and its rectangle copied into the picture. The
 * picture is shown when anything was drawn, and once the animations are done they are closed. The port's 32-bit
 * picture (see the top): the frames' indices are written as the screen palette's colours, straight into the picture
 * or when the buffer's rectangle is copied into it (1.2 never used an animation's own palette).
 * Deviation: an animation whose file did not open counts as being at its last
 * frame and is never drawn (1.2 read through the null SMACKW32 handle).
 */
void ShellDisplay::PlayAnimations()
{
    int drawn = 0;

    if (m_animationCount == 0 || !Ready())
        return;
    for (int i = 0; i < m_animationCount; i++) {
        ShellAnimation *animation = &m_animations[i];
        SmackPlayer *smk = animation->smk;

        if (smk == nullptr || smk->FrameNum() == smk->Frames() - 1) {
            switch (animation->mode) {
            case 0:
                animation->state = 2;
                break;
            case 1:
                if (smk != nullptr)
                    smk->Goto(0);                       /* SmackGoto */
                break;
            case 2:
                animation->pausedAt = (int32_t)time(nullptr);
                animation->state = 1;
                if (smk != nullptr)
                    smk->Goto(0);
                break;
            case 3:
                animation->state = 2;
                g_shellStopMovie = 1;
                break;
            }
        } else if (animation->mode == 2 && animation->state == 1 &&
                   (int32_t)time(nullptr) - animation->pausedAt > 5 && (rand() & 0xfffff) == 0) { /* 0x10034fab */
            animation->state = 0;
        }
    }
    for (int i = 0; i < m_animationCount; i++) {
        ShellAnimation *animation = &m_animations[i];
        SmackPlayer *smk = animation->smk;

        if (smk == nullptr || animation->state != 0 || g_shellStopMovie != 0)
            continue;
        if (animation->buffer == nullptr) {
            if (smk->Wait(Plat_TimeMs()) == 0) {        /* SmackWait (timeGetTime) */
                smk->DoFrame();                         /* SmackDoFrame */
                while (smk->ToBufferRect())             /* SmackToBufferRect(smk, 0) */
                    smk->ToBuffer(animation->left, animation->top, m_width, m_height, m_surface->bits, m_colours);
                if (smk->FrameNum() < smk->Frames() - 1)
                    smk->NextFrame();                   /* SmackNextFrame */
                drawn = 1;
            }
        } else {
            int wait = smk->Wait(Plat_TimeMs());
            const uint8_t *from = animation->buffer;

            smk->DoFrame();
            while (smk->ToBufferRect())
                smk->ToBuffer(0, 0, animation->width, animation->height, animation->buffer);
            if (wait == 0 && smk->FrameNum() < smk->Frames() - 1)
                smk->NextFrame();
            for (int y = animation->top; y < animation->height + animation->top; y++) {
                uint32_t *to = m_surface->bits + y * m_width + animation->left;

                for (int x = 0; x < animation->width; x++)
                    *to++ = m_colours[*from++];         /* the screen palette's colour (see the top) */
            }
            drawn = 1;
        }
    }
    if (drawn)
        Present();
    if (g_shellStopMovie != 0)
        CloseAnimations();
}

/* FUNCTION: HGSHELL 0x10032866: every animation closed (SmackClose) and its own buffer freed */
void ShellDisplay::CloseAnimations()
{
    if (m_animationCount > 0) {
        for (int i = 0; i < m_animationCount; i++) {
            if (m_animations[i].smk != nullptr)         /* SmackClose of a null handle does nothing */
                m_animations[i].smk->Close();
            m_animations[i].smk = nullptr;
            delete[] m_animations[i].buffer;
            m_animations[i].buffer = nullptr;
        }
        m_animationCount = 0;
    }
}

/*
 * FUNCTION: HGSHELL 0x10031e3d: the screen's Smacker animations opened, count records of (resource, mode, own
 * buffer). SMACKW32's sound is set to DirectSound first (SmackSoundUseDirectSound(0): not ported, the animations
 * have no sound) and the animations marked not done (g_shellStopMovie = 0). Each file is "<smk folder><name>.<ext>"
 * of its resource record, opened with every sound track asked for (SmackOpen(name, 0xfe000, -1)); its rectangle is
 * the record's and its mode is set (SetAnimationMode). Without its own buffer it is decoded straight into the
 * picture at the rectangle's corner (SmackToBuffer(smk, left, top, 640, 480, picture, 0)); with one, into a buffer
 * of (width + 2) x (height + 2) bytes, a row the rectangle's width (SmackToBuffer(smk, 0, 0, width, height, buffer,
 * 0)): the only one, B15UCSMK (base screen 0xf), has 196 rows and a rectangle of 194 rows at the picture's foot.
 * Every record counts, opened or not. The port's 32-bit picture: decoded straight into it, the frames' indices are
 * written as the screen palette's colours (see the top); the own buffer stays 8-bit.
 */
void ShellDisplay::StartAnimations(const int32_t *specs, int count)
{
    if (!Ready())
        return;
    /* SmackSoundUseDirectSound(0) */
    g_shellStopMovie = 0;
    for (int i = 0; i < count; i++) {
        const ShellResRecord *record = &m_resTable[specs[i * 3]];
        ShellAnimation *animation = &m_animations[i];
        HgString path = m_smkFolder + HgString(record->name, g_shellLanguage) + HgString(".", g_shellLanguage) +
                        HgString(record->ext, g_shellLanguage);
        char name[0xd8];

        path.ToBytes(name);
        animation->smk = OpenAnimationFile(name);       /* SmackOpen */
        if (animation->smk == nullptr) {
            animation->buffer = nullptr;                /* 1.2 left a stale pointer for CloseAnimations to free */
            continue;
        }
        animation->left = record->words[3];
        animation->top = record->words[4];
        animation->width = record->words[5] - record->words[3] + 1;
        animation->height = record->words[6] - record->words[4] + 1;
        SetAnimationMode(i, specs[i * 3 + 1]);
        if (specs[i * 3 + 2] == 0) {
            animation->buffer = nullptr;
            animation->smk->ToBuffer(animation->left, animation->top, m_width, m_height, m_surface->bits, m_colours);
        } else {
            animation->buffer = new uint8_t[(size_t)(animation->width + 2) * (size_t)(animation->height + 2)];
            animation->smk->ToBuffer(0, 0, animation->width, animation->height, animation->buffer);
        }
    }
    m_animationCount = count;
}

/* FUNCTION: HGSHELL 0x1003236d: the animations played (and the window's messages pumped) until they are done (a
 * mode 3 animation at its end) or a key or click stops them: with g_shellPopupMovie (0x10247754) set, the window
 * procedure turns those into g_shellStopMovie, as for a popup movie. */
void ShellDisplay::FinishAnimations()
{
    g_shellPopupMovie = 1;
    while (g_shellStopMovie == 0) {
        PlayAnimations();
        PumpMessage();
    }
    g_shellPopupMovie = 0;
}

/* FUNCTION: HGSHELL 0x100323c3: animation index's mode (0 .. 4) and its state: modes 0, 1 and 3 play (state 0),
 * modes 2 and 4 wait (state 1); another mode leaves the state as it is. */
void ShellDisplay::SetAnimationMode(int index, int mode)
{
    ShellAnimation *animation = &m_animations[index];

    animation->mode = mode;
    switch (mode) {
    case 0:
    case 1:
    case 3:
        animation->state = 0;
        break;
    case 2:
    case 4:
        animation->state = 1;
        break;
    }
}

/* FUNCTION: HGSHELL 0x10032bb2: the WAV resource name.ext played once (the one-shot voice, the one before it
 * released): 22050 Hz, mono, 8 bits, the whole file, as PlayLoop; then the resource released and dropped. */
void ShellDisplay::PlaySound(const char *name, const char *ext)
{
    char key[9];
    char type[0x27];
    uint32_t size;
    void *data;

    if (!m_soundOpen)
        return;
    snprintf(key, sizeof(key), "%s", name);     /* 1.2: strcpy into 9 and 0x27-byte buffers */
    snprintf(type, sizeof(type), "%s", ext);
    data = ShellRes_Load(key, type, &size);
    if (data == nullptr)
        return;
    if (m_sound != nullptr) {
        Audio_VoiceDestroy(m_sound);    /* Release */
        m_sound = nullptr;
    }
    m_sound = Audio_VoiceCreate(size, 22050, 1, 8);
    if (m_sound != nullptr) {
        void *part1, *part2;
        uint32_t bytes1, bytes2;

        if (Audio_VoiceLock(m_sound, 0, size, &part1, &bytes1, &part2, &bytes2, 0) == 0) {
            memcpy(part1, data, bytes1);
            if (part2 != nullptr)
                memcpy(part2, (uint8_t *)data + bytes1, bytes2);
            Audio_VoiceUnlock(m_sound, part1, bytes1, part2, bytes2);
            Audio_VoicePlay(m_sound, 0);
        }
    }
    ShellRes_Release(key, type);
    ShellRes_Drop(key, type);
}

void ShellDisplay::PlayLoop(int sound)
{
    ShellResRecord record;
    uint32_t size;
    void *data;

    if (sound == 0 || !m_soundOpen)
        return;
    m_loopSound = sound;
    memcpy(&record, &m_soundTable[sound], sizeof(record));
    data = ShellRes_Load(record.name, record.ext, &size);
    if (data == nullptr)
        return;
    if (m_loop != nullptr) {
        Audio_VoiceDestroy(m_loop);     /* Release */
        m_loop = nullptr;
    }
    /* CreateSoundBuffer: 22050 Hz, mono, 8 bits, the whole file (its RIFF header too, as 1.2 did) */
    m_loop = Audio_VoiceCreate(size, 22050, 1, 8);
    if (m_loop != nullptr) {
        void *part1, *part2;
        uint32_t bytes1, bytes2;

        Audio_VoiceSetVolume(m_loop, -1500);
        if (Audio_VoiceLock(m_loop, 0, size, &part1, &bytes1, &part2, &bytes2, 0) == 0) {
            memcpy(part1, data, bytes1);
            if (part2 != nullptr)
                memcpy(part2, (uint8_t *)data + bytes1, bytes2);
            Audio_VoiceUnlock(m_loop, part1, bytes1, part2, bytes2);
            Audio_VoicePlay(m_loop, 1);
        }
    }
    ShellRes_Release(record.name, record.ext);
    ShellRes_Drop(record.name, record.ext);
}

void ShellDisplay::StopLoop()
{
    if (!m_soundOpen || m_loop == nullptr)
        return;
    Audio_VoiceStop(m_loop);
    Audio_VoiceSetPosition(m_loop, 0);
    Audio_VoiceDestroy(m_loop);
    m_loop = nullptr;
}

void ShellDisplay::StopSound()
{
    if (!m_soundOpen || m_sound == nullptr)
        return;
    Audio_VoiceStop(m_sound);
    Audio_VoiceSetPosition(m_sound, 0);
    Audio_VoiceDestroy(m_sound);
    m_sound = nullptr;
}

void ShellDisplay::StopMovie()
{
    g_shellStopMovie = 1;
    if (g_shellMovie != nullptr)
        g_shellMovie->Stop();
}

void ShellDisplay::PlayMovie(int resource)
{
    PlayMovieRecord(&m_resTable[resource]);
}

int ShellDisplay::PlayMovieRecord(const ShellResRecord *record)
{
    HgString path(m_moviePath);
    char file[200];
    ShellEvent event;

    LoadPicture("B00BACK1", "PCX");
    Present();
    LoadPicture("B00BACK2", "PCX");
    Present();
    /* 0x100303e1: DirectSound released for the media player; the movie window (the "Movie" class, full screen) */
    g_shellMovieMode = 1;
    g_shellMovie = new ShellMovie();
    if (g_shellMovie->Init()) {
        path = path + (HgString(record->name, g_shellLanguage) + HgString(".AVI", g_shellLanguage));
        snprintf(file, sizeof(file), "%s", path.ToBytes());
        if (g_shellMovie->Open(file)) {
            /* the driver closed (0x10179adc) and opened again over the movie window (0x101797cb) */
            g_shellMovie->Play(m_window);
            g_shellMovie->Stop();
        }
        g_shellMovie->Close();
    }
    if (g_shellMovie != nullptr)
        delete g_shellMovie;
    g_shellMovie = nullptr;
    g_shellMovieMode = 0;
    /* the driver opened again over the shell's window; the movie window destroyed */
    LoadPicture("B00BACK1", "PCX");
    Present();
    InitSound();
    if (m_loopSound != -1)
        PlayLoop(m_loopSound);
    m_cursor->Show();
    event.type = 0xe;
    event.data = 0;
    m_app->Current()->Event(&event);    /* 0x10034a52 / 0x10029f78: the application's current screen */
    return 1;
}

void Shell_FlushClicks()
{
    int n = 0;

    for (;;) {
        n++;
        if (n > 9)
            return;
        PlatMessage msg;

        if (!Plat_PeekMessage(&msg, 0x201, 0x201))
            return;
    }
}

/* 1.2's loop of 0x100f1516: PeekMessage(0x100 .. 0x108, PM_REMOVE) until none is left */
void Shell_FlushKeys()
{
    PlatMessage msg;

    while (Plat_PeekMessage(&msg, 0x100, 0x108))
        ;
}

/* ---------------------------------------------------------------- text (0x10032e5f .. 0x10034a3d) */

/* the text and its translation: 1.2 copied the text's bytes into a buffer, looked them up in the text table and,
 * when the translation differed, copied the translation's bytes over them (a buffer of the text's length plus
 * extra, which a longer translation could overrun; here the buffer is sized for the longer of the two) */
static char *TranslatedBytes(const HgString *text, int extra, int *length)
{
    HgString translated;
    char *buffer;
    int size;

    {
        char *original = new char[(size_t)text->length * 2 + 1];

        text->ToBytes(original);
        translated = HgString(Text_Lookup(g_shellText, original), g_shellLanguage);
        delete[] original;
    }
    size = text->length > translated.length ? text->length : translated.length;
    buffer = new char[(size_t)size * 2 + (size_t)extra + 1];
    text->ToBytes(buffer);
    *length = text->length;
    if (translated.Differs(HgString(text))) {
        translated.ToBytes(buffer);
        *length = translated.length;
    }
    return buffer;
}

/* FUNCTION: HGSHELL 0x10035060 (single-byte text: KEYBOARD.DLL is not loaded, text.h) */
static void NextChar(char **p)
{
    *p += 1;
}

/* FUNCTION: HGSHELL 0x10033229: count copies of c put in front of text (the rest moved up, its end included) */
static void InsertChars(char *text, int count, char c)
{
    for (int i = (int)strlen(text); i > -1; i--)
        text[i + count] = text[i];
    memset(text, c, (size_t)count);
}

/* FUNCTION: HGSHELL 0x10034620 (a missing font gives 0; 1.2 read through the null pointer) */
int ShellDisplay::FontHeight(int font) const
{
    if (m_fonts[font] == nullptr)
        return 0;
    return Gfx_FontHeight(static_cast<const uint8_t *>(m_fonts[font]));
}

/* FUNCTION: HGSHELL 0x10034898: the width of text (translated) on one line: its characters' widths, a tab
 * 10 - (x mod 10) pixels; 0 for a font that is not loaded (the buffer holds double-byte text: 1.2's held length + 1
 * bytes) */
int ShellDisplay::TextWidth(int font, const HgString *text)
{
    const uint8_t *fontData = font < m_fontCount ? static_cast<const uint8_t *>(m_fonts[font]) : nullptr;
    HgString translated;
    char *buffer;
    int width = 0;

    buffer = new char[(size_t)text->length * 2 + 1];
    text->ToBytes(buffer);
    translated = HgString(Text_Lookup(g_shellText, buffer), g_shellLanguage);
    if (fontData != nullptr) {
        for (int i = 0; i < translated.length; i++) {
            uint16_t c = *translated.CharAt(i);

            if (c == 9)
                width += 10 - width % 10;
            else
                width += Gfx_CharWidth(fontData, c & 0xff);    /* 0x10035160: the single-byte font */
        }
    }
    delete[] buffer;
    return width;
}

/*
 * FUNCTION: HGSHELL 0x10034645
 * The height of text (translated) wrapped in width: the lines times the font's height. A line breaks when the
 * width is passed or at a line end; the word being measured (since the last space, tab, line end or dash) goes on
 * to the next line unless it alone is wider than the width. A tab is 10 - (x mod 10) pixels here.
 */
int ShellDisplay::TextHeight(int font, const HgString *text, int width)
{
    const uint8_t *fontData = static_cast<const uint8_t *>(m_fonts[font]);
    HgString translated;
    char *buffer;
    int x = 0;
    int lines = 1;
    int lineHeight = FontHeight(font);
    int length;

    buffer = new char[(size_t)text->length * 2 + 1];
    text->ToBytes(buffer);
    translated = HgString(Text_Lookup(g_shellText, buffer), g_shellLanguage);
    length = translated.length;
    if (font < m_fontCount && fontData != nullptr) {
        int word = 0;

        for (int i = 0; i < length; i++) {
            uint16_t c = *translated.CharAt(i);
            int w;

            if (c == 9)
                w = 10 - x % 10;
            else
                w = Gfx_CharWidth(fontData, c & 0xff);
            if (c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '-')
                word = 0;
            else
                word += w;
            x += w;
            if (width < x || c == '\n' || c == '\r') {
                if (width < word)
                    word = 0;
                x = word;
                lines++;
            }
        }
    }
    delete[] buffer;
    return lines * lineHeight;
}

/*
 * 0x10033e32 / 0x10032e5f (the same code, from a point or from the rectangle's corner): text (translated) drawn
 * left-aligned from (x, y) of the clip rectangle, wrapped at its width: a line ends at a line end or before the
 * character that passes the width, then goes back to the last space, tab or dash; lines stop at the clip's
 * bottom. A tab becomes '{' characters up to the next multiple of 10 characters.
 */
static void DrawWrapped(const uint8_t *font, ShellSurface *surface, const uint8_t *remap, int originX, int originY,
                        const HgString *text, int x, int y, const ShellRect *clip)
{
    ShellView view;
    char *buffer;
    char *p;
    char *end;
    int length;
    int width;
    int height;
    int lineHeight;

    view.x0 = clip->left + originX;
    view.y0 = clip->top + originY;
    view.x1 = clip->right + originX;
    view.y1 = clip->bottom + originY;
    view.surface = surface;
    buffer = TranslatedBytes(text, 1000, &length);
    p = buffer;
    end = buffer + length;
    width = view.x1 - view.x0 + 1;
    height = view.y1 - view.y0 + 1;
    lineHeight = Gfx_FontHeight(font);
    while (p < end && y < height) {
        char *line = p;
        char *stop;
        int w = x;

        while (p < end && *p != '\n') {
            if (*p == '\t') {
                int n;

                *p = '{';
                n = 9 - w % 10;
                InsertChars(p, n, '{');
                end += n;
                w += (n + 1) * Gfx_CharWidth(font, (uint8_t)*p);
                p += n;
            } else {
                w += Gfx_CharWidth(font, (uint8_t)*p);
            }
            if (width < w)
                break;
            NextChar(&p);
        }
        stop = p;
        if (p < end) {
            if (*p == '\n') {
                *p = '\0';
            } else {
                while (line <= p && *p != ' ' && *p != '\t' && *p != '-')
                    p--;
                if (p < line) {
                    *stop = '\0';
                    p = stop;
                } else {
                    *p = '\0';
                }
            }
        }
        if (*line != '\0')
            Gfx_DrawString(&view, x, y, font, line, remap);   /* 0x10035190 (single-byte, no 3D card) */
        y += lineHeight;
        NextChar(&p);
    }
    delete[] buffer;
}

/* FUNCTION: HGSHELL 0x10033e32: from point (in the picture), clipped to clip */
void ShellDisplay::DrawText(const HgString *text, const int32_t *point, const ShellRect *clip, int font)
{
    const uint8_t *fontData = static_cast<const uint8_t *>(m_fonts[font]);

    if (fontData == nullptr || !Ready())
        return;
    DrawWrapped(fontData, m_surface, m_remap, m_left, m_top, text, point[0] - clip->left, point[1] - clip->top,
                clip);
}

/* FUNCTION: HGSHELL 0x10032e5f: from the rectangle's corner */
void ShellDisplay::DrawTextInRect(const HgString *text, const ShellRect *rect, int font)
{
    const uint8_t *fontData = static_cast<const uint8_t *>(m_fonts[font]);

    if (fontData == nullptr || !Ready())
        return;
    DrawWrapped(fontData, m_surface, m_remap, m_left, m_top, text, 0, 0, rect);
}

/*
 * FUNCTION: HGSHELL 0x10033284
 * text (translated) right-aligned in rect, wrapped as DrawWrapped: each line is drawn at the width less its own
 * width once it is cut back to its last space, tab or dash (the cut characters' widths taken off; a line without
 * one has them all taken off and is drawn whole, as in 1.2).
 */
void ShellDisplay::DrawTextRight(const HgString *text, const ShellRect *rect, int font)
{
    const uint8_t *fontData = static_cast<const uint8_t *>(m_fonts[font]);
    ShellView view;
    char *buffer;
    char *p;
    char *end;
    int length;
    int width;
    int height;
    int lineHeight;
    int y = 0;

    if (fontData == nullptr || !Ready())
        return;
    view.x0 = rect->left + m_left;
    view.y0 = rect->top + m_top;
    view.x1 = rect->right + m_left;
    view.y1 = rect->bottom + m_top;
    view.surface = m_surface;
    buffer = TranslatedBytes(text, 1000, &length);
    p = buffer;
    end = buffer + length;
    width = view.x1 - view.x0 + 1;
    height = view.y1 - view.y0 + 1;
    lineHeight = Gfx_FontHeight(fontData);
    while (p < end && y < height) {
        char *line = p;
        int w = 0;

        while (p < end && *p != '\n') {
            if (*p == '\t') {
                int n;

                *p = '{';
                n = 9 - w % 10;
                InsertChars(p, n, '{');
                end += n;
                w += (n + 1) * Gfx_CharWidth(fontData, (uint8_t)*p);
                p += n;
            } else {
                w += Gfx_CharWidth(fontData, (uint8_t)*p);
            }
            if (width < w)
                break;
            NextChar(&p);
        }
        if (p < end) {
            if (*p == '\n') {
                *p = '\0';
            } else {
                char *stop = p;

                while (line <= p && *p != ' ' && *p != '\t' && *p != '-') {
                    w -= Gfx_CharWidth(fontData, (uint8_t)*p);
                    p--;
                }
                if (p < line) {
                    p = stop;
                    *stop = '\0';
                } else {
                    *p = '\0';
                }
            }
        }
        if (*line != '\0')
            Gfx_DrawString(&view, width - w, y, fontData, line, m_remap);   /* 0x10035190 */
        y += lineHeight;
        NextChar(&p);
    }
    delete[] buffer;
}

/*
 * FUNCTION: HGSHELL 0x10033a59
 * text (translated) centred in rect, wrapped as DrawWrapped (without tab handling); each line is centred on the
 * width of what fits before its last space, tab or dash (or its end). The wrapped height is measured and not used,
 * as in 1.2.
 */
void ShellDisplay::DrawTextCentered(const HgString *text, const ShellRect *rect, int font)
{
    const uint8_t *fontData = static_cast<const uint8_t *>(m_fonts[font]);
    ShellView view;
    char *buffer;
    char *p;
    char *end;
    int length;
    int width;
    int height;
    int lineHeight;
    int y = 0;

    if (fontData == nullptr || !Ready())
        return;
    view.x0 = rect->left + m_left;
    view.y0 = rect->top + m_top;
    view.x1 = rect->right + m_left;
    view.y1 = rect->bottom + m_top;
    view.surface = m_surface;
    buffer = TranslatedBytes(text, 0, &length);
    p = buffer;
    end = buffer + length;
    width = view.x1 - view.x0 + 1;
    height = view.y1 - view.y0 + 1;
    lineHeight = Gfx_FontHeight(fontData);
    (void)TextHeight(font, text, width);
    while (p <= end && y < height) {
        char *line = p;
        char *stop;
        int w = 0;
        int fit = 0;

        while (p <= end) {
            int cw;

            if (*p == '\n') {
                fit = w;
                break;
            }
            cw = Gfx_CharWidth(fontData, (uint8_t)*p);
            if (*p == ' ' || *p == '\t' || *p == '-' || (w + cw <= width && p == end))
                fit = w;
            w += cw;
            if (width < w)
                break;
            NextChar(&p);
        }
        stop = p;
        if (p <= end) {
            if (*p == '\n') {
                *p = '\0';
            } else {
                while (line <= p && *p != ' ' && *p != '\t' && *p != '-')
                    p--;
                if (p < line) {
                    *stop = '\0';
                    p = stop;
                } else {
                    *p = '\0';
                }
            }
        }
        if (*line != '\0')
            Gfx_DrawString(&view, (width - fit) / 2, y, fontData, line, m_remap);
        y += lineHeight;
        NextChar(&p);
    }
    delete[] buffer;
}

/*
 * FUNCTION: HGSHELL 0x1003420a
 * text (translated) centred in rect's width from rect's top, clipped to clip: as DrawTextCentered, but each line is
 * centred on the width measured up to the character that ended it (that character's width taken back when it
 * passed the width), not on what is drawn. The wrapped height is measured and not used, as in 1.2.
 */
void ShellDisplay::DrawTextCenteredAt(const HgString *text, const ShellRect *rect, const ShellRect *clip, int font)
{
    const uint8_t *fontData = static_cast<const uint8_t *>(m_fonts[font]);
    ShellView view;
    char *buffer;
    char *p;
    char *end;
    int length;
    int height;
    int lineHeight;
    int x;
    int y;
    int columnWidth;

    if (fontData == nullptr || !Ready())
        return;
    view.x0 = clip->left + m_left;
    view.y0 = clip->top + m_top;
    view.x1 = clip->right + m_left;
    view.y1 = clip->bottom + m_top;
    view.surface = m_surface;
    buffer = TranslatedBytes(text, 0, &length);
    p = buffer;
    end = buffer + length;
    height = view.y1 - view.y0 + 1;
    lineHeight = Gfx_FontHeight(fontData);
    (void)TextHeight(font, text, rect->right - rect->left + 1);
    x = rect->left - clip->left;
    columnWidth = rect->right - rect->left + 1;
    y = rect->top - clip->top;
    while (p < end && y < height) {
        char *line = p;
        char *stop;
        int w = 0;
        int cw = 0;

        while (p < end) {
            if (*p == '\n')
                break;
            cw = Gfx_CharWidth(fontData, (uint8_t)*p);
            w += cw;
            if (columnWidth < w)
                break;
            NextChar(&p);
        }
        if (p <= end && (*p == '\n' || *p == '\0'))
            cw = 0;
        stop = p;
        if (p < end) {
            if (*p == '\n') {
                *p = '\0';
            } else {
                while (line <= p && *p != ' ' && *p != '\t' && *p != '-')
                    p--;
                if (p < line) {
                    *stop = '\0';
                    p = stop;
                } else {
                    *p = '\0';
                }
            }
        }
        if (*line != '\0')
            Gfx_DrawString(&view, x + (columnWidth + cw - w) / 2, y, fontData, line, m_remap);
        y += lineHeight;
        NextChar(&p);
    }
    delete[] buffer;
}

/*
 * FUNCTION: HGSHELL 0x1003118d: draws picture resource `resource` from point (of the 640x480 picture) to the
 * surface's edge, as DrawResource does in a rectangle (a list's scroll thumb).
 */
void ShellDisplay::DrawResourceAt(int resource, const int32_t *point)
{
    ShellView view;
    ShellResRecord record;
    uint32_t size;
    uint8_t *data;
    int kind;

    if (!Ready() || resource < 0 || resource == -1)
        return;
    view.surface = m_surface;
    view.x0 = m_left + point[0];
    view.y0 = m_top + point[1];
    view.x1 = m_surface->maxX;
    view.y1 = m_surface->maxY;
    memcpy(&record, &m_resTable[resource], sizeof(record));
    data = (uint8_t *)ShellRes_Load(record.name, record.ext, &size);
    kind = PictureKind(record.ext);    /* 0x100307a1 */
    if (data == nullptr) {
        char missingName[] = "BZZMSSNG";
        char missingExt[] = "PCX";
        char missingName2[] = "BZZMSSNG";
        char missingExt2[] = "PCX";
        char text[16];
        ShellRect rect = {view.x0, view.y0, view.x1, view.y1};

        snprintf(text, sizeof(text), "%s.%s", record.name, record.ext);
        data = (uint8_t *)ShellRes_Load(missingName, missingExt, &size);
        if (data != nullptr)    /* as LoadPicture: 1.2 drew from a null pointer */
            Gfx_PcxDraw(&view, data, size);
        {
            HgString name(text, 0);

            DrawTextInRect(&name, &rect, 9);
        }
        ShellRes_Release(missingName2, missingExt2);
        return;
    }
    if (kind == 0)
        Gfx_PcxDraw(&view, data, size);
    else if (kind == 3)
        Gfx_ShpDraw(&view, data, size, 0, 0, 0);
    ShellRes_Release(record.name, record.ext);
}

/*
 * FUNCTION: HGSHELL 0x1003167f: the picture `name`.`ext` (the name cut at 8 bytes, the extension at 4) drawn with
 * its corner at point, as DrawResourceAt draws a resource's; a missing one draws BZZMSSNG.PCX with "name.ext" over
 * it. Nothing for a null name.
 */
void ShellDisplay::DrawPictureAt(const char *name, const char *ext, const int32_t *point)
{
    ShellView view;
    char ownName[12];
    char ownExt[8];
    uint32_t size;
    uint8_t *data;
    int kind;

    if (name == nullptr || !Ready())
        return;
    view.surface = m_surface;
    view.x0 = m_left + point[0];
    view.y0 = m_top + point[1];
    view.x1 = m_surface->maxX;
    view.y1 = m_surface->maxY;
    memset(ownName, 0, sizeof(ownName));
    memset(ownExt, 0, sizeof(ownExt));
    strncpy(ownName, name, 8);      /* 1.2: strcpy into 12 and 8 bytes */
    strncpy(ownExt, ext, 4);
    data = (uint8_t *)ShellRes_Load(ownName, ownExt, &size);
    kind = PictureKind(ext);        /* 0x1003070b */
    if (data == nullptr) {
        char missingName[] = "BZZMSSNG";
        char missingExt[] = "PCX";
        char missingName2[] = "BZZMSSNG";
        char missingExt2[] = "PCX";
        char text[16];
        ShellRect rect = {view.x0, view.y0, view.x1, view.y1};

        snprintf(text, sizeof(text), "%s.%s", ownName, ownExt);
        data = (uint8_t *)ShellRes_Load(missingName, missingExt, &size);
        if (data != nullptr)    /* as LoadPicture: 1.2 drew from a null pointer */
            Gfx_PcxDraw(&view, data, size);
        {
            HgString text16(text, 0);

            DrawTextInRect(&text16, &rect, 9);
        }
        ShellRes_Release(missingName2, missingExt2);
        return;
    }
    if (kind == 0)
        Gfx_PcxDraw(&view, data, size);
    else if (kind == 3)
        Gfx_ShpDraw(&view, data, size, 0, 0, 0);
    ShellRes_Release(ownName, ownExt);
}

/*
 * FUNCTION: HGSHELL 0x10034d31: the width and height of the picture `name`.`ext` (0x10183998 PCX: its corners;
 * 0x10183da3 GIF: the first image's; 0x10183ddb SHP: the first frame's two words); both left as they are when it is
 * missing. A file too short for its header, or a kind without a size, leaves them too (1.2 read past it, or took an
 * unset word).
 */
void ShellDisplay::PictureSize(const char *name, const char *ext, int *width, int *height)
{
    char ownName[12];
    char ownExt[8];
    uint32_t size = 0;
    const uint8_t *data;
    uint32_t packed = 0;
    int known = 0;
    int kind;

    memset(ownName, 0, sizeof(ownName));
    memset(ownExt, 0, sizeof(ownExt));
    strncpy(ownName, name, sizeof(ownName) - 1);    /* 1.2: strcpy */
    strncpy(ownExt, ext, sizeof(ownExt) - 1);
    data = static_cast<const uint8_t *>(ShellRes_Load(ownName, ownExt, &size));
    if (data == nullptr)
        return;
    kind = PictureKind(ext);
    if (kind == 0 && size >= 0xc) {
        int16_t x0, y0, x1, y1;

        memcpy(&x0, data + 4, 2);
        memcpy(&y0, data + 6, 2);
        memcpy(&x1, data + 8, 2);
        memcpy(&y1, data + 10, 2);
        packed = ((uint32_t)(uint16_t)(x1 - x0 + 1) << 16) | (uint16_t)(y1 - y0 + 1);
        known = 1;
    } else if (kind == 1 && size >= 0xd) {
        uint32_t at = 0xd;
        uint16_t w, h;

        if ((data[10] & 0x80) != 0)
            at += (uint32_t)(1 << ((data[10] & 7) + 1)) * 3;
        if (size >= at + 9) {
            memcpy(&w, data + at + 5, 2);
            memcpy(&h, data + at + 7, 2);
            packed = ((uint32_t)w << 16) | h;
            known = 1;
        }
    } else if (kind == 3 && size >= 0xc) {
        uint32_t frame;

        memcpy(&frame, data + 8, 4);
        if (frame <= size - 4) {
            memcpy(&packed, data + frame, 4);
            known = 1;
        }
    }
    if (known) {
        *width = (int)(packed >> 16);
        *height = (int)(packed & 0xffff);
    }
    ShellRes_Release(ownName, ownExt);
}

/* FUNCTION: HGSHELL 0x10034b4f: the width and height of picture resource `resource`: its record's name and
 * extension, then as 0x10034d31 (the same three readers; both left as they are when it is missing) */
void ShellDisplay::ResourceSize(int resource, int *width, int *height)
{
    ShellResRecord record;

    memcpy(&record, &m_resTable[resource], sizeof(record));
    PictureSize(record.name, record.ext, width, height);
}

/* FUNCTION: HGSHELL 0x10030d8e: as DrawResource with the picture given. 1.2 took a picture file's bytes and its
 * kind (PCX or SHP drawn; kinds 1 GIF and 2 IFF never given): its one caller, the territory map, passed its composed
 * map as PCX bytes ("PCX"). The port takes the territory map's composed 32-bit picture and draws its rows as 1.2's PCX
 * drawer did (0x101838eb: each row through 0x10183575 from the view's
 * corner, clipped to it). */
void ShellDisplay::DrawPictureData(const uint32_t *pixels, int width, int height, const ShellRect *rect)
{
    ShellView view;

    if (!Ready())
        return;
    view.surface = m_surface;
    view.x0 = m_left + rect->left;
    view.y0 = m_top + rect->top;
    view.x1 = m_left + rect->right;
    view.y1 = m_top + rect->bottom;
    for (int y = 0; y < height; y++)
        Gfx_PutLineRgba(&view, y, pixels + (size_t)y * (size_t)width, width);
}
