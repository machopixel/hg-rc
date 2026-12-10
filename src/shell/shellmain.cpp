/*
 * ShellMain (HGSHELL 1.2 export, 0x101735b0): the shell's start-up, its main loop and its end.
 */
#include <cstring>

#include "display.h"
#include "engine.h"
#include "hgapp.h"
#include "shellnet.h"
#include "screens_start.h"
#include "shell.h"
#include "text.h"

int g_shellCdCheck;
void *g_shellWindow;
void *g_shellInstance;
int g_shellWidth;
int g_shellHeight;
ShellSurface g_shellSurface;   // 0x1025c9e0: a copy of the display's surface record

/* 0x10173c0e */
static void SetScreenSize(int unused)
{
    (void)unused;
    g_shellWidth = 640;
    g_shellHeight = 480;
}

/* 0x10173bf7 */
static void SetInstance(void *instance, int unused)
{
    (void)unused;
    g_shellInstance = instance;
    SetScreenSize(0);
}

/* 1.2's Esc, by the screen the player is on (its jump table 0x10173ba3 / 0x10173bbb, screens 8 to 0x43) */
static int EscapeAction(int screen)
{
    switch (screen) {
    case 0x08:   /* the screens that ignore Esc */
    case 0x13:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
        return 0;
    case 0x39:   /* quit */
        return 2;
    case 0x3f:   /* back to the screen Esc came from */
        return 3;
    default:     /* the quit question (screen 0x3f), remembering where it came from */
        return 5;
    }
}

/*
 * The shell's state as at load. 1.2's HGSHELL.DLL was loaded afresh for every shell run (the launcher freed it
 * after each), so its globals started from their initial values each time; the new shell stays in HG.EXE and comes
 * back after every mission, so the state one run leaves is set back here.
 */
static void ResetGlobals()
{
    g_shellQuit = 0;
    g_shellPopupMovie = 0;
    g_shellMovieMode = 0;
    g_shellButtonDown = 0;
    g_shellKeyDown = 0;
    g_shellStopMovie = 0;
    Shell_ResetTimers();
    if (g_shellText != nullptr) {   /* Shell_StartLanguage reads it again */
        Text_Free(g_shellText);
        g_shellText = nullptr;
    }
    Shell_ResetWavmap();
}

/* 0x101735b0 */
extern "C" int ShellMain(void *instance, int unused, const char *script, int flags, void *window)
{
    int result = 0;
    ShellEvent timer;

    (void)script;
    ResetGlobals();
    g_shellCdCheck = flags == 1 ? 0 : !(flags & 2);
    timer.type = 0x20;
    timer.data = 0;    /* 1.2 leaves it unset */
    g_shellWindow = window;
    /* 1.2 read SHELLDLL.INI and loaded the render plug-ins (plugin\*.dll) here, for a 3D-card shell that 1.2 never
       turns on (its flag 0x102595c8 has no writer but zeros): dropped */
    SetInstance(instance, unused);
    if (!ShellEngine_Start()) {
        result = 0xff;
    } else {
        HGApp *app;
        ShellDisplay *display;
        ShellNet *net;
        ShellKeyboard *keyboard;

        Shell_StartLanguage();
        app = new HGApp(instance, "HGShell", g_shellWidth, g_shellHeight);
        display = app->Display();
        net = app->Net();
        keyboard = display->Keyboard();
        memcpy(&g_shellSurface, display->Surface(), sizeof(ShellSurface));
        if (g_shellWindow != nullptr) {
            int escapeHeld;
            int done;

            app->Slot04();
            display->LoadPicture("B00BACK1", "PCX");
            display->Present();
            app->Start();
            escapeHeld = 0;
            done = 0;
            do {
                display->PlayAnimations();
                app->Current()->Event(&timer);
                net->Pump();
                display->Present();
                display->Update();
                if (keyboard->IsDown(0x1b)) {
                    if (!escapeHeld) {
                        display->CloseAnimations();
                        escapeHeld = 1;
                        if (!app->Popup()) {
                            int screen = app->CurrentId();

                            switch (screen >= 8 && screen <= 0x43 ? EscapeAction(screen) : 5) {
                            case 2:
                                result = 0xff;
                                done = 1;
                                break;
                            case 3:
                                app->Goto(app->Value(3));
                                break;
                            case 5:
                                app->SetValue(3, screen);
                                app->Goto(0x3f);
                                break;
                            }
                        }
                    }
                } else {
                    escapeHeld = 0;
                }
                if ((keyboard->IsDown(0x11) && keyboard->IsDown(0x51)) || app->QuitAsked()) {
                    result = 0xff;
                    done = 1;
                }
                if (net->LaunchAsked()) {
                    app->Launch();
                    result = 0;
                    done = 1;
                } else if (app->MissionAsked()) {
                    result = 0;
                    done = 1;
                    net->Destroy();
                }
                if (display->Quit()) {
                    result = 0xff;
                    done = 1;
                }
            } while (!done);
            app->LeaveScreen();
        }
        ShellEngine_Stop();
        /* the display goes with the application (ShellDisplay's end): its driver closed (here the window's picture,
           so that the sim's loading screen opens it afresh), the window's messages routed away from the shell
           (0x41e), the sounds stopped and the audio closed, and the resource cache emptied */
        delete app;
    }
    /* 1.2 then called the render plug-in's LastDevice and freed the plug-in (0x1003abf5): none loaded (above) */
    return result;
}
