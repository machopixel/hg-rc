/* The view code's own state: the fields that only src/sim/view uses, grouped by the functions that use them
   together. They were single globals of 1.2's data (1.2 addresses in the comments). Every structure is put back to
   its starting value by Data_ResetAll. The scripted camera path and the camera modes are in camera.h
   (g_cameraState). */
#ifndef HG_SIM_DATA_VIEWSTATE_H
#define HG_SIM_DATA_VIEWSTATE_H

#include <stdint.h>

/* How the camera moves between frames (Camera_Frame and the Camera_Mode functions). */
typedef struct CameraMotion {
    float speedMax;             /* the free camera's speed limits and step, from the unit record +0x53c (1.2 0x101316d4) */
    float speedMin;
    float speedStep;
    uint32_t word3c;            /* the camera's +0x3c, kept by Camera_Frame */
    int32_t viewSaved;          /* Camera_SetMode's view, kept by Camera_SetupModes */
    int32_t mode;               /* Camera_Mode / Camera_SetMode */
    uint32_t switched;          /* set when the mode changed this frame */
    float lift;                 /* the chase camera's lift and when it started (Camera_ModeChase) */
    uint32_t liftTime;
    uint8_t glanceOff;          /* no glance key held (Camera_ModeFree) */
    float zoomDefault;          /* Camera_SetAspect (1.2 0x10188b40) */
} CameraMotion;

/* The blink of the view while it switches, and what it holds back (View_BlinkTick, View_DrawWithTarget). */
typedef struct ViewBlink {
    uint32_t start;             /* (1.2 0x1014b5b0) */
    uint32_t end;
    uint32_t state;
    uint32_t readoutHold;       /* (1.2 0x1018ea8c) */
    uint32_t flicker;           /* View_DrawWithTarget (1.2 0x1014b60c) */
} ViewBlink;

/* The view mode switch: the modes in use and what a switch keeps to put back (SwitchView, View_SwitchMode,
   View_SwitchToMap, View_ResetMode, View_RequestMode, View_SetPreset). */
typedef struct ViewModes {
    uint32_t previous;          /* the mode before the last request (1.2 0x1018ea74) */
    uint32_t saved;             /* (1.2 0x1018ea78) */
    uint32_t display;           /* set to 4 by the mode switch, the old one kept (1.2 0x1018ea80) */
    uint32_t modeSaved;         /* (1.2 0x1014b5bc) */
    uint32_t frameDriverSaved;  /* starts as 1 (1.2 0x1011efdc) */
    uint32_t hudObjectsASaved;  /* start as 1 (1.2 0x1011efe0, 0x1011efe8) */
    uint32_t hudObjectsBSaved;
    int32_t preset;             /* View_SetPreset: -1 none (1.2 0x101244fc) */
} ViewModes;

/* What the inset view's camera override keeps (Camera_PushOverride, Camera_PopOverride). */
typedef struct InsetSaved {
    uint32_t value;             /* (1.2 0x1028c7d4) */
    uint32_t flag;
    uint32_t camera[0x38];      /* the camera record as dwords */
    uint32_t screen[0x1a];      /* the render options as dwords */
} InsetSaved;

extern CameraMotion g_camMotion;
extern ViewBlink g_viewBlink;
extern ViewModes g_viewModes;
extern InsetSaved g_insetSaved;

#endif
