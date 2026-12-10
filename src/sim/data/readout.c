/* the target readout, the range warning, the panel slide, the timers. */
#include "readout.h"

/* The nav points, the target readout and the panel slide (readout.h): all start at zero, as in 1.2. */
NavPoints g_nav;
TargetReadout g_readout;
PanelSlide g_panelSlide;
uint32_t g_targetsLocked = 0;
struct TimerNode * g_timerCurrent = {0};
char g_textVersion[0x10] = {0};
char g_textClock[0x10] = {0};
