#include <string.h>
#include "../../platform/plat.h"
#include "crt_get_2.h"
#include "crt_str_2.h"
#include "../world/str_compare.h"
#include "crt_c.h"
#include "../util/access.h"
#include "crt_ch.h"
#include "fmt_double.h"
#include "../data/crt.h"
#include "../data/worldconst.h"
#include "../data/crt9.h"
#include "../data/records10.h"
#include "str_compare.h"




// FUNCTION: HGSIM 0x10107990
void __cdecl Crt_SetEnvP(void)
{
    const char *p = g_crtEnvAt;
    uint32_t count = 0;
    char **slot;

    while (*p != 0) {
        if (*p != '=')
            count++;
        p += strlen(p) + 1;
    }
    slot = Heap_Malloc((count + 1u) * (uint32_t)sizeof(char *));   /* count * 4 + 4 on 32-bit */
    g_crtEnviron = slot;
    if (slot == 0)
        Crt_AMsgExit(9);
    p = g_crtEnvAt;
    while (*p != 0) {
        uint32_t size = (uint32_t)strlen(p) + 1u;

        if (*p != '=') {
            *slot = Heap_Malloc(size);
            if (*slot == 0)
                Crt_AMsgExit(9);
            memcpy(*slot, p, strlen(p) + 1);
            slot++;
        }
        p += size;
    }
    Heap_FreeBlock(g_crtEnvAt);
    g_crtEnvAt = 0;
    *slot = 0;
}

// FUNCTION: HGSIM 0x10107a80
int32_t __cdecl Crt_SetArgv(void)
{
    int32_t nargs;
    int32_t nchars;
    const uint8_t *cmd;
    uint8_t *block;

    Plat_ProgramPath((g_crtModuleName), 0x104);    /* the program's path (GetModuleFileNameA in the original) */
    g_crtProgramName = (char *)g_crtModuleName;
    cmd = (const uint8_t *)g_crtCommandLine;
    if (cmd[0] == 0)
        cmd = ((const uint8_t *)g_crtModuleName);
    Crt_ParseCmdLine(cmd, 0, 0, &nargs, &nchars);
    block = Heap_Malloc((uint32_t)nchars + (uint32_t)nargs * (uint32_t)sizeof(char *));   /* nargs * 4 on 32-bit */
    if (block == 0)
        Crt_AMsgExit(8);
    Crt_ParseCmdLine(cmd, (char **)(void *)block, block + (uint32_t)nargs * (uint32_t)sizeof(char *), &nargs, &nchars);
    g_crtArgv = (char **)(void *)block;
    g_crtArgc = (uint32_t)(nargs - 1);
    return nargs - 1;
}

/* The environment block from the platform layer (SDL3's copy of the process environment, UTF-8). The original took
   GetEnvironmentStringsW, converted it with WideCharToMultiByte (the ANSI code page), or GetEnvironmentStrings
   when the wide one failed (the choice kept in g_crtEnvStringsHow), and copied it to its heap. Only names or
   values outside ASCII can differ (UTF-8 instead of the code page). */
// FUNCTION: HGSIM 0x10108220
char *__cdecl Crt_GetEnvStrings(void)
{
    return Plat_Environment();
}

// FUNCTION: HGSIM 0x10108430
void __cdecl Crt_NMsgWrite(uint32_t code)
{
    /* the original keeps the message at esp+0x14 and the program name right after it (esp+0xb4) */
    char frame[0xa0 + 0x104];
    char *msg = frame;
    char *prog = frame + 0xa0;
    char *name;
    uint32_t i;
    uint32_t f;
    const char *text;

    for (i = 0; i < CRT_ERROR_MESSAGES; i++)
        if (code == g_crtErrorMessages[i].code)
            break;
    /* the original compares the dword after the table (0x400) when no code matches; every caller passes one of
       the table's codes */
    if (i == CRT_ERROR_MESSAGES || code != g_crtErrorMessages[i].code)
        return;
    f = g_crtErrorMode;
    if (f == 1 || (f == 0 && g_crtAppType == 1)) {
        uint32_t written;
        uint32_t handle;

        if (g_crtHandleBlocks[0] == 0 || (handle = U32(g_crtHandleBlocks[0], 0x10)) == 0xffffffffu)
            handle = Plat_StdHandle(2);     /* GetStdHandle(STD_ERROR_HANDLE) in the original */
        text = g_crtErrorMessages[i].text;
        Plat_FileWrite(handle, text, (uint32_t)strlen(text), &written, 0);    /* WriteFile */
        return;
    }
    if (code == 0xfc)
        return;
    if (Plat_ProgramPath(prog, 0x104) == 0)        /* GetModuleFileNameA in the original */
        memcpy(prog, g_crtTextNoProgram, 23);
    name = prog;
    if (strlen(prog) + 1 > 0x3c) {
        name = prog + strlen(prog) - 0x3b;
        Str_CopyN(name, g_envTextDots, 3);  /* "..." */
    }
    memcpy(msg, g_crtTextRuntimeError, 26);
    memcpy(msg + strlen(msg), name, strlen(name) + 1);
    memcpy(msg + strlen(msg), g_envTextBreak, strlen(g_envTextBreak) + 1);
    text = g_crtErrorMessages[i].text;
    memcpy(msg + strlen(msg), text, strlen(text) + 1);
    Crt_MessageBox(msg, g_crtTextLibrary, 0x12010);
}
