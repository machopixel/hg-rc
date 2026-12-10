/* The world grid (see world.h). */
#include "world.h"
      /* 0x1017b988..0x1017c8eb, all zero in the DLL's stored data */

char g_partSol[8] = "sol_";
char g_partBarl[8] = "barl";
char g_partTurt[8] = "turt";
char g_partEye[8] = "eye_";
char g_partDumHdhd[12] = "dum_hdhd";
char g_part1Hdhd[8] = "1hdhd";
char g_part2Hdhd[8] = "2hdhd";
char g_partSolLlft[12] = "sol_llft";
char g_partSolRlft[12] = "sol_rlft";
char g_partEyeHdhd[12] = "eye_hdhd";
char g_partLash[8] = "lash";
char g_partDumRash[12] = "dum_rash";
char g_partRash[8] = "rash";
char g_partDumTrso[12] = "dum_trso";
char g_partSn[4] = "sn";
char g_partTrso[8] = "trso";
char g_partV13[4] = "v13";
char g_partV63[4] = "v63";
char g_partSolB[8] = "sol_";
char g_partEyeB[8] = "eye_";
char g_partTurtB[8] = "turt";
char g_partBarlB[8] = "barl";
char g_partSolC[8] = "sol_";
char g_partEyeC[8] = "eye_";
GridRings g_gridRings = {
    {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}},
    {{-1, 0}, {0, 1}, {1, 0}, {0, -1}},
    4, 4, 254008.0f, 246044.5f};
uint32_t g_spawnPlayer = 0xffffffff;
int32_t g_fogColourD = 0x40;
uint32_t g_detailWord = 0x1;
WorldGrid g_world = {0};
uint32_t g_missionHasV63 = 0;
uint32_t g_missionHasV13 = 0;
uint32_t g_missionHasGearD = 0;
uint32_t g_missionHasGearSA = 0;
uint32_t g_missionHasGearSN = 0;
uint32_t g_missionHasGearG = 0;
uint32_t g_wtbKey = 0;
uint32_t g_deferredCount = 0;
uint32_t g_deferredMax = 0;
void * g_textTally = {0};
char g_typeSdf[4] = "SDF";
char g_typeSdfC[4] = "SDF";
char g_textWorldTrackName[4] = "$";
char g_typeSdfD[4] = "SDF";
char g_worldTrackName[0x10] = {0};
