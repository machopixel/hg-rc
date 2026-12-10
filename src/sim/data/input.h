/* The input set-up's texts: device and channel names, map file names, suffixes, formats and errors, named. */
#ifndef HG_SIM_DATA_INPUT_H
#define HG_SIM_DATA_INPUT_H

#include "keynameset.h"

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

/* the menu's analog axis thresholds (was 0x1012b7f0 / 0x1012b7f4), its row spacing (0x1012b7f8) and the view's
   half turn in degrees (0x1012b804) */
extern const double g_menuRowStep;

/* the key table: a key's game code (0 = use its character) (was 0x10143a00) */
extern uint16_t g_keyTable[0x100];

/* One input binding (Input_BindingByName finds one by name): the name, the control it drives, its kind (0 analog,
   1 held, 2 pressed) and the analog range and scaling. */
typedef struct InputBinding {
    const char *name;
    void *target;
    uint32_t kind;
    uint32_t start;
    int32_t low;
    int32_t high;
    uint32_t shift;
    uint32_t flags;
} InputBinding;
#define INPUT_BINDINGS 0x6d
extern const InputBinding g_inputBindings[INPUT_BINDINGS];  /* (was 0x1013f160) */

/* The player's controls: what the bound inputs and the game keys set each frame (the unit record's +0x54 points
   here for the player, at its own +0x2a0 for the others). The field names are the binding names of
   g_inputBindings ("torso_tilt" ...). */
typedef struct PlayerControls {
    float     torsoTilt;             /* +0x00 */
    float     torsoPan;              /* +0x04 */
    float     throttle;              /* +0x08 */
    uint8_t   unused0c[4];
    float     legsPanDelta;          /* +0x10 */
    int16_t   key;                   /* +0x14: the pending key (Input_Poll; 0 = none) */
    uint8_t   torsoTiltPlus;         /* +0x16 */
    uint8_t   torsoTiltMinus;        /* +0x17 */
    uint8_t   torsoTiltReset;        /* +0x18 */
    uint8_t   torsoPanPlus;          /* +0x19 */
    uint8_t   torsoPanMinus;         /* +0x1a */
    uint8_t   torsoPanSet;           /* +0x1b */
    uint8_t   torsoPanReset;         /* +0x1c */
    uint8_t   feetToTorso;           /* +0x1d */
    uint8_t   jumpjetEnabled;        /* +0x1e */
    uint8_t   jumpjetFireLeft;       /* +0x1f */
    uint8_t   jumpjetFireRight;      /* +0x20 */
    uint8_t   jumpjetFireForward;    /* +0x21 */
    uint8_t   jumpjetFireBackward;   /* +0x22 */
    uint8_t   throttlePlus;          /* +0x23 */
    uint8_t   throttleMinus;         /* +0x24 */
    uint8_t   throttleSet;           /* +0x25 */
    uint8_t   weaponFire;            /* +0x26 */
    uint8_t   weaponCycle;           /* +0x27 */
    uint8_t   weaponFireGroup;       /* +0x28 */
    uint8_t   weaponFireGroup1;      /* +0x29 */
    uint8_t   weaponFireGroup2;      /* +0x2a */
    uint8_t   weaponFireGroup3;      /* +0x2b */
    uint8_t   weaponCycleGroup;      /* +0x2c */
    uint8_t   toggleGroupFire;       /* +0x2d */
    uint8_t   fireAllWeapons;        /* +0x2e: FIRE_ALL_WEAPONS */
    uint8_t   legsPanMinus;          /* +0x2f */
    uint8_t   legsPanPlus;           /* +0x30 */
    uint8_t   advanceNav;            /* +0x31 */
    uint8_t   previousNav;           /* +0x32 */
    uint8_t   resetNav;              /* +0x33 */
    uint8_t   advanceTarget;         /* +0x34 */
    uint8_t   previousTarget;        /* +0x35 */
    uint8_t   resetTarget;           /* +0x36 */
    uint8_t   targetReticle;         /* +0x37 */
    uint8_t   targetFriendly;        /* +0x38 */
    uint8_t   previousFriendly;      /* +0x39 */
    uint8_t   targetEnemy;           /* +0x3a */
    uint8_t   previousEnemy;         /* +0x3b */
    uint8_t   nearestEnemy;          /* +0x3c */
    uint8_t   targetLastShot;        /* +0x3d */
    uint8_t   inspectTarget;         /* +0x3e */
    uint8_t   nextObjective;         /* +0x3f: NEXT_OBJECTIVE */
    uint8_t   advanceGamething;      /* +0x40 */
    uint8_t   previousGamething;     /* +0x41 */
    uint8_t   resetGamething;        /* +0x42 */
    uint8_t   advanceGamepiece;      /* +0x43 */
    uint8_t   previousGamepiece;     /* +0x44 */
    uint8_t   resetGamepiece;        /* +0x45 */
    uint8_t   autopilot;             /* +0x46 */
    uint8_t   addWeaponToGroup1;     /* +0x47 */
    uint8_t   addWeaponToGroup2;     /* +0x48 */
    uint8_t   addWeaponToGroup3;     /* +0x49 */
    uint8_t   addWeaponToGroup4;     /* +0x4a */
    uint8_t   addWeaponToGroup5;     /* +0x4b */
    uint8_t   selfDestruct;          /* +0x4c */
    uint8_t   unused4d[1];
    uint8_t   walk;                  /* +0x4e */
    uint8_t   run;                   /* +0x4f */
    uint8_t   walkForward;           /* +0x50 */
    uint8_t   walkBackward;          /* +0x51 */
    uint8_t   runForward;            /* +0x52 */
    uint8_t   runBackward;           /* +0x53 */
    uint8_t   crouch;                /* +0x54 */
    uint8_t   standup;               /* +0x55 */
    uint8_t   skate;                 /* +0x56 */
    uint8_t   straffeLeft;           /* +0x57 */
    uint8_t   straffeRight;          /* +0x58 */
    uint8_t   toggle59;              /* +0x59: game-key command 0x57 toggles it */
    uint8_t   reverseDirection;      /* +0x5a */
    uint8_t   pickupDropWpn;         /* +0x5b */
    uint8_t   unused5c[4];
    float     pilotTilt;             /* +0x60 */
    float     pilotPan;              /* +0x64 */
    float     eyepointTilt;          /* +0x68 */
    float     eyepointPanDelta;      /* +0x6c */
    float     eyepointSlideDelta;    /* +0x70 */
    float     trackDistanceDelta;    /* +0x74 */
    float     trackHeightDelta;      /* +0x78 */
    float     zoomFactor;            /* +0x7c */
    uint8_t   pilotTiltPlus;         /* +0x80 */
    uint8_t   pilotTiltMinus;        /* +0x81 */
    uint8_t   pilotTiltReset;        /* +0x82 */
    uint8_t   pilotPanPlus;          /* +0x83 */
    uint8_t   pilotPanMinus;         /* +0x84 */
    uint8_t   pilotPanReset;         /* +0x85 */
    uint8_t   glanceLeft;            /* +0x86 */
    uint8_t   glanceRight;           /* +0x87 */
    uint8_t   glanceUp;              /* +0x88 */
    uint8_t   glanceDown;            /* +0x89 */
    uint8_t   eyepointTiltPlus;      /* +0x8a */
    uint8_t   eyepointTiltMinus;     /* +0x8b */
    uint8_t   eyepointTiltReset;     /* +0x8c */
    uint8_t   eyepointPanPlus;       /* +0x8d */
    uint8_t   eyepointPanMinus;      /* +0x8e */
    uint8_t   eyepointPanReset;      /* +0x8f */
    uint8_t   eyepointSlidePlus;     /* +0x90 */
    uint8_t   eyepointSlideMinus;    /* +0x91 */
    uint8_t   trackDistancePlus;     /* +0x92 */
    uint8_t   trackDistanceMinus;    /* +0x93 */
    uint8_t   trackHeightPlus;       /* +0x94 */
    uint8_t   trackHeightMinus;      /* +0x95 */
    uint8_t   zoomFactorPlus;        /* +0x96 */
    uint8_t   zoomFactorMinus;       /* +0x97 */
    uint8_t   zoomFactorReset;       /* +0x98 */
    uint8_t   unused99[7];
    float     menuItem;              /* +0xa0 */
    float     menuValue;             /* +0xa4 */
    uint8_t   unuseda8[2];
    uint8_t   menuItemReset;         /* +0xaa */
    uint8_t   unusedab[2];
    uint8_t   menuValueReset;        /* +0xad */
    uint8_t   menuEnter;             /* +0xae */
    uint8_t   menuAbort;             /* +0xaf */
} PlayerControls;
extern PlayerControls g_playerControls;  /* (was 0x1015fd38..0x1015fde7) */

/* An input device record (its driver fills it: the name first, the long name at +0xc, the channel and button counts
   at +0x58 / +0x5c, then the four name tables; the state the driver keeps at +0x70). */
typedef struct InputDevice {
    char name[0xc];             /* +0x00: the device's name (the Input_Setup* routines print it) */
    char longName[0x40];        /* +0x0c: its long name (the fatal messages show it) */
    char shortName[0xc];        /* +0x4c */
    uint32_t channelCount;      /* +0x58: the channels (Input_ChannelIndex) */
    uint32_t buttonCount;       /* +0x5c: the buttons (Input_ButtonIndex) */
    void **channelNames;        /* +0x60: the channels' long names */
    void **channelShort;        /* +0x64: the channels' names (Input_ChannelIndex looks them up) */
    void **buttonNames;         /* +0x68: the buttons' long names */
    void **buttonShort;         /* +0x6c: the buttons' names (Input_ButtonIndex looks them up) */
    uint32_t state;
} InputDevice;
typedef char InputDevice_channelCount_At[offsetof(InputDevice, channelCount) == 0x58 ? 1 : -1];
typedef char InputDevice_buttonCount_At[offsetof(InputDevice, buttonCount) == 0x5c ? 1 : -1];
#if UINTPTR_MAX == 0xffffffffu
typedef char InputDeviceSize[sizeof(InputDevice) == 0x74 ? 1 : -1];
#endif
/* A device's input buffer: 16 analog channels, then the key bit words. */
typedef struct InputDeviceBuffer {
    int32_t axes[16];
    uint32_t keyBits[4];
} InputDeviceBuffer;
/* The device tables, in the original's order (a sixth name written by Input_AddDevice's unbounded path lands on the
   drivers, as in the original) (was 0x1015f868..0x1015fd37). */
#define INPUT_DEVICES 5
typedef struct InputDevices {
    uint32_t open[6];                       /* the device opened (was 0x1015f868) */
    InputDevice record[INPUT_DEVICES];      /* (was 0x1015f880) */
    uint32_t unused244;
    InputDeviceBuffer buffer[INPUT_DEVICES];/* (was 0x1015fac8) */
    char name[INPUT_DEVICES][0x28];         /* the names asked for (was 0x1015fc58) */
    uint32_t driver[6];                     /* the driver that opened each (was 0x1015fd20) */
} InputDevices;

/* the counts while the maps are read (was 0x1015fde8..0x1015fdf8) */
extern uint32_t g_inputLineNo;  /* the map line read last */

/* A chord key (Input_ReadChord writes it, Flags_CheckList tests it): the device buffer's key bit word, the key's bit
   in it, and 1 when the key must be up (a '-' sign). 12 bytes in the original. */
typedef struct InputChordKey {
    uint32_t *word;
    uint32_t mask;
    uint32_t up;
} InputChordKey;
#define INPUT_CHORD_KEYS 8

/* An analog control slot (Input_AddAnalog): device and channel, the device buffer value it reads, its sink, the
   chord that enables it and whether it is a menu control. */
typedef struct InputAnalog {
    uint32_t device;
    uint32_t channel;
    void *source;
    HgWord last;                /* read as u32 and s32 */
    HgWord sign;
    void *sink;
    int32_t chordCount;
    InputChordKey chord[INPUT_CHORD_KEYS];
    uint32_t menu;
} InputAnalog;
#define INPUT_ANALOGS 0x32

#pragma pack(push, 2)
/* An analog sink (Input_AddAnalogSink): the binding id, where its value goes, the range and scaling, and the
   _plus / _minus / _reset / _set channels. */
typedef struct InputSink {
    void *id;                /* the binding's target (a float the sink reads) */
    void *value;             /* the address of `delta` or `current`, the value the channels move */
    HgWord range;               /* read as u32 and s32 */
    HgWord low;
    HgWord scale;
    uint8_t shift;
    uint8_t polled;
    uint32_t delta;
    HgWord current;
    uint32_t start;
    const uint8_t *plus;     /* the channel bytes of the _plus / _minus / _reset / _set bindings, 0 none */
    const uint8_t *minus;
    const uint8_t *reset;
    const uint8_t *set;
} InputSink;
/* A discrete control slot: the control byte it sets, its mode (0 pressed, 1 held), the last value, its chord and
   whether it is a menu control. */
typedef struct InputDiscrete {
    void *target;
    uint8_t mode;
    uint8_t last;
    int32_t chordCount;
    uint32_t menu;
    InputChordKey chord[INPUT_CHORD_KEYS];
} InputDiscrete;
#pragma pack(pop)
#define INPUT_SINKS 0x32
#define INPUT_DISCRETES 100

/* the game-key map: a key sequence's sum -> its game key (GameKey_LoadMap fills it) (was 0x10164bc8) */
extern uint8_t g_gameKeyMap[0x800];

/* the key queue: 64 codes, read at the head, written at the tail (was 0x10165ee0, 0x10166868, 0x1016686c) */
extern uint16_t g_keyQueue[0x40];

/* the input drivers' list (was 0x1013f150): the kind of each (platform/drivers.h; the original held their routine
   blocks) */
extern uint32_t g_inputDriverKeyboard;
extern uint32_t g_inputDriverMouse;
extern uint32_t g_inputDriverJoystick;

/* The input maps: the devices found and the controls bound to them (Input_LoadMaps, Input_AddDevice, Input_AddAnalog,
   Input_AddAnalogSink, Input_ReadMap, Input_PollAnalogs; were single globals of 1.2's data). */
typedef struct InputMaps {
    uint32_t pollAll;           /* starts as 1 (1.2 0x10114008) */
    int32_t joystick;           /* the joystick device and its pan and tilt analog slots; start as -1 */
    int32_t joystickPan;
    int32_t joystickTilt;
    int32_t keyboard;           /* the keyboard device */
    int32_t deviceCount;
    int32_t analogCount;        /* analog control slots (50 at most) */
    int32_t sinkCount;          /* analog sinks (50 at most) */
    int32_t discreteCount;      /* discrete control slots (100 at most) */
    InputDevices devices;       /* (1.2 0x10133008) */
    InputAnalog analogs[INPUT_ANALOGS];
    InputSink sinks[INPUT_SINKS];
    InputDiscrete discretes[INPUT_DISCRETES];
} InputMaps;

/* The ring of queued keys (Input_QueueKey, Input_KeyRingPop, Keyboard_Flush). */
typedef struct KeyRing {
    uint32_t head;              /* (1.2 0x10138cb8) */
    uint32_t tail;
} KeyRing;

extern InputMaps g_inputMaps;
extern KeyRing g_keyRing;

#endif
