/*
 * HG.exe: the Heavy Gear launcher.
 *
 * Creates the game window, then alternates between the front end (the shell, src/shell) and the simulation
 * (src/sim); both are part of this program (1.2 loaded them from HGSHELL.DLL and HGSIM.DLL). The shell writes the
 * mission setup to hgprm.cfg before returning; the launcher hands it to the sim.
 */
#include <windows.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../hooks/hook.h"
#include "debug.h"
#include "simrun.h"
#include "../sim/world/keyboard_flush.h"
#include "../sim/misc/misc_defs_2.h"
#include "strtable.h"
#include "../sim/platform/window_proc.h"
#include "../shell/shell.h"
#include "../net/hgnet.h"
#include "../platform/plat.h"

#define APP_NAME "Heavy Gear"

/* src/plugins/hgvk/hgvk.c: the built-in Vulkan renderer's registration */
void Hgvk_RegisterBuiltin(void);

/* Messages the shell and the sim send to pick who handles the shared window. */
#define WM_HG_ROUTE_DEFAULT (WM_USER + 30)
#define WM_HG_ROUTE_SIM     (WM_USER + 31)
#define WM_HG_ROUTE_SHELL   (WM_USER + 32)

enum { ROUTE_DEFAULT, ROUTE_SIM, ROUTE_SHELL };

/* hgprm.cfg, written by the shell. Only the sim command line is read here. */
/*
 * 1.2's launcher: the last argument of SimMain and ShellMain is (flags & 2), flags being a build option
 * stored in 1.2's hg.exe after the bytes 34 12 98 40 f9 37 88 e9 (1.0 passed 1), shipped as 0. The sim reads bit 2 as
 * "no CD": without it it runs its CD search and stops when it finds no CD (1.2 0x1006fb4a, [0x1014a590]); it gets
 * bit 2 here. The shell gets the shipped 0 (RunShell's call).
 */
#define HG_LAUNCH_FLAGS 2

#define PRM_SIZE        0x344
#define PRM_SIM_CMDLINE 0x240

#define ICON_DEFAULT 103
#define ICON_ALT     108

/* hInstance, hPrevInstance (always NULL), script or command line, ... */

/*
 * 1.2 loaded the ANET2 networking library by name only so it stayed resident while a network game ran (and kept an
 * unused table of 55 entry points, HG 0x40e02c, and the module, 0x40e108). The network is now the helpers built into
 * this program (src/net/hgnet.h): they start when a network screen
 * first opens them, and Net_Unload stops them where 1.2 unloaded ANET. Network play needs the new shell; the launcher
 * no longer loads anet2.dll.
 */

// GLOBAL: HG 0x40e114
static StrTable *g_strings;
// GLOBAL: HG 0x40e118
static WNDPROC g_shellWndProc;
// GLOBAL: HG 0x40e11c
static intptr_t(__stdcall *g_simWndProc)(void *window, uint32_t message, uintptr_t wParam, intptr_t lParam);
// GLOBAL: HG 0x40e120
static int g_route;

/* the new shell's window procedure (shell.h) in a WNDPROC */
static LRESULT CALLBACK NewShellWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)ShellWindowProc(hwnd, msg, (uint32_t)wParam, (uint32_t)lParam);
}
// GLOBAL: HG 0x40e124
static int g_classRegistered;

/* The original read the name into the 12-byte "shell.txt" literal itself. */
// GLOBAL: HG 0x40b610
static char g_shellFile[MAX_PATH] = "shell.txt";

// GLOBAL: HG 0x40e424
static const char *g_msgInsertCd;
// GLOBAL: HG 0x40e428
static const char *g_msgSetupFailed;
// GLOBAL: HG 0x40e42c
static const char *g_msgAlreadyRunning;
// GLOBAL: HG 0x40e430
static const char *g_msgNetMechBroken;
// GLOBAL: HG 0x40e434
static const char *g_msgSeeTechHelp;
// GLOBAL: HG 0x40e438
static const char *g_msgMissingComponents;
// GLOBAL: HG 0x40e43c
static const char *g_msgUse256Colors;
// GLOBAL: HG 0x40e444
static const char *g_msg16Colors;
// GLOBAL: HG 0x40e448
static const char *g_msgNetMechMissing;

/* 1.2 (UnloadAnet): cleared the 55-entry table and called FreeLibrary on anet2.dll until it failed, which destroyed
   ANET's state. Now the helpers' shutdown: every session token closed, GameNetworkingSockets stopped (nothing when
   the network was never started). 1.2's LoadAnet (HG 0x401350, LoadLibraryA("ANET2.DLL")) has no counterpart: the
   helpers start on the first HgNet_Create. */
// FUNCTION: HG 0x4011e0
static void Net_Unload(void)
{
    HgNet_Shutdown();
}

/* Finds "shell file = <name>" in lang.ini. Leaves out untouched if absent. */
// FUNCTION: HG 0x402030
static void ReadShellFileName(char *out)
{
    char line[256];
    FILE *fp;
    char *value;

    fp = fopen("lang.ini", "r");
    if (fp == NULL)
        return;
    memset(line, 0, sizeof(line));
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "shell file =") != NULL) {
            value = strchr(strtok(line, "\t\r\n"), '=');
            while (!isalpha((unsigned char)*value))
                value++;
            strcpy(out, value);
            break;
        }
    }
    fclose(fp);
}

// FUNCTION: HG 0x402150
static void LoadMessages(void)
{
    static char use256AndHelp[1024];

    ReadShellFileName(g_shellFile);
    g_strings = StrTable_Load(g_shellFile);

    g_msgAlreadyRunning = StrTable_Lookup(g_strings, "Heavy Gear is already running.");
    g_msgNetMechMissing = StrTable_Lookup(g_strings, "NetMech has not been installed.");
    g_msgNetMechBroken = StrTable_Lookup(g_strings, "NetMech has not been installed properly.");
    g_msgMissingComponents = StrTable_Lookup(g_strings,
        "Heavy Gear is unable to locate necessary program components.  Please check the "
        "\"Start In:\" directory specified in you HEAVY GEAR shortcut, or reinstall HEAVY GEAR.");
    g_msgInsertCd = StrTable_Lookup(g_strings,
        "\nPlease insert Heavy Gear CD 2: Gameplay CD into your CD-ROM drive.");
    g_msgSetupFailed = StrTable_Lookup(g_strings, "Unable to execute Heavy Gear setup program.");
    g_msg16Colors = StrTable_Lookup(g_strings,
        "Your Display Properties setting supports only 16 colors.  HEAVY GEAR requires a color "
        "palette of 256 colors.  Change your Display Properties using the Windows Control "
        "Panel, and run HEAVY GEAR again.");
    g_msgUse256Colors = StrTable_Lookup(g_strings,
        "Setting your Display Properties to use a 256-color palette may improve the "
        "performance of HEAVY GEAR: Heavy Gear movie playback.  ");
    g_msgSeeTechHelp = StrTable_Lookup(g_strings,
        "See Technical Help for more information.\n\nYou may change your Display Properties "
        "using the Windows Control Panel.  Would you\nlike to quit and change your settings now?");

    /*
     * The original strcat'ed straight onto the looked-up string. Untranslated,
     * that overwrote the literals stored after it, garbling the 16-color
     * message. Joined in a separate buffer here.
     */
    snprintf(use256AndHelp, sizeof(use256AndHelp), "%s%s", g_msgUse256Colors, g_msgSeeTechHelp);
    g_msgUse256Colors = use256AndHelp;

    /*
     * The original freed the table here, leaving translated messages pointing
     * at freed memory. It is kept alive instead.
     */
}

// FUNCTION: HG 0x4022a0
static LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_HG_ROUTE_DEFAULT:
        g_route = ROUTE_DEFAULT;
        break;
    case WM_HG_ROUTE_SIM:
        g_route = ROUTE_SIM;
        break;
    case WM_HG_ROUTE_SHELL:
        g_route = ROUTE_SHELL;
        break;
    }

    switch (g_route) {
    case ROUTE_SIM:
        return g_simWndProc(hwnd, msg, wParam, lParam);
    case ROUTE_SHELL:
        /* 1.2's shell draws only while it holds the focus: logged */
        if (msg == WM_SETFOCUS || msg == WM_KILLFOCUS || msg == WM_DESTROY)
            DebugPrintf("shell window %p: %s\n", (void *)hwnd,
                        msg == WM_SETFOCUS ? "focus gained" : msg == WM_KILLFOCUS ? "focus lost" : "destroyed");
        /* the new shell maps the pointer itself (Pic_ClientToPicture) */
        return g_shellWndProc(hwnd, msg, wParam, lParam);
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
}

/*
 * A captioned window centred on the desktop, or a borderless one covering it
 * when the desktop is no bigger than the game.
 */
// FUNCTION: HG 0x402330
static HWND CreateMainWindow(HINSTANCE hInstance, int width, int height, int altIcon)
{
    RECT rect;
    DWORD style = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    int screenW;
    int screenH;
    HWND hwnd;

    if (!g_classRegistered) {
        WNDCLASSA wc;

        g_classRegistered = 1;
        wc.style = CS_VREDRAW | CS_HREDRAW | CS_BYTEALIGNCLIENT;
        wc.lpfnWndProc = MainWndProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = hInstance;
        wc.hIcon = LoadIconA(hInstance, MAKEINTRESOURCEA(altIcon ? ICON_ALT : ICON_DEFAULT));
        wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        wc.lpszMenuName = NULL;
        wc.lpszClassName = APP_NAME;
        RegisterClassA(&wc);
    }

    rect.left = 0;
    rect.top = 0;
    rect.right = width;
    rect.bottom = height;
    screenW = GetSystemMetrics(SM_CXSCREEN);
    screenH = GetSystemMetrics(SM_CYSCREEN);

    if (screenW <= width && screenH <= height) {
        style = WS_POPUP;
    } else {
        AdjustWindowRect(&rect, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
        rect.bottom -= rect.top;   /* height */
        rect.right -= rect.left;   /* width */
        rect.top = (screenH - rect.bottom) / 2;
        rect.left = (screenW - rect.right) / 2;
    }

    hwnd = CreateWindowExA(0, APP_NAME, APP_NAME, style, rect.left, rect.top, rect.right,
                           rect.bottom, NULL, NULL, hInstance, NULL);
    if (hwnd == NULL)
        return NULL;
    SetMenu(hwnd, NULL);
    ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    UpdateWindow(hwnd);
    return hwnd;
}

// FUNCTION: HG 0x4024b0
static int RunSim(HWND hwnd, LPSTR cmdLine, int arg3, int arg4)
{
    int result;

    /* The sim is part of this program: Sim_Begin (the set-up around a run of the sim), SimMain by name, Sim_End.
       1.2 loaded HGSIM.DLL here, took its exports SimMain and SimWindowProc and freed it after. The instance passed
       is this program's (the sim keeps it in g_instance and never reads it). SimMain takes the instance and the
       window as 32-bit words like 1.2's: in this 64-bit program they are cut short, which is harmless because the
       sim uses neither as a handle (the window goes to Sound_Init and Force_Init, which ignore it; arg3 is always
       0). */
    Sim_Begin();
    g_simWndProc = Window_Proc;

    DebugPrintf("Entering Sim...\n");
    result = (int)SimMain((uint32_t)(uintptr_t)GetModuleHandleA(NULL), 0, cmdLine, (uint8_t *)(uintptr_t)arg3,
                          (uint32_t)arg4, (uint32_t)(uintptr_t)hwnd);
    DebugPrintf("Returned from Sim, retval=%d.\n", result);
    Sim_End();
    return result;
}

// FUNCTION: HG 0x402550
/* 1.2 loaded HGSHELL.DLL here and called its ShellMain / ShellWindowProc; now the shell built into this program
   (the new shell is the only shell; 1.2's HGSHELL.DLL is never loaded) */
static int RunShell(HWND hwnd, LPSTR script, int arg3)
{
    int result;

    g_shellWndProc = NewShellWindowProc;
    DebugPrintf("Entering the shell...\n");
    result = ShellMain(GetModuleHandleA(NULL), 0, script, arg3, hwnd);
    DebugPrintf("Returned from the shell, retval=%d.\n", result);
    return result;
}

// FUNCTION: HG 0x402600
static int IsAlreadyRunning(void)
{
    if (FindWindowA(APP_NAME, APP_NAME) != NULL)
        return 1;
    return FindWindowA(APP_NAME, APP_NAME) != NULL;
}

/*
 * The shell or the sim returns -1 to report a fatal error; any value whose low byte is 0xFF
 * means the player quit.
 */
static int IsFatal(int result) { return result == -1; }
static int IsQuit(int result) { return (result & 0xff) == 0xff; }

static void FatalDllError(void)
{
    /*
     * The original passes the number 0x485 where MessageBoxA expects a text
     * pointer; most likely a resource id that was never loaded.
     */
    MessageBoxA(NULL, (LPCSTR)(UINT_PTR)0x485, APP_NAME, MB_ICONHAND);
    exit(1);
}

/* Prints "MODULE.DLL+0xRVA" for an address inside a loaded module. */
static void LogAddress(FILE *fp, UINT_PTR addr)
{
    HMODULE mod;
    char path[MAX_PATH];
    const char *name;

    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)(UINT_PTR)addr, &mod) &&
        GetModuleFileNameA(mod, path, sizeof(path)) != 0) {
        name = strrchr(path, '\\');
        fprintf(fp, "%s+0x%lx", name != NULL ? name + 1 : path,
                (unsigned long)(addr - (UINT_PTR)mod));
    } else {
        fprintf(fp, "(no module)");
    }
}

/*
 * Added for the port: an unhandled exception is written to crash.log: the faulting address, the
 * registers, and every value on the stack that points into a loaded module
 * (the call chain, roughly). Windows still shows its own crash report after.
 */
static LONG WINAPI CrashFilter(EXCEPTION_POINTERS *info)
{
    const EXCEPTION_RECORD *rec = info->ExceptionRecord;
    const CONTEXT *ctx = info->ContextRecord;
    FILE *fp = fopen("crash.log", "at");
    UINT_PTR stack[48];
    UINT_PTR sp;
    SIZE_T got = 0;
    unsigned i;

    if (fp == NULL)
        return EXCEPTION_CONTINUE_SEARCH;

    fprintf(fp, "Exception 0x%08lx at 0x%08llx ", (unsigned long)rec->ExceptionCode,
            (unsigned long long)(UINT_PTR)rec->ExceptionAddress);
    LogAddress(fp, (UINT_PTR)rec->ExceptionAddress);
    fprintf(fp, "\n");
    if (rec->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && rec->NumberParameters >= 2)
        fprintf(fp, "  %s address 0x%08llx\n",
                rec->ExceptionInformation[0] == 0   ? "read from"
                : rec->ExceptionInformation[0] == 1 ? "write to"
                                                    : "execute at",
                (unsigned long long)rec->ExceptionInformation[1]);
#if defined(_M_X64)
    fprintf(fp, "  rax=%016llx rbx=%016llx rcx=%016llx rdx=%016llx\n", ctx->Rax, ctx->Rbx, ctx->Rcx, ctx->Rdx);
    fprintf(fp, "  rsi=%016llx rdi=%016llx rbp=%016llx rsp=%016llx\n", ctx->Rsi, ctx->Rdi, ctx->Rbp, ctx->Rsp);
    sp = ctx->Rsp;
#else
    fprintf(fp, "  eax=%08lx ebx=%08lx ecx=%08lx edx=%08lx\n", ctx->Eax, ctx->Ebx, ctx->Ecx,
            ctx->Edx);
    fprintf(fp, "  esi=%08lx edi=%08lx ebp=%08lx esp=%08lx\n", ctx->Esi, ctx->Edi, ctx->Ebp,
            ctx->Esp);
    sp = ctx->Esp;
#endif

    if (ReadProcessMemory(GetCurrentProcess(), (LPCVOID)sp, stack, sizeof(stack),
                          &got)) {
        fprintf(fp, "  stack values that point into modules:\n");
        for (i = 0; i < got / sizeof(stack[0]); i++) {
            HMODULE mod;

            if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                   (LPCSTR)stack[i], &mod)) {
                fprintf(fp, "    esp+0x%02x: 0x%08llx ", (unsigned)(i * sizeof(stack[0])), (unsigned long long)stack[i]);
                LogAddress(fp, stack[i]);
                fprintf(fp, "\n");
            }
        }
    }
    fprintf(fp, "\n");
    fclose(fp);
    return EXCEPTION_CONTINUE_SEARCH;
}

/* Set by BeforeSim (always); the sim then runs in a second copy of this exe (RunSimIsolated). */
static int g_isolateSim;

/*
 * Runs the sim in a child process.
 * The child takes the same command line (the "development shortcut" path of
 * WinMain) and returns the sim's result as its exit code. Returns 0 when the
 * child could not be started, so the caller can run the sim in this process.
 */
static int RunSimIsolated(HWND hwnd, const char *cmd, int *result)
{
    char exePath[MAX_PATH];
    char *cmdLine, *envBlock, *dst;
    char *env;
    const char *src;
    size_t envLen = 0, cmdLen;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD code = 1;
    BOOL ok;

    if (GetModuleFileNameA(NULL, exePath, sizeof(exePath)) == 0)
        return 0;
    cmdLen = strlen(exePath) + strlen(cmd) + 8;
    cmdLine = (char *)malloc(cmdLen);
    env = GetEnvironmentStringsA();
    if (cmdLine == NULL || env == NULL) {
        free(cmdLine);
        if (env != NULL)
            FreeEnvironmentStringsA(env);
        return 0;
    }
    sprintf(cmdLine, "\"%s\" %s", exePath, cmd);

    /* The environment without __COMPAT_LAYER, plus a marker for the child. */
    for (src = env; *src != '\0'; src += strlen(src) + 1)
        envLen += strlen(src) + 1;
    envBlock = (char *)malloc(envLen + sizeof("HG_CHILD=1") + 1);
    if (envBlock == NULL) {
        free(cmdLine);
        FreeEnvironmentStringsA(env);
        return 0;
    }
    dst = envBlock;
    for (src = env; *src != '\0'; src += strlen(src) + 1) {
        if (_strnicmp(src, "__COMPAT_LAYER=", 15) == 0)
            continue;
        strcpy(dst, src);
        dst += strlen(src) + 1;
    }
    strcpy(dst, "HG_CHILD=1");
    dst += sizeof("HG_CHILD=1");
    *dst = '\0';
    FreeEnvironmentStringsA(env);

    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    ok = CreateProcessA(exePath, cmdLine, NULL, NULL, FALSE, 0, envBlock, NULL, &si, &pi);
    free(envBlock);
    free(cmdLine);
    if (!ok) {
        DebugPrintf("Starting the sim without the compatibility layer failed, error %lu\n",
                    GetLastError());
        return 0;
    }
    DebugPrintf("Sim started in a separate process: %s\n", cmd);

    ShowWindow(hwnd, SW_HIDE);
    for (;;) {
        MSG msg;
        DWORD wait = MsgWaitForMultipleObjects(1, &pi.hProcess, FALSE, INFINITE, QS_ALLINPUT);

        if (wait == WAIT_OBJECT_0)
            break;
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    /* as in 1998, when the game window was the sim's own and kept the focus: the 1.2 shell that starts
       next reads its focus once (GetFocus() == its window) and draws nothing without it */
    SetForegroundWindow(hwnd);
    SetActiveWindow(hwnd);              /* GetFocus / GetActiveWindow are per thread: make them ours again */
    SetFocus(hwnd);
    DebugPrintf("Sim process ended: game window %p brought back, focus %p, foreground %p\n", (void *)hwnd,
                (void *)GetFocus(), (void *)GetForegroundWindow());
    *result = (int)code;
    return 1;
}

/*
 * Before the sim starts: it runs in a second copy of this exe (g_isolateSim), and its command line goes to the debug
 * log. The command line is passed on as it came: the Vulkan renderer is the only one and the sim has no renderer
 * word.
 */
static void BeforeSim(const char *cmd)
{
    g_isolateSim = 1;
    DebugPrintf("sim command line: %s\n", cmd);
}

// FUNCTION: HG 0x402640
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    unsigned char prm[PRM_SIZE];
    char *simCmdLine = (char *)prm + PRM_SIM_CMDLINE;
    LPSTR script;
    HWND hwnd;
    FILE *fp;
    int netGame;
    int result;
    int isChild;

    (void)hPrevInstance;
    (void)nCmdShow;

    /* Added for the port: HG_DEBUG=2 (debugger output) or 4 (debug.log). */
    if (getenv("HG_DEBUG") != NULL)
        g_debugMode = atoi(getenv("HG_DEBUG"));
    SetUnhandledExceptionFilter(CrashFilter);
    /* the Vulkan renderer is part of the program; the sim loads it as "plugin\HGVK.DLL" (platform/plat.h) */
    Hgvk_RegisterBuiltin();

    /* The isolated sim child (RunSimIsolated) must not undo the parent's state. */
    isChild = getenv("HG_CHILD") != NULL;
    if (!isChild) {
        DeleteFileA("nmsave.cfg");
        DeleteFileA("hgprm.cfg");
    }
    LoadMessages();

    if (GetDeviceCaps(GetDC(NULL), BITSPIXEL) < 8) {
        MessageBoxA(NULL, g_msg16Colors, APP_NAME, MB_ICONHAND);
        exit(1);
    }
    if (!isChild && IsAlreadyRunning()) {
        MessageBoxA(NULL, g_msgAlreadyRunning, APP_NAME, MB_ICONHAND);
        exit(1);
    }

    /* 1.2: hAnet = LoadAnet("ANET2.DLL") here (and again after the window and after each sim run); nothing now: the
       network helpers start with the first network screen (Net_Unload's comment) */

    /* With a command line, go straight into the sim (development shortcut). */
    if (_stricmp(lpCmdLine, "") != 0) {
        hwnd = CreateMainWindow(hInstance, 640, 480, 0);
        Plat_SetGameWindow(hwnd);   /* the process's one window: the platform's */
        _strupr(lpCmdLine);
        BeforeSim(lpCmdLine);
        /* The original tests for /N and -N here but ignores the result. */
        if (strstr(lpCmdLine, "/N") == NULL)
            (void)strstr(lpCmdLine, "-N");
        Net_Unload();   /* 1.2: UnloadAnet() */
        result = RunSim(hwnd, lpCmdLine, 0, HG_LAUNCH_FLAGS & 2);
        /* an isolated sim child holds the foreground; let the parent's game window have it back (the
           1.2 shell reads its focus once when it starts: without it, a black menu after a mission) */
        AllowSetForegroundWindow(ASFW_ANY);
        return result;
    }

    hwnd = CreateMainWindow(hInstance, 640, 480, 0);
    Plat_SetGameWindow(hwnd);

    script = "intro";
    for (;;) {
        /* the shell gets 1.2's shipped 0: it sets its flag [0x10259598] to (arg == 1 ? 0 : !(arg & 2)), so only the
           shipped 0 gives its full setup (a list of 0x49 entries, as 1.0's shell always has; 1 or 2 give 0x33); its
           CD search with that flag runs only for the DVD edition's movie path (wavmap.ini), which this install has not */
        result = RunShell(hwnd, script, 0);
        if (IsFatal(result))
            FatalDllError();
        else if (IsQuit(result)) {
            /* the helpers' shutdown at the program's end (1.2 left anet2.dll
               to the system) */
            Net_Unload();
            return result;
        }

        fp = fopen("hgprm.cfg", "rb");
        if (fp == NULL) {
            MessageBoxA(NULL, "Error opening Heavy Gear parameter file.", APP_NAME, MB_ICONHAND);
            exit(1);
        }
        if (fread(prm, sizeof(prm), 1, fp) != 1) {
            MessageBoxA(NULL, "Error reading Heavy Gear parameter file.", APP_NAME, MB_ICONHAND);
            exit(1);
        }
        fclose(fp);

        /* /N or -N marks a network (NetMech) game, which needs the network session the shell opened: it stays up
           (1.2: ANET stayed loaded), and the sim runs in this process. Otherwise the network stops here (1.2:
           UnloadAnet). */
        _strupr(simCmdLine);
        BeforeSim(simCmdLine);
        netGame = strstr(simCmdLine, "/N") != NULL || strstr(simCmdLine, "-N") != NULL;
        if (!netGame)
            Net_Unload();

        /* Not a network game: the sim runs in a second copy of this exe (RunSimIsolated); when that cannot be
         * started, in this process. */
        if (!(g_isolateSim && !netGame && RunSimIsolated(hwnd, simCmdLine, &result)))
            result = RunSim(hwnd, simCmdLine, 0, HG_LAUNCH_FLAGS & 2);
        if (IsFatal(result))
            FatalDllError();
        else if (IsQuit(result)) {
            Net_Unload();   /* at quit, as above */
            return result;
        }

        script = "sim";
    }
}
