#include "cmdline_parse.h"
#include "../sound/mono_clear.h"
#include "fns.h"
#include "../ai/entry_collect.h"
#include "../world/node_set_3.h"
#include "../world/str_compare.h"
#include "math_abs.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../util/access.h"
#include "../world/keyboard_flush.h"
#include "../data/world.h"
#include "../data/display.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/pool.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../ai/nav_set_2.h"
#include "../crt/crt_str_2.h"
#include "../crt/math_abs.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "../debug/mono_clear.h"
#include "../mission/mission_open.h"
#include "../net/anet_attach.h"
#include "../world/collide_no.h"
static const char g_strVesa480Dll[12] = "vesa480.dll";  /* vesa480.dll (was 0x10135550) */
static const char g_strThisProgramMustBeLaunchedFromHGEXE[44] = "This program must be launched from HG.EXE\n";  /* This program must be launched from HG.EXE\n (was 0x101354e8) */
static const char g_strS[4] = "s.$";  /* s.$ (was 0x10135514) */
static const char g_strOnegrid[8] = "onegrid";  /* onegrid (was 0x10135540) */
static const char g_strNogrid[8] = "nogrid";  /* nogrid (was 0x1013552c) */
static const char g_strMcgaDll[12] = "mcga.dll";  /* mcga.dll (was 0x10135560) */
static const char g_strLutdump[8] = "lutdump";  /* lutdump (was 0x1013556c) */
static const char g_strLow[4] = "low";  /* low (was 0x1013555c) */
static const char g_strHigh[8] = "high";  /* high (was 0x10135548) */
static const char g_strHgdebugTxt[12] = "hgdebug.txt";  /* hgdebug.txt (was 0x10135574) */
static const char g_strGriddraw[12] = "griddraw";  /* griddraw (was 0x10135534) */
static const char g_strGrid[8] = "grid";  /* grid (was 0x10135524) */
static const char g_strFmtSB[4] = "%s";  /* %s (was 0x1013558c) */
static const char g_strEmptyF[4] = " ,";  /*  , (was 0x101354e4) */


/* The driver name at 0x109e89e4 (12 bytes, then a terminator). */
static void W9d_SetDriver(const char *name)
{
    g_driverNameFlags = g_driverNameFlags | 1;
    Str_CopyN((g_driverName), name, 0xc);
    g_driverName2[0] = 0;
}

static void W9d_Switch(char *tok, uint32_t *opts)
{
    char *p;
    int c;

    switch (Crt_ToUpper((int8_t)tok[1])) {
    case 'B':
        p = Crt_StrChr(tok, '=');
        if (p != 0)
            g_animNameBackground = p + 1;
        break;
    case 'C':
        opts[0] = 1;
        break;
    case 'D':
        g_monoPresent = 1;
        break;
    case 'E':
        Crt_Remove((g_strHgdebugTxt));
        g_nameLookupOn = 1;
        break;
    case 'F': {
        int32_t n = 10;

        if (tok[2] == '=')
            n = Crt_StrToL(tok + 3, 0, 10);
        g_timerWaitMs = (int32_t)(u32a)((uint32_t)(0xb5 / n));
        break;
    }
    case 'G':
        p = Crt_StrChr(tok, '=');
        if (p != 0)
            g_animNameFrames = p + 1;
        break;
    case 'J':
        /* -J=path set the archive path only the deleted Archive_Open read; -J still
           turns the log on, as before */
        /* falls through */
    case 'L':
        g_logOn = 1;
        break;
    case 'M':
        Mono_Enable();
        g_monoPresent = 1;
        break;
    case 'N':
        g_netActive = 1;
        g_driverNameFlags = g_driverNameFlags | 4;
        p = Crt_StrChr(tok, '=');
        if (p == 0) {
            g_netConnectText[0] = 0;
        } else {
            Str_CopyN((g_netConnectText), p + 1, 0x100);
            g_cmdlineText[0] = 0;
        }
        Net_AttachSession();          /* 1.2: Anet_Attach("ANET2.DLL") (HGSIM 0x1003c5a0); now the helpers' session check */
        break;
    case 'O':
        if (tok[3] == '=') {
            c = Crt_ToUpper((int8_t)tok[2]);
            if (c == 'E')
                g_cmdOtherSide = tok + 4;
            else if (c == 'F')
                g_cmdOwnSide = tok + 4;
        }
        break;
    case 'P':
        g_cmdlineP = 1;
        break;
    case 'Q':
        Collide_NoModelBox();
        break;
    case 'R':
        g_cmdlineR = 1;
        break;
    case 'S':
        opts[1] = 0;
        break;
    case 'T':
        p = Crt_StrChr(tok, '=');
        if (p != 0)
            Mission_OpenArchive(p + 1);
        break;
    case 'V':
        if (Crt_ToUpper((int8_t)tok[2]) == 'G') {
            g_driverNameFlags = g_driverNameFlags | 1;
            p = Crt_StrChr(tok, '=');
            if (p == 0) {
                g_driverName[0] = 0;
            } else {
                Str_CopyN((g_driverName), p + 1, 0xc);
                g_driverName2[0] = 0;
            }
        } else if (tok[2] == '=') {
            uint32_t digit;

            if (g_crtMbCurMax > 1)
                digit = (uint32_t)Crt_IsCType((int8_t)tok[3], 4);
            else
                digit = U16(((const uint8_t *)g_crtCtypeAt[0]), (int32_t)(uint8_t)tok[3] * 2) & 4; /* unsigned index: 1.2 used the signed character */
            if (digit != 0)
                g_pluginDriver = (uint32_t)Crt_AToI(tok + 3);
        }
        break;
    case 'X':
        if (tok[2] == '=') {
            switch (Crt_ToUpper((int8_t)tok[3])) {
            case 'F':
                Nav_SetMode(4);
                break;
            case 'G':
                g_cmdLineXMode = 0;
                g_monoShowPage = 1;
                Nav_SetMode(1);
                break;
            case 'M':
            case 'P':
                g_cmdLineXMode = 1;
                g_monoShowPage = 0;
                Nav_SetMode(1);
                break;
            case 'S':
                Nav_SetMode(2);
                break;
            default:
                break;
            }
        }
        Mono_Enable();
        g_monoPresent = 1;
        opts[1] = 0;
        break;
    case 'Z':
        /* the display choice ("Z=H": the renderer, else software): ignored, the renderer is always there */
        break;
    default:
        Error_System(10, (g_strFmtSB), tok);
        break;
    }
}

// FUNCTION: HGSIM 0x1002ad50
int __cdecl CmdLine_Parse(char *cmdline, uint32_t *opts, char *rest)
{
    int result = 1;
    char *tok;

    if (cmdline == 0) {
        Crt_Printf((g_strThisProgramMustBeLaunchedFromHGEXE));
        result = 0;
    }
    Str_Copy(rest, (g_strS));
    tok = Str_NextToken_100fd560(cmdline, (g_strEmptyF));
    while (tok != 0) {
        if (tok[0] == '/' || tok[0] == '-') {
            char *sw = tok + 1;

            /* 1.2 also knows "/d3d" and "/3dfx" here (its 3D mode words); the port has neither word: the
               shell and the launcher do not send them */
            if (Str_CompareNoCase(sw, (g_strGrid)) == 0)
                g_world.gridOn = 1;
            else if (Str_CompareNoCase(sw, (g_strNogrid)) == 0)
                g_world.gridOn = 0;
            else if (Str_CompareNoCase(sw, (g_strGriddraw)) == 0)
                g_world.drawMarkers = 1;
            else if (Str_CompareNoCase(sw, (g_strOnegrid)) == 0)
                g_world.oneCell = 1;
            else if (Str_CompareNoCase(sw, (g_strHigh)) == 0)
                W9d_SetDriver((g_strVesa480Dll));
            else if (Str_CompareNoCase(sw, (g_strLow)) == 0)
                W9d_SetDriver((g_strMcgaDll));
            else if (Str_CompareNoCase(sw, (g_strLutdump)) == 0)
                g_imageSizeCount = 1;
            else
                W9d_Switch(tok, opts);
        } else {
            Str_Copy(rest, tok);
        }
        tok = Str_NextToken_100fd560(0, (g_strEmptyF));
    }
    Mono_PutTopLine(rest);
    return result;
}
