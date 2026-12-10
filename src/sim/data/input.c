/* The input set-up's texts: device and channel names, map file names, suffixes, formats and errors. */
#include "input.h"

const double g_menuRowStep = 1.5;

typedef char PlayerControlsSize[sizeof(PlayerControls) == 0xb0 ? 1 : -1];

#if UINTPTR_MAX == 0xffffffffu
typedef char InputDevicesSize[sizeof(InputDevices) == 0x4d0 ? 1 : -1];
#endif

#if UINTPTR_MAX == 0xffffffffu
typedef char InputAnalogSize[sizeof(InputAnalog) == 0x80 ? 1 : -1];
typedef char InputSinkSize[sizeof(InputSink) == 0x32 ? 1 : -1];
typedef char InputDiscreteSize[sizeof(InputDiscrete) == 0x6e ? 1 : -1];   /* INPUT_DRIVER_KEYBOARD */
#endif
uint32_t g_inputDriverMouse = 2;      /* INPUT_DRIVER_MOUSE */
uint32_t g_inputDriverJoystick = 3;   /* INPUT_DRIVER_JOYSTICK */
const InputBinding g_inputBindings[INPUT_BINDINGS] = {
    { "torso_tilt", &g_playerControls.torsoTilt, 0, 0, -60, 60, 4, 0 },
    { "torso_tilt_plus", &g_playerControls.torsoTiltPlus, 1, 0, 0, 0, 0, 0 },
    { "torso_tilt_minus", &g_playerControls.torsoTiltMinus, 1, 0, 0, 0, 0, 0 },
    { "torso_tilt_reset", &g_playerControls.torsoTiltReset, 1, 0, 0, 0, 0, 0 },
    { "torso_pan", &g_playerControls.torsoPan, 0, 0, -90, 90, 3, 0 },
    { "torso_pan_plus", &g_playerControls.torsoPanPlus, 1, 0, 0, 0, 0, 0 },
    { "torso_pan_minus", &g_playerControls.torsoPanMinus, 1, 0, 0, 0, 0, 0 },
    { "torso_pan_set", &g_playerControls.torsoPanSet, 1, 0, 0, 0, 0, 0 },
    { "torso_pan_reset", &g_playerControls.torsoPanReset, 1, 0, 0, 0, 0, 0 },
    { "feet_to_torso", &g_playerControls.feetToTorso, 2, 0, 0, 0, 0, 0 },
    { "throttle", &g_playerControls.throttle, 0, 0, -120, 1082, 6, 16 },
    { "legs_pan_delta", &g_playerControls.legsPanDelta, 0, 0, -1024, 1024, 7, 0 },
    { "jumpjet_enabled", &g_playerControls.jumpjetEnabled, 2, 0, 0, 0, 0, 0 },
    { "jumpjet_fire_left", &g_playerControls.jumpjetFireLeft, 2, 0, 0, 0, 0, 0 },
    { "jumpjet_fire_right", &g_playerControls.jumpjetFireRight, 2, 0, 0, 0, 0, 0 },
    { "jumpjet_fire_forward", &g_playerControls.jumpjetFireForward, 2, 0, 0, 0, 0, 0 },
    { "jumpjet_fire_backward", &g_playerControls.jumpjetFireBackward, 2, 0, 0, 0, 0, 0 },
    { "walk", &g_playerControls.walk, 0, 0, -1024, 1024, 4, 0 },
    { "run", &g_playerControls.run, 0, 0, -1024, 1024, 4, 0 },
    { "walk_forward", &g_playerControls.walkForward, 1, 0, 0, 0, 0, 0 },
    { "walk_backward", &g_playerControls.walkBackward, 1, 0, 0, 0, 0, 0 },
    { "run_forward", &g_playerControls.runForward, 1, 0, 0, 0, 0, 0 },
    { "run_backward", &g_playerControls.runBackward, 1, 0, 0, 0, 0, 0 },
    { "crouch", &g_playerControls.crouch, 1, 0, 0, 0, 0, 0 },
    { "standup", &g_playerControls.standup, 1, 0, 0, 0, 0, 0 },
    { "skate", &g_playerControls.skate, 2, 0, 0, 0, 0, 0 },
    { "straffe_left", &g_playerControls.straffeLeft, 1, 0, 0, 0, 0, 0 },
    { "straffe_right", &g_playerControls.straffeRight, 1, 0, 0, 0, 0, 0 },
    { "reverse_direction", &g_playerControls.reverseDirection, 2, 0, 0, 0, 0, 0 },
    { "pickup_drop_wpn", &g_playerControls.pickupDropWpn, 1, 0, 0, 0, 0, 0 },
    { "throttle_plus", &g_playerControls.throttlePlus, 1, 0, 0, 0, 0, 0 },
    { "throttle_minus", &g_playerControls.throttleMinus, 1, 0, 0, 0, 0, 0 },
    { "throttle_set", &g_playerControls.throttleSet, 1, 0, 0, 0, 0, 0 },
    { "weapon_fire", &g_playerControls.weaponFire, 1, 0, 0, 0, 0, 0 },
    { "weapon_cycle", &g_playerControls.weaponCycle, 2, 0, 0, 0, 0, 0 },
    { "weapon_fire_group", &g_playerControls.weaponFireGroup, 1, 0, 0, 0, 0, 0 },
    { "weapon_fire_group_1", &g_playerControls.weaponFireGroup1, 1, 0, 0, 0, 0, 0 },
    { "weapon_fire_group_2", &g_playerControls.weaponFireGroup2, 1, 0, 0, 0, 0, 0 },
    { "weapon_fire_group_3", &g_playerControls.weaponFireGroup3, 1, 0, 0, 0, 0, 0 },
    { "weapon_cycle_group", &g_playerControls.weaponCycleGroup, 2, 0, 0, 0, 0, 0 },
    { "toggle_group_fire", &g_playerControls.toggleGroupFire, 2, 0, 0, 0, 0, 0 },
    { "legs_pan_minus", &g_playerControls.legsPanMinus, 1, 0, 0, 0, 0, 0 },
    { "legs_pan_plus", &g_playerControls.legsPanPlus, 1, 0, 0, 0, 0, 0 },
    { "advance_nav", &g_playerControls.advanceNav, 2, 0, 0, 0, 0, 0 },
    { "previous_nav", &g_playerControls.previousNav, 2, 0, 0, 0, 0, 0 },
    { "reset_nav", &g_playerControls.resetNav, 2, 0, 0, 0, 0, 0 },
    { "advance_target", &g_playerControls.advanceTarget, 2, 0, 0, 0, 0, 0 },
    { "previous_target", &g_playerControls.previousTarget, 2, 0, 0, 0, 0, 0 },
    { "reset_target", &g_playerControls.resetTarget, 2, 0, 0, 0, 0, 0 },
    { "target_reticle", &g_playerControls.targetReticle, 2, 0, 0, 0, 0, 0 },
    { "target_friendly", &g_playerControls.targetFriendly, 2, 0, 0, 0, 0, 0 },
    { "previous_friendly", &g_playerControls.previousFriendly, 2, 0, 0, 0, 0, 0 },
    { "target_enemy", &g_playerControls.targetEnemy, 2, 0, 0, 0, 0, 0 },
    { "previous_enemy", &g_playerControls.previousEnemy, 2, 0, 0, 0, 0, 0 },
    { "nearest_enemy", &g_playerControls.nearestEnemy, 2, 0, 0, 0, 0, 0 },
    { "target_last_shot", &g_playerControls.targetLastShot, 2, 0, 0, 0, 0, 0 },
    { "inspect_target", &g_playerControls.inspectTarget, 2, 0, 0, 0, 0, 0 },
    { "advance_gamepiece", &g_playerControls.advanceGamepiece, 2, 0, 0, 0, 0, 0 },
    { "previous_gamepiece", &g_playerControls.previousGamepiece, 2, 0, 0, 0, 0, 0 },
    { "reset_gamepiece", &g_playerControls.resetGamepiece, 2, 0, 0, 0, 0, 0 },
    { "advance_gamething", &g_playerControls.advanceGamething, 2, 0, 0, 0, 0, 0 },
    { "previous_gamething", &g_playerControls.previousGamething, 2, 0, 0, 0, 0, 0 },
    { "reset_gamething", &g_playerControls.resetGamething, 2, 0, 0, 0, 0, 0 },
    { "self_destruct", &g_playerControls.selfDestruct, 2, 0, 0, 0, 0, 0 },
    { "autopilot", &g_playerControls.autopilot, 2, 0, 0, 0, 0, 0 },
    { "add_weapon_to_group_1", &g_playerControls.addWeaponToGroup1, 2, 0, 0, 0, 0, 0 },
    { "add_weapon_to_group_2", &g_playerControls.addWeaponToGroup2, 2, 0, 0, 0, 0, 0 },
    { "add_weapon_to_group_3", &g_playerControls.addWeaponToGroup3, 2, 0, 0, 0, 0, 0 },
    { "add_weapon_to_group_4", &g_playerControls.addWeaponToGroup4, 2, 0, 0, 0, 0, 0 },
    { "add_weapon_to_group_5", &g_playerControls.addWeaponToGroup5, 2, 0, 0, 0, 0, 0 },
    { "pilot_tilt", &g_playerControls.pilotTilt, 0, 0, -60, 60, 5, 0 },
    { "pilot_tilt_plus", &g_playerControls.pilotTiltPlus, 1, 0, 0, 0, 0, 0 },
    { "pilot_tilt_minus", &g_playerControls.pilotTiltMinus, 1, 0, 0, 0, 0, 0 },
    { "pilot_tilt_reset", &g_playerControls.pilotTiltReset, 1, 0, 0, 0, 0, 0 },
    { "pilot_pan", &g_playerControls.pilotPan, 0, 0, -70, 70, 5, 0 },
    { "pilot_pan_plus", &g_playerControls.pilotPanPlus, 1, 0, 0, 0, 0, 0 },
    { "pilot_pan_minus", &g_playerControls.pilotPanMinus, 1, 0, 0, 0, 0, 0 },
    { "pilot_pan_reset", &g_playerControls.pilotPanReset, 1, 0, 0, 0, 0, 0 },
    { "glance_left", &g_playerControls.glanceLeft, 1, 0, 0, 0, 0, 0 },
    { "glance_right", &g_playerControls.glanceRight, 1, 0, 0, 0, 0, 0 },
    { "glance_up", &g_playerControls.glanceUp, 1, 0, 0, 0, 0, 0 },
    { "glance_down", &g_playerControls.glanceDown, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_tilt", &g_playerControls.eyepointTilt, 0, 0, -16, 16, 4, 0 },
    { "eyepoint_tilt_plus", &g_playerControls.eyepointTiltPlus, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_tilt_minus", &g_playerControls.eyepointTiltMinus, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_tilt_reset", &g_playerControls.eyepointTiltReset, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_pan_delta", &g_playerControls.eyepointPanDelta, 0, 0, -72, 72, 4, 0 },
    { "eyepoint_pan_plus", &g_playerControls.eyepointPanPlus, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_pan_minus", &g_playerControls.eyepointPanMinus, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_pan_reset", &g_playerControls.eyepointPanReset, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_slide_delta", &g_playerControls.eyepointSlideDelta, 0, 0, -3600, 3600, 6, 0 },
    { "eyepoint_slide_plus", &g_playerControls.eyepointSlidePlus, 1, 0, 0, 0, 0, 0 },
    { "eyepoint_slide_minus", &g_playerControls.eyepointSlideMinus, 1, 0, 0, 0, 0, 0 },
    { "track_distance_delta", &g_playerControls.trackDistanceDelta, 0, 0, -3600, 3600, 6, 0 },
    { "track_distance_plus", &g_playerControls.trackDistancePlus, 1, 0, 0, 0, 0, 0 },
    { "track_distance_minus", &g_playerControls.trackDistanceMinus, 1, 0, 0, 0, 0, 0 },
    { "track_height_delta", &g_playerControls.trackHeightDelta, 0, 0, -3600, 3600, 6, 0 },
    { "track_height_plus", &g_playerControls.trackHeightPlus, 1, 0, 0, 0, 0, 0 },
    { "track_height_minus", &g_playerControls.trackHeightMinus, 1, 0, 0, 0, 0, 0 },
    { "zoom_factor", &g_playerControls.zoomFactor, 0, 1, 1, 4, 6, 0 },
    { "zoom_factor_plus", &g_playerControls.zoomFactorPlus, 1, 0, 0, 0, 0, 0 },
    { "zoom_factor_minus", &g_playerControls.zoomFactorMinus, 1, 0, 0, 0, 0, 0 },
    { "zoom_factor_reset", &g_playerControls.zoomFactorReset, 1, 0, 0, 0, 0, 0 },
    { "menu_item", &g_playerControls.menuItem, 0, 0, -1, 1, 4, 0 },
    { "menu_item_reset", &g_playerControls.menuItemReset, 1, 0, 0, 0, 0, 0 },
    { "menu_value", &g_playerControls.menuValue, 0, 0, -1, 1, 4, 0 },
    { "menu_value_reset", &g_playerControls.menuValueReset, 1, 0, 0, 0, 0, 0 },
    { "menu_enter", &g_playerControls.menuEnter, 2, 0, 0, 0, 0, 0 },
    { "menu_abort", &g_playerControls.menuAbort, 2, 0, 0, 0, 0, 0 }
};
InputMaps g_inputMaps = {
    .pollAll = 1,
    .joystick = -1,
    .joystickPan = -1,
    .joystickTilt = -1,
};
KeyRing g_keyRing;
KeyNameSet g_keyNameSet;
uint32_t g_inputDriverKeyboard = 1;
uint16_t g_keyTable[0x100] = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0008, 0x0009, 0x0000, 0x0000,
    0x0000, 0x000d, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01ff, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x001b, 0x0000, 0x0000, 0x0000, 0x0000, 0x0020, 0x00c4, 0x00c5, 0x00c3,
    0x00c2, 0x00c9, 0x00c6, 0x00c8, 0x00c7, 0x0000, 0x0000, 0x0000, 0x0000, 0x00c0, 0x00c1, 0x0000,
    0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067,
    0x0068, 0x0069, 0x006a, 0x006b, 0x006c, 0x006d, 0x006e, 0x006f, 0x0070, 0x0071, 0x0072, 0x0073,
    0x0074, 0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x007a, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x00c0, 0x00c3, 0x00c7, 0x00c5, 0x00c9, 0x0000, 0x00c8, 0x00c2, 0x00c6, 0x00c4, 0x00cb, 0x00cd,
    0x0000, 0x00cc, 0x002e, 0x00ca, 0x00b1, 0x00b2, 0x00b3, 0x00b4, 0x00b5, 0x00b6, 0x00b7, 0x00b8,
    0x00b9, 0x00ba, 0x00bb, 0x00bc, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000
};
PlayerControls g_playerControls = {0};
uint32_t g_inputLineNo = 0;
uint8_t g_gameKeyMap[0x800] = {0};
uint16_t g_keyQueue[0x40] = {0};
