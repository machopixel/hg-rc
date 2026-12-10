/*
 * The routines game objects name in their method words. The original kept the routine's address in the object; the
 * word now holds the routine's number below (a range of its own from 0x7f8d5a00; nothing depends on the range) and
 * the method's dispatcher calls that routine by name in a switch (no table of
 * function pointers). An RT_ name follows its routine's C name.
 */
#ifndef HG_SIM_ROUTINES_H
#define HG_SIM_ROUTINES_H

enum {
    RT_NONE = 0,
    RT_FIRST = 0x7f8d5a00,
    /* the HUD objects' base methods (HudObj_Init sets them) */
    RT_HudObj_Init = 0x7f8d5a01,
    RT_HudObj_Method108Default = 0x7f8d5a02,
    RT_HudObj_SetWord8 = 0x7f8d5a03,
    RT_HudObj_SetWordC = 0x7f8d5a04,
    RT_HudObj_SetName = 0x7f8d5a05,
    RT_HudObj_SetRect = 0x7f8d5a06,
    RT_HudObj_SetWord30 = 0x7f8d5a07,
    RT_HudObj_SetSelection = 0x7f8d5a08,
    RT_HudObj_SetWordF4 = 0x7f8d5a09,
    RT_HudObj_SetBounds = 0x7f8d5a0a,
    RT_HudObj_SetWord6 = 0x7f8d5a0b,
    RT_HudObj_Show = 0x7f8d5a0c,
    RT_HudObj_Hide = 0x7f8d5a0d,
    /* the HUD panels' own (+0x138..+0x144) */
    RT_Hud_DrawPaneRect = 0x7f8d5a10,
    RT_Hud_DrawRange = 0x7f8d5a11,
    RT_Hud_DrawWeaponSlot = 0x7f8d5a12,
    RT_Hud_DrawViewPane = 0x7f8d5a13,
    RT_Hud_DrawTargetView = 0x7f8d5a14,
    RT_Hud_DrawTargetPane = 0x7f8d5a15,
    RT_Hud_DrawObjectivesScreen = 0x7f8d5a16,
    RT_Hud_DrawSidePanel = 0x7f8d5a17,
    RT_Hud_DrawMessageBlock = 0x7f8d5a18,
    RT_Hud_DrawStatusText = 0x7f8d5a19,
    RT_Hud_DrawAlarm = 0x7f8d5a1a,
    RT_Hud_DrawScore = 0x7f8d5a1b,
    RT_Hud_DrawWeaponPanel = 0x7f8d5a1c,
    RT_Hud_DrawPanelFrame = 0x7f8d5a1d,
    RT_Hud_DrawRangeAlt = 0x7f8d5a1e,
    RT_HudObj_ReplayIf = 0x7f8d5a1f,
    RT_HudObj_Replay = 0x7f8d5a20,
    /* the in-game menus' routines (data/menus.c) and the C runtime's exit routine */
    RT_HudObj_FillAll = 0x7f8d5a40,
    RT_Menu_FillSlotEntry = 0x7f8d5a41,
    RT_Menu_SlotState = 0x7f8d5a42,
    RT_Group_OwnProfile = 0x7f8d5a43,
    RT_Menu_SetProfile = 0x7f8d5a44,
    RT_Unit_SlotOrder = 0x7f8d5a45,
    RT_Model_CopyTag = 0x7f8d5a46,
    RT_Menu_SetRecordRoutine = 0x7f8d5a47,
    RT_HudObj_FillFirst = 0x7f8d5a48,
    RT_HudObj_FillSecond = 0x7f8d5a49,
    RT_HudObj_FillThird = 0x7f8d5a4a,
    RT_Menu_SetState2D = 0x7f8d5a4b,
    RT_Debug_SlotAttack = 0x7f8d5a4c,
    RT_Menu_SetMode2 = 0x7f8d5a4d,
    RT_Menu_SetState22 = 0x7f8d5a4e,
    RT_Debug_SlotState1 = 0x7f8d5a4f,
    RT_Menu_SetMode3 = 0x7f8d5a50,
    RT_Menu_SetState47 = 0x7f8d5a51,
    RT_Debug_SlotState5 = 0x7f8d5a52,
    RT_Menu_SetMode6 = 0x7f8d5a53,
    RT_Mission_ClearRow = 0x7f8d5a54,
    RT_Mission_ClearObjective = 0x7f8d5a55,
    RT_Mission_ClearRowB = 0x7f8d5a56,
    RT_Menu_UnitStateText = 0x7f8d5a57,
    RT_Menu_CycleItem = 0x7f8d5a58,
    RT_Proc_ExitQuick = 0x7f8d5a59,
    /* the cache's time routine (g_fileCache.timeRoutine) */
    RT_Clock_TicksMs = 0x7f8d5a5a,
    RT_Win_TimeGetTime = 0x7f8d5a5b,
    /* the pause / main menu's routines (data/menus9.c) */
    RT_Audio_GetOption = 0x7f8d5a60,
    RT_Audio_SetOptionLive = 0x7f8d5a61,
    RT_Audio_SetOption = 0x7f8d5a62,
    RT_Audio_ApplySavedOption = 0x7f8d5a63,
    RT_Audio_VolumeScaled = 0x7f8d5a64,
    RT_Audio_SetBrightness = 0x7f8d5a65,
    RT_Audio_SetVolume = 0x7f8d5a66,
    RT_Audio_ApplyVolume = 0x7f8d5a67,
    RT_Menu_OnKey = 0x7f8d5a68,
    RT_Menu_KeyMatches = 0x7f8d5a69,
    RT_Menu_DrawItem = 0x7f8d5a6a,
    RT_Menu_ChoiceItem = 0x7f8d5a6b,
    RT_Settings_ApplyAll = 0x7f8d5a6c,
    RT_Settings_GetWord64 = 0x7f8d5a6d,
    RT_Settings_SetWord64 = 0x7f8d5a6e,
    RT_Settings_GetParticles = 0x7f8d5a6f,
    RT_Settings_SetParticles = 0x7f8d5a70,
    RT_Settings_GetLights = 0x7f8d5a71,
    RT_Settings_SetLights = 0x7f8d5a72,
    RT_Settings_GetShadows = 0x7f8d5a73,
    RT_Settings_SetShadows = 0x7f8d5a74,
    RT_Settings_GetSound3d = 0x7f8d5a75,
    /* the gear kinds' init routines and gear methods (data/gearkinds.c) */
    RT_Gear_AllocControl = 0x7f8d5a80,
    RT_Gear_Reset = 0x7f8d5a81,
    RT_Unit_MoveFrame = 0x7f8d5a82,
    RT_Gear_FrameUpdate = 0x7f8d5a83,
    RT_Gear_StateTick = 0x7f8d5a84,
    RT_Cockpit_UpdateIf = 0x7f8d5a85,
    RT_Gear_Destroyed = 0x7f8d5a86,
    RT_Gear_AllocControlHeaders = 0x7f8d5a87,
    RT_Control_Clear = 0x7f8d5a88,
    RT_Control_Reset = 0x7f8d5a89,
    RT_Control_Step = 0x7f8d5a8a,
    RT_Control_MethodNone = 0x7f8d5a8b,
    RT_Gear_AllocRecord = 0x7f8d5a8c,
    RT_Gear_ResetState = 0x7f8d5a8d,
    RT_Gear_TickTimers = 0x7f8d5a8e,
    RT_Gear_TickAi = 0x7f8d5a8f,
    RT_Gear_MethodNone = 0x7f8d5a90,
    /* the systems menu's routines (data/menus10.c) */
    RT_Options_Get = 0x7f8d5a91,
    RT_Options_Set = 0x7f8d5a92,
    /* the action routines (data/actions.c) */
    RT_Word_Combine = 0x7f8d5aa0,
    RT_Word_ClearLow = 0x7f8d5aa1,
    RT_Unit_PickNearestByRange = 0x7f8d5aa2,
    RT_Unit_PickNearestTarget = 0x7f8d5aa3,
    RT_Unit_PickFarthestTarget = 0x7f8d5aa4,
    RT_Unit_PickGroupTarget = 0x7f8d5aa5,
    RT_Group_TryKey = 0x7f8d5aa6,
    RT_Ai_StopUnit = 0x7f8d5aa7,
    RT_Ai_SteerTo = 0x7f8d5aa8,
    RT_Ai_StopAndAct = 0x7f8d5aa9,
    RT_Action_EntryAlwaysTrue = 0x7f8d5aaa,
    RT_Unit_ClearOrders = 0x7f8d5aab,
    RT_Unit_PushOrder = 0x7f8d5aac,
    RT_Unit_PopAction = 0x7f8d5aad,
    RT_Group_LeaderPendingOrder = 0x7f8d5aae,
    /* the weapon kinds' firing routines (data/weapons.c, WeaponDef +4) */
    RT_Weapon_LaunchMissile = 0x7f8d5ab0,
    RT_Weapon_FireShot = 0x7f8d5ab1,
    /* the "done" routine of a shrinking object (the keyed values' +0x10, Fade_Start's argument) */
    RT_Slot_DeleteObjects = 0x7f8d5ab2,
    RT_Node_DeleteTree = 0x7f8d5ab3,
    /* the world file's timed tasks (TSK kinds 0, 1, 2, 4, 5; a timer node's +0) */
    RT_Anim_ParseMotionRecord = 0x7f8d5ab4,
    RT_Anim_ParseNumberRecord = 0x7f8d5ab5,
    RT_Anim_ParseTurnRecord = 0x7f8d5ab6,
    RT_Anim_ParseNameRecord = 0x7f8d5ab7,
    RT_Task_FollowPath = 0x7f8d5ab8,
    /* the effect records' update routines (W32_REC_UPDATE) */
    RT_Railgun_Update = 0x7f8d5ac0,
    RT_Accelerator_Update = 0x7f8d5ac1,
    RT_Laser_Update = 0x7f8d5ac2,
    RT_Shockwave_Update = 0x7f8d5ac3,
    RT_Sparks_Update = 0x7f8d5ac4,
    RT_SkateDust_Update = 0x7f8d5ac5,
    RT_Smoke_Update = 0x7f8d5ac6,
    RT_GrenadeBlast_Update = 0x7f8d5ac7,
    RT_MissileBlast_Update = 0x7f8d5ac8,
    RT_Tracer_Update = 0x7f8d5ac9,
    RT_BounceDust_Update = 0x7f8d5aca,
    RT_FootDust_Update = 0x7f8d5acb,
    RT_Fx_StepTrailEnd = 0x7f8d5acc,
    RT_Fx_StepFollow = 0x7f8d5ace,
    RT_Fx_StepFollowWall = 0x7f8d5acf,
    RT_Fx_StepDrift = 0x7f8d5ad0,
    RT_Fx_StepRise = 0x7f8d5ad1,
    RT_Fx_StepRise2 = 0x7f8d5ad2,
    RT_Fx_StepRise3 = 0x7f8d5ad3,
    RT_Fx_StepDriftColour = 0x7f8d5ad4,
    RT_Fx_StepDriftLong = 0x7f8d5ad5,
    RT_Fx_StepDriftJitter = 0x7f8d5ad6,
    RT_Fx_StepDriftAttached = 0x7f8d5ad7,
    RT_Fx_StepRise22 = 0x7f8d5ad8,
    RT_Fx_StepMove45 = 0x7f8d5ada,
    RT_Fx_MoveOrDropA = 0x7f8d5adb,
    RT_Fx_MoveOrDropB = 0x7f8d5adc,
    /* the effect records' draw routines (W32_REC_DRAW) */
    RT_Railgun_Draw = 0x7f8d5ae0,
    RT_Beam_Draw = 0x7f8d5ae1,
    RT_Beam_DrawB = 0x7f8d5ae2,
    RT_Shockwave_Draw = 0x7f8d5ae3,
    RT_Sparks_Draw = 0x7f8d5ae4,
    RT_SkateDust_Draw = 0x7f8d5ae5,
    RT_Smoke_Draw = 0x7f8d5ae6,
    RT_GrenadeBlast_Draw = 0x7f8d5ae7,
    RT_MissileBlast_Draw = 0x7f8d5ae8,
    RT_Tracer_Draw = 0x7f8d5ae9,
    RT_BounceDust_Draw = 0x7f8d5aea,
    RT_FootDust_Draw = 0x7f8d5aeb,
    RT_Fx_IsSet = 0x7f8d5aec,
    RT_Fx_DrawBeam = 0x7f8d5aee,
    RT_Fx_DrawBeamB = 0x7f8d5aef,
    RT_Fx_DrawQuads = 0x7f8d5af0,
    RT_Fx_DrawFountain = 0x7f8d5af1,
    RT_Fx_DrawQuadsColour = 0x7f8d5af2,
    RT_Fx_DrawBurst = 0x7f8d5af3,
    RT_Fx_DrawParticleQuads = 0x7f8d5af4,
    RT_Render_DrawMarkerQuad = 0x7f8d5af6,
    RT_Fx_DrawPixels = 0x7f8d5af8,
    RT_Fx_DrawLine = 0x7f8d5af9,
    RT_Fx_DrawPoint = 0x7f8d5afa
    /* 0x7f8d5b00 / 0x7f8d5b01 are not used */
};

/*
 * A routine number has the type of its family. A family's number is a one-field struct, so the compiler refuses to
 * call it, to pass it to another family's dispatcher or to use it as an integer; the only thing to do with one is to
 * store it or to hand it to its own dispatcher, which calls the routine by name. Fam_Of(word) takes a number from a
 * record word (records still read by offset); Fam_None is the empty number. The struct is passed and laid out as the
 * 32-bit word it replaces.
 */
#define RT_FAMILY(Fam)                                                                                              \
    typedef struct Fam { unsigned int id; } Fam;                                                                    \
    static __inline Fam Fam##_Of(unsigned int id) { Fam r; r.id = id; return r; }                                    \
    static __inline Fam Fam##_None(void) { Fam r; r.id = RT_NONE; return r; }

RT_FAMILY(MenuCheckRt)      /* a menu's check routine (Menu +0x14): Menu_Check (menucalls.c) */
RT_FAMILY(GearInitRt)       /* a gear kind's set-up routine: Gear_Init (gearcalls.c) */
RT_FAMILY(GearMethodRt)     /* a gear object's methods (+0x30..+0x44): Gear_Method (gearcalls.c) */
RT_FAMILY(ActionStateRt)    /* the action routines (data/actions.c): Action_State / Action_Kind / Action_Entry */
RT_FAMILY(ActionKindRt)
RT_FAMILY(ActionEntryRt)
RT_FAMILY(WeaponFireRt)     /* a weapon kind's firing routine (WeaponDef +4): Weapon_Fire (weapon/weapon_handle.c) */
RT_FAMILY(ObjectDoneRt)     /* a shrinking object's "done" routine: Object_Done (world/obj_grid.c) */
RT_FAMILY(WorldTaskRt)      /* a timer node's task routine (node +0): World_Task (core/timer_remove.c) */
RT_FAMILY(FxUpdateRt)       /* an effect record's update and draw routines: Fx_Update / Fx_Draw (fx/fx_family.c) */
RT_FAMILY(FxDrawRt)
RT_FAMILY(WeaponTickRt)     /* a weapon kind's per-frame routine (WeaponDef +0): Weapon_Tick (weapon/weapon_handle.c) */

#endif
