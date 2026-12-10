/* State of the render code (renderown.h): starting values as in 1.2's data; members not named start at zero. */
#include "renderown.h"

Lighting g_lighting = {
    .scale = 0x80,
    .viewX = 1.0f,
    .shade = 0x1,
    .colourR = 0xff,
    .colourG = 0xff,
    .colourB = 0xff,
};
LightPool g_lightPool;
SkyDome g_sky = {
    .scale = 128.0f,
    .radius = 40000.0f,
    .cell = 625.0f,
    .horizonTile = 1.0f,
    .drift = 128.0f,
    .speed = 8.0f,
    .fogStart = 1.0f,
};
DayCycle g_day = {
    .time = 43200,
    .timeStart = 43200,
};
PaletteUse g_paletteUse = {
    .active = 0x10,
    .wanted = 0x10,
    .index = 0xffffffff,
    .previous = 0xffffffff,
};
PolyFrame g_polyDraw;
TextureGroups g_texGroups;
TestImages g_testImages;
PickSlots g_pickSlots = {
    .picked = 0xffffffffu,
    .pickedValue = 0xffffffffu,
};
