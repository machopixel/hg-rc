/* The view code's own state (viewstate.h): starting values as in 1.2's data; members not named start at zero. */
#include "viewstate.h"

CameraMotion g_camMotion = {
    .speedMax = 0.0f,
    .speedMin = 0.0f,
    .speedStep = 0.0f,
    .lift = 0.0f,
    .zoomDefault = 0.0f,
};
ViewBlink g_viewBlink;
ViewModes g_viewModes = {
    .frameDriverSaved = 1,
    .hudObjectsASaved = 0x1,
    .hudObjectsBSaved = 0x1,
    .preset = -1,
};
InsetSaved g_insetSaved;
