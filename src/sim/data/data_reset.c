/* Kept by hand: add every writable named data object here when it is added, removed or changed.

   Data_ResetAll: every writable named object back to its starting value, at every sim start (Crt_StartUp).
   The original got fresh data from each load of HGSIM.DLL; our named data lives in HG.exe and is not reloaded.
   Several missions run in one process in network games and in the in-process fallback (the sim's child process
   could not start); this takes the reload's place on every platform. Objects that start at
   zero are cleared; the others are copied back from g_dataStart, which the first call fills from the objects
   themselves (the first sim start of the process, before any sim code runs). Const objects never change.
   17 objects cleared, 102 copied back; 43 const left out. */
#include <stdint.h>
#include <string.h>

#include "data_reset.h"
#include "matchstats.h"
#include "corestate.h"
#include "debugstate.h"
#include "renderown.h"
#include "menustate.h"
#include "worldstate.h"
#include "filestate.h"
#include "missionstate.h"
#include "aistate.h"
#include "weaponstate.h"
#include "soundstate.h"
#include "fxstate.h"
#include "gearstate.h"
#include "viewstate.h"
#include "hudstate.h"
#include "translated.h"
#include "gamewindow.h"
#include "../render/plugindisp_refresh.h"
#include "../routines.h"
#include "actions.h"
#include "callslots.h"
#include "camera.h"
#include "collide.h"
#include "consts10.h"
#include "consts9.h"
#include "crt.h"
#include "crt9.h"
#include "debris.h"
#include "debug.h"
#include "display.h"
#include "effects.h"
#include "entries.h"
#include "files.h"
#include "force.h"
#include "fxdata.h"
#include "game9.h"
#include "gamekey.h"
#include "gear.h"
#include "gearkinds.h"
#include "gfxdata.h"
#include "groups.h"
#include "hud.h"
#include "hud9.h"
#include "input.h"
#include "keynames.h"
#include "keys.h"
#include "labels.h"
#include "lang.h"
#include "math.h"
#include "menu.h"
#include "menus.h"
#include "menus10.h"
#include "menus9.h"
#include "missions.h"
#include "mono.h"
#include "netconst.h"
#include "netgame.h"
#include "objectives.h"
#include "objtext.h"
#include "orders.h"
#include "pack.h"
#include "platform.h"
#include "pof.h"
#include "pool.h"
#include "radio.h"
#include "range.h"
#include "readout.h"
#include "records10.h"
#include "records9.h"
#include "renderconst.h"
#include "renderstate.h"
#include "scene.h"
#include "screen9.h"
#include "settings.h"
#include "shots.h"
#include "sight.h"
#include "sim9.h"
#include "state9.h"
#include "states.h"
#include "strings10.h"
#include "strings9.h"
#include "tables9.h"
#include "textpanels.h"
#include "texts.h"
#include "timers.h"
#include "units.h"
#include "view.h"
#include "view9.h"
#include "viewlayout.h"
#include "views.h"
#include "weapons.h"
#include "weapons_table.h"
#include "world.h"
#include "worldconst.h"
#include "wtb.h"
#include "animfolder.h"
#include "formation.h"
#include "fadeslot.h"
#include "soundnames.h"
#include "slot16.h"
#include "sceneobject.h"


/* the objects with other starting values than zero: their address and size */
static const struct {
    void *at;
    uint32_t size;
} kStart[1004] = {
    {(void *)&g_scaleK0Point2, (uint32_t)sizeof(g_scaleK0Point2)},
    {(void *)&g_scaleK0Point15, (uint32_t)sizeof(g_scaleK0Point15)},
    {(void *)&g_scaleKTenth, (uint32_t)sizeof(g_scaleKTenth)},
    {(void *)&g_unitKMinus46, (uint32_t)sizeof(g_unitKMinus46)},
    {(void *)&g_unitK46, (uint32_t)sizeof(g_unitK46)},
    {(void *)&g_unitK0Point167, (uint32_t)sizeof(g_unitK0Point167)},
    {(void *)&g_unitK0Point15625, (uint32_t)sizeof(g_unitK0Point15625)},
    {(void *)&g_unitK1Point52588Em5, (uint32_t)sizeof(g_unitK1Point52588Em5)},
    {(void *)&g_unitKMinus0Point015625, (uint32_t)sizeof(g_unitKMinus0Point015625)},
    {(void *)&g_shotKFour, (uint32_t)sizeof(g_shotKFour)},
    {(void *)&g_shotK16, (uint32_t)sizeof(g_shotK16)},
    /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//     {(void *)&g_displayDdraw, (uint32_t)sizeof(g_displayDdraw)},
//     {(void *)&g_displayDispDib, (uint32_t)sizeof(g_displayDispDib)},
//     {(void *)&g_screenDdraw0, (uint32_t)sizeof(g_screenDdraw0)},
//     {(void *)&g_screenDdraw1, (uint32_t)sizeof(g_screenDdraw1)},
//     {(void *)&g_screenDdraw2, (uint32_t)sizeof(g_screenDdraw2)},
//     {(void *)&g_screenDdraw3, (uint32_t)sizeof(g_screenDdraw3)},
//     {(void *)&g_screenDispDib, (uint32_t)sizeof(g_screenDispDib)},
    {(void *)&g_screenGdi, (uint32_t)sizeof(g_screenGdi)},
    {(void *)&g_screenPlugin, (uint32_t)sizeof(g_screenPlugin)},
    {(void *)&g_inputDriverMouse, (uint32_t)sizeof(g_inputDriverMouse)},
    {(void *)&g_inputDriverJoystick, (uint32_t)sizeof(g_inputDriverJoystick)},
    {(void *)&g_netNrSentA, (uint32_t)sizeof(g_netNrSentA)},
    {(void *)&g_netNrSentB, (uint32_t)sizeof(g_netNrSentB)},
    {(void *)&g_fxFades, (uint32_t)sizeof(g_fxFades)},
    {(void *)&g_actionRecordsAt, (uint32_t)sizeof(g_actionRecordsAt)},
    {(void *)&g_actionKindPairs, (uint32_t)sizeof(g_actionKindPairs)},
    {(void *)&g_screenshotText, (uint32_t)sizeof(g_screenshotText)},
    {(void *)&g_actionRecordsAtTarget, (uint32_t)sizeof(g_actionRecordsAtTarget)},
    {(void *)&g_skyFileMode, (uint32_t)sizeof(g_skyFileMode)},
    {(void *)&g_skyFileName, (uint32_t)sizeof(g_skyFileName)},
    {(void *)&g_strAFXHDWPSF, (uint32_t)sizeof(g_strAFXHDWPSF)},
    {(void *)&g_strAFXHDWPSG, (uint32_t)sizeof(g_strAFXHDWPSG)},
    {(void *)&g_strAFXHDWPSH, (uint32_t)sizeof(g_strAFXHDWPSH)},
    {(void *)&g_strAFXHDWPSI, (uint32_t)sizeof(g_strAFXHDWPSI)},
    {(void *)&g_strAFXHDWPSJ, (uint32_t)sizeof(g_strAFXHDWPSJ)},
    {(void *)&g_strAFXHDWPSK, (uint32_t)sizeof(g_strAFXHDWPSK)},
    {(void *)&g_strAFXHDWPSL, (uint32_t)sizeof(g_strAFXHDWPSL)},
    {(void *)&g_strAFXHDWPSM, (uint32_t)sizeof(g_strAFXHDWPSM)},
    {(void *)&g_strAFXHDWPSN, (uint32_t)sizeof(g_strAFXHDWPSN)},
    {(void *)&g_strAFXHDWPSO, (uint32_t)sizeof(g_strAFXHDWPSO)},
    {(void *)&g_strAFXHDWPSP, (uint32_t)sizeof(g_strAFXHDWPSP)},
    {(void *)&g_strAFXHDWPSQ, (uint32_t)sizeof(g_strAFXHDWPSQ)},
    {(void *)&g_strAFXHDWPSR, (uint32_t)sizeof(g_strAFXHDWPSR)},
    {(void *)&g_strAFXHDWPSS, (uint32_t)sizeof(g_strAFXHDWPSS)},
    {(void *)&g_strAFXHDMSB, (uint32_t)sizeof(g_strAFXHDMSB)},
    {(void *)&g_strAFXHDWPST, (uint32_t)sizeof(g_strAFXHDWPST)},
    {(void *)&g_strAFXHDWPSU, (uint32_t)sizeof(g_strAFXHDWPSU)},
    {(void *)&g_strAFXHDMSBB, (uint32_t)sizeof(g_strAFXHDMSBB)},
    {(void *)&g_strAFXHDWPSV, (uint32_t)sizeof(g_strAFXHDWPSV)},
    {(void *)&g_strAFXHDWPSW, (uint32_t)sizeof(g_strAFXHDWPSW)},
    {(void *)&g_strAFXHDMSBC, (uint32_t)sizeof(g_strAFXHDMSBC)},
    {(void *)&g_strAFXHDWPSX, (uint32_t)sizeof(g_strAFXHDWPSX)},
    {(void *)&g_strAFXHDWPSY, (uint32_t)sizeof(g_strAFXHDWPSY)},
    {(void *)&g_strAFXHDMSBD, (uint32_t)sizeof(g_strAFXHDMSBD)},
    {(void *)&g_strAFXHDWPSZ, (uint32_t)sizeof(g_strAFXHDWPSZ)},
    {(void *)&g_strAFXHDWPS_27, (uint32_t)sizeof(g_strAFXHDWPS_27)},
    {(void *)&g_strAFXHDMSBE, (uint32_t)sizeof(g_strAFXHDMSBE)},
    {(void *)&g_strAFXHDWPS_28, (uint32_t)sizeof(g_strAFXHDWPS_28)},
    {(void *)&g_strAFXHDWPS_29, (uint32_t)sizeof(g_strAFXHDWPS_29)},
    {(void *)&g_strAFXHDMSBF, (uint32_t)sizeof(g_strAFXHDMSBF)},
    {(void *)&g_strAFXBEEP1, (uint32_t)sizeof(g_strAFXBEEP1)},
    {(void *)&g_strAFXHGENGB, (uint32_t)sizeof(g_strAFXHGENGB)},
    {(void *)&g_strAFXHBEEPB, (uint32_t)sizeof(g_strAFXHBEEPB)},
    {(void *)&g_strAFXHDWPS_31, (uint32_t)sizeof(g_strAFXHDWPS_31)},
    {(void *)&g_strAFXHDWPS_32, (uint32_t)sizeof(g_strAFXHDWPS_32)},
    {(void *)&g_partSol, (uint32_t)sizeof(g_partSol)},
    {(void *)&g_partBarl, (uint32_t)sizeof(g_partBarl)},
    {(void *)&g_partTurt, (uint32_t)sizeof(g_partTurt)},
    {(void *)&g_partEye, (uint32_t)sizeof(g_partEye)},
    {(void *)&g_partDumHdhd, (uint32_t)sizeof(g_partDumHdhd)},
    {(void *)&g_part1Hdhd, (uint32_t)sizeof(g_part1Hdhd)},
    {(void *)&g_part2Hdhd, (uint32_t)sizeof(g_part2Hdhd)},
    {(void *)&g_partSolLlft, (uint32_t)sizeof(g_partSolLlft)},
    {(void *)&g_partSolRlft, (uint32_t)sizeof(g_partSolRlft)},
    {(void *)&g_partEyeHdhd, (uint32_t)sizeof(g_partEyeHdhd)},
    {(void *)&g_partLash, (uint32_t)sizeof(g_partLash)},
    {(void *)&g_partDumRash, (uint32_t)sizeof(g_partDumRash)},
    {(void *)&g_partRash, (uint32_t)sizeof(g_partRash)},
    {(void *)&g_partDumTrso, (uint32_t)sizeof(g_partDumTrso)},
    {(void *)&g_partSn, (uint32_t)sizeof(g_partSn)},
    {(void *)&g_partTrso, (uint32_t)sizeof(g_partTrso)},
    {(void *)&g_partV13, (uint32_t)sizeof(g_partV13)},
    {(void *)&g_partV63, (uint32_t)sizeof(g_partV63)},
    {(void *)&g_partSolB, (uint32_t)sizeof(g_partSolB)},
    {(void *)&g_partEyeB, (uint32_t)sizeof(g_partEyeB)},
    {(void *)&g_partTurtB, (uint32_t)sizeof(g_partTurtB)},
    {(void *)&g_partBarlB, (uint32_t)sizeof(g_partBarlB)},
    {(void *)&g_partSolC, (uint32_t)sizeof(g_partSolC)},
    {(void *)&g_partEyeC, (uint32_t)sizeof(g_partEyeC)},
    {(void *)&g_window, (uint32_t)sizeof(g_window)},
    {(void *)&g_text, (uint32_t)sizeof(g_text)},
    {(void *)&g_cameraState, (uint32_t)sizeof(g_cameraState)},
    {(void *)&g_nav, (uint32_t)sizeof(g_nav)},
    {(void *)&g_readout, (uint32_t)sizeof(g_readout)},
    {(void *)&g_panelSlide, (uint32_t)sizeof(g_panelSlide)},
    {(void *)&g_keyNames, (uint32_t)sizeof(g_keyNames)},
    {(void *)&g_radarBox, (uint32_t)sizeof(g_radarBox)},
    {(void *)&g_cockpit, (uint32_t)sizeof(g_cockpit)},
    {(void *)&g_hudBlink, (uint32_t)sizeof(g_hudBlink)},
    {(void *)&g_hudView, (uint32_t)sizeof(g_hudView)},
    {(void *)&g_hudMarks, (uint32_t)sizeof(g_hudMarks)},
    {(void *)&g_radarImage, (uint32_t)sizeof(g_radarImage)},
    {(void *)&g_hudLayout, (uint32_t)sizeof(g_hudLayout)},
    {(void *)&g_camMotion, (uint32_t)sizeof(g_camMotion)},
    {(void *)&g_viewBlink, (uint32_t)sizeof(g_viewBlink)},
    {(void *)&g_viewModes, (uint32_t)sizeof(g_viewModes)},
    {(void *)&g_insetSaved, (uint32_t)sizeof(g_insetSaved)},
    {(void *)&g_wtb, (uint32_t)sizeof(g_wtb)},
    {(void *)&g_modelPairs, (uint32_t)sizeof(g_modelPairs)},
    {(void *)&g_loadingAnim, (uint32_t)sizeof(g_loadingAnim)},
    {(void *)&g_playerFrame, (uint32_t)sizeof(g_playerFrame)},
    {(void *)&g_fxPool, (uint32_t)sizeof(g_fxPool)},
    {(void *)&g_fxTables, (uint32_t)sizeof(g_fxTables)},
    {(void *)&g_effectView, (uint32_t)sizeof(g_effectView)},
    {(void *)&g_emitters, (uint32_t)sizeof(g_emitters)},
    {(void *)&g_debrisTable, (uint32_t)sizeof(g_debrisTable)},
    {(void *)&g_music, (uint32_t)sizeof(g_music)},
    {(void *)&g_soundPairs, (uint32_t)sizeof(g_soundPairs)},
    {(void *)&g_cdDrive, (uint32_t)sizeof(g_cdDrive)},
    {(void *)&g_radioQueue, (uint32_t)sizeof(g_radioQueue)},
    {(void *)&g_missileView, (uint32_t)sizeof(g_missileView)},
    {(void *)&g_shotBlast, (uint32_t)sizeof(g_shotBlast)},
    {(void *)&g_shotWatch, (uint32_t)sizeof(g_shotWatch)},
    {(void *)&g_weaponFire, (uint32_t)sizeof(g_weaponFire)},
    {(void *)&g_inputMaps, (uint32_t)sizeof(g_inputMaps)},
    {(void *)&g_keyRing, (uint32_t)sizeof(g_keyRing)},
    {(void *)&g_keyNameSet, (uint32_t)sizeof(g_keyNameSet)},
    {(void *)&g_aiOrderSteps, (uint32_t)sizeof(g_aiOrderSteps)},
    {(void *)&g_ownMove, (uint32_t)sizeof(g_ownMove)},
    {(void *)&g_groupBook, (uint32_t)sizeof(g_groupBook)},
    {(void *)&g_missionNames, (uint32_t)sizeof(g_missionNames)},
    {(void *)&g_missionSides, (uint32_t)sizeof(g_missionSides)},
    {(void *)&g_fileCache, (uint32_t)sizeof(g_fileCache)},
    {(void *)&g_resItems, (uint32_t)sizeof(g_resItems)},
    {(void *)&g_cpuId, (uint32_t)sizeof(g_cpuId)},
    {(void *)&g_nodeWalk, (uint32_t)sizeof(g_nodeWalk)},
    {(void *)&g_attachList, (uint32_t)sizeof(g_attachList)},
    {(void *)&g_worldLoad, (uint32_t)sizeof(g_worldLoad)},
    {(void *)&g_sceneObjs, (uint32_t)sizeof(g_sceneObjs)},
    {(void *)&g_levelNodes, (uint32_t)sizeof(g_levelNodes)},
    {(void *)&g_partList, (uint32_t)sizeof(g_partList)},
    {(void *)&g_polySort, (uint32_t)sizeof(g_polySort)},
    {(void *)&g_screenKeys, (uint32_t)sizeof(g_screenKeys)},
    {(void *)&g_noisyScreen, (uint32_t)sizeof(g_noisyScreen)},
    {(void *)&g_lighting, (uint32_t)sizeof(g_lighting)},
    {(void *)&g_lightPool, (uint32_t)sizeof(g_lightPool)},
    {(void *)&g_sky, (uint32_t)sizeof(g_sky)},
    {(void *)&g_day, (uint32_t)sizeof(g_day)},
    {(void *)&g_paletteUse, (uint32_t)sizeof(g_paletteUse)},
    {(void *)&g_polyDraw, (uint32_t)sizeof(g_polyDraw)},
    {(void *)&g_texGroups, (uint32_t)sizeof(g_texGroups)},
    {(void *)&g_testImages, (uint32_t)sizeof(g_testImages)},
    {(void *)&g_pickSlots, (uint32_t)sizeof(g_pickSlots)},
    {(void *)&g_mono, (uint32_t)sizeof(g_mono)},
    {(void *)&g_clock, (uint32_t)sizeof(g_clock)},
    {(void *)&g_callIds, (uint32_t)sizeof(g_callIds)},
    {(void *)&g_soundDistances, (uint32_t)sizeof(g_soundDistances)},
    {(void *)&g_tableDefaults, (uint32_t)sizeof(g_tableDefaults)},
    {(void *)&g_slotTable1, (uint32_t)sizeof(g_slotTable1)},
    {(void *)&g_slotTable3, (uint32_t)sizeof(g_slotTable3)},
    {(void *)&g_slotTable6, (uint32_t)sizeof(g_slotTable6)},
    {(void *)&g_slotTable2, (uint32_t)sizeof(g_slotTable2)},
    {(void *)&g_slotTable4, (uint32_t)sizeof(g_slotTable4)},
    {(void *)&g_slotTable5, (uint32_t)sizeof(g_slotTable5)},
    {(void *)&g_restoreObjects, (uint32_t)sizeof(g_restoreObjects)},
    {(void *)&g_languageFonts, (uint32_t)sizeof(g_languageFonts)},
    {(void *)&g_iniSectionPos, (uint32_t)sizeof(g_iniSectionPos)},
    {(void *)&g_quatNext, (uint32_t)sizeof(g_quatNext)},
    {(void *)&g_moveHeightLimit, (uint32_t)sizeof(g_moveHeightLimit)},
    {(void *)&g_moveSlopeLimit, (uint32_t)sizeof(g_moveSlopeLimit)},
    {(void *)&g_loadTimer, (uint32_t)sizeof(g_loadTimer)},
    {(void *)&g_gdiPalette, (uint32_t)sizeof(g_gdiPalette)},
    {(void *)&g_menuTextureModeList, (uint32_t)sizeof(g_menuTextureModeList)},
    {(void *)&g_readoutRanks, (uint32_t)sizeof(g_readoutRanks)},
    {(void *)&g_hudMapSaved, (uint32_t)sizeof(g_hudMapSaved)},
    {(void *)&g_depthFar, (uint32_t)sizeof(g_depthFar)},
    {(void *)&g_depthRange, (uint32_t)sizeof(g_depthRange)},
    {(void *)&g_viewRectAt, (uint32_t)sizeof(g_viewRectAt)},
    {(void *)&g_layoutPointsAt, (uint32_t)sizeof(g_layoutPointsAt)},
    {(void *)&g_polyTexCoordsA, (uint32_t)sizeof(g_polyTexCoordsA)},
    {(void *)&g_polyTexCoordsB, (uint32_t)sizeof(g_polyTexCoordsB)},
    {(void *)&g_polyTexCoordsC, (uint32_t)sizeof(g_polyTexCoordsC)},
    {(void *)&g_archiveCache, (uint32_t)sizeof(g_archiveCache)},
    {(void *)&g_sortArenaBytes, (uint32_t)sizeof(g_sortArenaBytes)},
    {(void *)&g_nodeShade, (uint32_t)sizeof(g_nodeShade)},
    {(void *)&g_modelLoaded, (uint32_t)sizeof(g_modelLoaded)},
    {(void *)&g_kindPairs, (uint32_t)sizeof(g_kindPairs)},
    {(void *)&g_objectKindDefault, (uint32_t)sizeof(g_objectKindDefault)},
    {(void *)&g_objectKindTarget, (uint32_t)sizeof(g_objectKindTarget)},
    {(void *)&g_keyToggle, (uint32_t)sizeof(g_keyToggle)},
    {(void *)&g_effectMode, (uint32_t)sizeof(g_effectMode)},
    {(void *)&g_rotateSteps, (uint32_t)sizeof(g_rotateSteps)},
    {(void *)&g_soundSetupDone, (uint32_t)sizeof(g_soundSetupDone)},
    {(void *)&g_refreshStep, (uint32_t)sizeof(g_refreshStep)},
    {(void *)&g_soundOn, (uint32_t)sizeof(g_soundOn)},
    {(void *)&g_entryCount, (uint32_t)sizeof(g_entryCount)},
    {(void *)&g_entriesReady, (uint32_t)sizeof(g_entriesReady)},
    {(void *)&g_screenshotNumber, (uint32_t)sizeof(g_screenshotNumber)},
    {(void *)&g_animBusy, (uint32_t)sizeof(g_animBusy)},
    {(void *)&g_listBlock, (uint32_t)sizeof(g_listBlock)},
    {(void *)&g_gdiWindow, (uint32_t)sizeof(g_gdiWindow)},
    {(void *)&g_ddrawSurfaceA, (uint32_t)sizeof(g_ddrawSurfaceA)},
    {(void *)&g_ddrawSurfaceB, (uint32_t)sizeof(g_ddrawSurfaceB)},
    {(void *)&g_ddrawSurfaceC, (uint32_t)sizeof(g_ddrawSurfaceC)},
    {(void *)&g_ddrawSurfaceD, (uint32_t)sizeof(g_ddrawSurfaceD)},
    {(void *)&g_ddrawShown, (uint32_t)sizeof(g_ddrawShown)},
    {(void *)&g_radarPane, (uint32_t)sizeof(g_radarPane)},
    {(void *)&g_copyBlock, (uint32_t)sizeof(g_copyBlock)},
    {(void *)&g_hudLabelAt, (uint32_t)sizeof(g_hudLabelAt)},
    {(void *)&g_hudTextAt, (uint32_t)sizeof(g_hudTextAt)},
    {(void *)&g_paletteFrom, (uint32_t)sizeof(g_paletteFrom)},
    {(void *)&g_paletteRange, (uint32_t)sizeof(g_paletteRange)},
    {(void *)&g_keep650, (uint32_t)sizeof(g_keep650)},
    {(void *)&g_lookObject, (uint32_t)sizeof(g_lookObject)},
    {(void *)&g_stateOffset, (uint32_t)sizeof(g_stateOffset)},
    {(void *)&g_cmdOwnSide, (uint32_t)sizeof(g_cmdOwnSide)},
    {(void *)&g_cmdOtherSide, (uint32_t)sizeof(g_cmdOtherSide)},
    {(void *)&g_listBlockA, (uint32_t)sizeof(g_listBlockA)},
    {(void *)&g_listBlockB, (uint32_t)sizeof(g_listBlockB)},
    {(void *)&g_lookListLoaded, (uint32_t)sizeof(g_lookListLoaded)},
    {(void *)&g_lookListLoadedB, (uint32_t)sizeof(g_lookListLoadedB)},
    {(void *)&g_lookItems, (uint32_t)sizeof(g_lookItems)},
    {(void *)&g_selectWords, (uint32_t)sizeof(g_selectWords)},
    {(void *)&g_loadEntries, (uint32_t)sizeof(g_loadEntries)},
    {(void *)&g_loadWords, (uint32_t)sizeof(g_loadWords)},
    {(void *)&g_deferredLimit, (uint32_t)sizeof(g_deferredLimit)},
    {(void *)&g_nodeUsed, (uint32_t)sizeof(g_nodeUsed)},
    {(void *)&g_nodeRecords, (uint32_t)sizeof(g_nodeRecords)},
    {(void *)&g_nodeSlotLinks, (uint32_t)sizeof(g_nodeSlotLinks)},
    {(void *)&g_listItems, (uint32_t)sizeof(g_listItems)},
    {(void *)&g_noiseTable, (uint32_t)sizeof(g_noiseTable)},
    {(void *)&g_randomTable, (uint32_t)sizeof(g_randomTable)},
    {(void *)&g_objectBlockA, (uint32_t)sizeof(g_objectBlockA)},
    {(void *)&g_blitResult, (uint32_t)sizeof(g_blitResult)},
    {(void *)&g_ddrawResult, (uint32_t)sizeof(g_ddrawResult)},
    {(void *)&g_gdiResult, (uint32_t)sizeof(g_gdiResult)},
    {(void *)&g_netReceiveSize, (uint32_t)sizeof(g_netReceiveSize)},
    {(void *)&g_palette2D, (uint32_t)sizeof(g_palette2D)},
    {(void *)&g_volumeTables, (uint32_t)sizeof(g_volumeTables)},
    {(void *)&g_bitmapHeader, (uint32_t)sizeof(g_bitmapHeader)},
    {(void *)&g_rayNode, (uint32_t)sizeof(g_rayNode)},
    {(void *)&g_panelRects2, (uint32_t)sizeof(g_panelRects2)},
    {(void *)&g_cmdlineText, (uint32_t)sizeof(g_cmdlineText)},
    {(void *)&g_recordsNext, (uint32_t)sizeof(g_recordsNext)},
    {(void *)&g_recordsA, (uint32_t)sizeof(g_recordsA)},
    {(void *)&g_recordsB, (uint32_t)sizeof(g_recordsB)},
    {(void *)&g_loaderSlots, (uint32_t)sizeof(g_loaderSlots)},
    {(void *)&g_recordsC, (uint32_t)sizeof(g_recordsC)},
    {(void *)&g_tableValues, (uint32_t)sizeof(g_tableValues)},
    {(void *)&g_callCounter, (uint32_t)sizeof(g_callCounter)},
    {(void *)&g_actionStates, (uint32_t)sizeof(g_actionStates)},
    {(void *)&g_nameEntryCount, (uint32_t)sizeof(g_nameEntryCount)},
    {(void *)&g_partKinds, (uint32_t)sizeof(g_partKinds)},
    {(void *)&g_partTables, (uint32_t)sizeof(g_partTables)},
    {(void *)&g_pluginShown, (uint32_t)sizeof(g_pluginShown)},
    {(void *)&g_pluginDriver, (uint32_t)sizeof(g_pluginDriver)},
    {(void *)&g_pluginWord08, (uint32_t)sizeof(g_pluginWord08)},
    {(void *)&g_pluginViewport, (uint32_t)sizeof(g_pluginViewport)},
    {(void *)&g_pluginPick, (uint32_t)sizeof(g_pluginPick)},
    {(void *)&g_pluginIndex, (uint32_t)sizeof(g_pluginIndex)},
    {(void *)&g_volumeSaved, (uint32_t)sizeof(g_volumeSaved)},
    {(void *)&g_volumeScaled, (uint32_t)sizeof(g_volumeScaled)},
    {(void *)&g_langCharPairs, (uint32_t)sizeof(g_langCharPairs)},
    {(void *)&g_langRecord, (uint32_t)sizeof(g_langRecord)},
    {(void *)&g_hudPoints, (uint32_t)sizeof(g_hudPoints)},
    {(void *)&g_hudItemsOwn, (uint32_t)sizeof(g_hudItemsOwn)},
    {(void *)&g_nodeNext, (uint32_t)sizeof(g_nodeNext)},
    {(void *)&g_nodeTransform, (uint32_t)sizeof(g_nodeTransform)},
    {(void *)&g_nodeTransformDefault, (uint32_t)sizeof(g_nodeTransformDefault)},
    {(void *)&g_tarBlockAt, (uint32_t)sizeof(g_tarBlockAt)},
    {(void *)&g_rangeInMetres, (uint32_t)sizeof(g_rangeInMetres)},
    {(void *)&g_chatTarget, (uint32_t)sizeof(g_chatTarget)},
    {(void *)&g_sidePanelMode, (uint32_t)sizeof(g_sidePanelMode)},
    {(void *)&g_fullScreenBusy, (uint32_t)sizeof(g_fullScreenBusy)},
    {(void *)&g_paletteSource, (uint32_t)sizeof(g_paletteSource)},
    {(void *)&g_displayPalette, (uint32_t)sizeof(g_displayPalette)},
    {(void *)&g_frameBuffer, (uint32_t)sizeof(g_frameBuffer)},
    {(void *)&g_renderMode, (uint32_t)sizeof(g_renderMode)},
    {(void *)&g_windowCoversDisplay, (uint32_t)sizeof(g_windowCoversDisplay)},
    {(void *)&g_displayWidth, (uint32_t)sizeof(g_displayWidth)},
    {(void *)&g_displayHeight, (uint32_t)sizeof(g_displayHeight)},
    {(void *)&g_netLibrary, (uint32_t)sizeof(g_netLibrary)},
    {(void *)&g_dayLimit, (uint32_t)sizeof(g_dayLimit)},
    {(void *)&g_dayCount, (uint32_t)sizeof(g_dayCount)},
    {(void *)&g_dayKeyHold, (uint32_t)sizeof(g_dayKeyHold)},
    {(void *)&g_projFileChains, (uint32_t)sizeof(g_projFileChains)},
    {(void *)&g_projFileCount, (uint32_t)sizeof(g_projFileCount)},
    {(void *)&g_resetWordA, (uint32_t)sizeof(g_resetWordA)},
    {(void *)&g_resetWordB, (uint32_t)sizeof(g_resetWordB)},
    {(void *)&g_tarStat, (uint32_t)sizeof(g_tarStat)},
    {(void *)&g_paletteNames, (uint32_t)sizeof(g_paletteNames)},
    {(void *)&g_language, (uint32_t)sizeof(g_language)},
    {(void *)&g_readoutPending, (uint32_t)sizeof(g_readoutPending)},
    {(void *)&g_readoutTime, (uint32_t)sizeof(g_readoutTime)},
    {(void *)&g_sineTable, (uint32_t)sizeof(g_sineTable)},
    {(void *)&g_modifierKeys, (uint32_t)sizeof(g_modifierKeys)},
    {(void *)&g_slotsLast, (uint32_t)sizeof(g_slotsLast)},
    {(void *)&g_keyRepeatQueue, (uint32_t)sizeof(g_keyRepeatQueue)},
    {(void *)&g_cameraSaved, (uint32_t)sizeof(g_cameraSaved)},
    {(void *)&g_entryBlock, (uint32_t)sizeof(g_entryBlock)},
    {(void *)&g_identityColours, (uint32_t)sizeof(g_identityColours)},
    {(void *)&g_units, (uint32_t)sizeof(g_units)},
    {(void *)&g_frameSteps, (uint32_t)sizeof(g_frameSteps)},
    {(void *)&g_scratch750, (uint32_t)sizeof(g_scratch750)},
    {(void *)&g_quitRequested, (uint32_t)sizeof(g_quitRequested)},
    {(void *)&g_quitCount, (uint32_t)sizeof(g_quitCount)},
    {(void *)&g_worldTimer, (uint32_t)sizeof(g_worldTimer)},
    {(void *)&g_gameConfig, (uint32_t)sizeof(g_gameConfig)},
    {(void *)&g_playerSelf, (uint32_t)sizeof(g_playerSelf)},
    {(void *)&g_simDeadline, (uint32_t)sizeof(g_simDeadline)},
    {(void *)&g_cmdlineR, (uint32_t)sizeof(g_cmdlineR)},
    {(void *)&g_instance, (uint32_t)sizeof(g_instance)},
    {(void *)&g_heapCurrent, (uint32_t)sizeof(g_heapCurrent)},
    {(void *)&g_heapSmall, (uint32_t)sizeof(g_heapSmall)},
    {(void *)&g_heapDefault, (uint32_t)sizeof(g_heapDefault)},
    {(void *)&g_heapMediumA, (uint32_t)sizeof(g_heapMediumA)},
    {(void *)&g_heapMediumB, (uint32_t)sizeof(g_heapMediumB)},
    {(void *)&g_heapLarge, (uint32_t)sizeof(g_heapLarge)},
    {(void *)&g_heapModels, (uint32_t)sizeof(g_heapModels)},
    {(void *)&g_heapUnpack, (uint32_t)sizeof(g_heapUnpack)},
    {(void *)&g_simRunning, (uint32_t)sizeof(g_simRunning)},
    {(void *)&g_debugOverlay, (uint32_t)sizeof(g_debugOverlay)},
    {(void *)&g_clockResume, (uint32_t)sizeof(g_clockResume)},
    {(void *)&g_linesAccelerated, (uint32_t)sizeof(g_linesAccelerated)},
    {(void *)&g_netSetupFlags, (uint32_t)sizeof(g_netSetupFlags)},
    {(void *)&g_wtbLogCount, (uint32_t)sizeof(g_wtbLogCount)},
    {(void *)&g_imageSizeCount, (uint32_t)sizeof(g_imageSizeCount)},
    {(void *)&g_replayBuffer, (uint32_t)sizeof(g_replayBuffer)},
    {(void *)&g_replayBufferSize, (uint32_t)sizeof(g_replayBufferSize)},
    {(void *)&g_textureTableState, (uint32_t)sizeof(g_textureTableState)},
    {(void *)&g_testTextureRock, (uint32_t)sizeof(g_testTextureRock)},
    {(void *)&g_testTextureSand, (uint32_t)sizeof(g_testTextureSand)},
    {(void *)&g_backdropColour, (uint32_t)sizeof(g_backdropColour)},
    {(void *)&g_skyColour, (uint32_t)sizeof(g_skyColour)},
    {(void *)&g_groundColour, (uint32_t)sizeof(g_groundColour)},
    {(void *)&g_horizonColour, (uint32_t)sizeof(g_horizonColour)},
    {(void *)&g_colourWord84, (uint32_t)sizeof(g_colourWord84)},
    {(void *)&g_fogDensity, (uint32_t)sizeof(g_fogDensity)},
    {(void *)&g_fogFactor, (uint32_t)sizeof(g_fogFactor)},
    {(void *)&g_lightsOn, (uint32_t)sizeof(g_lightsOn)},
    {(void *)&g_mainCamera, (uint32_t)sizeof(g_mainCamera)},
    {(void *)&g_camera, (uint32_t)sizeof(g_camera)},
    {(void *)&g_renderOptions, (uint32_t)sizeof(g_renderOptions)},
    {(void *)&g_viewPointX, (uint32_t)sizeof(g_viewPointX)},
    {(void *)&g_polyPlainEdges, (uint32_t)sizeof(g_polyPlainEdges)},
    {(void *)&g_colourTable16, (uint32_t)sizeof(g_colourTable16)},
    {(void *)&g_glyphLeadTable, (uint32_t)sizeof(g_glyphLeadTable)},
    {(void *)&g_glyphCodeLength, (uint32_t)sizeof(g_glyphCodeLength)},
    {(void *)&g_textColour, (uint32_t)sizeof(g_textColour)},
    {(void *)&g_palette, (uint32_t)sizeof(g_palette)},
    {(void *)&g_viewDepthScale, (uint32_t)sizeof(g_viewDepthScale)},
    {(void *)&g_viewProj, (uint32_t)sizeof(g_viewProj)},
    {(void *)&g_triangleCount, (uint32_t)sizeof(g_triangleCount)},
    {(void *)&g_vertexProjCount, (uint32_t)sizeof(g_vertexProjCount)},
    {(void *)&g_projList, (uint32_t)sizeof(g_projList)},
    {(void *)&g_objectDepth, (uint32_t)sizeof(g_objectDepth)},
    {(void *)&g_projOk, (uint32_t)sizeof(g_projOk)},
    {(void *)&g_projCount, (uint32_t)sizeof(g_projCount)},
    {(void *)&g_vertexPool, (uint32_t)sizeof(g_vertexPool)},
    {(void *)&g_objectDepthMode, (uint32_t)sizeof(g_objectDepthMode)},
    {(void *)&g_penX, (uint32_t)sizeof(g_penX)},
    {(void *)&g_penY, (uint32_t)sizeof(g_penY)},
    {(void *)&g_renderDriver, (uint32_t)sizeof(g_renderDriver)},
    {(void *)&g_textureSlots, (uint32_t)sizeof(g_textureSlots)},
    {(void *)&g_fogColourA, (uint32_t)sizeof(g_fogColourA)},
    {(void *)&g_fogColourB, (uint32_t)sizeof(g_fogColourB)},
    {(void *)&g_fogColourC, (uint32_t)sizeof(g_fogColourC)},
    {(void *)&g_fogSwitch, (uint32_t)sizeof(g_fogSwitch)},
    {(void *)&g_skyVertexTurn, (uint32_t)sizeof(g_skyVertexTurn)},
    {(void *)&g_drawObjectWord, (uint32_t)sizeof(g_drawObjectWord)},
    {(void *)&g_polyLimit, (uint32_t)sizeof(g_polyLimit)},
    {(void *)&g_insetOn, (uint32_t)sizeof(g_insetOn)},
    {(void *)&g_archiveTable, (uint32_t)sizeof(g_archiveTable)},
    {(void *)&g_sortListStart, (uint32_t)sizeof(g_sortListStart)},
    {(void *)&g_sortBase, (uint32_t)sizeof(g_sortBase)},
    {(void *)&g_sortTop, (uint32_t)sizeof(g_sortTop)},
    {(void *)&g_sortNext, (uint32_t)sizeof(g_sortNext)},
    {(void *)&g_sortCapacity, (uint32_t)sizeof(g_sortCapacity)},
    {(void *)&g_nodeTrack, (uint32_t)sizeof(g_nodeTrack)},
    {(void *)&g_nodeRoot, (uint32_t)sizeof(g_nodeRoot)},
    {(void *)&g_listCount, (uint32_t)sizeof(g_listCount)},
    {(void *)&g_deferredKeys, (uint32_t)sizeof(g_deferredKeys)},
    {(void *)&g_deferredIds, (uint32_t)sizeof(g_deferredIds)},
    {(void *)&g_nodeIndexTable, (uint32_t)sizeof(g_nodeIndexTable)},
    {(void *)&g_nodeValueTable, (uint32_t)sizeof(g_nodeValueTable)},
    {(void *)&g_slotValue, (uint32_t)sizeof(g_slotValue)},
    {(void *)&g_slotCount, (uint32_t)sizeof(g_slotCount)},
    {(void *)&g_skyPhases, (uint32_t)sizeof(g_skyPhases)},
    {(void *)&g_skyPhase, (uint32_t)sizeof(g_skyPhase)},
    {(void *)&g_soundPanScale, (uint32_t)sizeof(g_soundPanScale)},
    {(void *)&g_gravity, (uint32_t)sizeof(g_gravity)},
    {(void *)&g_massScale, (uint32_t)sizeof(g_massScale)},
    {(void *)&g_dayLength, (uint32_t)sizeof(g_dayLength)},
    {(void *)&g_yearDays, (uint32_t)sizeof(g_yearDays)},
    {(void *)&g_temperature, (uint32_t)sizeof(g_temperature)},
    {(void *)&g_packetSlot, (uint32_t)sizeof(g_packetSlot)},
    {(void *)&g_modelsLoaded, (uint32_t)sizeof(g_modelsLoaded)},
    {(void *)&g_animBoneKeys, (uint32_t)sizeof(g_animBoneKeys)},
    {(void *)&g_settingsRecord, (uint32_t)sizeof(g_settingsRecord)},
    {(void *)&g_fxScale, (uint32_t)sizeof(g_fxScale)},
    {(void *)&g_ownMarkOn, (uint32_t)sizeof(g_ownMarkOn)},
    {(void *)&g_regenShown, (uint32_t)sizeof(g_regenShown)},
    {(void *)&g_selectedUnit, (uint32_t)sizeof(g_selectedUnit)},
    {(void *)&g_selectedPlayer, (uint32_t)sizeof(g_selectedPlayer)},
    {(void *)&g_widgetsLeft, (uint32_t)sizeof(g_widgetsLeft)},
    {(void *)&g_forceFeedback, (uint32_t)sizeof(g_forceFeedback)},
    {(void *)&g_screenNoiseX, (uint32_t)sizeof(g_screenNoiseX)},
    {(void *)&g_screenNoiseY, (uint32_t)sizeof(g_screenNoiseY)},
    {(void *)&g_matchKills, (uint32_t)sizeof(g_matchKills)},
    {(void *)&g_key2cPressed, (uint32_t)sizeof(g_key2cPressed)},
    {(void *)&g_objectFileReload, (uint32_t)sizeof(g_objectFileReload)},
    {(void *)&g_alarmOn, (uint32_t)sizeof(g_alarmOn)},
    {(void *)&g_unitRequests, (uint32_t)sizeof(g_unitRequests)},
    {(void *)&g_missionOver, (uint32_t)sizeof(g_missionOver)},
    {(void *)&g_mechKind, (uint32_t)sizeof(g_mechKind)},
    {(void *)&g_steerOn, (uint32_t)sizeof(g_steerOn)},
    {(void *)&g_analogSeen, (uint32_t)sizeof(g_analogSeen)},
    {(void *)&g_steerOffset, (uint32_t)sizeof(g_steerOffset)},
    {(void *)&g_objectsRestore, (uint32_t)sizeof(g_objectsRestore)},
    {(void *)&g_cheatUsed, (uint32_t)sizeof(g_cheatUsed)},
    {(void *)&g_sideTextShown, (uint32_t)sizeof(g_sideTextShown)},
    {(void *)&g_mouseAxisTexts, (uint32_t)sizeof(g_mouseAxisTexts)},
    {(void *)&g_mouseButtonTexts, (uint32_t)sizeof(g_mouseButtonTexts)},
    {(void *)&g_mouseAxisShort, (uint32_t)sizeof(g_mouseAxisShort)},
    {(void *)&g_mouseButtonShort, (uint32_t)sizeof(g_mouseButtonShort)},
    {(void *)&g_projectFiles, (uint32_t)sizeof(g_projectFiles)},
    {(void *)&g_gameMode, (uint32_t)sizeof(g_gameMode)},
    {(void *)&g_modeRequest, (uint32_t)sizeof(g_modeRequest)},
    {(void *)&g_navMode, (uint32_t)sizeof(g_navMode)},
    {(void *)&g_viewRect, (uint32_t)sizeof(g_viewRect)},
    {(void *)&g_drawCells, (uint32_t)sizeof(g_drawCells)},
    {(void *)&g_bannerBlock, (uint32_t)sizeof(g_bannerBlock)},
    {(void *)&g_animLoaded, (uint32_t)sizeof(g_animLoaded)},
    {(void *)&g_pickOn, (uint32_t)sizeof(g_pickOn)},
    {(void *)&g_farList, (uint32_t)sizeof(g_farList)},
    {(void *)&g_nearList, (uint32_t)sizeof(g_nearList)},
    {(void *)&g_monoObjectCount, (uint32_t)sizeof(g_monoObjectCount)},
    {(void *)&g_namesOnly, (uint32_t)sizeof(g_namesOnly)},
    {(void *)&g_labelFont, (uint32_t)sizeof(g_labelFont)},
    {(void *)&g_keyTextOnce, (uint32_t)sizeof(g_keyTextOnce)},
    {(void *)&g_matchStats, (uint32_t)sizeof(g_matchStats)},
    {(void *)&g_navAnswer, (uint32_t)sizeof(g_navAnswer)},
    {(void *)&g_sound3dListener, (uint32_t)sizeof(g_sound3dListener)},
    {(void *)&g_sound3dBuffer, (uint32_t)sizeof(g_sound3dBuffer)},
    {(void *)&g_actionRoutines, (uint32_t)sizeof(g_actionRoutines)},
    {(void *)&g_callSlotStates, (uint32_t)sizeof(g_callSlotStates)},
    {(void *)&g_actionSetStates, (uint32_t)sizeof(g_actionSetStates)},
    {(void *)&g_actionSetItems, (uint32_t)sizeof(g_actionSetItems)},
    {(void *)&g_actionSets, (uint32_t)sizeof(g_actionSets)},
    {(void *)&g_collide, (uint32_t)sizeof(g_collide)},
    {(void *)&g_debris, (uint32_t)sizeof(g_debris)},
    {(void *)&g_debugTestTextures, (uint32_t)sizeof(g_debugTestTextures)},
    {(void *)&g_monoClearCacheItems, (uint32_t)sizeof(g_monoClearCacheItems)},
    {(void *)&g_monoShowPage, (uint32_t)sizeof(g_monoShowPage)},
    {(void *)&g_newRecordTag, (uint32_t)sizeof(g_newRecordTag)},
    {(void *)&g_shotCurveCount, (uint32_t)sizeof(g_shotCurveCount)},
    {(void *)&g_soundState, (uint32_t)sizeof(g_soundState)},
    {(void *)&g_soundDevice, (uint32_t)sizeof(g_soundDevice)},
    {(void *)&g_displayShowPending, (uint32_t)sizeof(g_displayShowPending)},
    {(void *)&g_displayGdi, (uint32_t)sizeof(g_displayGdi)},
    {(void *)&g_displayPlugin, (uint32_t)sizeof(g_displayPlugin)},
    {(void *)&g_displayDriver, (uint32_t)sizeof(g_displayDriver)},
    {(void *)&g_screenDriver, (uint32_t)sizeof(g_screenDriver)},
    {(void *)&g_screenDriverSaved, (uint32_t)sizeof(g_screenDriverSaved)},
    {(void *)&g_cmdLineXMode, (uint32_t)sizeof(g_cmdLineXMode)},
    {(void *)&g_displayDcOpen, (uint32_t)sizeof(g_displayDcOpen)},
    {(void *)&g_displayBitmap, (uint32_t)sizeof(g_displayBitmap)},
    {(void *)&g_screenFormat, (uint32_t)sizeof(g_screenFormat)},
    {(void *)&g_screenPixels, (uint32_t)sizeof(g_screenPixels)},
    {(void *)&g_fxCount, (uint32_t)sizeof(g_fxCount)},
    {(void *)&g_depthOffset, (uint32_t)sizeof(g_depthOffset)},
    {(void *)&g_radarKind1, (uint32_t)sizeof(g_radarKind1)},
    {(void *)&g_effectSlots, (uint32_t)sizeof(g_effectSlots)},
    {(void *)&g_entries, (uint32_t)sizeof(g_entries)},
    {(void *)&g_animRecords, (uint32_t)sizeof(g_animRecords)},
    {(void *)&g_forceTable, (uint32_t)sizeof(g_forceTable)},
    {(void *)&g_fxPanePoint, (uint32_t)sizeof(g_fxPanePoint)},
    {(void *)&g_gearKinds, (uint32_t)sizeof(g_gearKinds)},
    {(void *)&g_gfxEncoder, (uint32_t)sizeof(g_gfxEncoder)},
    {(void *)&g_gfxRemap, (uint32_t)sizeof(g_gfxRemap)},
    {(void *)&g_gfxCorners, (uint32_t)sizeof(g_gfxCorners)},
    {(void *)&g_groups, (uint32_t)sizeof(g_groups)},
    {(void *)&g_ownSide, (uint32_t)sizeof(g_ownSide)},
    {(void *)&g_hudPaletteOn, (uint32_t)sizeof(g_hudPaletteOn)},
    {(void *)&g_hudAltLabels, (uint32_t)sizeof(g_hudAltLabels)},
    {(void *)&g_hudShotMarkAt, (uint32_t)sizeof(g_hudShotMarkAt)},
    {(void *)&g_tallyTime, (uint32_t)sizeof(g_tallyTime)},
    {(void *)&g_tallyTick, (uint32_t)sizeof(g_tallyTick)},
    {(void *)&g_tallyStep, (uint32_t)sizeof(g_tallyStep)},
    {(void *)&g_tallyBlinks, (uint32_t)sizeof(g_tallyBlinks)},
    {(void *)&g_tallyWhich, (uint32_t)sizeof(g_tallyWhich)},
    {(void *)&g_tallyShown, (uint32_t)sizeof(g_tallyShown)},
    {(void *)&g_hudPalettes, (uint32_t)sizeof(g_hudPalettes)},
    {(void *)&g_hudColours, (uint32_t)sizeof(g_hudColours)},
    {(void *)&g_hudGlitch, (uint32_t)sizeof(g_hudGlitch)},
    {(void *)&g_hudMap, (uint32_t)sizeof(g_hudMap)},
    {(void *)&g_hudObjectsA, (uint32_t)sizeof(g_hudObjectsA)},
    {(void *)&g_hudObjectsB, (uint32_t)sizeof(g_hudObjectsB)},
    {(void *)&g_hudMapToggle, (uint32_t)sizeof(g_hudMapToggle)},
    {(void *)&g_restoreA, (uint32_t)sizeof(g_restoreA)},
    {(void *)&g_hudPanelValues, (uint32_t)sizeof(g_hudPanelValues)},
    {(void *)&g_restoreHudMap, (uint32_t)sizeof(g_restoreHudMap)},
    {(void *)&g_restoreModeRequest, (uint32_t)sizeof(g_restoreModeRequest)},
    {(void *)&g_hudPanelSaved, (uint32_t)sizeof(g_hudPanelSaved)},
    {(void *)&g_statusText, (uint32_t)sizeof(g_statusText)},
    {(void *)&g_hudPanels, (uint32_t)sizeof(g_hudPanels)},
    {(void *)&g_driverNameFlags, (uint32_t)sizeof(g_driverNameFlags)},
    {(void *)&g_inputDriverKeyboard, (uint32_t)sizeof(g_inputDriverKeyboard)},
    {(void *)&g_keyTable, (uint32_t)sizeof(g_keyTable)},
    {(void *)&g_playerControls, (uint32_t)sizeof(g_playerControls)},
    {(void *)&g_inputLineNo, (uint32_t)sizeof(g_inputLineNo)},
    {(void *)&g_gameKeyMap, (uint32_t)sizeof(g_gameKeyMap)},
    {(void *)&g_keyQueue, (uint32_t)sizeof(g_keyQueue)},
    {(void *)&g_langCharMaps, (uint32_t)sizeof(g_langCharMaps)},
    {(void *)&g_autoEject, (uint32_t)sizeof(g_autoEject)},
    {(void *)&g_debugKillSystem, (uint32_t)sizeof(g_debugKillSystem)},
    {(void *)&g_debugKillKind, (uint32_t)sizeof(g_debugKillKind)},
    {(void *)&g_shapePane, (uint32_t)sizeof(g_shapePane)},
    {(void *)&g_shapePaneUnfitted, (uint32_t)sizeof(g_shapePaneUnfitted)},
    {(void *)&g_hudLabels, (uint32_t)sizeof(g_hudLabels)},
    {(void *)&g_hudShapeNames, (uint32_t)sizeof(g_hudShapeNames)},
    {(void *)&g_hudSegments, (uint32_t)sizeof(g_hudSegments)},
    {(void *)&g_atanTable, (uint32_t)sizeof(g_atanTable)},
    {(void *)&g_menuItemWidths, (uint32_t)sizeof(g_menuItemWidths)},
    {(void *)&g_objectiveEnd, (uint32_t)sizeof(g_objectiveEnd)},
    {(void *)&g_animPlayerCount, (uint32_t)sizeof(g_animPlayerCount)},
    {(void *)&g_endQuitTick, (uint32_t)sizeof(g_endQuitTick)},
    {(void *)&g_endFadeTick, (uint32_t)sizeof(g_endFadeTick)},
    {(void *)&g_keyFlag58, (uint32_t)sizeof(g_keyFlag58)},
    {(void *)&g_keyFlag28, (uint32_t)sizeof(g_keyFlag28)},
    {(void *)&g_endStarted, (uint32_t)sizeof(g_endStarted)},
    {(void *)&g_monoPresent, (uint32_t)sizeof(g_monoPresent)},
    {(void *)&g_keyB0Allowed, (uint32_t)sizeof(g_keyB0Allowed)},
    {(void *)&g_chatLineLength, (uint32_t)sizeof(g_chatLineLength)},
    {(void *)&g_codeTableLoaded, (uint32_t)sizeof(g_codeTableLoaded)},
    {(void *)&g_gameOver, (uint32_t)sizeof(g_gameOver)},
    {(void *)&g_respawnPending, (uint32_t)sizeof(g_respawnPending)},
    {(void *)&g_screenshotRequest, (uint32_t)sizeof(g_screenshotRequest)},
    {(void *)&g_respawnState, (uint32_t)sizeof(g_respawnState)},
    {(void *)&g_menuFormationList, (uint32_t)sizeof(g_menuFormationList)},
    {(void *)&g_menuSquadOrderList, (uint32_t)sizeof(g_menuSquadOrderList)},
    {(void *)&g_menuUnitStateList, (uint32_t)sizeof(g_menuUnitStateList)},
    {(void *)&g_menuMissionChannel, (uint32_t)sizeof(g_menuMissionChannel)},
    {(void *)&g_menuMissionChannelItems, (uint32_t)sizeof(g_menuMissionChannelItems)},
    {(void *)&g_menuChangeFormation2, (uint32_t)sizeof(g_menuChangeFormation2)},
    {(void *)&g_menuChangeFormation2Items, (uint32_t)sizeof(g_menuChangeFormation2Items)},
    {(void *)&g_menuCommandSquad2, (uint32_t)sizeof(g_menuCommandSquad2)},
    {(void *)&g_menuCommandSquad2Items, (uint32_t)sizeof(g_menuCommandSquad2Items)},
    {(void *)&g_menuSquadMate1Channel, (uint32_t)sizeof(g_menuSquadMate1Channel)},
    {(void *)&g_menuSquadMate1ChannelItems, (uint32_t)sizeof(g_menuSquadMate1ChannelItems)},
    {(void *)&g_menuSquadMate2Channel, (uint32_t)sizeof(g_menuSquadMate2Channel)},
    {(void *)&g_menuSquadMate2ChannelItems, (uint32_t)sizeof(g_menuSquadMate2ChannelItems)},
    {(void *)&g_menuCommandPoint42, (uint32_t)sizeof(g_menuCommandPoint42)},
    {(void *)&g_menuCommandPoint42Items, (uint32_t)sizeof(g_menuCommandPoint42Items)},
    {(void *)&g_menuCommandPoint52, (uint32_t)sizeof(g_menuCommandPoint52)},
    {(void *)&g_menuCommandPoint52Items, (uint32_t)sizeof(g_menuCommandPoint52Items)},
    {(void *)&g_menuSquadMate6Channel, (uint32_t)sizeof(g_menuSquadMate6Channel)},
    {(void *)&g_menuSquadMate6ChannelItems, (uint32_t)sizeof(g_menuSquadMate6ChannelItems)},
    {(void *)&g_menuSquadMate5Channel, (uint32_t)sizeof(g_menuSquadMate5Channel)},
    {(void *)&g_menuSquadMate5ChannelItems, (uint32_t)sizeof(g_menuSquadMate5ChannelItems)},
    {(void *)&g_menuSquadMate4Channel, (uint32_t)sizeof(g_menuSquadMate4Channel)},
    {(void *)&g_menuSquadMate4ChannelItems, (uint32_t)sizeof(g_menuSquadMate4ChannelItems)},
    {(void *)&g_menuSquadMate3Channel, (uint32_t)sizeof(g_menuSquadMate3Channel)},
    {(void *)&g_menuSquadMate3ChannelItems, (uint32_t)sizeof(g_menuSquadMate3ChannelItems)},
    {(void *)&g_menuSquadMate2Channel2, (uint32_t)sizeof(g_menuSquadMate2Channel2)},
    {(void *)&g_menuSquadMate2Channel2Items, (uint32_t)sizeof(g_menuSquadMate2Channel2Items)},
    {(void *)&g_menuSquadMate1Channel2, (uint32_t)sizeof(g_menuSquadMate1Channel2)},
    {(void *)&g_menuSquadMate1Channel2Items, (uint32_t)sizeof(g_menuSquadMate1Channel2Items)},
    {(void *)&g_menuSystems, (uint32_t)sizeof(g_menuSystems)},
    {(void *)&g_menuSystemsItems, (uint32_t)sizeof(g_menuSystemsItems)},
    {(void *)&g_menuOffOnList, (uint32_t)sizeof(g_menuOffOnList)},
    {(void *)&g_menuNoYesList, (uint32_t)sizeof(g_menuNoYesList)},
    {(void *)&g_menuLowHighList, (uint32_t)sizeof(g_menuLowHighList)},
    {(void *)&g_menuOffLowMediumHighList, (uint32_t)sizeof(g_menuOffLowMediumHighList)},
    {(void *)&g_menuAbortMission, (uint32_t)sizeof(g_menuAbortMission)},
    {(void *)&g_menuAbortMissionItems, (uint32_t)sizeof(g_menuAbortMissionItems)},
    {(void *)&g_menuBrightness, (uint32_t)sizeof(g_menuBrightness)},
    {(void *)&g_menuBrightnessItems, (uint32_t)sizeof(g_menuBrightnessItems)},
    {(void *)&g_menuFleeToWindows, (uint32_t)sizeof(g_menuFleeToWindows)},
    {(void *)&g_menuFleeToWindowsItems, (uint32_t)sizeof(g_menuFleeToWindowsItems)},
    {(void *)&g_menuMain, (uint32_t)sizeof(g_menuMain)},
    {(void *)&g_menuMainItems, (uint32_t)sizeof(g_menuMainItems)},
    {(void *)&g_menuCombatVariables, (uint32_t)sizeof(g_menuCombatVariables)},
    {(void *)&g_menuCombatVariablesItems, (uint32_t)sizeof(g_menuCombatVariablesItems)},
    {(void *)&g_menuAudio, (uint32_t)sizeof(g_menuAudio)},
    {(void *)&g_menuAudioItems, (uint32_t)sizeof(g_menuAudioItems)},
    {(void *)&g_missions, (uint32_t)sizeof(g_missions)},
    {(void *)&g_debugUnitMode, (uint32_t)sizeof(g_debugUnitMode)},
    {(void *)&g_orderLogCount, (uint32_t)sizeof(g_orderLogCount)},
    {(void *)&g_debugExtraShotCheck, (uint32_t)sizeof(g_debugExtraShotCheck)},
    {(void *)&g_monoEnabled, (uint32_t)sizeof(g_monoEnabled)},
    {(void *)&g_objectiveTime, (uint32_t)sizeof(g_objectiveTime)},
    {(void *)&g_pack, (uint32_t)sizeof(g_pack)},
    {(void *)&g_errorLastCode, (uint32_t)sizeof(g_errorLastCode)},
    {(void *)&g_animBoxX, (uint32_t)sizeof(g_animBoxX)},
    {(void *)&g_animBoxY, (uint32_t)sizeof(g_animBoxY)},
    {(void *)&g_fogFloor, (uint32_t)sizeof(g_fogFloor)},
    {(void *)&g_lightAlways, (uint32_t)sizeof(g_lightAlways)},
    {(void *)&g_pofSlotNext, (uint32_t)sizeof(g_pofSlotNext)},
    {(void *)&g_textMultiByte, (uint32_t)sizeof(g_textMultiByte)},
    {(void *)&g_langLibrary, (uint32_t)sizeof(g_langLibrary)},
    {(void *)&g_logOn, (uint32_t)sizeof(g_logOn)},
    {(void *)&g_logFile, (uint32_t)sizeof(g_logFile)},
    {(void *)&g_radioReplies, (uint32_t)sizeof(g_radioReplies)},
    {(void *)&g_radioBanks, (uint32_t)sizeof(g_radioBanks)},
    {(void *)&g_radioSpeakers, (uint32_t)sizeof(g_radioSpeakers)},
    {(void *)&g_radioCalls, (uint32_t)sizeof(g_radioCalls)},
    {(void *)&g_radioOrders, (uint32_t)sizeof(g_radioOrders)},
    {(void *)&g_radioChatter, (uint32_t)sizeof(g_radioChatter)},
    {(void *)&g_targetsLocked, (uint32_t)sizeof(g_targetsLocked)},
    {(void *)&g_timerCurrent, (uint32_t)sizeof(g_timerCurrent)},
    {(void *)&g_hudFont, (uint32_t)sizeof(g_hudFont)},
    {(void *)&g_screen, (uint32_t)sizeof(g_screen)},
    {(void *)&g_settings, (uint32_t)sizeof(g_settings)},
    {(void *)&g_effectCameraOn, (uint32_t)sizeof(g_effectCameraOn)},
    {(void *)&g_shotHitter, (uint32_t)sizeof(g_shotHitter)},
    {(void *)&g_collisionShot, (uint32_t)sizeof(g_collisionShot)},
    {(void *)&g_shots, (uint32_t)sizeof(g_shots)},
    {(void *)&g_beams, (uint32_t)sizeof(g_beams)},
    {(void *)&g_cmdlineP, (uint32_t)sizeof(g_cmdlineP)},
    {(void *)&g_nameLookupOn, (uint32_t)sizeof(g_nameLookupOn)},
    {(void *)&g_unitCount, (uint32_t)sizeof(g_unitCount)},
    {(void *)&g_slotTableCount, (uint32_t)sizeof(g_slotTableCount)},
    {(void *)&g_simTime, (uint32_t)sizeof(g_simTime)},
    {(void *)&g_realTime, (uint32_t)sizeof(g_realTime)},
    {(void *)&g_frameTime, (uint32_t)sizeof(g_frameTime)},
    {(void *)&g_timerMode, (uint32_t)sizeof(g_timerMode)},
    {(void *)&g_timerFast, (uint32_t)sizeof(g_timerFast)},
    {(void *)&g_timerWaitMs, (uint32_t)sizeof(g_timerWaitMs)},
    {(void *)&g_timersReady, (uint32_t)sizeof(g_timersReady)},
    {(void *)&g_eventLockUntil, (uint32_t)sizeof(g_eventLockUntil)},
    {(void *)&g_animBoneIds, (uint32_t)sizeof(g_animBoneIds)},
    {(void *)&g_animBoneRashOn, (uint32_t)sizeof(g_animBoneRashOn)},
    {(void *)&g_quatIdentity, (uint32_t)sizeof(g_quatIdentity)},
    {(void *)&g_animNames, (uint32_t)sizeof(g_animNames)},
    {(void *)&g_chunkTags, (uint32_t)sizeof(g_chunkTags)},
    {(void *)&g_tagPofChunk, (uint32_t)sizeof(g_tagPofChunk)},
    {(void *)&g_timerObjects, (uint32_t)sizeof(g_timerObjects)},
    {(void *)&g_langTextTable, (uint32_t)sizeof(g_langTextTable)},
    {(void *)&g_animDraw, (uint32_t)sizeof(g_animDraw)},
    {(void *)&g_animBackground, (uint32_t)sizeof(g_animBackground)},
    {(void *)&g_animFrames, (uint32_t)sizeof(g_animFrames)},
    {(void *)&g_animFrameCount, (uint32_t)sizeof(g_animFrameCount)},
    {(void *)&g_animNameBackground, (uint32_t)sizeof(g_animNameBackground)},
    {(void *)&g_animNameFrames, (uint32_t)sizeof(g_animNameFrames)},
    {(void *)&g_cacheTypes, (uint32_t)sizeof(g_cacheTypes)},
    {(void *)&g_timerState, (uint32_t)sizeof(g_timerState)},
    {(void *)&g_displayLocked, (uint32_t)sizeof(g_displayLocked)},
    {(void *)&g_insetProjection, (uint32_t)sizeof(g_insetProjection)},
    {(void *)&g_visibleCells, (uint32_t)sizeof(g_visibleCells)},
    {(void *)&g_cellWalk, (uint32_t)sizeof(g_cellWalk)},
    {(void *)&g_fovSin, (uint32_t)sizeof(g_fovSin)},
    {(void *)&g_fovCos, (uint32_t)sizeof(g_fovCos)},
    {(void *)&g_viewBlock, (uint32_t)sizeof(g_viewBlock)},
    {(void *)&g_viewModeLayouts, (uint32_t)sizeof(g_viewModeLayouts)},
    {(void *)&g_viewRects, (uint32_t)sizeof(g_viewRects)},
    {(void *)&g_animPlayers, (uint32_t)sizeof(g_animPlayers)},
    {(void *)&g_weaponDefs, (uint32_t)sizeof(g_weaponDefs)},
    {(void *)&g_gridRings, (uint32_t)sizeof(g_gridRings)},
    {(void *)&g_spawnPlayer, (uint32_t)sizeof(g_spawnPlayer)},
    {(void *)&g_fogColourD, (uint32_t)sizeof(g_fogColourD)},
    {(void *)&g_detailWord, (uint32_t)sizeof(g_detailWord)},
    {(void *)&g_world, (uint32_t)sizeof(g_world)},
    {(void *)&g_missionHasV63, (uint32_t)sizeof(g_missionHasV63)},
    {(void *)&g_missionHasV13, (uint32_t)sizeof(g_missionHasV13)},
    {(void *)&g_missionHasGearD, (uint32_t)sizeof(g_missionHasGearD)},
    {(void *)&g_missionHasGearSA, (uint32_t)sizeof(g_missionHasGearSA)},
    {(void *)&g_missionHasGearSN, (uint32_t)sizeof(g_missionHasGearSN)},
    {(void *)&g_missionHasGearG, (uint32_t)sizeof(g_missionHasGearG)},
    {(void *)&g_wtbKey, (uint32_t)sizeof(g_wtbKey)},
    {(void *)&g_deferredCount, (uint32_t)sizeof(g_deferredCount)},
    {(void *)&g_deferredMax, (uint32_t)sizeof(g_deferredMax)},
    {(void *)&g_textTally, (uint32_t)sizeof(g_textTally)},
    {(void *)&g_layerMap, (uint32_t)sizeof(g_layerMap)},
    {(void *)&g_modelLayer, (uint32_t)sizeof(g_modelLayer)},
    {(void *)&g_lookList, (uint32_t)sizeof(g_lookList)},
    {(void *)&g_modelOwner, (uint32_t)sizeof(g_modelOwner)},
    {(void *)&g_wtbLog, (uint32_t)sizeof(g_wtbLog)},
    {(void *)&g_netResendTicks, (uint32_t)sizeof(g_netResendTicks)},
    {(void *)&g_netOwnKey, (uint32_t)sizeof(g_netOwnKey)},
    {(void *)&g_netLeavingKey, (uint32_t)sizeof(g_netLeavingKey)},
    {(void *)&g_netSetupDone, (uint32_t)sizeof(g_netSetupDone)},
    {(void *)&g_netActive, (uint32_t)sizeof(g_netActive)},
    {(void *)&g_netPlayerCount, (uint32_t)sizeof(g_netPlayerCount)},
    {(void *)&g_netHostHeard, (uint32_t)sizeof(g_netHostHeard)},
    {(void *)&g_netSyncCount, (uint32_t)sizeof(g_netSyncCount)},
    {(void *)&g_netRxCount, (uint32_t)sizeof(g_netRxCount)},
    {(void *)&g_netRxUnknown, (uint32_t)sizeof(g_netRxUnknown)},
    {(void *)&g_netSuSent, (uint32_t)sizeof(g_netSuSent)},
    {(void *)&g_netGoPending, (uint32_t)sizeof(g_netGoPending)},
    {(void *)&g_netGameGiven, (uint32_t)sizeof(g_netGameGiven)},
    {(void *)&g_netMsgDA, (uint32_t)sizeof(g_netMsgDA)},
    {(void *)&g_netFirstBlockSize, (uint32_t)sizeof(g_netFirstBlockSize)},
    {(void *)&g_netMsgWE, (uint32_t)sizeof(g_netMsgWE)},
    {(void *)&g_netMsgShort, (uint32_t)sizeof(g_netMsgShort)},
    {(void *)&g_netMsgCA, (uint32_t)sizeof(g_netMsgCA)},
    {(void *)&g_netMsgTC, (uint32_t)sizeof(g_netMsgTC)},
    {(void *)&g_netMsgAI, (uint32_t)sizeof(g_netMsgAI)},
    {(void *)&g_netMsgRG, (uint32_t)sizeof(g_netMsgRG)},
    {(void *)&g_netMsgOR, (uint32_t)sizeof(g_netMsgOR)},
    {(void *)&g_netMsgDM, (uint32_t)sizeof(g_netMsgDM)},
    {(void *)&g_netMsgPU, (uint32_t)sizeof(g_netMsgPU)},
    {(void *)&g_netMsgDR, (uint32_t)sizeof(g_netMsgDR)},
    {(void *)&g_netMsgDS, (uint32_t)sizeof(g_netMsgDS)},
    {(void *)&g_netMsgNR, (uint32_t)sizeof(g_netMsgNR)},
    {(void *)&g_netMsgSN, (uint32_t)sizeof(g_netMsgSN)},
    {(void *)&g_netMsgCH, (uint32_t)sizeof(g_netMsgCH)},
    {(void *)&g_netState, (uint32_t)sizeof(g_netState)},
    {(void *)&g_netRole, (uint32_t)sizeof(g_netRole)},
    {(void *)&g_netSession, (uint32_t)sizeof(g_netSession)},
    {(void *)&g_netHostKey, (uint32_t)sizeof(g_netHostKey)},
    {(void *)&g_netTallied, (uint32_t)sizeof(g_netTallied)},
    {(void *)&g_netNextResendA, (uint32_t)sizeof(g_netNextResendA)},
    {(void *)&g_netNextResendB, (uint32_t)sizeof(g_netNextResendB)},
    {(void *)&g_netSsSent, (uint32_t)sizeof(g_netSsSent)},
    {(void *)&g_netGame, (uint32_t)sizeof(g_netGame)},
    {(void *)&g_netRecv, (uint32_t)sizeof(g_netRecv)},
    {(void *)&g_netMsgCO, (uint32_t)sizeof(g_netMsgCO)},
    {(void *)&g_netLag, (uint32_t)sizeof(g_netLag)},
    {(void *)&g_netSnSize, (uint32_t)sizeof(g_netSnSize)},
    {(void *)&g_skyTexHandle, (uint32_t)sizeof(g_skyTexHandle)},
    {(void *)&g_horizonTexHandle, (uint32_t)sizeof(g_horizonTexHandle)},
    {(void *)&g_recordFieldRoutine, (uint32_t)sizeof(g_recordFieldRoutine)},
    {(void *)&g_crtExitRoutine, (uint32_t)sizeof(g_crtExitRoutine)},
    {(void *)&g_crtTokenNext, (uint32_t)sizeof(g_crtTokenNext)},
    {(void *)&g_crtErrno, (uint32_t)sizeof(g_crtErrno)},
    {(void *)&g_crtDosErrno, (uint32_t)sizeof(g_crtDosErrno)},
    {(void *)&g_crtUmask, (uint32_t)sizeof(g_crtUmask)},
    {(void *)&g_crtArgc, (uint32_t)sizeof(g_crtArgc)},
    {(void *)&g_crtArgv, (uint32_t)sizeof(g_crtArgv)},
    {(void *)&g_crtEnviron, (uint32_t)sizeof(g_crtEnviron)},
    {(void *)&g_crtProgramName, (uint32_t)sizeof(g_crtProgramName)},
    {(void *)&g_crtExitReturn, (uint32_t)sizeof(g_crtExitReturn)},
    {(void *)&g_crtExiting, (uint32_t)sizeof(g_crtExiting)},
    {(void *)&g_crtExitDone, (uint32_t)sizeof(g_crtExitDone)},
    {(void *)&g_crtFlushCount, (uint32_t)sizeof(g_crtFlushCount)},
    {(void *)&g_crtStdBuffers, (uint32_t)sizeof(g_crtStdBuffers)},
    {(void *)&g_crtLocaleCtype, (uint32_t)sizeof(g_crtLocaleCtype)},
    {(void *)&g_crtCodePage, (uint32_t)sizeof(g_crtCodePage)},
    {(void *)&g_crtTimeText, (uint32_t)sizeof(g_crtTimeText)},
    {(void *)&g_crtMbType, (uint32_t)sizeof(g_crtMbType)},
    {(void *)&g_crtMbCodePage, (uint32_t)sizeof(g_crtMbCodePage)},
    {(void *)&g_crtCodePageFromSystem, (uint32_t)sizeof(g_crtCodePageFromSystem)},
    {(void *)&g_crtBannerHook, (uint32_t)sizeof(g_crtBannerHook)},
    {(void *)&g_crtCommitMode, (uint32_t)sizeof(g_crtCommitMode)},
    {(void *)&g_crtFileMode, (uint32_t)sizeof(g_crtFileMode)},
    {(void *)&g_crtMbCurMax, (uint32_t)sizeof(g_crtMbCurMax)},
    {(void *)&g_crtRandSeed, (uint32_t)sizeof(g_crtRandSeed)},
    {(void *)&g_crtDaysBeforeMonth, (uint32_t)sizeof(g_crtDaysBeforeMonth)},
    {(void *)&g_crtDaysBeforeMonthLeap, (uint32_t)sizeof(g_crtDaysBeforeMonthLeap)},
    {(void *)&g_crtModuleName, (uint32_t)sizeof(g_crtModuleName)},
    {(void *)&g_crtIob, (uint32_t)sizeof(g_crtIob)},
    {(void *)&g_crtErrnoMap, (uint32_t)sizeof(g_crtErrnoMap)},
    {(void *)&g_crtBadHandle, (uint32_t)sizeof(g_crtBadHandle)},
    {(void *)&g_crtEnvAt, (uint32_t)sizeof(g_crtEnvAt)},
    {(void *)&g_crtErrorMode, (uint32_t)sizeof(g_crtErrorMode)},
    {(void *)&g_crtAppType, (uint32_t)sizeof(g_crtAppType)},
    {(void *)&g_crtHandleBlocks, (uint32_t)sizeof(g_crtHandleBlocks)},
    {(void *)&g_crtHandleCount, (uint32_t)sizeof(g_crtHandleCount)},
    {(void *)&g_crtCommandLine, (uint32_t)sizeof(g_crtCommandLine)},
    {(void *)&g_crtStreams, (uint32_t)sizeof(g_crtStreams)},
    {(void *)&g_crtStreamCount, (uint32_t)sizeof(g_crtStreamCount)},
    {(void *)&g_crtCtypeAt, (uint32_t)sizeof(g_crtCtypeAt)},
    {(void *)&g_crtCtype, (uint32_t)sizeof(g_crtCtype)},
    {(void *)&g_fxText, (uint32_t)sizeof(g_fxText)},
    {(void *)&g_tallyNone, (uint32_t)sizeof(g_tallyNone)},
    {(void *)&g_tallyText, (uint32_t)sizeof(g_tallyText)},
    {(void *)&g_driverName, (uint32_t)sizeof(g_driverName)},
    {(void *)&g_driverName2, (uint32_t)sizeof(g_driverName2)},
    {(void *)&g_netConnectText, (uint32_t)sizeof(g_netConnectText)},
    {(void *)&g_langDllName, (uint32_t)sizeof(g_langDllName)},
    {(void *)&g_langSimFile, (uint32_t)sizeof(g_langSimFile)},
    {(void *)&g_monoSpaces, (uint32_t)sizeof(g_monoSpaces)},
    {(void *)&g_cpuVendor, (uint32_t)sizeof(g_cpuVendor)},
    {(void *)&g_animPathB, (uint32_t)sizeof(g_animPathB)},
    {(void *)&g_animPathA, (uint32_t)sizeof(g_animPathA)},
    {(void *)&g_textVersion, (uint32_t)sizeof(g_textVersion)},
    {(void *)&g_textClock, (uint32_t)sizeof(g_textClock)},
    {(void *)&g_iniLine, (uint32_t)sizeof(g_iniLine)},
    {(void *)&g_iniKey, (uint32_t)sizeof(g_iniKey)},
    {(void *)&g_iniValue, (uint32_t)sizeof(g_iniValue)},
    {(void *)&g_errorTextB, (uint32_t)sizeof(g_errorTextB)},
    {(void *)&g_hudLine, (uint32_t)sizeof(g_hudLine)},
    {(void *)&g_objectBlockB, (uint32_t)sizeof(g_objectBlockB)},
    {(void *)&g_objectBlockC, (uint32_t)sizeof(g_objectBlockC)},
    {(void *)&g_viewSavedPane, (uint32_t)sizeof(g_viewSavedPane)},
    {(void *)&g_worldTitle, (uint32_t)sizeof(g_worldTitle)},
    {(void *)&g_projDirectory, (uint32_t)sizeof(g_projDirectory)},
    {(void *)&g_readoutText, (uint32_t)sizeof(g_readoutText)},
    {(void *)&g_missionName, (uint32_t)sizeof(g_missionName)},
    {(void *)&g_skyTextureName, (uint32_t)sizeof(g_skyTextureName)},
    {(void *)&g_horizonTextureName, (uint32_t)sizeof(g_horizonTextureName)},
    {(void *)&g_textKeyEmpty, (uint32_t)sizeof(g_textKeyEmpty)},
    {(void *)&g_cdTitle, (uint32_t)sizeof(g_cdTitle)},
    {(void *)&g_pathBuffer, (uint32_t)sizeof(g_pathBuffer)},
    {(void *)&g_emptyText, (uint32_t)sizeof(g_emptyText)},
    {(void *)&g_strHeavygPrj, (uint32_t)sizeof(g_strHeavygPrj)},
    {(void *)&g_strSDF, (uint32_t)sizeof(g_strSDF)},
    {(void *)&g_strSDFC, (uint32_t)sizeof(g_strSDFC)},
    {(void *)&g_dumpFmt3DI, (uint32_t)sizeof(g_dumpFmt3DI)},
    {(void *)&g_strGDF, (uint32_t)sizeof(g_strGDF)},
    {(void *)&g_strVPWPN, (uint32_t)sizeof(g_strVPWPN)},
    {(void *)&g_strVPDWN, (uint32_t)sizeof(g_strVPDWN)},
    {(void *)&g_strVPRER, (uint32_t)sizeof(g_strVPRER)},
    {(void *)&g_errorText, (uint32_t)sizeof(g_errorText)},
    {(void *)&g_txtMessageLine3, (uint32_t)sizeof(g_txtMessageLine3)},
    {(void *)&g_txtMessageLine1, (uint32_t)sizeof(g_txtMessageLine1)},
    {(void *)&g_txtMessageLine2, (uint32_t)sizeof(g_txtMessageLine2)},
    {(void *)&g_nameFilter, (uint32_t)sizeof(g_nameFilter)},
    {(void *)&g_typeSdf, (uint32_t)sizeof(g_typeSdf)},
    {(void *)&g_typeSdfC, (uint32_t)sizeof(g_typeSdfC)},
    {(void *)&g_worldTrackName, (uint32_t)sizeof(g_worldTrackName)},
    {(void *)&g_wtbLogPath, (uint32_t)sizeof(g_wtbLogPath)},
    {(void *)&g_monoBackgroundA, (uint32_t)sizeof(g_monoBackgroundA)},
    {(void *)&g_monoBackgroundB, (uint32_t)sizeof(g_monoBackgroundB)},
    {(void *)&g_monoBackgroundC, (uint32_t)sizeof(g_monoBackgroundC)},
    {(void *)&g_textTestAlpha, (uint32_t)sizeof(g_textTestAlpha)},
    {(void *)&g_textTestBeta, (uint32_t)sizeof(g_textTestBeta)},
    {(void *)&g_textWorldTrackName, (uint32_t)sizeof(g_textWorldTrackName)},
    {(void *)&g_typeSdfD, (uint32_t)sizeof(g_typeSdfD)},
    {(void *)&g_linkNodes, (uint32_t)sizeof(g_linkNodes)},
    {(void *)&g_keyNameList, (uint32_t)sizeof(g_keyNameList)},
    {(void *)&g_langRecordTable3, (uint32_t)sizeof(g_langRecordTable3)},
    {(void *)&g_menuOptCurrentForm, (uint32_t)sizeof(g_menuOptCurrentForm)},
    {(void *)&g_menuOptStatus, (uint32_t)sizeof(g_menuOptStatus)},
    {(void *)&g_menuOptStatus2, (uint32_t)sizeof(g_menuOptStatus2)},
    {(void *)&g_menuOptStatus3, (uint32_t)sizeof(g_menuOptStatus3)},
    {(void *)&g_menuOptStatus4, (uint32_t)sizeof(g_menuOptStatus4)},
    {(void *)&g_menuOptStatus5, (uint32_t)sizeof(g_menuOptStatus5)},
    {(void *)&g_menuOptEchelonLeft, (uint32_t)sizeof(g_menuOptEchelonLeft)},
    {(void *)&g_menuOptEchelonRight, (uint32_t)sizeof(g_menuOptEchelonRight)},
    {(void *)&g_menuOptLineAbreast, (uint32_t)sizeof(g_menuOptLineAbreast)},
    {(void *)&g_menuOptLineAstern, (uint32_t)sizeof(g_menuOptLineAstern)},
    {(void *)&g_menuOptVForm, (uint32_t)sizeof(g_menuOptVForm)},
    {(void *)&g_menuOptWedge, (uint32_t)sizeof(g_menuOptWedge)},
    {(void *)&g_menuOptFlankMyTarget, (uint32_t)sizeof(g_menuOptFlankMyTarget)},
    {(void *)&g_menuOptScoutMyTarget, (uint32_t)sizeof(g_menuOptScoutMyTarget)},
    {(void *)&g_menuOptGetToCover, (uint32_t)sizeof(g_menuOptGetToCover)},
    {(void *)&g_menuOptAttackMyTarget, (uint32_t)sizeof(g_menuOptAttackMyTarget)},
    {(void *)&g_menuOptEngageAtWill2, (uint32_t)sizeof(g_menuOptEngageAtWill2)},
    {(void *)&g_menuOptReturnToFormation, (uint32_t)sizeof(g_menuOptReturnToFormation)},
    {(void *)&g_menuOptDefendMyTarget, (uint32_t)sizeof(g_menuOptDefendMyTarget)},
    {(void *)&g_menuOptFlankMyTarget2, (uint32_t)sizeof(g_menuOptFlankMyTarget2)},
    {(void *)&g_menuOptMessageLine1, (uint32_t)sizeof(g_menuOptMessageLine1)},
    {(void *)&g_menuOptMessageLine2, (uint32_t)sizeof(g_menuOptMessageLine2)},
    {(void *)&g_menuOptMessageLine3, (uint32_t)sizeof(g_menuOptMessageLine3)},
    {(void *)&g_menuEmptyList, (uint32_t)sizeof(g_menuEmptyList)},
    {(void *)&g_menuOptLightAmplification, (uint32_t)sizeof(g_menuOptLightAmplification)},
    {(void *)&g_menuOptImageEnhancement, (uint32_t)sizeof(g_menuOptImageEnhancement)},
    {(void *)&g_menuOptHud, (uint32_t)sizeof(g_menuOptHud)},
    {(void *)&g_menuOptAutoEject, (uint32_t)sizeof(g_menuOptAutoEject)},
    {(void *)&g_menuOptConfirm, (uint32_t)sizeof(g_menuOptConfirm)},
    {(void *)&g_menuOptBrightness, (uint32_t)sizeof(g_menuOptBrightness)},
    {(void *)&g_menuOptParticles, (uint32_t)sizeof(g_menuOptParticles)},
    {(void *)&g_menuOptMultipleLights, (uint32_t)sizeof(g_menuOptMultipleLights)},
    {(void *)&g_menuOptShadows, (uint32_t)sizeof(g_menuOptShadows)},
    {(void *)&g_menuOptJoystickAutoCenter, (uint32_t)sizeof(g_menuOptJoystickAutoCenter)},
    {(void *)&g_menuOptSoundEffects, (uint32_t)sizeof(g_menuOptSoundEffects)},
    {(void *)&g_menuOptVoice, (uint32_t)sizeof(g_menuOptVoice)},
    {(void *)&g_menuOptMusic, (uint32_t)sizeof(g_menuOptMusic)},
    {(void *)&g_menuOpt3dSound, (uint32_t)sizeof(g_menuOpt3dSound)},
    {(void *)&g_tableSource, (uint32_t)sizeof(g_tableSource)},
    {(void *)&g_folderTable, (uint32_t)sizeof(g_folderTable)},
    {(void *)&g_viewRectBase, (uint32_t)sizeof(g_viewRectBase)},
    {(void *)&g_layoutPoints, (uint32_t)sizeof(g_layoutPoints)},
    {(void *)&g_objectKindTargetTarget, (uint32_t)sizeof(g_objectKindTargetTarget)},
    {(void *)&g_kindPairsTarget, (uint32_t)sizeof(g_kindPairsTarget)},
    {(void *)&g_fontPanelState, (uint32_t)sizeof(g_fontPanelState)},
    {(void *)&g_fontPanelOut, (uint32_t)sizeof(g_fontPanelOut)},
    {(void *)&g_initBlocks, (uint32_t)sizeof(g_initBlocks)},
    {(void *)&g_linkHead, (uint32_t)sizeof(g_linkHead)},
    {(void *)&g_groupNames, (uint32_t)sizeof(g_groupNames)},
    {(void *)&g_groupRows, (uint32_t)sizeof(g_groupRows)},
    {(void *)&g_folderEntries, (uint32_t)sizeof(g_folderEntries)},
    {(void *)&g_soundQueue, (uint32_t)sizeof(g_soundQueue)},
    {(void *)&g_planeRecords, (uint32_t)sizeof(g_planeRecords)},
    {(void *)&g_nameEntriesB, (uint32_t)sizeof(g_nameEntriesB)},
    {(void *)&g_crtStdinBuffer, (uint32_t)sizeof(g_crtStdinBuffer)},
    {(void *)&g_panelSlots, (uint32_t)sizeof(g_panelSlots)},
    {(void *)&g_slotPickObject, (uint32_t)sizeof(g_slotPickObject)},
    {(void *)&g_tarBlock, (uint32_t)sizeof(g_tarBlock)},
    {(void *)&g_treeRecords, (uint32_t)sizeof(g_treeRecords)},
    {(void *)&g_soundSlots, (uint32_t)sizeof(g_soundSlots)},
    {(void *)&g_keyedValues, (uint32_t)sizeof(g_keyedValues)},
    {(void *)&g_kindRecords, (uint32_t)sizeof(g_kindRecords)},
    {(void *)&g_soundRequests, (uint32_t)sizeof(g_soundRequests)},
    {(void *)&g_slotTable, (uint32_t)sizeof(g_slotTable)},
    {(void *)&g_timerObjectsTarget, (uint32_t)sizeof(g_timerObjectsTarget)},
    {(void *)&g_timerObjectsTargetC, (uint32_t)sizeof(g_timerObjectsTargetC)},
    {(void *)&g_timerObjectsTargetB, (uint32_t)sizeof(g_timerObjectsTargetB)},
    {(void *)&g_timerObjectsTargetD, (uint32_t)sizeof(g_timerObjectsTargetD)},
    {(void *)&g_viewLabelNames, (uint32_t)sizeof(g_viewLabelNames)},
    {(void *)&g_menuSlider, (uint32_t)sizeof(g_menuSlider)},
    {(void *)&g_menuSliderSlldebar, (uint32_t)sizeof(g_menuSliderSlldebar)},
    {(void *)&g_menuSliderSlidebar, (uint32_t)sizeof(g_menuSliderSlidebar)},
    {(void *)&g_menuSliderSlldeknb, (uint32_t)sizeof(g_menuSliderSlldeknb)},
    {(void *)&g_menuSliderSlideknb, (uint32_t)sizeof(g_menuSliderSlideknb)},
    {(void *)&g_keyNameTexts, (uint32_t)sizeof(g_keyNameTexts)},
    {(void *)&g_keyNameNone, (uint32_t)sizeof(g_keyNameNone)},
    {(void *)&g_viewRectBaseTargetC, (uint32_t)sizeof(g_viewRectBaseTargetC)},
    {(void *)&g_viewRectBaseTargetB, (uint32_t)sizeof(g_viewRectBaseTargetB)},
    {(void *)&g_viewRectBaseTarget, (uint32_t)sizeof(g_viewRectBaseTarget)},
    {(void *)&g_viewPanelOut, (uint32_t)sizeof(g_viewPanelOut)},
    {(void *)&g_timerObjectsTargetDTargetB, (uint32_t)sizeof(g_timerObjectsTargetDTargetB)},
    {(void *)&g_viewPanelState, (uint32_t)sizeof(g_viewPanelState)},
    {(void *)&g_timerObjectsTargetBTarget, (uint32_t)sizeof(g_timerObjectsTargetBTarget)},
    {(void *)&g_timerObjectsTargetCTargetB, (uint32_t)sizeof(g_timerObjectsTargetCTargetB)},
    {(void *)&g_panelMenuStacks, (uint32_t)sizeof(g_panelMenuStacks)},
    {(void *)&g_panelRects, (uint32_t)sizeof(g_panelRects)},
    {(void *)&g_panelSlotData2, (uint32_t)sizeof(g_panelSlotData2)},
    {(void *)&g_panelSlotData, (uint32_t)sizeof(g_panelSlotData)},
    {(void *)&g_strESCAPSCR, (uint32_t)sizeof(g_strESCAPSCR)},
    {(void *)&g_strX, (uint32_t)sizeof(g_strX)},
    {(void *)&g_strBASE6X76, (uint32_t)sizeof(g_strBASE6X76)},
    {(void *)&g_timerObjectsTargetTarget, (uint32_t)sizeof(g_timerObjectsTargetTarget)},
    {(void *)&g_timerObjectsTargetCTarget, (uint32_t)sizeof(g_timerObjectsTargetCTarget)},
    {(void *)&g_timerObjectsTargetBTargetB, (uint32_t)sizeof(g_timerObjectsTargetBTargetB)},
    {(void *)&g_timerObjectsTargetDTarget, (uint32_t)sizeof(g_timerObjectsTargetDTarget)},
    {(void *)&g_fileExtensions, (uint32_t)sizeof(g_fileExtensions)},
    {(void *)&g_cheatCodes, (uint32_t)sizeof(g_cheatCodes)},
    {(void *)&g_fileExtWAV, (uint32_t)sizeof(g_fileExtWAV)},
    {(void *)&g_fileExtXEL, (uint32_t)sizeof(g_fileExtXEL)},
    {(void *)&g_fileExtXYC, (uint32_t)sizeof(g_fileExtXYC)},
    {(void *)&g_fileExtSHP, (uint32_t)sizeof(g_fileExtSHP)},
    {(void *)&g_fileExtFONT, (uint32_t)sizeof(g_fileExtFONT)},
    {(void *)&g_fileExtMENU, (uint32_t)sizeof(g_fileExtMENU)},
    {(void *)&g_fileExtDISP, (uint32_t)sizeof(g_fileExtDISP)},
    {(void *)&g_fileExtXMID, (uint32_t)sizeof(g_fileExtXMID)},
    {(void *)&g_fileExtCOL, (uint32_t)sizeof(g_fileExtCOL)},
    {(void *)&g_fileExtTABL, (uint32_t)sizeof(g_fileExtTABL)},
    {(void *)&g_fileExtWTB, (uint32_t)sizeof(g_fileExtWTB)},
    {(void *)&g_fileExtTEXT, (uint32_t)sizeof(g_fileExtTEXT)},
    {(void *)&g_fileExt3DI, (uint32_t)sizeof(g_fileExt3DI)},
    {(void *)&g_fileExtMGI, (uint32_t)sizeof(g_fileExtMGI)},
    {(void *)&g_fileExtHDI, (uint32_t)sizeof(g_fileExtHDI)},
    {(void *)&g_fileExtCPIT, (uint32_t)sizeof(g_fileExtCPIT)},
    {(void *)&g_fileExtVPT, (uint32_t)sizeof(g_fileExtVPT)},
    {(void *)&g_fileExtMPIT, (uint32_t)sizeof(g_fileExtMPIT)},
    {(void *)&g_fileExtBWD, (uint32_t)sizeof(g_fileExtBWD)},
    {(void *)&g_fileExtVER, (uint32_t)sizeof(g_fileExtVER)},
    {(void *)&g_fileExtAIT, (uint32_t)sizeof(g_fileExtAIT)},
    {(void *)&g_fileExtMEK, (uint32_t)sizeof(g_fileExtMEK)},
    {(void *)&g_fileExtTBL, (uint32_t)sizeof(g_fileExtTBL)},
    {(void *)&g_fileExtMUS, (uint32_t)sizeof(g_fileExtMUS)},
    {(void *)&g_fileExtGIF, (uint32_t)sizeof(g_fileExtGIF)},
    {(void *)&g_fileExtNTXT, (uint32_t)sizeof(g_fileExtNTXT)},
    {(void *)&g_fileExtPCX, (uint32_t)sizeof(g_fileExtPCX)},
    {(void *)&g_fileExtSfl, (uint32_t)sizeof(g_fileExtSfl)},
    {(void *)&g_fileExtXel, (uint32_t)sizeof(g_fileExtXel)},
    {(void *)&g_fileExtXyc, (uint32_t)sizeof(g_fileExtXyc)},
    {(void *)&g_fileExtShp, (uint32_t)sizeof(g_fileExtShp)},
    {(void *)&g_fileExtFnt, (uint32_t)sizeof(g_fileExtFnt)},
    {(void *)&g_fileExtDll, (uint32_t)sizeof(g_fileExtDll)},
    {(void *)&g_fileExtDllB, (uint32_t)sizeof(g_fileExtDllB)},
    {(void *)&g_fileExtXmi, (uint32_t)sizeof(g_fileExtXmi)},
    {(void *)&g_fileExtCol, (uint32_t)sizeof(g_fileExtCol)},
    {(void *)&g_fileExtTbl, (uint32_t)sizeof(g_fileExtTbl)},
    {(void *)&g_fileExtWtb, (uint32_t)sizeof(g_fileExtWtb)},
    {(void *)&g_fileExtXxt, (uint32_t)sizeof(g_fileExtXxt)},
    {(void *)&g_fileExt3di, (uint32_t)sizeof(g_fileExt3di)},
    {(void *)&g_fileExtMgi, (uint32_t)sizeof(g_fileExtMgi)},
    {(void *)&g_fileExtHdi, (uint32_t)sizeof(g_fileExtHdi)},
    {(void *)&g_fileExtCpi, (uint32_t)sizeof(g_fileExtCpi)},
    {(void *)&g_fileExtVpi, (uint32_t)sizeof(g_fileExtVpi)},
    {(void *)&g_fileExtPit, (uint32_t)sizeof(g_fileExtPit)},
    {(void *)&g_fileExtBwd, (uint32_t)sizeof(g_fileExtBwd)},
    {(void *)&g_fileExtAit, (uint32_t)sizeof(g_fileExtAit)},
    {(void *)&g_fileExtMek, (uint32_t)sizeof(g_fileExtMek)},
    {(void *)&g_fileExtLum, (uint32_t)sizeof(g_fileExtLum)},
    {(void *)&g_fileExtMus, (uint32_t)sizeof(g_fileExtMus)},
    {(void *)&g_fileExtGif, (uint32_t)sizeof(g_fileExtGif)},
    {(void *)&g_fileExtTxt, (uint32_t)sizeof(g_fileExtTxt)},
    {(void *)&g_fileExtPcx, (uint32_t)sizeof(g_fileExtPcx)},
    {(void *)&g_fileExtLut, (uint32_t)sizeof(g_fileExtLut)},
    {(void *)&g_cheatYZoxlDacikfclxkmcyors, (uint32_t)sizeof(g_cheatYZoxlDacikfclxkmcyors)},
    {(void *)&g_cheatCdFdoxhcfcSED, (uint32_t)sizeof(g_cheatCdFdoxhcfcSED)},
    {(void *)&g_cheatCdFdoxhcfcSELL, (uint32_t)sizeof(g_cheatCdFdoxhcfcSELL)},
    {(void *)&g_cheatCyoodlcxokdncyoodxkcdoooo, (uint32_t)sizeof(g_cheatCyoodlcxokdncyoodxkcdoooo)},
    {(void *)&g_cheatDfcgcOnKggeED, (uint32_t)sizeof(g_cheatDfcgcOnKggeED)},
    {(void *)&g_cheatDfcgcOnKggeELL, (uint32_t)sizeof(g_cheatDfcgcOnKggeELL)},
    {(void *)&g_cheatEoebbbfffooofffoooo, (uint32_t)sizeof(g_cheatEoebbbfffooofffoooo)},
    {(void *)&g_cheatBokXkiacdmED, (uint32_t)sizeof(g_cheatBokXkiacdmED)},
    {(void *)&g_cheatBokXkiacdmELL, (uint32_t)sizeof(g_cheatBokXkiacdmELL)},
    {(void *)&g_cheatO, (uint32_t)sizeof(g_cheatO)},
    {(void *)&g_cheatOIegcdmKIbkKmkcd, (uint32_t)sizeof(g_cheatOIegcdmKIbkKmkcd)},
    {(void *)&g_cheatC, (uint32_t)sizeof(g_cheatC)},
    {(void *)&g_cheatCd, (uint32_t)sizeof(g_cheatCd)},
    {(void *)&g_cheatGzOY, (uint32_t)sizeof(g_cheatGzOY)},
    {(void *)&g_cheatXo, (uint32_t)sizeof(g_cheatXo)},
    {(void *)&g_cheatFcaoBoiegyKxhkhs, (uint32_t)sizeof(g_cheatFcaoBoiegyKxhkhs)},
    {(void *)&g_cheatEd, (uint32_t)sizeof(g_cheatEd)},
    {(void *)&g_cheatCgoIegzxoyycedAosOdkhfon, (uint32_t)sizeof(g_cheatCgoIegzxoyycedAosOdkhfon)},
    {(void *)&g_cheatCgoIegzxoyycedAosNcykhfon, (uint32_t)sizeof(g_cheatCgoIegzxoyycedAosNcykhfon)},
    {(void *)&g_cheatH, (uint32_t)sizeof(g_cheatH)},
    {(void *)&g_cheatHeDncdmYzboxoy, (uint32_t)sizeof(g_cheatHeDncdmYzboxoy)},
    {(void *)&g_cheatIx, (uint32_t)sizeof(g_cheatIx)},
    {(void *)&g_cheatCdlcdcOGzOYED, (uint32_t)sizeof(g_cheatCdlcdcOGzOYED)},
    {(void *)&g_cheatCdlcdcOGzOYELL, (uint32_t)sizeof(g_cheatCdlcdcOGzOYELL)},
    {(void *)&g_cheatHobefngsmfexsfexs, (uint32_t)sizeof(g_cheatHobefngsmfexsfexs)},
    {(void *)&g_cheatLxooOsoGenoEd, (uint32_t)sizeof(g_cheatLxooOsoGenoEd)},
    {(void *)&g_cheatKZlch, (uint32_t)sizeof(g_cheatKZlch)},
    {(void *)&g_cheatCgoOrzkdycedOdkhfon, (uint32_t)sizeof(g_cheatCgoOrzkdycedOdkhfon)},
    {(void *)&g_cheatCgoOrzkdycedNcykhfon, (uint32_t)sizeof(g_cheatCgoOrzkdycedNcykhfon)},
    {(void *)&g_cheatLf, (uint32_t)sizeof(g_cheatLf)},
    {(void *)&g_cheatKEMxeZcdmOdkhfon, (uint32_t)sizeof(g_cheatKEMxeZcdmOdkhfon)},
    {(void *)&g_cheatKEMxeZcdmNcykhfon, (uint32_t)sizeof(g_cheatKEMxeZcdmNcykhfon)},
    {(void *)&g_cheatK, (uint32_t)sizeof(g_cheatK)},
    {(void *)&g_cheatFokncdmXoiCifoOdkhfon, (uint32_t)sizeof(g_cheatFokncdmXoiCifoOdkhfon)},
    {(void *)&g_cheatFokncdmXoiCifoNcykhfon, (uint32_t)sizeof(g_cheatFokncdmXoiCifoNcykhfon)},
    {(void *)&g_cheatLxlxkKgokgokgokgoo, (uint32_t)sizeof(g_cheatLxlxkKgokgokgokgoo)},
};

/* the objects that start at zero */
static const struct {
    void *at;
    uint32_t size;
} kZero[15] = {
    {(void *)&g_fxRecords, (uint32_t)sizeof(g_fxRecords)},
    {(void *)&g_crtMbLocale, (uint32_t)sizeof(g_crtMbLocale)},
    {(void *)&g_crtMbCaseInfo, (uint32_t)sizeof(g_crtMbCaseInfo)},
    {(void *)&g_wtbTexelTotal, (uint32_t)sizeof(g_wtbTexelTotal)},
    {(void *)&g_netMsgKI, (uint32_t)sizeof(g_netMsgKI)},
    {(void *)&g_netHandoverNext, (uint32_t)sizeof(g_netHandoverNext)},
    {(void *)&g_netNextHandover, (uint32_t)sizeof(g_netNextHandover)},
    {(void *)&g_selectFlags, (uint32_t)sizeof(g_selectFlags)},
    {(void *)&g_worldNameAt, (uint32_t)sizeof(g_worldNameAt)},
    {(void *)&g_cdTrackRead, (uint32_t)sizeof(g_cdTrackRead)},
    {(void *)&g_moveStarted, (uint32_t)sizeof(g_moveStarted)},
    {(void *)&g_onceDone, (uint32_t)sizeof(g_onceDone)},
    {(void *)&g_stateFiveCount, (uint32_t)sizeof(g_stateFiveCount)},
    {(void *)&g_txtRespawnTitle, (uint32_t)sizeof(g_txtRespawnTitle)},
    {(void *)&g_cellQuarter, (uint32_t)sizeof(g_cellQuarter)},
};

/* the starting values of kStart, one after the other, filled by the first call (static, not the sim heap: that
   one ends with Crt_ShutDown) */
static uint8_t g_dataStart[0
                           + sizeof(g_scaleK0Point2)
                           + sizeof(g_scaleK0Point15)
                           + sizeof(g_scaleKTenth)
                           + sizeof(g_unitKMinus46)
                           + sizeof(g_unitK46)
                           + sizeof(g_unitK0Point167)
                           + sizeof(g_unitK0Point15625)
                           + sizeof(g_unitK1Point52588Em5)
                           + sizeof(g_unitKMinus0Point015625)
                           + sizeof(g_shotKFour)
                           + sizeof(g_shotK16)
                           /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//                            + sizeof(g_displayDdraw)
//                            + sizeof(g_displayDispDib)
//                            + sizeof(g_screenDdraw0)
//                            + sizeof(g_screenDdraw1)
//                            + sizeof(g_screenDdraw2)
//                            + sizeof(g_screenDdraw3)
//                            + sizeof(g_screenDispDib)
                           + sizeof(g_screenGdi)
                           + sizeof(g_screenPlugin)
                           + sizeof(g_inputDriverMouse)
                           + sizeof(g_inputDriverJoystick)
                           + sizeof(g_netNrSentA)
                           + sizeof(g_netNrSentB)
                           + sizeof(g_fxFades)
                           + sizeof(g_actionRecordsAt)
                           + sizeof(g_actionKindPairs)
                           + sizeof(g_screenshotText)
                           + sizeof(g_actionRecordsAtTarget)
                           + sizeof(g_skyFileMode)
                           + sizeof(g_skyFileName)
                           + sizeof(g_strAFXHDWPSF)
                           + sizeof(g_strAFXHDWPSG)
                           + sizeof(g_strAFXHDWPSH)
                           + sizeof(g_strAFXHDWPSI)
                           + sizeof(g_strAFXHDWPSJ)
                           + sizeof(g_strAFXHDWPSK)
                           + sizeof(g_strAFXHDWPSL)
                           + sizeof(g_strAFXHDWPSM)
                           + sizeof(g_strAFXHDWPSN)
                           + sizeof(g_strAFXHDWPSO)
                           + sizeof(g_strAFXHDWPSP)
                           + sizeof(g_strAFXHDWPSQ)
                           + sizeof(g_strAFXHDWPSR)
                           + sizeof(g_strAFXHDWPSS)
                           + sizeof(g_strAFXHDMSB)
                           + sizeof(g_strAFXHDWPST)
                           + sizeof(g_strAFXHDWPSU)
                           + sizeof(g_strAFXHDMSBB)
                           + sizeof(g_strAFXHDWPSV)
                           + sizeof(g_strAFXHDWPSW)
                           + sizeof(g_strAFXHDMSBC)
                           + sizeof(g_strAFXHDWPSX)
                           + sizeof(g_strAFXHDWPSY)
                           + sizeof(g_strAFXHDMSBD)
                           + sizeof(g_strAFXHDWPSZ)
                           + sizeof(g_strAFXHDWPS_27)
                           + sizeof(g_strAFXHDMSBE)
                           + sizeof(g_strAFXHDWPS_28)
                           + sizeof(g_strAFXHDWPS_29)
                           + sizeof(g_strAFXHDMSBF)
                           + sizeof(g_strAFXBEEP1)
                           + sizeof(g_strAFXHGENGB)
                           + sizeof(g_strAFXHBEEPB)
                           + sizeof(g_strAFXHDWPS_31)
                           + sizeof(g_strAFXHDWPS_32)
                           + sizeof(g_partSol)
                           + sizeof(g_partBarl)
                           + sizeof(g_partTurt)
                           + sizeof(g_partEye)
                           + sizeof(g_partDumHdhd)
                           + sizeof(g_part1Hdhd)
                           + sizeof(g_part2Hdhd)
                           + sizeof(g_partSolLlft)
                           + sizeof(g_partSolRlft)
                           + sizeof(g_partEyeHdhd)
                           + sizeof(g_partLash)
                           + sizeof(g_partDumRash)
                           + sizeof(g_partRash)
                           + sizeof(g_partDumTrso)
                           + sizeof(g_partSn)
                           + sizeof(g_partTrso)
                           + sizeof(g_partV13)
                           + sizeof(g_partV63)
                           + sizeof(g_partSolB)
                           + sizeof(g_partEyeB)
                           + sizeof(g_partTurtB)
                           + sizeof(g_partBarlB)
                           + sizeof(g_partSolC)
                           + sizeof(g_partEyeC)
                           + sizeof(g_window)
                           + sizeof(g_text)
                           + sizeof(g_cameraState)
                           + sizeof(g_nav)
                           + sizeof(g_readout)
                           + sizeof(g_panelSlide)
                           + sizeof(g_keyNames)
                           + sizeof(g_radarBox)
                           + sizeof(g_cockpit)
                           + sizeof(g_hudBlink)
                           + sizeof(g_hudView)
                           + sizeof(g_hudMarks)
                           + sizeof(g_radarImage)
                           + sizeof(g_hudLayout)
                           + sizeof(g_camMotion)
                           + sizeof(g_viewBlink)
                           + sizeof(g_viewModes)
                           + sizeof(g_insetSaved)
                           + sizeof(g_wtb)
                           + sizeof(g_modelPairs)
                           + sizeof(g_loadingAnim)
                           + sizeof(g_playerFrame)
                           + sizeof(g_fxPool)
                           + sizeof(g_fxTables)
                           + sizeof(g_effectView)
                           + sizeof(g_emitters)
                           + sizeof(g_debrisTable)
                           + sizeof(g_music)
                           + sizeof(g_soundPairs)
                           + sizeof(g_cdDrive)
                           + sizeof(g_radioQueue)
                           + sizeof(g_missileView)
                           + sizeof(g_shotBlast)
                           + sizeof(g_shotWatch)
                           + sizeof(g_weaponFire)
                           + sizeof(g_inputMaps)
                           + sizeof(g_keyRing)
                           + sizeof(g_keyNameSet)
                           + sizeof(g_aiOrderSteps)
                           + sizeof(g_ownMove)
                           + sizeof(g_groupBook)
                           + sizeof(g_missionNames)
                           + sizeof(g_missionSides)
                           + sizeof(g_fileCache)
                           + sizeof(g_resItems)
                           + sizeof(g_cpuId)
                           + sizeof(g_nodeWalk)
                           + sizeof(g_attachList)
                           + sizeof(g_worldLoad)
                           + sizeof(g_sceneObjs)
                           + sizeof(g_levelNodes)
                           + sizeof(g_partList)
                           + sizeof(g_polySort)
                           + sizeof(g_screenKeys)
                           + sizeof(g_noisyScreen)
                           + sizeof(g_lighting)
                           + sizeof(g_lightPool)
                           + sizeof(g_sky)
                           + sizeof(g_day)
                           + sizeof(g_paletteUse)
                           + sizeof(g_polyDraw)
                           + sizeof(g_texGroups)
                           + sizeof(g_testImages)
                           + sizeof(g_pickSlots)
                           + sizeof(g_mono)
                           + sizeof(g_clock)
                           + sizeof(g_callIds)
                           + sizeof(g_soundDistances)
                           + sizeof(g_tableDefaults)
                           + sizeof(g_slotTable1)
                           + sizeof(g_slotTable3)
                           + sizeof(g_slotTable6)
                           + sizeof(g_slotTable2)
                           + sizeof(g_slotTable4)
                           + sizeof(g_slotTable5)
                           + sizeof(g_restoreObjects)
                           + sizeof(g_languageFonts)
                           + sizeof(g_iniSectionPos)
                           + sizeof(g_quatNext)
                           + sizeof(g_moveHeightLimit)
                           + sizeof(g_moveSlopeLimit)
                           + sizeof(g_loadTimer)
                           + sizeof(g_gdiPalette)
                           + sizeof(g_menuTextureModeList)
                           + sizeof(g_readoutRanks)
                           + sizeof(g_hudMapSaved)
                           + sizeof(g_depthFar)
                           + sizeof(g_depthRange)
                           + sizeof(g_viewRectAt)
                           + sizeof(g_layoutPointsAt)
                           + sizeof(g_polyTexCoordsA)
                           + sizeof(g_polyTexCoordsB)
                           + sizeof(g_polyTexCoordsC)
                           + sizeof(g_archiveCache)
                           + sizeof(g_sortArenaBytes)
                           + sizeof(g_nodeShade)
                           + sizeof(g_modelLoaded)
                           + sizeof(g_kindPairs)
                           + sizeof(g_objectKindDefault)
                           + sizeof(g_objectKindTarget)
                           + sizeof(g_keyToggle)
                           + sizeof(g_effectMode)
                           + sizeof(g_rotateSteps)
                           + sizeof(g_soundSetupDone)
                           + sizeof(g_refreshStep)
                           + sizeof(g_soundOn)
                           + sizeof(g_entryCount)
                           + sizeof(g_entriesReady)
                           + sizeof(g_screenshotNumber)
                           + sizeof(g_animBusy)
                           + sizeof(g_listBlock)
                           + sizeof(g_gdiWindow)
                           + sizeof(g_ddrawSurfaceA)
                           + sizeof(g_ddrawSurfaceB)
                           + sizeof(g_ddrawSurfaceC)
                           + sizeof(g_ddrawSurfaceD)
                           + sizeof(g_ddrawShown)
                           + sizeof(g_radarPane)
                           + sizeof(g_copyBlock)
                           + sizeof(g_hudLabelAt)
                           + sizeof(g_hudTextAt)
                           + sizeof(g_paletteFrom)
                           + sizeof(g_paletteRange)
                           + sizeof(g_keep650)
                           + sizeof(g_lookObject)
                           + sizeof(g_stateOffset)
                           + sizeof(g_cmdOwnSide)
                           + sizeof(g_cmdOtherSide)
                           + sizeof(g_listBlockA)
                           + sizeof(g_listBlockB)
                           + sizeof(g_lookListLoaded)
                           + sizeof(g_lookListLoadedB)
                           + sizeof(g_lookItems)
                           + sizeof(g_selectWords)
                           + sizeof(g_loadEntries)
                           + sizeof(g_loadWords)
                           + sizeof(g_deferredLimit)
                           + sizeof(g_nodeUsed)
                           + sizeof(g_nodeRecords)
                           + sizeof(g_nodeSlotLinks)
                           + sizeof(g_listItems)
                           + sizeof(g_noiseTable)
                           + sizeof(g_randomTable)
                           + sizeof(g_objectBlockA)
                           + sizeof(g_blitResult)
                           + sizeof(g_ddrawResult)
                           + sizeof(g_gdiResult)
                           + sizeof(g_netReceiveSize)
                           + sizeof(g_palette2D)
                           + sizeof(g_volumeTables)
                           + sizeof(g_bitmapHeader)
                           + sizeof(g_rayNode)
                           + sizeof(g_panelRects2)
                           + sizeof(g_cmdlineText)
                           + sizeof(g_recordsNext)
                           + sizeof(g_recordsA)
                           + sizeof(g_recordsB)
                           + sizeof(g_loaderSlots)
                           + sizeof(g_recordsC)
                           + sizeof(g_tableValues)
                           + sizeof(g_callCounter)
                           + sizeof(g_actionStates)
                           + sizeof(g_nameEntryCount)
                           + sizeof(g_partKinds)
                           + sizeof(g_partTables)
                           + sizeof(g_pluginShown)
                           + sizeof(g_pluginDriver)
                           + sizeof(g_pluginWord08)
                           + sizeof(g_pluginViewport)
                           + sizeof(g_pluginPick)
                           + sizeof(g_pluginIndex)
                           + sizeof(g_volumeSaved)
                           + sizeof(g_volumeScaled)
                           + sizeof(g_langCharPairs)
                           + sizeof(g_langRecord)
                           + sizeof(g_hudPoints)
                           + sizeof(g_hudItemsOwn)
                           + sizeof(g_nodeNext)
                           + sizeof(g_nodeTransform)
                           + sizeof(g_nodeTransformDefault)
                           + sizeof(g_tarBlockAt)
                           + sizeof(g_rangeInMetres)
                           + sizeof(g_chatTarget)
                           + sizeof(g_sidePanelMode)
                           + sizeof(g_fullScreenBusy)
                           + sizeof(g_paletteSource)
                           + sizeof(g_displayPalette)
                           + sizeof(g_frameBuffer)
                           + sizeof(g_renderMode)
                           + sizeof(g_windowCoversDisplay)
                           + sizeof(g_displayWidth)
                           + sizeof(g_displayHeight)
                           + sizeof(g_netLibrary)
                           + sizeof(g_dayLimit)
                           + sizeof(g_dayCount)
                           + sizeof(g_dayKeyHold)
                           + sizeof(g_projFileChains)
                           + sizeof(g_projFileCount)
                           + sizeof(g_resetWordA)
                           + sizeof(g_resetWordB)
                           + sizeof(g_tarStat)
                           + sizeof(g_paletteNames)
                           + sizeof(g_language)
                           + sizeof(g_readoutPending)
                           + sizeof(g_readoutTime)
                           + sizeof(g_sineTable)
                           + sizeof(g_modifierKeys)
                           + sizeof(g_slotsLast)
                           + sizeof(g_keyRepeatQueue)
                           + sizeof(g_cameraSaved)
                           + sizeof(g_entryBlock)
                           + sizeof(g_identityColours)
                           + sizeof(g_units)
                           + sizeof(g_frameSteps)
                           + sizeof(g_scratch750)
                           + sizeof(g_quitRequested)
                           + sizeof(g_quitCount)
                           + sizeof(g_worldTimer)
                           + sizeof(g_gameConfig)
                           + sizeof(g_playerSelf)
                           + sizeof(g_simDeadline)
                           + sizeof(g_cmdlineR)
                           + sizeof(g_instance)
                           + sizeof(g_heapCurrent)
                           + sizeof(g_heapSmall)
                           + sizeof(g_heapDefault)
                           + sizeof(g_heapMediumA)
                           + sizeof(g_heapMediumB)
                           + sizeof(g_heapLarge)
                           + sizeof(g_heapModels)
                           + sizeof(g_heapUnpack)
                           + sizeof(g_simRunning)
                           + sizeof(g_debugOverlay)
                           + sizeof(g_clockResume)
                           + sizeof(g_linesAccelerated)
                           + sizeof(g_netSetupFlags)
                           + sizeof(g_wtbLogCount)
                           + sizeof(g_imageSizeCount)
                           + sizeof(g_replayBuffer)
                           + sizeof(g_replayBufferSize)
                           + sizeof(g_textureTableState)
                           + sizeof(g_testTextureRock)
                           + sizeof(g_testTextureSand)
                           + sizeof(g_backdropColour)
                           + sizeof(g_skyColour)
                           + sizeof(g_groundColour)
                           + sizeof(g_horizonColour)
                           + sizeof(g_colourWord84)
                           + sizeof(g_fogDensity)
                           + sizeof(g_fogFactor)
                           + sizeof(g_lightsOn)
                           + sizeof(g_mainCamera)
                           + sizeof(g_camera)
                           + sizeof(g_renderOptions)
                           + sizeof(g_viewPointX)
                           + sizeof(g_polyPlainEdges)
                           + sizeof(g_colourTable16)
                           + sizeof(g_glyphLeadTable)
                           + sizeof(g_glyphCodeLength)
                           + sizeof(g_textColour)
                           + sizeof(g_palette)
                           + sizeof(g_viewDepthScale)
                           + sizeof(g_viewProj)
                           + sizeof(g_triangleCount)
                           + sizeof(g_vertexProjCount)
                           + sizeof(g_projList)
                           + sizeof(g_objectDepth)
                           + sizeof(g_projOk)
                           + sizeof(g_projCount)
                           + sizeof(g_vertexPool)
                           + sizeof(g_objectDepthMode)
                           + sizeof(g_penX)
                           + sizeof(g_penY)
                           + sizeof(g_renderDriver)
                           + sizeof(g_textureSlots)
                           + sizeof(g_fogColourA)
                           + sizeof(g_fogColourB)
                           + sizeof(g_fogColourC)
                           + sizeof(g_fogSwitch)
                           + sizeof(g_skyVertexTurn)
                           + sizeof(g_drawObjectWord)
                           + sizeof(g_polyLimit)
                           + sizeof(g_insetOn)
                           + sizeof(g_archiveTable)
                           + sizeof(g_sortListStart)
                           + sizeof(g_sortBase)
                           + sizeof(g_sortTop)
                           + sizeof(g_sortNext)
                           + sizeof(g_sortCapacity)
                           + sizeof(g_nodeTrack)
                           + sizeof(g_nodeRoot)
                           + sizeof(g_listCount)
                           + sizeof(g_deferredKeys)
                           + sizeof(g_deferredIds)
                           + sizeof(g_nodeIndexTable)
                           + sizeof(g_nodeValueTable)
                           + sizeof(g_slotValue)
                           + sizeof(g_slotCount)
                           + sizeof(g_skyPhases)
                           + sizeof(g_skyPhase)
                           + sizeof(g_soundPanScale)
                           + sizeof(g_gravity)
                           + sizeof(g_massScale)
                           + sizeof(g_dayLength)
                           + sizeof(g_yearDays)
                           + sizeof(g_temperature)
                           + sizeof(g_packetSlot)
                           + sizeof(g_modelsLoaded)
                           + sizeof(g_animBoneKeys)
                           + sizeof(g_settingsRecord)
                           + sizeof(g_fxScale)
                           + sizeof(g_ownMarkOn)
                           + sizeof(g_regenShown)
                           + sizeof(g_selectedUnit)
                           + sizeof(g_selectedPlayer)
                           + sizeof(g_widgetsLeft)
                           + sizeof(g_forceFeedback)
                           + sizeof(g_screenNoiseX)
                           + sizeof(g_screenNoiseY)
                           + sizeof(g_matchKills)
                           + sizeof(g_key2cPressed)
                           + sizeof(g_objectFileReload)
                           + sizeof(g_alarmOn)
                           + sizeof(g_unitRequests)
                           + sizeof(g_missionOver)
                           + sizeof(g_mechKind)
                           + sizeof(g_steerOn)
                           + sizeof(g_analogSeen)
                           + sizeof(g_steerOffset)
                           + sizeof(g_objectsRestore)
                           + sizeof(g_cheatUsed)
                           + sizeof(g_sideTextShown)
                           + sizeof(g_mouseAxisTexts)
                           + sizeof(g_mouseButtonTexts)
                           + sizeof(g_mouseAxisShort)
                           + sizeof(g_mouseButtonShort)
                           + sizeof(g_projectFiles)
                           + sizeof(g_gameMode)
                           + sizeof(g_modeRequest)
                           + sizeof(g_navMode)
                           + sizeof(g_viewRect)
                           + sizeof(g_drawCells)
                           + sizeof(g_bannerBlock)
                           + sizeof(g_animLoaded)
                           + sizeof(g_pickOn)
                           + sizeof(g_farList)
                           + sizeof(g_nearList)
                           + sizeof(g_monoObjectCount)
                           + sizeof(g_namesOnly)
                           + sizeof(g_labelFont)
                           + sizeof(g_keyTextOnce)
                           + sizeof(g_matchStats)
                           + sizeof(g_navAnswer)
                           + sizeof(g_sound3dListener)
                           + sizeof(g_sound3dBuffer)
                           + sizeof(g_actionRoutines)
                           + sizeof(g_callSlotStates)
                           + sizeof(g_actionSetStates)
                           + sizeof(g_actionSetItems)
                           + sizeof(g_actionSets)
                           + sizeof(g_collide)
                           + sizeof(g_debris)
                           + sizeof(g_debugTestTextures)
                           + sizeof(g_monoClearCacheItems)
                           + sizeof(g_monoShowPage)
                           + sizeof(g_newRecordTag)
                           + sizeof(g_shotCurveCount)
                           + sizeof(g_soundState)
                           + sizeof(g_soundDevice)
                           + sizeof(g_displayShowPending)
                           + sizeof(g_displayGdi)
                           + sizeof(g_displayPlugin)
                           + sizeof(g_displayDriver)
                           + sizeof(g_screenDriver)
                           + sizeof(g_screenDriverSaved)
                           + sizeof(g_cmdLineXMode)
                           + sizeof(g_displayDcOpen)
                           + sizeof(g_displayBitmap)
                           + sizeof(g_screenFormat)
                           + sizeof(g_screenPixels)
                           + sizeof(g_fxCount)
                           + sizeof(g_depthOffset)
                           + sizeof(g_radarKind1)
                           + sizeof(g_effectSlots)
                           + sizeof(g_entries)
                           + sizeof(g_animRecords)
                           + sizeof(g_forceTable)
                           + sizeof(g_fxPanePoint)
                           + sizeof(g_gearKinds)
                           + sizeof(g_gfxEncoder)
                           + sizeof(g_gfxRemap)
                           + sizeof(g_gfxCorners)
                           + sizeof(g_groups)
                           + sizeof(g_ownSide)
                           + sizeof(g_hudPaletteOn)
                           + sizeof(g_hudAltLabels)
                           + sizeof(g_hudShotMarkAt)
                           + sizeof(g_tallyTime)
                           + sizeof(g_tallyTick)
                           + sizeof(g_tallyStep)
                           + sizeof(g_tallyBlinks)
                           + sizeof(g_tallyWhich)
                           + sizeof(g_tallyShown)
                           + sizeof(g_hudPalettes)
                           + sizeof(g_hudColours)
                           + sizeof(g_hudGlitch)
                           + sizeof(g_hudMap)
                           + sizeof(g_hudObjectsA)
                           + sizeof(g_hudObjectsB)
                           + sizeof(g_hudMapToggle)
                           + sizeof(g_restoreA)
                           + sizeof(g_hudPanelValues)
                           + sizeof(g_restoreHudMap)
                           + sizeof(g_restoreModeRequest)
                           + sizeof(g_hudPanelSaved)
                           + sizeof(g_statusText)
                           + sizeof(g_hudPanels)
                           + sizeof(g_driverNameFlags)
                           + sizeof(g_inputDriverKeyboard)
                           + sizeof(g_keyTable)
                           + sizeof(g_playerControls)
                           + sizeof(g_inputLineNo)
                           + sizeof(g_gameKeyMap)
                           + sizeof(g_keyQueue)
                           + sizeof(g_langCharMaps)
                           + sizeof(g_autoEject)
                           + sizeof(g_debugKillSystem)
                           + sizeof(g_debugKillKind)
                           + sizeof(g_shapePane)
                           + sizeof(g_shapePaneUnfitted)
                           + sizeof(g_hudLabels)
                           + sizeof(g_hudShapeNames)
                           + sizeof(g_hudSegments)
                           + sizeof(g_atanTable)
                           + sizeof(g_menuItemWidths)
                           + sizeof(g_objectiveEnd)
                           + sizeof(g_animPlayerCount)
                           + sizeof(g_endQuitTick)
                           + sizeof(g_endFadeTick)
                           + sizeof(g_keyFlag58)
                           + sizeof(g_keyFlag28)
                           + sizeof(g_endStarted)
                           + sizeof(g_monoPresent)
                           + sizeof(g_keyB0Allowed)
                           + sizeof(g_chatLineLength)
                           + sizeof(g_codeTableLoaded)
                           + sizeof(g_gameOver)
                           + sizeof(g_respawnPending)
                           + sizeof(g_screenshotRequest)
                           + sizeof(g_respawnState)
                           + sizeof(g_menuFormationList)
                           + sizeof(g_menuSquadOrderList)
                           + sizeof(g_menuUnitStateList)
                           + sizeof(g_menuMissionChannel)
                           + sizeof(g_menuMissionChannelItems)
                           + sizeof(g_menuChangeFormation2)
                           + sizeof(g_menuChangeFormation2Items)
                           + sizeof(g_menuCommandSquad2)
                           + sizeof(g_menuCommandSquad2Items)
                           + sizeof(g_menuSquadMate1Channel)
                           + sizeof(g_menuSquadMate1ChannelItems)
                           + sizeof(g_menuSquadMate2Channel)
                           + sizeof(g_menuSquadMate2ChannelItems)
                           + sizeof(g_menuCommandPoint42)
                           + sizeof(g_menuCommandPoint42Items)
                           + sizeof(g_menuCommandPoint52)
                           + sizeof(g_menuCommandPoint52Items)
                           + sizeof(g_menuSquadMate6Channel)
                           + sizeof(g_menuSquadMate6ChannelItems)
                           + sizeof(g_menuSquadMate5Channel)
                           + sizeof(g_menuSquadMate5ChannelItems)
                           + sizeof(g_menuSquadMate4Channel)
                           + sizeof(g_menuSquadMate4ChannelItems)
                           + sizeof(g_menuSquadMate3Channel)
                           + sizeof(g_menuSquadMate3ChannelItems)
                           + sizeof(g_menuSquadMate2Channel2)
                           + sizeof(g_menuSquadMate2Channel2Items)
                           + sizeof(g_menuSquadMate1Channel2)
                           + sizeof(g_menuSquadMate1Channel2Items)
                           + sizeof(g_menuSystems)
                           + sizeof(g_menuSystemsItems)
                           + sizeof(g_menuOffOnList)
                           + sizeof(g_menuNoYesList)
                           + sizeof(g_menuLowHighList)
                           + sizeof(g_menuOffLowMediumHighList)
                           + sizeof(g_menuAbortMission)
                           + sizeof(g_menuAbortMissionItems)
                           + sizeof(g_menuBrightness)
                           + sizeof(g_menuBrightnessItems)
                           + sizeof(g_menuFleeToWindows)
                           + sizeof(g_menuFleeToWindowsItems)
                           + sizeof(g_menuMain)
                           + sizeof(g_menuMainItems)
                           + sizeof(g_menuCombatVariables)
                           + sizeof(g_menuCombatVariablesItems)
                           + sizeof(g_menuAudio)
                           + sizeof(g_menuAudioItems)
                           + sizeof(g_missions)
                           + sizeof(g_debugUnitMode)
                           + sizeof(g_orderLogCount)
                           + sizeof(g_debugExtraShotCheck)
                           + sizeof(g_monoEnabled)
                           + sizeof(g_objectiveTime)
                           + sizeof(g_pack)
                           + sizeof(g_errorLastCode)
                           + sizeof(g_animBoxX)
                           + sizeof(g_animBoxY)
                           + sizeof(g_fogFloor)
                           + sizeof(g_lightAlways)
                           + sizeof(g_pofSlotNext)
                           + sizeof(g_textMultiByte)
                           + sizeof(g_langLibrary)
                           + sizeof(g_logOn)
                           + sizeof(g_logFile)
                           + sizeof(g_radioReplies)
                           + sizeof(g_radioBanks)
                           + sizeof(g_radioSpeakers)
                           + sizeof(g_radioCalls)
                           + sizeof(g_radioOrders)
                           + sizeof(g_radioChatter)
                           + sizeof(g_targetsLocked)
                           + sizeof(g_timerCurrent)
                           + sizeof(g_hudFont)
                           + sizeof(g_screen)
                           + sizeof(g_settings)
                           + sizeof(g_effectCameraOn)
                           + sizeof(g_shotHitter)
                           + sizeof(g_collisionShot)
                           + sizeof(g_shots)
                           + sizeof(g_beams)
                           + sizeof(g_cmdlineP)
                           + sizeof(g_nameLookupOn)
                           + sizeof(g_unitCount)
                           + sizeof(g_slotTableCount)
                           + sizeof(g_simTime)
                           + sizeof(g_realTime)
                           + sizeof(g_frameTime)
                           + sizeof(g_timerMode)
                           + sizeof(g_timerFast)
                           + sizeof(g_timerWaitMs)
                           + sizeof(g_timersReady)
                           + sizeof(g_eventLockUntil)
                           + sizeof(g_animBoneIds)
                           + sizeof(g_animBoneRashOn)
                           + sizeof(g_quatIdentity)
                           + sizeof(g_animNames)
                           + sizeof(g_chunkTags)
                           + sizeof(g_tagPofChunk)
                           + sizeof(g_timerObjects)
                           + sizeof(g_langTextTable)
                           + sizeof(g_animDraw)
                           + sizeof(g_animBackground)
                           + sizeof(g_animFrames)
                           + sizeof(g_animFrameCount)
                           + sizeof(g_animNameBackground)
                           + sizeof(g_animNameFrames)
                           + sizeof(g_cacheTypes)
                           + sizeof(g_timerState)
                           + sizeof(g_displayLocked)
                           + sizeof(g_insetProjection)
                           + sizeof(g_visibleCells)
                           + sizeof(g_cellWalk)
                           + sizeof(g_fovSin)
                           + sizeof(g_fovCos)
                           + sizeof(g_viewBlock)
                           + sizeof(g_viewModeLayouts)
                           + sizeof(g_viewRects)
                           + sizeof(g_animPlayers)
                           + sizeof(g_weaponDefs)
                           + sizeof(g_gridRings)
                           + sizeof(g_spawnPlayer)
                           + sizeof(g_fogColourD)
                           + sizeof(g_detailWord)
                           + sizeof(g_world)
                           + sizeof(g_missionHasV63)
                           + sizeof(g_missionHasV13)
                           + sizeof(g_missionHasGearD)
                           + sizeof(g_missionHasGearSA)
                           + sizeof(g_missionHasGearSN)
                           + sizeof(g_missionHasGearG)
                           + sizeof(g_wtbKey)
                           + sizeof(g_deferredCount)
                           + sizeof(g_deferredMax)
                           + sizeof(g_textTally)
                           + sizeof(g_layerMap)
                           + sizeof(g_modelLayer)
                           + sizeof(g_lookList)
                           + sizeof(g_modelOwner)
                           + sizeof(g_wtbLog)
                           + sizeof(g_netResendTicks)
                           + sizeof(g_netOwnKey)
                           + sizeof(g_netLeavingKey)
                           + sizeof(g_netSetupDone)
                           + sizeof(g_netActive)
                           + sizeof(g_netPlayerCount)
                           + sizeof(g_netHostHeard)
                           + sizeof(g_netSyncCount)
                           + sizeof(g_netRxCount)
                           + sizeof(g_netRxUnknown)
                           + sizeof(g_netSuSent)
                           + sizeof(g_netGoPending)
                           + sizeof(g_netGameGiven)
                           + sizeof(g_netMsgDA)
                           + sizeof(g_netFirstBlockSize)
                           + sizeof(g_netMsgWE)
                           + sizeof(g_netMsgShort)
                           + sizeof(g_netMsgCA)
                           + sizeof(g_netMsgTC)
                           + sizeof(g_netMsgAI)
                           + sizeof(g_netMsgRG)
                           + sizeof(g_netMsgOR)
                           + sizeof(g_netMsgDM)
                           + sizeof(g_netMsgPU)
                           + sizeof(g_netMsgDR)
                           + sizeof(g_netMsgDS)
                           + sizeof(g_netMsgNR)
                           + sizeof(g_netMsgSN)
                           + sizeof(g_netMsgCH)
                           + sizeof(g_netState)
                           + sizeof(g_netRole)
                           + sizeof(g_netSession)
                           + sizeof(g_netHostKey)
                           + sizeof(g_netTallied)
                           + sizeof(g_netNextResendA)
                           + sizeof(g_netNextResendB)
                           + sizeof(g_netSsSent)
                           + sizeof(g_netGame)
                           + sizeof(g_netRecv)
                           + sizeof(g_netMsgCO)
                           + sizeof(g_netLag)
                           + sizeof(g_netSnSize)
                           + sizeof(g_skyTexHandle)
                           + sizeof(g_horizonTexHandle)
                           + sizeof(g_recordFieldRoutine)
                           + sizeof(g_crtExitRoutine)
                           + sizeof(g_crtTokenNext)
                           + sizeof(g_crtErrno)
                           + sizeof(g_crtDosErrno)
                           + sizeof(g_crtUmask)
                           + sizeof(g_crtArgc)
                           + sizeof(g_crtArgv)
                           + sizeof(g_crtEnviron)
                           + sizeof(g_crtProgramName)
                           + sizeof(g_crtExitReturn)
                           + sizeof(g_crtExiting)
                           + sizeof(g_crtExitDone)
                           + sizeof(g_crtFlushCount)
                           + sizeof(g_crtStdBuffers)
                           + sizeof(g_crtLocaleCtype)
                           + sizeof(g_crtCodePage)
                           + sizeof(g_crtTimeText)
                           + sizeof(g_crtMbType)
                           + sizeof(g_crtMbCodePage)
                           + sizeof(g_crtCodePageFromSystem)
                           + sizeof(g_crtBannerHook)
                           + sizeof(g_crtCommitMode)
                           + sizeof(g_crtFileMode)
                           + sizeof(g_crtMbCurMax)
                           + sizeof(g_crtRandSeed)
                           + sizeof(g_crtDaysBeforeMonth)
                           + sizeof(g_crtDaysBeforeMonthLeap)
                           + sizeof(g_crtModuleName)
                           + sizeof(g_crtIob)
                           + sizeof(g_crtErrnoMap)
                           + sizeof(g_crtBadHandle)
                           + sizeof(g_crtEnvAt)
                           + sizeof(g_crtErrorMode)
                           + sizeof(g_crtAppType)
                           + sizeof(g_crtHandleBlocks)
                           + sizeof(g_crtHandleCount)
                           + sizeof(g_crtCommandLine)
                           + sizeof(g_crtStreams)
                           + sizeof(g_crtStreamCount)
                           + sizeof(g_crtCtypeAt)
                           + sizeof(g_crtCtype)
                           + sizeof(g_fxText)
                           + sizeof(g_tallyNone)
                           + sizeof(g_tallyText)
                           + sizeof(g_driverName)
                           + sizeof(g_driverName2)
                           + sizeof(g_netConnectText)
                           + sizeof(g_langDllName)
                           + sizeof(g_langSimFile)
                           + sizeof(g_monoSpaces)
                           + sizeof(g_cpuVendor)
                           + sizeof(g_animPathB)
                           + sizeof(g_animPathA)
                           + sizeof(g_textVersion)
                           + sizeof(g_textClock)
                           + sizeof(g_iniLine)
                           + sizeof(g_iniKey)
                           + sizeof(g_iniValue)
                           + sizeof(g_errorTextB)
                           + sizeof(g_hudLine)
                           + sizeof(g_objectBlockB)
                           + sizeof(g_objectBlockC)
                           + sizeof(g_viewSavedPane)
                           + sizeof(g_worldTitle)
                           + sizeof(g_projDirectory)
                           + sizeof(g_readoutText)
                           + sizeof(g_missionName)
                           + sizeof(g_skyTextureName)
                           + sizeof(g_horizonTextureName)
                           + sizeof(g_textKeyEmpty)
                           + sizeof(g_cdTitle)
                           + sizeof(g_pathBuffer)
                           + sizeof(g_emptyText)
                           + sizeof(g_strHeavygPrj)
                           + sizeof(g_strSDF)
                           + sizeof(g_strSDFC)
                           + sizeof(g_dumpFmt3DI)
                           + sizeof(g_strGDF)
                           + sizeof(g_strVPWPN)
                           + sizeof(g_strVPDWN)
                           + sizeof(g_strVPRER)
                           + sizeof(g_errorText)
                           + sizeof(g_txtMessageLine3)
                           + sizeof(g_txtMessageLine1)
                           + sizeof(g_txtMessageLine2)
                           + sizeof(g_nameFilter)
                           + sizeof(g_typeSdf)
                           + sizeof(g_typeSdfC)
                           + sizeof(g_worldTrackName)
                           + sizeof(g_wtbLogPath)
                           + sizeof(g_monoBackgroundA)
                           + sizeof(g_monoBackgroundB)
                           + sizeof(g_monoBackgroundC)
                           + sizeof(g_textTestAlpha)
                           + sizeof(g_textTestBeta)
                           + sizeof(g_textWorldTrackName)
                           + sizeof(g_typeSdfD)
                           + sizeof(g_linkNodes)
                           + sizeof(g_keyNameList)
                           + sizeof(g_langRecordTable3)
                           + sizeof(g_menuOptCurrentForm)
                           + sizeof(g_menuOptStatus)
                           + sizeof(g_menuOptStatus2)
                           + sizeof(g_menuOptStatus3)
                           + sizeof(g_menuOptStatus4)
                           + sizeof(g_menuOptStatus5)
                           + sizeof(g_menuOptEchelonLeft)
                           + sizeof(g_menuOptEchelonRight)
                           + sizeof(g_menuOptLineAbreast)
                           + sizeof(g_menuOptLineAstern)
                           + sizeof(g_menuOptVForm)
                           + sizeof(g_menuOptWedge)
                           + sizeof(g_menuOptFlankMyTarget)
                           + sizeof(g_menuOptScoutMyTarget)
                           + sizeof(g_menuOptGetToCover)
                           + sizeof(g_menuOptAttackMyTarget)
                           + sizeof(g_menuOptEngageAtWill2)
                           + sizeof(g_menuOptReturnToFormation)
                           + sizeof(g_menuOptDefendMyTarget)
                           + sizeof(g_menuOptFlankMyTarget2)
                           + sizeof(g_menuOptMessageLine1)
                           + sizeof(g_menuOptMessageLine2)
                           + sizeof(g_menuOptMessageLine3)
                           + sizeof(g_menuEmptyList)
                           + sizeof(g_menuOptLightAmplification)
                           + sizeof(g_menuOptImageEnhancement)
                           + sizeof(g_menuOptHud)
                           + sizeof(g_menuOptAutoEject)
                           + sizeof(g_menuOptConfirm)
                           + sizeof(g_menuOptBrightness)
                           + sizeof(g_menuOptParticles)
                           + sizeof(g_menuOptMultipleLights)
                           + sizeof(g_menuOptShadows)
                           + sizeof(g_menuOptJoystickAutoCenter)
                           + sizeof(g_menuOptSoundEffects)
                           + sizeof(g_menuOptVoice)
                           + sizeof(g_menuOptMusic)
                           + sizeof(g_menuOpt3dSound)
                           + sizeof(g_tableSource)
                           + sizeof(g_folderTable)
                           + sizeof(g_viewRectBase)
                           + sizeof(g_layoutPoints)
                           + sizeof(g_objectKindTargetTarget)
                           + sizeof(g_kindPairsTarget)
                           + sizeof(g_fontPanelState)
                           + sizeof(g_fontPanelOut)
                           + sizeof(g_initBlocks)
                           + sizeof(g_linkHead)
                           + sizeof(g_groupNames)
                           + sizeof(g_groupRows)
                           + sizeof(g_folderEntries)
                           + sizeof(g_soundQueue)
                           + sizeof(g_planeRecords)
                           + sizeof(g_nameEntriesB)
                           + sizeof(g_crtStdinBuffer)
                           + sizeof(g_panelSlots)
                           + sizeof(g_slotPickObject)
                           + sizeof(g_tarBlock)
                           + sizeof(g_treeRecords)
                           + sizeof(g_soundSlots)
                           + sizeof(g_keyedValues)
                           + sizeof(g_kindRecords)
                           + sizeof(g_soundRequests)
                           + sizeof(g_slotTable)
                           + sizeof(g_timerObjectsTarget)
                           + sizeof(g_timerObjectsTargetC)
                           + sizeof(g_timerObjectsTargetB)
                           + sizeof(g_timerObjectsTargetD)
                           + sizeof(g_viewLabelNames)
                           + sizeof(g_menuSlider)
                           + sizeof(g_menuSliderSlldebar)
                           + sizeof(g_menuSliderSlidebar)
                           + sizeof(g_menuSliderSlldeknb)
                           + sizeof(g_menuSliderSlideknb)
                           + sizeof(g_keyNameTexts)
                           + sizeof(g_keyNameNone)
                           + sizeof(g_viewRectBaseTargetC)
                           + sizeof(g_viewRectBaseTargetB)
                           + sizeof(g_viewRectBaseTarget)
                           + sizeof(g_viewPanelOut)
                           + sizeof(g_timerObjectsTargetDTargetB)
                           + sizeof(g_viewPanelState)
                           + sizeof(g_timerObjectsTargetBTarget)
                           + sizeof(g_timerObjectsTargetCTargetB)
                           + sizeof(g_panelMenuStacks)
                           + sizeof(g_panelRects)
                           + sizeof(g_panelSlotData2)
                           + sizeof(g_panelSlotData)
                           + sizeof(g_strESCAPSCR)
                           + sizeof(g_strX)
                           + sizeof(g_strBASE6X76)
                           + sizeof(g_timerObjectsTargetTarget)
                           + sizeof(g_timerObjectsTargetCTarget)
                           + sizeof(g_timerObjectsTargetBTargetB)
                           + sizeof(g_timerObjectsTargetDTarget)
                           + sizeof(g_fileExtensions)
                           + sizeof(g_cheatCodes)
                           + sizeof(g_fileExtWAV)
                           + sizeof(g_fileExtXEL)
                           + sizeof(g_fileExtXYC)
                           + sizeof(g_fileExtSHP)
                           + sizeof(g_fileExtFONT)
                           + sizeof(g_fileExtMENU)
                           + sizeof(g_fileExtDISP)
                           + sizeof(g_fileExtXMID)
                           + sizeof(g_fileExtCOL)
                           + sizeof(g_fileExtTABL)
                           + sizeof(g_fileExtWTB)
                           + sizeof(g_fileExtTEXT)
                           + sizeof(g_fileExt3DI)
                           + sizeof(g_fileExtMGI)
                           + sizeof(g_fileExtHDI)
                           + sizeof(g_fileExtCPIT)
                           + sizeof(g_fileExtVPT)
                           + sizeof(g_fileExtMPIT)
                           + sizeof(g_fileExtBWD)
                           + sizeof(g_fileExtVER)
                           + sizeof(g_fileExtAIT)
                           + sizeof(g_fileExtMEK)
                           + sizeof(g_fileExtTBL)
                           + sizeof(g_fileExtMUS)
                           + sizeof(g_fileExtGIF)
                           + sizeof(g_fileExtNTXT)
                           + sizeof(g_fileExtPCX)
                           + sizeof(g_fileExtSfl)
                           + sizeof(g_fileExtXel)
                           + sizeof(g_fileExtXyc)
                           + sizeof(g_fileExtShp)
                           + sizeof(g_fileExtFnt)
                           + sizeof(g_fileExtDll)
                           + sizeof(g_fileExtDllB)
                           + sizeof(g_fileExtXmi)
                           + sizeof(g_fileExtCol)
                           + sizeof(g_fileExtTbl)
                           + sizeof(g_fileExtWtb)
                           + sizeof(g_fileExtXxt)
                           + sizeof(g_fileExt3di)
                           + sizeof(g_fileExtMgi)
                           + sizeof(g_fileExtHdi)
                           + sizeof(g_fileExtCpi)
                           + sizeof(g_fileExtVpi)
                           + sizeof(g_fileExtPit)
                           + sizeof(g_fileExtBwd)
                           + sizeof(g_fileExtAit)
                           + sizeof(g_fileExtMek)
                           + sizeof(g_fileExtLum)
                           + sizeof(g_fileExtMus)
                           + sizeof(g_fileExtGif)
                           + sizeof(g_fileExtTxt)
                           + sizeof(g_fileExtPcx)
                           + sizeof(g_fileExtLut)
                           + sizeof(g_cheatYZoxlDacikfclxkmcyors)
                           + sizeof(g_cheatCdFdoxhcfcSED)
                           + sizeof(g_cheatCdFdoxhcfcSELL)
                           + sizeof(g_cheatCyoodlcxokdncyoodxkcdoooo)
                           + sizeof(g_cheatDfcgcOnKggeED)
                           + sizeof(g_cheatDfcgcOnKggeELL)
                           + sizeof(g_cheatEoebbbfffooofffoooo)
                           + sizeof(g_cheatBokXkiacdmED)
                           + sizeof(g_cheatBokXkiacdmELL)
                           + sizeof(g_cheatO)
                           + sizeof(g_cheatOIegcdmKIbkKmkcd)
                           + sizeof(g_cheatC)
                           + sizeof(g_cheatCd)
                           + sizeof(g_cheatGzOY)
                           + sizeof(g_cheatXo)
                           + sizeof(g_cheatFcaoBoiegyKxhkhs)
                           + sizeof(g_cheatEd)
                           + sizeof(g_cheatCgoIegzxoyycedAosOdkhfon)
                           + sizeof(g_cheatCgoIegzxoyycedAosNcykhfon)
                           + sizeof(g_cheatH)
                           + sizeof(g_cheatHeDncdmYzboxoy)
                           + sizeof(g_cheatIx)
                           + sizeof(g_cheatCdlcdcOGzOYED)
                           + sizeof(g_cheatCdlcdcOGzOYELL)
                           + sizeof(g_cheatHobefngsmfexsfexs)
                           + sizeof(g_cheatLxooOsoGenoEd)
                           + sizeof(g_cheatKZlch)
                           + sizeof(g_cheatCgoOrzkdycedOdkhfon)
                           + sizeof(g_cheatCgoOrzkdycedNcykhfon)
                           + sizeof(g_cheatLf)
                           + sizeof(g_cheatKEMxeZcdmOdkhfon)
                           + sizeof(g_cheatKEMxeZcdmNcykhfon)
                           + sizeof(g_cheatK)
                           + sizeof(g_cheatFokncdmXoiCifoOdkhfon)
                           + sizeof(g_cheatFokncdmXoiCifoNcykhfon)
                           + sizeof(g_cheatLxlxkKgokgokgokgoo)
                          ];
static int g_dataStartSet;

void Data_ResetAll(void)
{
    uint32_t i, at = 0;

    if (!g_dataStartSet) {
        for (i = 0; i < sizeof(kStart) / sizeof(kStart[0]); i++) {
            memcpy(g_dataStart + at, kStart[i].at, kStart[i].size);
            at += kStart[i].size;
        }
        g_dataStartSet = 1;
        return;
    }
    for (i = 0; i < sizeof(kStart) / sizeof(kStart[0]); i++) {
        memcpy(kStart[i].at, g_dataStart + at, kStart[i].size);
        at += kStart[i].size;
    }
    for (i = 0; i < sizeof(kZero) / sizeof(kZero[0]); i++)
        memset(kZero[i].at, 0, kZero[i].size);
}
