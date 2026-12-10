#include <string.h>
#include "../data/matchstats.h"
#include "../data/units.h"
#include "../debug/replay.h"

#include "misc_defs_2.h"
#include "../render/render_defs.h"
#include <stdint.h>
#include "../render/first_device.h"
#include "../util/access.h"
#include "../../platform/plat.h"
#include "../../platform/sim_platform.h"
#include "cmdline_parse.h"
#include "../core/core.h"
#include "../files/crt_f.h"
#include "../data/world.h"
#include "../data/wtb.h"
#include "../crt/crt_f.h"
#include "../crt/fmt_double.h"
#include "../files/crt_str.h"
#include "../../platform/damagelog.h"
#include "../data/mono.h"
#include "plugin_load.h"
#include "../hud/camera_pop.h"
#include "../gear/heap_alloc.h"
#include "filerec_copy.h"
#include "../hud/hud_draw_8.h"
#include "../world/str_compare.h"
#include "../sound/mono_show.h"
#include "../net/net_process.h"
#include "../render/plugindisp_refresh.h"
#include "../debug/screenshot_code.h"
#include "../debug/model_add.h"
#include "../ai/ai_target.h"
#include "../debug/debug_select.h"
#include "../ai/anim_step.h"
#include "group_for.h"
#include "../ai/unit_pick.h"
#include "../ai/image_free.h"
#include "../ai/radio_expire.h"
#include "../ai/menu_set.h"
#include "../ai/audio_mission.h"
#include "debug_unit.h"
#include "../util/hudobj_init.h"
#include "../weapon/shot_add.h"
#include "fx_spawn.h"
#include "../world/cache_dump.h"
#include "../fx/fade_finish.h"
#include "../ai/unit_for.h"
#include "audio_set.h"
#include "../world/collide_nearest.h"
#include "../hud/hudobj_set_2.h"
#include "../ai/clock_aux.h"
#include "../core/clock_frame.h"
#include "../core/clock_reset.h"
#include "../ai/entry_collect.h"
#include "../debug/mono_clear.h"
#include "../gear/screen_alloc.h"
#include "../world/mono_clear.h"
#include "../debug/camera_update.h"
#include "menu_key.h"
#include "../ai/game_shutdown.h"
#include "../world/grid_free.h"
#include "../world/part_list.h"
#include "../ai/display_restart.h"
#include "../world/grid_quad.h"
#include "../gear/anim_fall.h"
#include "../gear/geartype_value1e.h"
#include "../view/camera_ground.h"
#include "../files/camera_mode.h"
#include "../gear/animplayer_release.h"
#include <stdint.h>
#include "../net/gearword_pack.h"
#include "../gear/input_reload.h"
#include "../hud/input_poll.h"
#include "../ai/input_close.h"
#include "../menu/light_enable.h"
#include "../world/light_free.h"
#include "../debug/error_fatal.h"
#include "../world/matrix_to.h"
#include "../hud/hud_draw_9.h"
#include "../menu/screen_add.h"
#include "../input/input_setup.h"
#include "../menu/objective_add.h"
#include "../hud/hud_reset.h"
#include "../mission/objective_evaluate.h"
#include "../mission/objective_update.h"
#include "../mission/mercs_load.h"
#include "../net/hud_save.h"
#include "../menu/title_show.h"
#include "../world/keyboard_flush.h"
#include "../world/cell_for.h"
#include "netsave_load.h"
#include "world_count.h"
#include "../gear/obj_tree.h"
#include "../hud/pane_draw.h"
#include "../hud/fx_draw.h"
#include "../ai/segment_compute.h"
#include "../files/settings_apply.h"
#include "light_depth.h"
#include "../render/sky_load.h"
#include "../render/node_set.h"
#include "../world/node_turn.h"
#include "../render/archive_item.h"
#include "../world/sceneobj_frame.h"
#include "../hud/cache_load.h"
#include "../ai/ai_pending.h"
#include "../core/timer_remove.h"
#include "fns_100d.h"
#include "../fx/palette_load.h"
#include "../world/emitter_init.h"
#include "world_reset.h"
#include "match_tally.h"
#include "../menu/str_c.h"
#include "../crt/crt_c.h"
#include "../view/detail.h"
#include "../hud/gfx_draw.h"
#include "../menu/menu_set.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "../data/display.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/pool.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../platform/drivers.h"
#include "../render/plugin.h"
#include "../data/texts.h"
#include "../data/settings.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/platform.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../ai/entry_clear.h"
#include "../ai/target_reset.h"
#include "../ai/unit_for_2.h"
#include "../core/clock_aux.h"
#include "../core/game_shutdown.h"
#include "../core/game_toggle.h"
#include "../core/rand_seed.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../debug/debug_draw_2.h"
#include "../debug/error_system.h"
#include "../debug/mono_show_2.h"
#include "../files/cache_free_2.h"
#include "../files/cache_load.h"
#include "../files/carcfg_load.h"
#include "../files/image_free.h"
#include "../files/lang_ready.h"
#include "../files/lang_setup.h"
#include "../fx/effectslot_tick.h"
#include "../fx/emitter_init.h"
#include "../fx/fx_after.h"
#include "../fx/fx_draw_2.h"
#include "../fx/fx_draw_3.h"
#include "../fx/fx_switch.h"
#include "../gear/anim_loading.h"
#include "../gear/anim_step.h"
#include "../gear/animplayer_play.h"
#include "../gear/gear_clear.h"
#include "../gear/gear_load.h"
#include "../gear/gear_run.h"
#include "../gear/gear_run_2.h"
#include "../hud/cockpit_load_2.h"
#include "../hud/hud_save.h"
#include "../input/force_exit.h"
#include "../input/force_start.h"
#include "../input/input_close.h"
#include "../input/input_poll.h"
#include "../input/input_reload.h"
#include "../input/keyboard_flush.h"
#include "../menu/menu_mission.h"
#include "../menu/menu_poll.h"
#include "../menu/mercs_load.h"
#include "../menu/pause_draw.h"
#include "../menu/screen_alloc.h"
#include "../menu/screen_draw.h"
#include "../menu/screen_free.h"
#include "../menu/screen_refresh.h"
#include "../mission/match_tally.h"
#include "../mission/objective_add.h"
#include "../net/anet_unload.h"
#include "../net/net_assign.h"
#include "../net/net_game.h"
#include "../net/net_ready.h"
#include "../net/net_set.h"
#include "../net/netsave_load.h"
#include "../render/display_restart.h"
#include "../render/display_set.h"
#include "../render/display_shutdown.h"
#include "../render/display_size.h"
#include "../render/gfx_draw.h"
#include "../render/light_depth.h"
#include "../render/light_enable.h"
#include "../render/light_free.h"
#include "../render/palette_load.h"
#include "../render/palette_load_2.h"
#include "../render/render_init.h"
#include "../render/sky_tick.h"
#include "../sound/audio_mission.h"
#include "../sound/cd_find.h"
#include "../sound/music_tick.h"
#include "../sound/radio_expire.h"
#include "../sound/radio_reset.h"
#include "../sound/sound_tick.h"
#include "../util/table_reset_2.h"
#include "../view/camera_mode_3.h"
#include "../view/camera_update.h"
#include "../world/node_launch.h"
#include "../world/world_count.h"
#include "../world/world_reset_2.h"
#include "../mission/match_reset.h"
#include "../mission/mission_reset.h"
#include "../weapon/shot_reset.h"

#ifdef _MSC_VER
#include <excpt.h>
static const char g_strZeroGamethings[20] = "ZeroGamethings()\n";  /* ZeroGamethings()\n (was 0x1014b36c) */
static const char g_strZeroChunx[16] = "ZeroChunx()\n";  /* ZeroChunx()\n (was 0x1014b380) */
static const char g_strXELFilenameFmtS[20] = "XEL Filename: %s\n";  /* XEL Filename: %s\n (was 0x1014b4d0) */
static const char g_strWinMain2PauseTimerFalse[32] = "WinMain(2): pause_timer(false)";  /* WinMain(2): pause_timer(false) (was 0x1014b610) */
static const char g_strWinMain1PauseTimerTRUE[32] = "WinMain(1): pause_timer(TRUE)";  /* WinMain(1): pause_timer(TRUE) (was 0x1014b33c) */
static const char g_strUpdateGeoCache[20] = "UpdateGeoCache()\n";  /* UpdateGeoCache()\n (was 0x1014b480) */
static const char g_strTotalTextureMapsUsedFmtD[32] = "\nTotal Texture Maps Used: %d\n";  /* \nTotal Texture Maps Used: %d\n (was 0x1014b4e4) */
static const char g_strTextureMemoryUsedFmtDBytes[36] = "\nTexture Memory Used: %d bytes\n\n";  /* \nTexture Memory Used: %d bytes\n\n (was 0x1014b498) */
static const char g_strTextureMapsUsed[20] = "Texture Maps Used:\n";  /* Texture Maps Used:\n (was 0x1014b4bc) */
static const char g_strStartSupAnim[16] = "StartSupAnim()\n";  /* StartSupAnim()\n (was 0x1014b2c4) */
static const char g_strStartPalettes[20] = "StartPalettes()\n";  /* StartPalettes()\n (was 0x1014b5d0) */
static const char g_strSimEntranceDbug[20] = "SimEntranceDbug()\n";  /* SimEntranceDbug()\n (was 0x1014b5bc) */
static const char g_strSetRes[12] = "SetRes()\n";  /* SetRes()\n (was 0x1014b3b8) */
static const char g_strSecondRender[16] = "SecondRender()\n";  /* SecondRender()\n (was 0x1014b598) */
static const char g_strScan[8] = "scan";  /* scan (was 0x1014b1dc) */
static const char g_strResetClocks[16] = "ResetClocks()\n";  /* ResetClocks()\n (was 0x1014b32c) */
static const char g_strRegisterMenu[20] = "RegisterMenu()...\n";  /* RegisterMenu()...\n (was 0x1014b458) */
static const char g_strLoadWorld[16] = "LoadWorld()\n";  /* LoadWorld()\n (was 0x1014b390) */
static const char g_strInitStaticMem[20] = "InitStaticMem()\n";  /* InitStaticMem()\n (was 0x1014b2d4) */
static const char g_strInitRandom[16] = "InitRandom()\n";  /* InitRandom()\n (was 0x1014b2fc) */
static const char g_strInitExternalCtrl[20] = "InitExternalCtrl()\n";  /* InitExternalCtrl()\n (was 0x1014b5e4) */
static const char g_strInitDrawMode[16] = "InitDrawMode()\n";  /* InitDrawMode()\n (was 0x1014b218) */
static const char g_strHgsndCfgC[12] = "hgsnd.cfg";  /* hgsnd.cfg (was 0x1014b1cc) */
static const char g_strHgsndCfgB[12] = "hgsnd.cfg";  /* hgsnd.cfg (was 0x1014b1c0) */
static const char g_strHgdifCfgB[12] = "hgdif.cfg";  /* hgdif.cfg (was 0x1014b250) */
static const char g_strHgdifCfg[12] = "hgdif.cfg";  /* hgdif.cfg (was 0x1014b244) */
static const char g_strHeavyGear[12] = "Heavy Gear";  /* Heavy Gear (was 0x1014b64c) */
static const char g_strHGNETCFGB[12] = "HGNET.CFG";  /* HGNET.CFG (was 0x1014b234) */
static const char g_strHGNETCFG[12] = "HGNET.CFG";  /* HGNET.CFG (was 0x1014b228) */
static const char g_strGoLaunchGOREADY[24] = "GoLaunch == GO_READY\n";  /* GoLaunch == GO_READY\n (was 0x1014b5f8) */
static const char g_strGenerateGammas[20] = "generate_gammas()\n";  /* generate_gammas()\n (was 0x1014b2e8) */
static const char g_strFmtSE[4] = "%s";  /* %s (was 0x1014b25c) */
static const char g_strFmtSD[4] = "%s";  /* %s (was 0x1014b240) */
static const char g_strFmtSC[4] = "%s";  /* %s (was 0x1014b1d8) */
static const char g_strFirstStaticCache[20] = "FirstStaticCache()\n";  /* FirstStaticCache()\n (was 0x1014b3d8) */
static const char g_strFirstShots[16] = "FirstShots()\n";  /* FirstShots()\n (was 0x1014b35c) */
static const char g_strFirstShadowManager[24] = "FirstShadowManager()\n";  /* FirstShadowManager()\n (was 0x1014b504) */
static const char g_strFirstResource[20] = "FirstResource()\n";  /* FirstResource()\n (was 0x1014b298) */
static const char g_strFirstRender[16] = "FirstRender()\n";  /* FirstRender()\n (was 0x1014b31c) */
static const char g_strFirstPowerUp[16] = "FirstPowerUp()\n";  /* FirstPowerUp()\n (was 0x1014b51c) */
static const char g_strFirstPerfSetting[20] = "FirstPerfSetting()\n";  /* FirstPerfSetting()\n (was 0x1014b5a8) */
static const char g_strFirstNetwork[16] = "FirstNetwork()\n";  /* FirstNetwork()\n (was 0x1014b270) */
static const char g_strFirstMenu[16] = "FirstMenu()\n";  /* FirstMenu()\n (was 0x1014b448) */
static const char g_strFirstInputs[16] = "FirstInputs()\n";  /* FirstInputs()\n (was 0x1014b438) */
static const char g_strFirstIFTable[16] = "FirstIFTable()\n";  /* FirstIFTable()\n (was 0x1014b564) */
static const char g_strFirstGPAnim[16] = "FirstGPAnim()\n";  /* FirstGPAnim()\n (was 0x1014b414) */
static const char g_strFirstFForce[16] = "FirstFForce()\n";  /* FirstFForce()\n (was 0x1014b540) */
static const char g_strFirstEyepoint[20] = "FirstEyepoint()\n";  /* FirstEyepoint()\n (was 0x1014b424) */
static const char g_strFirstExternalCtrl[24] = "FirstExternalCtrl()\n";  /* FirstExternalCtrl()\n (was 0x1014b280) */
static const char g_strFirstEnvironment[20] = "FirstEnvironment()\n";  /* FirstEnvironment()\n (was 0x1014b3c4) */
static const char g_strFirstDropPickup[20] = "FirstDropPickup()\n";  /* FirstDropPickup()\n (was 0x1014b52c) */
static const char g_strFirstCoverPoints[20] = "FirstCoverPoints()\n";  /* FirstCoverPoints()\n (was 0x1014b550) */
static const char g_strFirstClock[16] = "FirstClock()\n";  /* FirstClock()\n (was 0x1014b260) */
static const char g_strFirstClassFunctions[24] = "FirstClassFunctions()\n";  /* FirstClassFunctions()\n (was 0x1014b574) */
static const char g_strFirstAudio[16] = "FirstAudio()\n";  /* FirstAudio()\n (was 0x1014b30c) */
static const char g_strFirstAI[12] = "FirstAI()\n";  /* FirstAI()\n (was 0x1014b58c) */
static const char g_strDoFirstObjtv[20] = "DoFirstObjtv()...\n";  /* DoFirstObjtv()...\n (was 0x1014b46c) */
static const char g_strDbt[8] = ".dbt";  /* .dbt (was 0x1014b1e4) */
static const char g_strCollectMissionAudio[24] = "CollectMissionAudio()\n";  /* CollectMissionAudio()\n (was 0x1014b3a0) */
static const char g_strCallingEndTheMission[28] = "Calling EndTheMission()\n";  /* Calling EndTheMission()\n (was 0x1014b630) */
static const char g_strCachePreloads[20] = "CachePreloads()\n";  /* CachePreloads()\n (was 0x1014b3ec) */
static const char g_strCacheIni[12] = "cache.ini";  /* cache.ini (was 0x1014b2ac) */
static const char g_strAttemptingToShutdownFromAnUnknownFatalEr[52] = "Attempting to shutdown from an unknown fatal error.";  /* Attempting to shutdown from an unknown fatal error (was 0x1014b658) */
static const char g_strAfterWorldLoader[20] = "AfterWorldLoader()\n";  /* AfterWorldLoader()\n (was 0x1014b400) */
static const char g_strAB[4] = "a+";  /* a+ (was 0x1014b494) */

/* Each call pushes its arguments and pops them right after, as in the original. */
#pragma optimize("", off)
#define W21_TRY __try
#define W21_FINALLY __finally
#define W21_ABNORMAL() AbnormalTermination()
#else
#define W21_TRY
#define W21_FINALLY
#define W21_ABNORMAL() 0 /* only the MSVC build has the __try; elsewhere no exception unwinds through it */
#endif

typedef uint32_t(__cdecl *W21F0)(void);
typedef uint32_t(__cdecl *W21F1)(uint32_t);
typedef uint32_t(__cdecl *W21F4)(uint32_t, uint32_t, uint32_t, uint32_t);

/* a function pointer kept in DLL data */

/* the display driver's flip test through slot +0x20 of [0x1015e688] (-1 without [0x1017b920]) */
static int32_t W21_DriverReady(void)
{
    if (g_window.active != 0)
        return (int32_t)Display_Ask();
    return -1;
}

/* the MEMORYSTATUS Plat_MemoryStatus fills (0x20 bytes, its length set first) */
typedef struct SimMemStatus {
    uint32_t length;            /* +0x0: 0x20 */
    uint32_t load;
    uint32_t totalPhys;         /* +0x8: the only word the game reads */
    uint32_t availPhys;
    uint32_t totalPage;
    uint32_t availPage;
    uint32_t totalVirtual;
    uint32_t availVirtual;
} SimMemStatus;
typedef char SimMemStatus_Size[sizeof(SimMemStatus) == 0x20 ? 1 : -1];

/* the six heaps, the first one sized by the physical memory; system error 9 when even its smallest size fails */
static void W21_Heaps(const SimMemStatus *memStatus)
{
    if (memStatus->totalPhys > 0x1e84800)
        g_heapDefault = SimPlat_HeapCreate(1, 0x3e8000, 0);
    else if (memStatus->totalPhys > 0x16e3600)
        g_heapDefault = SimPlat_HeapCreate(1, 0x1f4000, 0);
    else
        g_heapDefault = SimPlat_HeapCreate(1, 0xfa000, 0);
    g_heapMediumA = SimPlat_HeapCreate(1, 0x177000, 0);
    g_heapMediumB = SimPlat_HeapCreate(1, 0x177000, 0);
    g_heapLarge = SimPlat_HeapCreate(1, 0x36b000, 0);
    g_heapSmall = SimPlat_HeapCreate(1, 0xaa000, 0);
    g_heapModels = SimPlat_HeapCreate(1, 0x20000, 0);
    if (g_heapDefault == 0) {
        g_heapDefault = SimPlat_HeapCreate(1, 0xfa000, 0);
        if (g_heapDefault == 0)
            Error_System((uint32_t)(9), g_text.insufficientMemoryAvailable);
    }
    g_heapCurrent = g_heapDefault;
    /* 1.2 (0x1006fcfc) notes the time here; its texture preload stops 30 s after (Vulkan only) */
    g_w31TexStart = Plat_TicksMs();
}

/* 1.2 0x1014a590: the CD is needed */
uint32_t g_w33CdNeeded;

// FUNCTION: HGSIM 0x10084feb
uint32_t __cdecl SimMain(uint32_t instance, uint32_t unused1, char *cmdline, uint8_t *net, uint32_t unused2,
                           uint32_t window)
{
    uint8_t systemTime[0x10];   /* [ebp-0x30] */
    FirstDeviceParams drv;      /* [ebp-0x88], the display driver's start record (1.2: 0x50 bytes; first_device.h) */
    uint32_t opts[2];           /* [ebp-0x90] / [ebp-0x8c] */
    char mission[0x48];         /* [ebp-0xd8] */
    SimMemStatus memStatus;     /* [ebp-0x108] */
    uint32_t firstQuit = 0, zero34 = 0, zeroDc = 0, i, j, hasDc;
    const uint8_t *fd;
    int32_t cfg, ret;
    uint32_t cd;
    const char *name;

    (void)unused1;
    /* 1.2 (0x1006fb36): the launcher's last argument but one says whether the CD is needed: 1 (1.0's launcher) or
       without bit 2 yes, with bit 2 ("no CD") no; 1.2 keeps it in [0x1014a590] (g_w33CdNeeded) */
    cd = 1;
    if (unused2 != 1)
        cd = (unused2 & 2) == 0;
    g_w33CdNeeded = cd;
    g_world.gridOn = 1;
    Lang_Setup();
    (void)window;               /* 1.2 keeps it ([0x1014a594]); the platform has it (Plat_GameWindow) */
    g_instance = instance;
    {
        int sw, sh;

        Plat_ScreenSize(&sw, &sh);      /* GetSystemMetrics(SM_CXSCREEN / SM_CYSCREEN): SDL3 */
        g_displayWidth = (int32_t)(u32a)((uint32_t)sw);
        g_displayHeight = (int32_t)(u32a)((uint32_t)sh);
    }
    /* GlobalAlloc / GlobalSize / GetSystemTime / GlobalMemoryStatus: the platform's */
    g_replayBuffer = Plat_BlockAlloc(0x249f0);
    g_replayBufferSize = (int32_t)(u32a)(Plat_BlockSize(BYTES(g_replayBuffer)));
    Plat_SystemTime(systemTime);
    Mem_Fill(&memStatus, 0, sizeof(memStatus));
    memStatus.length = sizeof(memStatus);
    Plat_MemoryStatus(&memStatus);
    W21_Heaps(&memStatus);
    opts[1] = 1;
    opts[0] = 0;
    /* 1.2 copied the environment variable HEAVYGEARPATH into the data folder here (getenv + strcpy, 0x1006fd1b..
       0x1006fd3f); dropped */
    /* SetEnvironmentVariableA("FX_GLIDE_NO_SPLASH", "1"): only 3dfx's Glide read it; deleted (Vulkan only) */
    if ((int32_t)NetSave_LoadFile((const char *)(g_strHgsndCfgB), &g_settingsRecord) == -1) {
        if (g_settingsRecord == 0)
            Error_System((uint32_t)(0x11), (const char *)(g_strFmtSC), (const char *)g_strHgsndCfgC);
        else
            memcpy(g_settingsRecord, ((uint8_t *)&g_settings.audioOption3), 0x1b * 4);
    } else {
        memcpy(((uint8_t *)&g_settings.audioOption3), g_settingsRecord, 0x1b * 4);
    }
    if (g_settingsRecord != 0) {
        View_SetTextures((uint32_t)(zeroDc), (uint32_t)(SETREC->textures));
        View_SetTerrainTextures((uint32_t)(zeroDc), (uint32_t)(SETREC->terrainTextures));
    }
    g_volumeScaled = (int32_t)(u32a)(SETREC->volume);
    g_volumeSaved = (int32_t)(u32a)(((u32a)g_volumeScaled));
    g_driverNameFlags = 0;
    if ((int8_t)SETREC->driverName[0] != 0) {
        g_driverNameFlags |= 1;
        if (Str_CompareNoCase((const char *)SETREC->driverName, (const char *)(g_strScan)) == 0) {
            g_driverName[0] = 0;
        } else {
            Str_CopyN((char *)(g_driverName), (const char *)SETREC->driverName, (uint32_t)(0xc));
            g_driverName2[0] = 0;
        }
    }
    if (CmdLine_Parse((char *)(cmdline), (uint32_t *)(opts), (char *)(mission)) == 0)
        return 0;
    if (g_imageSizeCount != 0) {
        Str_Copy(g_wtbLogPath, (const char *)(mission));
        Str_Cat(g_wtbLogPath, (const char *)(g_strDbt));
    }
    /* 1.2 asks for a renderer plugin by slot here (Plugin_Choose "RASTER" 0x1006fed0..) and stops with error 0x51
       when a software one was chosen; the Vulkan renderer is built in and the only one, so nothing is chosen */
    if (g_w33CdNeeded != 0) {          /* 1.2: the CD search only when the CD is needed */
        if ((int8_t)Cd_FindDrive() == 0)
            Error_System((uint32_t)(0x53), g_text.pleaseInsertHeavyGearCd, (uint32_t)(0));
        else
            Plat_SystemTime(systemTime);
    }
    Display_SizeFromDriverName((const char *)(g_driverName));
    if (g_logOn != 0)
        Log_Open();
    /* 1.2 loads the plugins listed in dllfile.ini here (0x10036876); the built-in Vulkan renderer needs no load */
    if (Screen_SetupViewport() == 0)
        Error_System((uint32_t)(0x50), (const char *)((uint32_t)(0)));
    /* 1.2 (SimMain 0x1006ffb0..) sets its 3DFX / PowerVR mode flag [0x1014b954] here from the plugin's name. The
       port has only the Vulkan renderer and always runs that mode: the name test and the flag are gone and the
       mode's side of every test is unconditional */
    Debug_DamageLogPrint((const char *)(g_strInitDrawMode));
    Display_SetMode((uint32_t)(5), (uint32_t)(0), &g_screen.rect, (uint32_t)(0xffffffffu), (uint32_t)(0xffffffffu), (uint32_t)(0));
    Plat_WindowSend(Plat_GameWindow(), 0x41f, 0, 0);
    Plat_WindowSend(Plat_GameWindow(), 0x1c, 1, 0);
    Plat_CursorVisible(0);          /* the original's ShowCursor(FALSE) loop: SDL3 */
    g_window.mouse.cursorShown = 0;
    if (g_netActive != 0) {
        if (net == 0)
            net = (uint8_t *)SimPlat_HeapAlloc(g_heapCurrent, 9, 0x13c);
        ((NetGame *)net)->keys = (uint16_t *)SimPlat_HeapAlloc(g_heapCurrent, 9, 0x10);   /* the players' keys */
        Mem_Fill(((NetGame *)net)->keys, (uint32_t)(0xfa01), (uint32_t)(0x10));
        if ((int8_t)g_netConnectText[0] == 0) {
            g_playerSelf = 0;
            g_netRole = 0;
            g_timerMode = 0;
            UNIT(g_playerSelf)->driver.u32 = 0;
        } else {
            NetSave_Load((void *)(net));
            Str_CopyN(((NetGame *)net)->name, (const char *)(g_netConnectText), (uint32_t)(0x100));
            ((NetGame *)net)->name[0xff] = 0;
            g_netActive = (uint32_t)((NetGame *)net)->playerCount;
        }
    }
    if (g_netActive != 0) {
        cfg = (int32_t)Settings_Load((const char *)(g_strHGNETCFG), &g_gameConfig);
        if (cfg == -1 || g_gameConfig == 0)
            Error_System((uint32_t)(0x11), (const char *)(g_strFmtSD), (const char *)g_strHGNETCFGB);
    } else {
        cfg = (int32_t)Settings_Load((const char *)(g_strHgdifCfg), &g_gameConfig);
        if (cfg == -1 || g_gameConfig == 0)
            Error_System((uint32_t)(0x11), (const char *)(g_strFmtSE), (const char *)g_strHgdifCfgB);
    }
    Debug_DamageLogPrint((const char *)(g_strFirstClock));
    W21_TRY {
        Clock_Restart();
        Debug_DamageLogPrint((const char *)(g_strFirstNetwork));
        Net_GameStart(net);
        Debug_DamageLogPrint((const char *)(g_strFirstExternalCtrl));
        if (Net_Ready() == 0) {
            g_quitRequested = 1;
            g_quitCount = 3;
        }
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strFirstResource));
        Cache_Start((char *)(g_strHeavygPrj), (const char *)(g_strCacheIni));
        Debug_DamageLogPrint((const char *)(g_strStartSupAnim));
        /* the original's GetDC and GetDeviceCaps(NUMCOLORS) == -1: a true-colour screen, which every screen is now
           (SDL3 and Vulkan; no 256-colour palette device): always 1 */
        hasDc = 1;
        Anim_StartLoading((uint32_t)(hasDc));
        Debug_DamageLogPrint((const char *)(g_strInitStaticMem));
        Net_ProcessMessages();
        Lang_Ready();     /* (the original pushes the mission name; 0x100b6590 reads no argument) */
        Debug_DamageLogPrint((const char *)(g_strGenerateGammas));
        Gamma_BuildTable();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strInitRandom));
        Rand_Seed((uint32_t)(zero34));
        Debug_DamageLogPrint((const char *)(g_strFirstAudio));
        Audio_MissionStart((uint32_t)(window));
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strFirstRender));
        Render_Init();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strResetClocks));
        Clock_ResetAll();
        Debug_DamageLogPrint((const char *)(g_strWinMain1PauseTimerTRUE));
        Timer_Pause((unsigned short)((uint32_t)(0x80)), (short)((uint32_t)(1)));
        Debug_DamageLogPrint((const char *)(g_strFirstShots));
        Shot_ResetAll();
        Debug_DamageLogPrint((const char *)(g_strZeroGamethings));
        Target_ResetAll();
        Debug_DamageLogPrint((const char *)(g_strZeroChunx));
        Fade_FinishAll();
        Net_ProcessMessages();
        Light_ResetAll();
        Emitter_InitAll();
        Debug_DamageLogPrint((const char *)(g_strLoadWorld));
        World_Reset((const char *)(mission));
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strCollectMissionAudio));
        SaveGame_Register();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strSetRes));
        Screen_RefreshRects();
        Debug_DamageLogPrint((const char *)(g_strFirstEnvironment));
        Sky_SetupDay();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strFirstStaticCache));
        SceneObj_LoadAll();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strCachePreloads));
        Table_ResetSetsCall();
        Net_ProcessMessages();
        Cache_DropFree((char *)FILE_EXT(FX_WTB));
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strAfterWorldLoader));
        Match_TallyStart();
        Debug_DamageLogPrint((const char *)(g_strFirstGPAnim));
        Gear_ClearSlotsLast();
        Debug_DamageLogPrint((const char *)(g_strFirstEyepoint));
        Camera_SetupModes();
        Debug_DamageLogPrint((const char *)(g_strFirstInputs));
        Input_Reload();
        Net_ProcessMessages();
        Radio_Reset();
        Net_ProcessMessages();
        Sky_Load((const char *)(mission));
        Debug_DamageLogPrint((const char *)(g_strFirstMenu));
        Cockpit_Load();
        Debug_DamageLogPrint((const char *)(g_strRegisterMenu));
        Screen_AddKey((uint32_t)(1));
        Screen_AddKey((uint32_t)(2));
        Screen_AddKey((uint32_t)(3));
        Screen_AddKey((uint32_t)(5));
        Screen_AddKey((uint32_t)(6));
        Screen_AddKey((uint32_t)(4));
        Screen_AddKey((uint32_t)(7));
        Screen_AddKey((uint32_t)(8));
        Screen_AddKey((uint32_t)(9));
        Screen_AddKey((uint32_t)(10));
        Debug_DamageLogPrint((const char *)(g_strDoFirstObjtv));
        for (i = 0; (int32_t)i < g_missions.sideCount; i++) {
            Net_ProcessMessages();
            Objective_Start(&g_missions.sides[i], (uint32_t)(i));
        }
        Debug_DamageLogPrint((const char *)(g_strUpdateGeoCache));
        SceneObj_FrameUpdate();
        Net_ProcessMessages();
        if (g_imageSizeCount != 0) {
            g_wtbLog = (void *)(Crt_FOpen(g_wtbLogPath, (const char *)(g_strAB)));
            Crt_FPrintf((void *)g_wtbLog, (const char *)(g_strTextureMemoryUsedFmtDBytes), (uint32_t)(g_wtbTexelTotal));
            Crt_FPrintf((void *)g_wtbLog, (const char *)(g_strTextureMapsUsed));
            for (i = 0; (int32_t)i < 0x200; i++) {
                Net_ProcessMessages();
                g_worldNameAt = (const char *)W31_NAME(i, 0); /* the moved table */
                for (j = 0; (int32_t)j < 0x20; j++) {
                    if (*(const int8_t *)g_worldNameAt == 0) /* a pointer into our table now */
                        break;
                    g_wtbLogCount += 1;
                    Crt_FPrintf((void *)g_wtbLog, (const char *)(g_strXELFilenameFmtS), g_worldNameAt);
                    g_worldNameAt += W31_FRAME_SIZE;
                }
            }
            Crt_FPrintf((void *)g_wtbLog, (const char *)(g_strTotalTextureMapsUsedFmtD), (uint32_t)(g_wtbLogCount));
            g_worldNameAt = 0;
            Crt_FClose((void *)g_wtbLog);
            g_wtbLog = 0;
        }
        Debug_DamageLogPrint((const char *)(g_strFirstShadowManager));
        Shadow_Build();
        Debug_DamageLogPrint((const char *)(g_strFirstPowerUp));
        Slot16_ResetAll();
        Debug_DamageLogPrint((const char *)(g_strFirstDropPickup));
        Part_ListInitCall();
        Debug_DamageLogPrint((const char *)(g_strFirstFForce));
        if (SETREC->forceFeedback != 0) {
            if (Force_Start((uint32_t)(window), (uint32_t)(0)) == 0)
                g_forceFeedback = 1;
            Net_ProcessMessages();
        }
        Match_ResetStats();
        Debug_DamageLogPrint((const char *)(g_strFirstCoverPoints));
        Entry_Rebuild();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strFirstIFTable));
        Ai_BuildWeaponTable();
        Debug_DamageLogPrint((const char *)(g_strFirstClassFunctions));
        Gear_RunMethods();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strFirstAI));
        if (g_netActive != 0)
            Net_AssignOwners();
        else
            Mission_ResetSides();
        Debug_DamageLogPrint((const char *)(g_strSecondRender));
        World_LinkCells();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strFirstPerfSetting));
        Settings_Apply();
        if (g_monoPresent != 0) {
            Debug_DamageLogPrint((const char *)(g_strSimEntranceDbug));
            Mono_ShowVersion((const char *)(mission), (uint32_t)(0));
        }
        Net_ProcessMessages();
        Fx_AfterPoolNone();
        Net_ProcessMessages();
        World_CountSingle();
        Display_Shutdown();
        /* the "3dfx" display set-up, the only one left */
        g_pluginWord08 = 0;
        g_pluginDriver = 6;
        g_displayDriver = &g_displayPlugin;
        if (Display_SetMode((uint32_t)(g_pluginDriver), (uint32_t)(g_pluginWord08), &g_screen.rect, (uint32_t)(((u32a)g_window.mode.w)), (uint32_t)(((u32a)g_window.mode.h)), (uint32_t)(0)) == 0)
            Error_System((uint32_t)(0x50), g_text.errorProfilingVideoModes);
        if (((u32a)g_window.mode.w) == 0x280 && ((u32a)g_window.mode.h) == 0x1e0) {
            g_screen.lineWidth1 = (uint32_t)g_screen.pane.image->maxX + 1;
            g_screen.lineHeight1 = (uint32_t)g_screen.pane.image->maxY + 1;
            g_screen.pane.image->maxY = (int32_t)((uint32_t)g_screen.pane.image->maxY - 1);
            g_screen.lineLeft = 0;
            g_screen.lineTop = 0;
            g_screen.lineRight = (uint32_t)g_screen.pane.right;
            g_screen.lineBottom = (uint32_t)g_screen.pane.bottom;
            g_screen.lineSurface = 1;
            /* 1.2 also sets the surface descriptor (+0x00: &g_screen.lineSurface), the render target (+0x2c:
               [0x1014a114], g_displayInitArgB) and the window (+0x4c), which the renderer does not read: first_device.h */
            memset(&drv, 0, sizeof(drv));   /* the fields the original never sets */
            drv.ddraw = NULL;               /* -0x68: 1.2 passed its DirectDraw object (0x1014a108); none here */
            drv.width = 0x280;              /* -0x4c */
            drv.height = 0x1e0;             /* -0x48 */
            drv.zMask = 0xffff;             /* -0x44 */
            drv.cacheSize = 0x200;          /* -0x60 */
            drv.textureBpp = 8;             /* -0x84 */
            /* 1.2: its 3DFX / PowerVR flag here (1.0: 0x80) */
            drv.flags = 1u;    /* -0x80: 1 = the 3DFX / PowerVR mode, always on */
            if (SETREC->at03c != 0)
                drv.flags |= 0x200;
            if (g_fogSwitch != 0) {
                drv.flags |= 2;
                drv.fogMode = 3;            /* -0x78 */
                drv.fogColor = ((uint32_t)g_fogColourD << 24) | ((uint32_t)g_fogColourA << 16) | ((uint32_t)g_fogColourB << 8) | (uint32_t)g_fogColourC;
                drv.fogStart = 1.0f;        /* -0x70: 0x3f800000 */
                drv.fogEnd = 500000.0f;     /* -0x6c: 0x48f42400 */
            }
            FirstDevice(&drv);
        }
        /* 1.2 (0x1006fae1) sets up the effect pool here, after the display and renderer set-up (its particle
           layout and the particle types' textures depend on the 3D mode) */
        Fx_FillPool();
        if (hasDc != 0) {           /* the original asks GetDeviceCaps(NUMCOLORS) again: a true-colour screen */
            Debug_DamageLogPrint((const char *)(g_strStartPalettes));
            Palette_LoadCustom((uint32_t)(0));
            Net_ProcessMessages();
        } else {
            name = g_paletteNames[16];
            if ((int8_t)name[0] != 0) {
                fd = ((const uint8_t *)Cache_Load((char *)(name), (char *)FILE_EXT(FX_COL), (uint32_t *)0));
                if (fd != 0)
                    Display_SetPalette(0, 0x100, fd, 1);
                Net_ProcessMessages();
            }
        }
        if (g_hudPaletteOn == 0) {
            g_hudPaletteOn = 1;
            Hud_SavePalette();
        }
        g_window.shown = 1;
        if (g_replayBuffer != 0)
            Plat_BlockFree(BYTES(g_replayBuffer));
        g_replayBuffer = 0;
        g_replayBufferSize = (int32_t)(u32a)(0);
        if (g_heapModels != 0)
            SimPlat_HeapDestroy(g_heapModels);
        g_heapModels = 0;
        if (g_fullScreenBusy == 0)
            g_netSetupFlags |= 2;
        STATS->at01d = 1;
        STATS->scorer.u32 = 0xffffffffu;
        g_clockResume = 1;
        Render_PreloadFileTextures();
        Net_ProcessMessages();
        Render_PreloadTextures();
        Net_ProcessMessages();
        Debug_DamageLogPrint((const char *)(g_strInitExternalCtrl));
        Net_SetPlayerFlags();
        while (((s32a)g_quitCount) < 3) {
            Window_MessageStep();
            if (g_window.activation == 0)
                continue;
            if (g_netSetupFlags == 3) {
                Debug_DamageLogPrint((const char *)(g_strGoLaunchGOREADY));
                g_netSetupFlags |= 0x80000000u;
                Debug_DamageLogPrint((const char *)(g_strWinMain2PauseTimerFalse));
                Music_ReadTrack();
                Timer_Pause((unsigned short)((uint32_t)(0x80)), (short)((uint32_t)(0)));
                g_respawnState = 0;
            } else if (g_netActive != 0 && (g_netSetupFlags & 0x80000000u) == 0) {
                if (g_simDeadline == 0)
                    g_simDeadline = g_realTime + 0xb5;
                else if (((s32a)g_realTime) > ((s32a)g_simDeadline))
                    g_respawnState = 3;
            }
            Replay_Frame();                 /* the replay test (debug/replay.h): frame mark and state digest */
            Clock_RunSteps();
            if (g_monoEnabled != 0)         /* the debug text screen's changed rows to debug.log */
                Debug_MonoScreen(g_monoScreen, (int)(MONO_SCREEN_BYTES / 0xA0u));
            Clock_Frame();
            Input_PollAnalogs();
            Menu_PollKey();
            Menu_MissionFrame((uint32_t)(0), (uint32_t)(0), (uint32_t)(0));
            Timer_RunDue(&g_worldTimer);
            Net_ProcessMessages();
            Unit_CurrentCallback3c();
            Unit_ForEachCallback34();
            Anim_StepUnits();
            Unit_ForEachCallback38();
            Shot_TickAll();
            EffectSlot_TickAll();
            Fx_UpdateAll();
            Camera_Frame();
            Debris_TickAll();
            Emitter_TickAll();
            Attach_UpdateAll();
            Force_Play();
            Light_TickTimers();
            if ((g_netSetupFlags & 0x80000000u) != 0)
                SceneObj_FrameUpdate();
            Texture_AnimateAll();
            g_linesAccelerated = 1;
            Render_FrameDriver();
            if (g_linesAccelerated == 0 || W21_DriverReady() == 0) {
                g_linesAccelerated = 0;
                Debug_DrawGrid();
                Gear_RunOwnMethod40();
                Title_Show();
                Screen_UpdateAll();
                W30_Line(&g_screen.pane, (uint32_t)(0), (uint32_t)(0x1df), (uint32_t)(0x27f), (uint32_t)(0x1df), (uint32_t)(0), (uint32_t)(g_hudColours[0xf0]));
                W30_Line(&g_screen.pane, (uint32_t)(0x27f), (uint32_t)(0), (uint32_t)(0x27f), (uint32_t)(0x1df), (uint32_t)(0), (uint32_t)(g_hudColours[0xf0]));
                if (g_simRunning != 0 && g_debugOverlay != 0)
                    Pause_DrawShape();
                if (g_screenshotRequest != 0) {
                    g_screenshotRequest = 0;
                    Timer_Pause((unsigned short)((uint32_t)(0x80)), (short)((uint32_t)(1)));
                    Screenshot_Save();
                    Timer_Pause((unsigned short)((uint32_t)(0x80)), (short)((uint32_t)(0)));
                    Crt_SPrintf((char *)(g_screenshotText), g_text.gifSavedHg0000Gif);
                    Hud_ShowMessage((const char *)(g_screenshotText), g_statusText, (uint32_t)(0x16a), (uint32_t)(0x32));
                }
            }
            Screen_DrawOverlays();
            g_linesAccelerated = 1;
            Camera_Update();
            RenderRefresh();
            if ((g_netSetupFlags & 0x80000000u) != 0) {
                Sound_TickTimer();
                Radio_ExpireHead();
            }
            Sky_Tick();
            Objective_EvaluateAll();
            Music_TickRepeat();
            Game_TogglePause();
            if (g_quitRequested != 0 && firstQuit == 0) {
                g_quitCount += 1;
                firstQuit = 1;
                g_window.shown = 0;
            }
            g_netSetupFlags |= 2;
        }
        Net_ProcessMessages();
        Palette_LoadSpecial((uint32_t)(STATS->at01d & 4));
        if (W21_DriverReady() == 0) {
            W30_Wipe(&g_screen.pane, (uint32_t)(0));
        }
        Net_ProcessMessages();
        Screen_DrawOverlays();
        while (Plat_DropEvent() != 0)
            Net_ProcessMessages();
        Plat_WindowSend(Plat_GameWindow(), 0x41e, 0, 0);
        Entry_ClearTable();
        CarCfg_Load();
        Unit_ForEachCallback44();
        Net_ProcessMessages();
        Audio_Shutdown();
        Screen_FreeKeys();
        Net_ProcessMessages();
        Clock_Close();
        Image_FreeAll();
        Net_ProcessMessages();
        Cache_FreeAll();
        Game_Shutdown();
        Net_ProcessMessages();
        Input_CloseAll();
        Net_ProcessMessages();
        /* 1.2 frees the renderer plugin's library here (0x1003693c); the renderer is built in */
        Net_ProcessMessages();
        Part_ListFreeCall();
        Force_ExitSystem();
        Net_ProcessMessages();
        if (g_logOn != 0)
            Log_Close();
        Debug_DamageLogPrint((const char *)(g_strCallingEndTheMission));
        Net_ProcessMessages();
        Objective_UpdateTime();
        Mission_SaveConfig();
        Net_ProcessMessages();
    }
    W21_FINALLY {
        if (W21_ABNORMAL() != 0 && g_timersReady != 0) {
            Plat_WindowSend(Plat_GameWindow(), 0x41e, 0, 0);
            Plat_MessageBox(0, (g_strAttemptingToShutdownFromAnUnknownFatalEr), (g_strHeavyGear), 0x10);
        }
    }
    Net_ProcessMessages();
    if (g_heapModels != 0)
        SimPlat_HeapDestroy(g_heapModels);
    if (g_heapDefault != 0)
        SimPlat_HeapDestroy(g_heapDefault);
    if (g_heapMediumA != 0)
        SimPlat_HeapDestroy(g_heapMediumA);
    if (g_heapMediumB != 0)
        SimPlat_HeapDestroy(g_heapMediumB);
    if (g_heapSmall != 0)
        SimPlat_HeapDestroy(g_heapSmall);
    if (g_heapLarge != 0)
        SimPlat_HeapDestroy(g_heapLarge);
    Net_ProcessMessages();
    g_heapCurrent = 0;
    g_heapModels = 0;
    g_heapDefault = 0;
    g_heapMediumA = 0;
    g_heapMediumB = 0;
    g_heapSmall = 0;
    g_heapLarge = 0;
    g_heapUnpack = 0;
    Plat_CursorVisible(1);
    Net_ProcessMessages();
    Net_FreeBuffers();
    ret = g_objectiveEnd != 0 ? 0xff : 0;
    return (uint32_t)ret;
}
