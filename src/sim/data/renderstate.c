/* The main camera record, the camera pointer, the render options. */
#include "renderstate.h"
#include "vertex.h"
#include "../render/plugindisp_refresh.h"

char g_skyFileMode[4] = "r";
char g_skyFileName[12] = "skygnd.par";   /* FRAME_DRIVER_SCENE (the DLL held Frame_Render) */
const float g_identityMatrix[12] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
uint32_t g_textureTableState = 0xfffffffe;
uint32_t g_testTextureRock = 0x1ff;
uint32_t g_testTextureSand = 0x1ff;
uint32_t g_backdropColour = 0xf0;
uint32_t g_skyColour = 0xc0;
uint32_t g_groundColour = 0xdf;
uint32_t g_horizonColour = 0xea;
uint32_t g_colourWord84 = 0xffffffff;
float g_fogDensity = 1.0f;
float g_fogFactor = 255.0f;
uint32_t g_lightsOn = 0x1;
Camera g_mainCamera = {
    .x = 0.0f, .y = 0.0f, .z = 0.0f,
    .rot = { 0.0f, 0.0f, 0.0f },
    .fov = { .f32 = 1.0f },
    .light = { 1000.0f, 10000.0f, -1000.0f },
    .lightOn = 1, .ambient = 0x48,
    .clipLeft = { .u32 = 0 }, .clipRight = { .u32 = 0x13f }, .clipTop = { .u32 = 0 }, .clipBottom = { .u32 = 0xc7 },
    .nearRange = { .f32 = 64.0f },
    .farPlane = { .f32 = 150000.0f },
};
Camera * g_camera = &g_mainCamera;
RenderOptions g_renderOptions = { 0x0, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0xc0, 0xdf, 0x1, 0x0, 0x0, 0x0, 0x0, 0x186a0, 0x10000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };
uint32_t g_viewPointX = 0x24;
uint32_t g_polyPlainEdges = 0x1;
uint16_t g_colourTable16[0x100] = {0};
const uint8_t * g_glyphLeadTable = 0;
uint32_t g_glyphCodeLength = 0x1;
uint8_t g_textColour = 0;
uint32_t g_palette[0x100] = {0};
float g_viewDepthScale = 0;
ViewProjection g_viewProj = {0};
uint32_t g_triangleCount = 0;
uint32_t g_vertexProjCount = 0;
struct ProjVertex * g_projList[0xff] = {0};
float g_objectDepth = 0;
uint32_t g_projOk = 0;
uint32_t g_projCount = 0;
DrawVertex g_vertexPool[0xff] = {0};
uint32_t g_objectDepthMode = 0;
uint32_t g_penX = 0;
uint32_t g_penY = 0;
RenderDriver g_renderDriver = {0};
TextureSlot g_textureSlots[TEXTURE_SLOTS] = {0};
struct W31Texture *g_skyTexHandle = 0;
struct W31Texture *g_horizonTexHandle = 0;
char g_textTestAlpha[12] = "TALPHA00";
char g_textTestBeta[12] = "TBETA000";
