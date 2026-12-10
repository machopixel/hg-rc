/* Constants of the HUD, compass, marker and range / collision code, named (were the DLL's .rdata
   0x1012b5a0..0x1012b613 and the tag at 0x10145200). Each is the DLL's stored value. */
#ifndef HG_SIM_DATA_RANGE_H
#define HG_SIM_DATA_RANGE_H

/* the radar's scale: the screen height / 2.0 / 50.0 (Hud_ScaleAnchors) (were 0x1012b5a0 / 0x1012b5a4) */
extern const float g_radarHalf;
extern const float g_radarUnits;
/* 90.0: a quarter turn in degrees (Hud_RotatePoint, Hud_DrawDisplay) (was 0x1012b5a8) */
/* the range marker: its text offset (20.0, 45.0), the range divisor 100.0, the limit 1000.0 and the
   kilometre 1000.0 (a double) (were 0x1012b5ac..0x1012b5c7) */
/* the pitch ladder's limits (Hud_DrawDisplay): -3.0, 3.0, 1e-7 and -90.0 (were 0x1012b5c8..0x1012b5d7) */
/* the compass: a full turn 360.0 and its step 10.0 (were 0x1012b5d8 / 0x1012b5dc) */
/* 0.5 (a double): the half of a text's width (Hud_DrawMessage) (was 0x1012b5e0) */
/* the range and collision maths: 1e-7 (below it a value
   counts as 0), 1.0, 0.0, 2.0, 4.0, 8.0 and -2.0 (were 0x1012b5f8..0x1012b613) */
extern const float g_rangeTiny;
extern const float g_rangeZero;
extern const float g_rangeTwo;
extern const float g_rangeFour;

#endif
