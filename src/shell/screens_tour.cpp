/*
 * The tour and multiplayer pilot screens, the tour's squad screens and the training screen (screens_tour.h),
 * ported from HGSHELL 1.2. The title's Tour button sets value 0x29 to 1 and goes to screen 1; Multiplayer sets it
 * to 2, value 0x1a to 0x22 and goes to screen 1; Training goes to screen 0x10.
 *
 * Values used: 0x29 the game mode (1 tour, 2 multiplayer); 1 the screen popup 8 goes back to; 0x2a the delete
 * question's answer (1 yes, popup 0x48); 0x15 a random number and 0x27 / strings 0xb, 0xc the chosen pilot's sides
 * (screen 1's Accept); 0x1a the mission, with string 2 its scene; 0 the screen after the mission (training's
 * Accept).
 *
 * Deviations (the briefing view's 3D scenes: "Shell 3D engine" step 5): the
 * briefing view's scenes are drawn through the shell's copy of the 3D library (lib3d.h) like the gear views. The territory map (composed from its three pictures) reads only inside its pictures' data. Training's
 * Accept asks the sim for the mission through the application's Launch (hgapp.cpp).
 */
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "controls.h"
#include "display.h"
#include "engine.h"
#include "hgapp.h"
#include "items.h"
#include "lists.h"
#include "missions.h"
#include "pilot.h"
#include "rescache.h"
#include "screens_story.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "text.h"
#include "texts.h"

extern "C" {
#include "../platform/plat.h"
}

#include "lib3d.h"

/* static strings of 1.2, made with the language as it was at start (0) */
static HgString g_textCncsForces2("CNCS Forces", 0);  // 0x10253f28
static HgString g_textAstForces2("AST Forces", 0);    // 0x10253fc8
static HgString g_textNorth("North", 0);              // 0x10254d60
static HgString g_textSouth("South", 0);              // 0x10254778
static HgString g_textLineFeed('\n');                  // 0x10254f90

/* 0x10254808: the ranks, by a pilot's field 2 */
const HgString g_shellRankNames[23] = {
    HgString("Corporal", 0),            // 0x10254808
    HgString("Senior Corporal", 0),     // 0x10254818
    HgString("Ranger", 0),              // 0x10254828
    HgString("Senior Ranger", 0),       // 0x10254838
    HgString("Sergeant", 0),            // 0x10254848
    HgString("Senior Sergeant", 0),     // 0x10254858
    HgString("Sergeant Major", 0),      // 0x10254868
    HgString("Lieutenant", 0),          // 0x10254878
    HgString("Captain", 0),             // 0x10254888
    HgString("Major", 0),               // 0x10254898
    HgString("Colonel", 0),             // 0x102548a8
    HgString("Sous-Caporal", 0),        // 0x102548b8
    HgString("Caporal", 0),             // 0x102548c8
    HgString("Sous-Sergent", 0),        // 0x102548d8
    HgString("Sergent", 0),             // 0x102548e8
    HgString("Sous-Adjudant", 0),       // 0x102548f8
    HgString("Adjudant", 0),            // 0x10254908
    HgString("Adjudant-Chef", 0),       // 0x10254918
    HgString("Sergent-Major", 0),       // 0x10254928
    HgString("Sous-Lieutenant", 0),     // 0x10254938
    HgString("Lieutenant", 0),          // 0x10254948
    HgString("Sous-Commandant", 0),     // 0x10254958
    HgString("Commandant", 0),          // 0x10254968
};

/* 0x102569f8: the 19 units' names (texts.h), by a pilot's field 7 */
HgString *const g_shellUnitNames[19] = {
    &g_text21stBlackJackals, &g_text67thHarvestWind, &g_text11thProphetSWish, &g_text29thNorthernStar,
    &g_text81stTemplars, &g_text31stGrassrunners, &g_text55thStormRiders, &g_text74thNovaRedriders,
    &g_text33rdRovingGuns, &g_text7thCatSPaws, &g_text17thSandDemons, &g_text21stGreenHell, &g_text5thTinMen,
    &g_text12thIgnusLegionaires, &g_text49thSilverVipersMILICIA, &g_text12thAzureDevilsMILICIA, &g_text99thSkyhawks,
    &g_text1stPrideOfTheRepublic, &g_text2ndLegionNoireTheDamned,
};

static const char *const g_unitRequirements[19] = {  /* 0x101aafa0: 19 x 0x80 bytes */
    "Combat Priority of B1 or less.",
    "None.",
    "None.",
    "None.",
    "Combat priority of B9 or better.",
    "Completed two successful Recon missions without regenerating or getting killed.",
    "Completed two Strike missions and earned three kills without getting killed or regenerating.",
    "B5 Combat Priority or better with at least three kills in a successful \"Hold the Line\" mission.",
    "Successfully complete, without being killed once, two Strike or Supply Raid missions.",
    "B5 combat priority, ten kills in five missions in which the pilot never died.",
    "Combat Priority of B1 or less.",
    "Combat Priority of B1 or less.",
    "None.",
    "C7 Combat Priority.",
    "Minimum C1 combat priority.",
    "Successfully complete, without being killed, three recon missions.",
    "Survive three missions with at least 4 kills.",
    "Minimum A5 combat priority.",
    "B5 combat priority, ten kills in five missions in which the pilot never died.",
};
const char *const g_shellUnitPerks[19] = {  /* 0x101ab9a0: 19 x 0x100 bytes */
    "Effective combat priority never exceeds B1.  +10 Victory points for every Garrison completed with a member of the Black Jackals in the game.",
    "None.",
    "None.",
    "None.",
    "Effective combat priority never falls below a C5.",
    "Can perform Rear Area Raid; Supply Raids with a member of the Grassrunners in the mission return double the normal amount of supply points.",
    "Can perform the Rear Area Raid or Rear Area Strike Mission.",
    "Effective combat priority never falls below a B5.",
    "May take Rear Area Raid mission, may take Pursue Mission without winning a Battle Mission.",
    "May participate in Rear Area Raid and Rear Area Strike missions.  Minimum Combat Priority of B5 at all times.",
    "Combat Priority never goes above B1.",
    "Combat Priority never goes above B1.",
    "None.",
    "Never falls below C7 combat priority.",
    "Minimum Combat priority is always at least a C1.",
    "May take Rear Area Raid mission.  +1 intelligence point for every recon mission successfully completed with a member of the 12th Azure Devils in the mission.",
    "May participate in Rear Area Raid.",
    "Minimum combat priority is always at least a B1.",
    "May participate in Rear Area Strike missions.  Minimum of B5 combat priority at all times.  +10 victory points for any Rear Area Strike missions with a member of The Damned.",
};

/* 0x10002f40 */
static void Offset(ShellRect *rect, int dx, int dy)
{
    rect->left += dx;
    rect->right += dx;
    rect->top += dy;
    rect->bottom += dy;
}

/* ---------------------------------------------------------------- the territory map */

/* 0x101a9fd8: the borders of the 19 regions */
static const float g_regionBorders[0x13] = {
    0.0f, 0.1f, 0.15f, 0.2f, 0.25f, 0.3f, 0.35f, 0.4f, 0.45f, 0.5f, 0.55f, 0.6f, 0.65f, 0.7f, 0.75f, 0.8f, 0.85f,
    0.9f, 1.0f,
};

/* FUNCTION: HGSHELL 0x1008994f: the rectangle, the borders and the random ones (0.5, then 0x10089aaf: (rand() %
 * 1000) / 50000 + 0.5 each, the x87 at double precision, stored as floats), the three picture names (1.2: strcpy
 * into 0x14 bytes each), no pictures, the overlay */
ShellTerritoryMap::ShellTerritoryMap(ShellDisplay *display, const ShellRect *rect, const char *base,
                                     const char *north, const char *south, int overlay)
{
    int i;

    m_rect = *rect;
    m_shown = 0;
    m_display = display;
    for (i = 0; i < 0x13; i++) {
        m_borders[i] = g_regionBorders[i];
        m_random[i] = 0.5f;
    }
    for (i = 0; i < 0x13; i++)      /* 0x10089aaf */
        m_random[i] = (float)((double)(rand() % 1000) / 50000.0 + 0.5);
    snprintf(m_base, sizeof(m_base), "%s", base);
    snprintf(m_north, sizeof(m_north), "%s", north);
    snprintf(m_south, sizeof(m_south), "%s", south);
    m_marker = -1;
    m_overlay = overlay;
    for (ShellPcxImage *&picture : m_pictures)
        picture = nullptr;
    m_composed = nullptr;
    m_composedWidth = 0;
    m_composedHeight = 0;
}

/* FUNCTION: HGSHELL 0x100aef0f: the base class alone: the same fields, no overlay */
ShellTerritoryMap::ShellTerritoryMap(ShellDisplay *display, const ShellRect *rect, const char *base,
                                     const char *north, const char *south)
    : ShellTerritoryMap(display, rect, base, north, south, -1)
{
}

/* the port's: the pictures and the composed map freed (1.2 left them to Leave) */
ShellTerritoryMap::~ShellTerritoryMap()
{
    for (ShellPcxImage *&picture : m_pictures) {
        delete picture;
        picture = nullptr;
    }
    delete[] m_composed;
    m_composed = nullptr;
}

/* FUNCTION: HGSHELL 0x100af4c3: when they differ from the map's, the 19 fractions taken (each bounded to 0 .. 1),
 * then the map composed again (0x100af954) and drawn. Without its pictures (the map not entered) nothing is composed
 * (1.2 composed with the pictures Leave had freed). */
void ShellTerritoryMap::SetControl(const float *control)
{
    if (memcmp(control, m_random, sizeof(m_random)) == 0)
        return;
    for (int i = 0; i < 0x13; i++) {
        if (control[i] < 0.0f)
            m_random[i] = 0.0f;
        else if (control[i] <= 1.0f)
            m_random[i] = control[i];
        else
            m_random[i] = 1.0f;
    }
    Compose();
    Draw();
}

/* FUNCTION: HGSHELL 0x100af0cc: shown, no gear marker; when the north and south names are set, the three pictures
 * (base, north, south) made and loaded, the composed map's buffer made (1.2: for PCX bytes, its rectangle's width x
 * height x 3 / 2 + 0x381 bytes; the port's 32-bit picture: the base picture's size, its rows as 1.2's PCX rows, the
 * bytes per line rounded up to even) and the map composed */
void ShellTerritoryMap::Enter()
{
    int w;
    int h;

    ShellItem::Enter();
    m_marker = -1;
    if (m_north[0] != '\0' && m_south[0] != '\0') {
        m_pictures[0] = new ShellPcxImage(m_base);
        m_pictures[1] = new ShellPcxImage(m_north);
        m_pictures[2] = new ShellPcxImage(m_south);
        m_pictures[0]->Load();
        m_pictures[1]->Load();
        m_pictures[2]->Load();
        w = m_pictures[0]->Width();
        h = m_pictures[0]->Height();
        m_composedWidth = w + (w & 1);      /* 0x10023f9d's bytes per line */
        m_composedHeight = h;
        m_composed = new uint32_t[(size_t)m_composedWidth * (size_t)m_composedHeight + 1];
        Compose();
    }
}

/* FUNCTION: HGSHELL 0x100af2da: the three pictures and the composed map freed (here also forgotten) */
void ShellTerritoryMap::Leave()
{
    for (ShellPcxImage *&picture : m_pictures) {
        delete picture;
        picture = nullptr;
    }
    delete[] m_composed;
    m_composed = nullptr;
    m_composedWidth = 0;
    m_composedHeight = 0;
    ShellItem::Leave();
}

/* FUNCTION: HGSHELL 0x100af397 */
int ShellTerritoryMap::Event(ShellEvent *event)
{
    (void)event;
    return 0;
}

/*
 * FUNCTION: HGSHELL 0x100af954 (on the base picture, with the north and south ones, the borders and the shares): the
 * base picture's pixels copied, then for each column x (a float from 0 by 1) the region k whose border x / width
 * first reaches, the share t there (the first share at x 0, else the line between the shares of k - 1 and k), the
 * column's rows 0 .. (t - 0.15 t t) height taken from the north picture, row t height set to colour 7 (the front)
 * and the rows from (0.15 t t + 0.7 t + 0.15) height down taken from the south picture; 1.2 wrote the result as PCX
 * bytes into the composed map (the base picture's slot 0x0c, 0x10024224 / 0x10023f9d), which its drawer turned into
 * screen colours. The port composes straight into the 32-bit composed map:
 * every index copied is written as the screen palette's colour (the surface's colours), the front as colour 7's, and
 * the even-rounding column of 1.2's PCX rows as colour 0's. The x87 worked at double precision, the floats stored
 * where 1.2 stored them; the rows are truncated as its ftol did. The front's row is skipped at t = 1 (1.2 wrote one
 * row past the pixels) and reads stay inside each picture's pixels.
 */
void ShellTerritoryMap::Compose()
{
    static const float c = 0.15f;   /* 0x101aa670 */
    static const float d = 0.7f;    /* 0x101aa674 */
    ShellPcxImage *base = m_pictures[0];
    ShellPcxImage *north = m_pictures[1];
    ShellPcxImage *south = m_pictures[2];
    const uint32_t *colours = m_display->Surface()->colours;
    uint32_t *pixels = m_composed;
    int pitch = m_composedWidth;
    uint32_t count;
    int width;
    int height;
    float fw;
    float fh;
    float x;
    int k = 0;

    if (base == nullptr || north == nullptr || south == nullptr || m_composed == nullptr)
        return;
    width = base->Width();
    height = base->Height();
    fh = (float)height;
    fw = (float)width;
    count = (uint32_t)(width * height);
    if (pitch < width || m_composedHeight < height)
        return;
    for (int y = 0; y < height; y++) {          /* the base picture's pixels (0 past them), the even column 0 */
        for (int column = 0; column < pitch; column++) {
            uint32_t i = (uint32_t)(y * width + column);

            pixels[y * pitch + column] =
                colours[column < width && i < base->PixelBytes() ? base->Pixels()[i] : 0];
        }
    }
    auto copyFrom = [&](const ShellPcxImage *from, int y, int column) {
        uint32_t i = (uint32_t)(y * width + column);

        if (i < count && i < from->PixelBytes())
            pixels[y * pitch + column] = colours[from->Pixels()[i]];
    };
    for (x = 0.0f; x < fw; x += 1.0f) {
        float t;
        float top;
        float bottom;
        int column;
        int row;
        int y;

        while ((double)x / (double)fw > (double)m_borders[k] && k < 0x12)
            k++;
        if (x == 0.0f) {
            t = m_random[0];
        } else {
            float slope = (float)(((double)m_random[k] - (double)m_random[k - 1]) /
                                  ((double)m_borders[k] - (double)m_borders[k - 1]));

            t = (float)(((double)x / (double)fw - (double)m_borders[k - 1]) * (double)slope +
                        (double)m_random[k - 1]);
        }
        top = (float)(((double)t - (double)c * (double)t * (double)t) * (double)fh);
        bottom = (float)(((double)c * (double)t * (double)t + (double)d * (double)t + (double)c) * (double)fh);
        column = (int)x;
        for (y = 0; y <= (int)top; y++)
            copyFrom(north, y, column);
        row = (int)((double)fh * (double)t);
        if (row >= 0 && row < height)
            pixels[row * pitch + column] = colours[7];
        for (y = (int)bottom; y < height; y++)
            copyFrom(south, y, column);
    }
}

/* FUNCTION: HGSHELL 0x100af3a6: while shown, the composed map drawn over the rectangle (0x10030d8e; 1.2 drew its PCX
 * bytes, the port its 32-bit picture, clipped to the rectangle as 1.2's PCX drawer clipped), then the gear
 * marker B05SGEAR.SHP centred on (left + marker x (width / 17), top + height x the marker region's share). A marker
 * outside the 19 regions draws none (1.2 read past the shares). */
void ShellTerritoryMap::DrawMap()
{
    int32_t point[2];
    int w;
    int h;
    int markerWidth = 0;
    int markerHeight = 0;

    if (m_shown == 0 || m_composed == nullptr)
        return;
    m_display->DrawPictureData(m_composed, m_composedWidth, m_composedHeight, &m_rect);
    if (m_marker == -1 || m_marker < 0 || m_marker >= 0x13)
        return;
    w = m_rect.right - m_rect.left + 1;
    point[0] = m_rect.left + m_marker * (int)((double)w / 17.0);
    h = m_rect.bottom - m_rect.top + 1;
    point[1] = m_rect.top + (int)((double)h * (double)m_random[m_marker]);
    m_display->PictureSize("B05SGEAR", "SHP", &markerWidth, &markerHeight);
    point[0] -= markerWidth / 2;
    point[1] -= markerHeight / 2;
    m_display->DrawPictureAt("B05SGEAR", "SHP", point);
}

/* FUNCTION: HGSHELL 0x10089b18: the composed map and the gear marker (0x100af3a6), then the overlay over the
 * rectangle (the base class, screen 0x3e, draws the first part only) */
void ShellTerritoryMap::Draw()
{
    DrawMap();
    if (m_overlay != -1)
        m_display->DrawResource(m_overlay, &m_rect);
}

/* ---------------------------------------------------------------- the PCX picture */

/* FUNCTION: HGSHELL 0x100af621 (0x1002384b, 0x10023642): no pixels, the name (1.2: strcpy into 0xc bytes) */
ShellPcxImage::ShellPcxImage(const char *name) : m_width(0), m_height(0), m_pixels(nullptr), m_pixelBytes(0)
{
    memset(m_head, 0, sizeof(m_head));
    memset(m_palette, 0, sizeof(m_palette));
    memset(m_name, 0, sizeof(m_name));
    strncpy(m_name, name, sizeof(m_name) - 1);
}

/* FUNCTION: HGSHELL 0x100af658: the pixels freed */
ShellPcxImage::~ShellPcxImage()
{
    delete[] m_pixels;
}

/*
 * FUNCTION: HGSHELL 0x10023b1e: the head (0x80 bytes); the width is the head's bytes per line (+0x42), the height
 * ymax - ymin + 1; planes x bytes per line x height bytes of pixels, run-length decoded (a byte 0xc0 | n repeats the
 * next one n times) until width x height are there; then the palette part. 1 when it ends the data exactly. The reads
 * stop at the end of the data (0 past it) and the runs at the end of the pixels (1.2 went past both).
 */
int ShellPcxImage::Read(const uint8_t *data, uint32_t size)
{
    uint32_t pos = 0x80;
    uint32_t i = 0;
    uint32_t total;
    auto byteAt = [&](uint32_t at) -> uint8_t { return at < size ? data[at] : 0; };

    memset(m_head, 0, sizeof(m_head));
    memcpy(m_head, data, size < 0x80 ? size : 0x80);
    m_width = (int)((uint32_t)(m_head[8] | m_head[9] << 8) - (uint32_t)(m_head[4] | m_head[5] << 8)) + 1;
    m_height = (int)((uint32_t)(m_head[0xa] | m_head[0xb] << 8) - (uint32_t)(m_head[6] | m_head[7] << 8)) + 1;
    m_width = m_head[0x42] | m_head[0x43] << 8;
    delete[] m_pixels;
    m_pixelBytes = (uint32_t)m_head[0x41] * (uint32_t)m_width * (uint32_t)m_height;
    m_pixels = new uint8_t[m_pixelBytes + 1];
    memset(m_pixels, 0, m_pixelBytes + 1);
    total = (uint32_t)(m_height * m_width);
    while (i < total) {
        uint8_t b = byteAt(pos);

        if ((b & 0xc0) == 0xc0) {
            uint8_t value = byteAt(pos + 1);

            pos += 2;
            for (int n = 0; n < (b & 0x3f); n++) {
                if (i < m_pixelBytes)
                    m_pixels[i] = value;
                i++;
            }
        } else {
            if (i < m_pixelBytes)
                m_pixels[i] = b;
            i++;
            pos++;
        }
        if (pos > size && i < total)    /* the port's end: nothing more to read */
            break;
    }
    for (uint32_t j = 0; j < sizeof(m_palette); j++)
        m_palette[j] = byteAt(pos + j);
    return pos + 0x301 == size;
}

/* FUNCTION: HGSHELL 0x100af674: the resource <name>.PCX read (then released); nothing when it is not found */
void ShellPcxImage::Load()
{
    char ext[4] = {'P', 'C', 'X', 0};
    char ext2[4] = {'P', 'C', 'X', 0};
    uint32_t size = 0;
    void *data;

    data = ShellRes_Load(m_name, ext, &size);
    if (data != nullptr) {
        Read(static_cast<const uint8_t *>(data), size);
        ShellRes_Release(m_name, ext2);
    }
}

/* ---------------------------------------------------------------- the briefing view */

enum { BRIEFING_MAX_STEPS = (0x23f0 - 0x231e) / 0x15 };   /* the steps the record holds */

/* FUNCTION: HGSHELL 0x10072e2f */
ShellBriefingView::ShellBriefingView(const ShellRect *rect, ShellDisplay *display, const ShellRect *textRect,
                                     int background, int overlay, int resource38, int font, uint8_t color,
                                     void *camera, void *screenRect, void *options, void *sizes, ShellItem *map)
{
    m_rect = *rect;
    m_display = display;
    m_textRect = *textRect;
    m_background = background;
    m_overlay = overlay;
    m_resource38 = resource38;
    m_font = font;
    m_color = color;
    m_cameraRecord = camera;
    m_screenRect = screenRect;
    m_options = options;
    m_screenSizes = sizes;
    m_map = map;
    m_running = 0;
    m_shown = 0;
    m_done = 0;
    m_figureCount = 0;
    m_root = nullptr;
    /* the port's: 1.2 left these unset (see LoadStep) */
    m_start = 0;
    m_step = -1;
    for (HgNode *&figure : m_figures)
        figure = nullptr;
    memset(m_record, 0, sizeof(m_record));
    memset(&m_scene, 0, sizeof(m_scene));
    for (float &value : m_camera)
        value = 0.0f;
}

/* FUNCTION: HGSHELL 0x10071ce2: the arrow keys turn the camera by 5 degrees, the keypad's 2 / 8, 4 / 6 and + / -
 * move it by 100; the view is drawn again. 1 for a key taken. */
int ShellBriefingView::Event(ShellEvent *event)
{
    if (event->type != 0x13)
        return 0;
    switch (event->data) {
    case 0x25:
        m_camera[4] -= 5.0f;
        break;
    case 0x26:
        m_camera[3] += 5.0f;
        break;
    case 0x27:
        m_camera[4] += 5.0f;
        break;
    case 0x28:
        m_camera[3] -= 5.0f;
        break;
    case 0x62:
        m_camera[2] += 100.0f;
        break;
    case 0x64:
        m_camera[0] -= 100.0f;
        break;
    case 0x66:
        m_camera[0] += 100.0f;
        break;
    case 0x68:
        m_camera[2] -= 100.0f;
        break;
    case 0x6b:
        m_camera[1] += 100.0f;
        break;
    case 0x6d:
        m_camera[1] -= 100.0f;
        break;
    default:
        return 0;
    }
    Draw();
    return 1;
}

static uint32_t FloatBits(float value)
{
    uint32_t bits;

    memcpy(&bits, &value, 4);
    return bits;
}

static float FigureFloat(const uint8_t *figure, int offset)
{
    float value;

    memcpy(&value, figure + offset, 4);
    return value;
}

static uint32_t FigureWord(const uint8_t *figure, int offset)
{
    uint32_t value;

    memcpy(&value, figure + offset, 4);
    return value;
}

static void PutWord(uint8_t *record, int offset, int32_t value)
{
    memcpy(record + offset, &value, 4);
}

/*
 * FUNCTION: HGSHELL 0x10110644 (with 0x101106dd): the briefing scene `name` (cut at '.') read from its BRF resource
 * into scene: the camera's six words, the figure count and the figures (each one's name upper-cased); the resource
 * released and dropped from the cache. 0 when it is missing. The port's bounds: the name is cut to 15 characters, the
 * figures to 200 and to the resource's size, a name is upper-cased within its record (1.2 copied and upper-cased
 * past them).
 */
static int Briefing_ReadScene(const char *sceneName, ShellBriefingScene *scene)
{
    char name[16];
    char ext[4] = {'B', 'R', 'F', 0};
    uint32_t size = 0;
    const uint8_t *data;
    char *dot;
    int32_t count;

    strncpy(name, sceneName, sizeof(name) - 1);     /* 1.2: strcpy */
    name[sizeof(name) - 1] = '\0';
    dot = strchr(name, '.');
    if (dot != nullptr)
        *dot = '\0';
    data = static_cast<const uint8_t *>(ShellRes_Load(name, ext, &size));
    if (data == nullptr)
        return 0;
    memset(scene, 0, sizeof(*scene));
    if (size >= 0x1c) {
        memcpy(scene->camera, data, 0x18);
        memcpy(&count, data + 0x18, 4);
        if (count < 0)
            count = 0;
        if (count > BRIEFING_MAX_FIGURES)
            count = BRIEFING_MAX_FIGURES;
        if ((uint32_t)count > (size - 0x1c) / 0x31)
            count = (int32_t)((size - 0x1c) / 0x31);
        scene->count = count;
        memcpy(scene->figures, data + 0x1c, (size_t)count * 0x31);
        for (int i = 0; i < count; i++) {
            for (int j = 0; j < 0x31 && scene->figures[i][j] != 0; j++)
                scene->figures[i][j] = (uint8_t)toupper(scene->figures[i][j]);   /* _strupr */
        }
    }
    strcpy(ext, "BRF");
    ShellRes_Release(name, ext);
    strcpy(ext, "BRF");
    ShellRes_Drop(name, ext);
    return 1;
}

/*
 * FUNCTION: HGSHELL 0x100725fb: no scene; the step's scene read (record +0x1b62, 0x2d bytes a step); when it is
 * there: its figure count and camera taken, a root node made (Node_New, flags 0x14) at 0, 0, 0 unturned, and each
 * figure's WTB model loaded (Wtb_SetScale with the figure's scale first, then Wtb_LoadModel, which sets the scale to
 * 1 again, as in 1.2) and hung on the root in a node of its own; the resource released and dropped from the cache.
 * The root goes to the middle of the loaded figures' box (each axis (largest + smallest) / 2, floats), each figure is
 * turned by its angles and placed from the middle. 1 when the scene was there, else 0 (the step draws nothing then).
 */
int ShellBriefingView::LoadStep(int step)
{
    float maxX = 1.1754944e-38f;
    float maxY = 1.1754944e-38f;
    float maxZ = 1.1754944e-38f;
    float minZ = 3.4028235e+38f;
    float minY = 3.4028235e+38f;
    float minX = 3.4028235e+38f;
    float midX, midY, midZ;
    char sceneName[0x2e];

    m_root = nullptr;
    memcpy(sceneName, m_record + 0x1b62 + step * 0x2d, 0x2d);
    sceneName[0x2d] = '\0';
    if (Briefing_ReadScene(sceneName, &m_scene) == 0)
        return 0;
    m_figureCount = m_scene.count;
    memcpy(m_camera, m_scene.camera, sizeof(m_camera));
    m_root = Lib3d::Node_New(nullptr, 0x14);       /* 0x10049ca0 */
    Lib3d::Node_SetLocalPosition(m_root, 0, 0, 0); /* 0x1004a175 */
    Lib3d::Node_SetRotation(m_root, 0, 0, 0, 0);   /* 0x1004a508 */
    for (int i = 0; i < m_figureCount; i++) {
        uint8_t *figure = m_scene.figures[i];
        char ext[4] = {'W', 'T', 'B', 0};
        uint32_t size = 0;
        void *data;

        figure[8] = 0;
        m_figures[i] = nullptr;     /* the port's: 1.2 kept the last step's entry for a missing resource */
        Lib3d::Wtb_SetScale(FigureFloat(figure, 0x25), FigureFloat(figure, 0x29), FigureFloat(figure, 0x2d)); /* 0x10058d56 */
        data = ShellRes_Load(reinterpret_cast<char *>(figure), ext, &size);
        if (data != nullptr) {
            Lib3d::ModelObject *model = Lib3d::Wtb_LoadModel(data, &size);  /* 0x1005a068 */

            if (model != nullptr) {
                float x = FigureFloat(figure, 0xd);
                float y = FigureFloat(figure, 0x11);
                float z = FigureFloat(figure, 0x15);

                if (maxX < x)
                    maxX = x;
                if (maxY < y)
                    maxY = y;
                if (maxZ < z)
                    maxZ = z;
                if (x < minX)
                    minX = x;
                if (y < minY)
                    minY = y;
                if (z < minZ)
                    minZ = z;
                m_figures[i] = Lib3d::Node_New(m_root, 0x14);
                Lib3d::Node_SetObject(m_figures[i], model);    /* 0x10049f79 */
                Lib3d::Model_SetOwner(model, m_figures[i]);    /* 0x1003824d */
            }
            strcpy(ext, "WTB");
            ShellRes_Release(reinterpret_cast<char *>(figure), ext);
            strcpy(ext, "WTB");
            ShellRes_Drop(reinterpret_cast<char *>(figure), ext);
        }
    }
    midX = (maxX + minX) / 2.0f;
    midY = (maxY + minY) / 2.0f;
    midZ = (maxZ + minZ) / 2.0f;
    Lib3d::Node_SetLocalPosition(m_root, FloatBits(midX), FloatBits(midY), FloatBits(midZ));
    for (int i = 0; i < m_figureCount; i++) {
        const uint8_t *figure = m_scene.figures[i];

        if (m_figures[i] == nullptr)
            continue;
        Lib3d::Node_SetRotation(m_figures[i], FigureWord(figure, 0x19), FigureWord(figure, 0x1d), FigureWord(figure, 0x21),
                         0);
        Lib3d::Node_SetLocalPosition(m_figures[i], FloatBits(FigureFloat(figure, 0xd) - midX),
                              FloatBits(FigureFloat(figure, 0x11) - midY), FloatBits(FigureFloat(figure, 0x15) - midZ));
    }
    return 1;
}

/*
 * FUNCTION: HGSHELL 0x10072251: with a scene and the display ready: the render options' draw mode and the camera (its
 * 0xe0 bytes) kept; the library's drawing surface record set to the view's rectangle (in the screen), the camera's
 * clip rectangle to the same, its place and angles to the view's (x, y, z, then +0x10, +0xc, +0x14 from the view's
 * fourth, fifth and sixth), its viewport made (Camera_Viewport), the screen's sizes recorded, its matrix made and
 * made current; the scene's tree updated and drawn (Scene_DrawTreeNow) and the 3D driver's frame end (the polygons
 * put into the view's rectangle of the picture, as the gear views do: ShellEngine_RenderRefresh); the draw mode and
 * the camera put back.
 */
void ShellBriefingView::DrawScene()
{
    Lib3d::RenderOptions *options = static_cast<Lib3d::RenderOptions *>(m_options);
    uint8_t *camera = static_cast<uint8_t *>(m_cameraRecord);
    ShellView *screen = static_cast<ShellView *>(m_screenRect);
    uint8_t *sizes = static_cast<uint8_t *>(m_screenSizes);
    uint8_t savedCamera[0xe0];
    uint32_t drawMode;
    int32_t left;
    int32_t top;
    ShellSurface *image;

    if (m_root == nullptr || m_display->Ready() == 0)
        return;
    drawMode = options->drawMode;
    left = m_display->Left();
    top = m_display->Top();
    image = m_display->Surface();     /* the menu surface (0x10032deb) */
    screen->surface = image;
    screen->x0 = left + m_rect.left;
    screen->y0 = top + m_rect.top;
    screen->x1 = left + m_rect.right;
    screen->y1 = top + m_rect.bottom;
    memcpy(savedCamera, camera, sizeof(savedCamera));
    PutWord(camera, 0x2c, left);
    PutWord(camera, 0x34, top);
    PutWord(camera, 0x30, left + m_rect.right - m_rect.left);
    PutWord(camera, 0x38, top + m_rect.bottom - m_rect.top);
    PutWord(camera, 0x4c, 0);
    PutWord(camera, 0x50, 0);
    memcpy(camera, &m_camera[0], 4);
    memcpy(camera + 4, &m_camera[1], 4);
    memcpy(camera + 8, &m_camera[2], 4);
    memcpy(camera + 0x10, &m_camera[3], 4);
    memcpy(camera + 0xc, &m_camera[4], 4);
    memcpy(camera + 0x14, &m_camera[5], 4);
    Lib3d::Camera_Viewport(camera);         /* 0x10056736 */
    {
        const ShellSurface *record = image;

        PutWord(sizes, 4, record->maxX + 1);
        PutWord(sizes, 8, record->maxY + 1);
        PutWord(sizes, 0xc, (int32_t)(uintptr_t)record->bits);   /* the port's renderer does not read it */
    }
    PutWord(sizes, 0x10, m_rect.left);
    PutWord(sizes, 0x14, m_rect.top);
    PutWord(sizes, 0x18, m_rect.right);
    PutWord(sizes, 0x1c, m_rect.bottom);
    Lib3d::Camera_BuildMatrix(camera);      /* 0x1005698e */
    Lib3d::Camera_MakeCurrent(camera);      /* 0x100563c0 */
    Lib3d::Node_Update(m_root);             /* 0x1004abc7 */
    ShellEngine_SetPalette(m_display->Surface()->colours);     /* the port's, see engine.h */
    Lib3d::Scene_DeferTreeAt(m_root);       /* 0x10047189 */
    ShellEngine_RenderRefresh(m_display->Surface(), &m_rect);  /* [0x1027b654] */
    options->drawMode = drawMode;
    memcpy(camera, savedCamera, sizeof(savedCamera));
}

/*
 * FUNCTION: HGSHELL 0x10072f4e: while running, the step of the seconds since the start (the record's steps one after
 * the other, each its seconds); the first time the briefing's text. A new step: the last step's scene freed (from the
 * second step on), then after the last one the view stops and the map is drawn, else the step's scene loaded and its
 * WAV played; the same step: its scene turned. Then, while there is a step and its scene was there or it is not new,
 * the map background, the scene (0x10072251) and the overlay.
 */
void ShellBriefingView::Draw()
{
    int32_t count;
    int elapsed;
    int step;
    int drawn = 0;

    if (m_shown == 0 || m_running == 0)
        return;
    memcpy(&count, m_record + 0x231a, 4);
    if (count > BRIEFING_MAX_STEPS)
        count = BRIEFING_MAX_STEPS;     /* 1.2 read past the record for a larger count */
    elapsed = (int)(Plat_TicksMs() / 1000) - m_start;   /* 1.2: clock() / 1000 */
    if (m_step == -1) {
        step = 0;
        DrawText();
    } else {
        int total = 0;

        step = 0;
        while (step < count && total < elapsed) {
            int32_t seconds;

            memcpy(&seconds, m_record + 0x231e + step * 0x15, 4);
            step++;
            total += seconds;
        }
        if (elapsed < total)
            step--;
    }
    if (m_step < step) {
        if (step > 0 && m_root != nullptr) {
            /* the last step's scene: its nodes freed (0x1004af49, no callback: the models stay allocated, as in
               1.2) and each figure's resource released once more (it was dropped at loading) */
            Lib3d::Node_DetachTree(m_root, nullptr);
            for (int i = 0; i < m_figureCount; i++) {
                char ext[4] = {'W', 'T', 'B', 0};

                m_figures[i] = nullptr;
                ShellRes_Release(reinterpret_cast<char *>(m_scene.figures[i]), ext);
            }
        }
        m_figureCount = 0;
        if (step == count) {
            m_done = 1;
            m_running = 0;
            m_map->Draw();
        } else {
            char name[14];

            drawn = LoadStep(step);
            memcpy(name, m_record + 0x2326 + step * 0x15, 13);
            name[13] = '\0';
            m_display->PlaySound(name, "WAV");
        }
    } else {
        if (m_root != nullptr)
            Lib3d::Node_Rotate(m_root, 0, 0x40a00000u, 0, 0);     /* 0x1004a555: 5 degrees */
        drawn = 1;
    }
    if (step < count && drawn != 0) {
        m_display->DrawResource(m_background, &m_rect);
        DrawScene();
        m_display->DrawResource(m_overlay, &m_rect);
    }
    m_step = step;
}

/* FUNCTION: HGSHELL 0x10072b04: the briefing resource `briefing` read into the view's record (Briefing_Read) */
void ShellBriefingView::Load(const char *briefing)
{
    if (m_shown != 0)
        Briefing_Read(briefing, m_record);
}

/* FUNCTION: HGSHELL 0x10072ad3 */
void ShellBriefingView::SetRecord(const uint8_t *record)
{
    if (m_shown != 0)
        memcpy(m_record, record, sizeof(m_record));
}

/* FUNCTION: HGSHELL 0x10072b30: stopped, it starts from the first step (and is drawn); running, it stops */
void ShellBriefingView::Toggle()
{
    if (m_shown == 0)
        return;
    if (m_running == 0) {
        m_step = -1;
        m_running = 1;
        m_done = 0;
        m_start = (int)(Plat_TicksMs() / 1000);
        Draw();
    } else {
        Stop();
    }
}

/* FUNCTION: HGSHELL 0x10073213: the map drawn and the step's sound stopped */
void ShellBriefingView::Stop()
{
    if (m_running != 0) {
        m_running = 0;
        m_done = 1;
        m_map->Draw();
        m_display->StopSound();
    }
}

/* FUNCTION: HGSHELL 0x10072c27: the record's text (+0x1a) in the text rectangle */
void ShellBriefingView::DrawText()
{
    HgString text(reinterpret_cast<const char *>(m_record + 0x1a), g_shellLanguage);

    m_display->SetTextColor(m_color);
    m_display->DrawTextInRect(&text, &m_textRect, m_font);
    m_display->ResetTextColor();
}

/* ---------------------------------------------------------------- actions */

/* FUNCTION: HGSHELL 0x10016026 */
RandomValueAction::RandomValueAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x10016075 (0x10034fab: rand()) */
void RandomValueAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, rand());
}

/* FUNCTION: HGSHELL 0x100d8d4e */
SideNamesAction::SideNamesAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100d8d94 (1.2 read through a null pilot; then nothing changes) */
void SideNamesAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    if (pilot->Faction() == 1) {
        m_app->SetString(0xb, g_textCncsForces2);
        m_app->SetString(0xc, g_textAstForces2);
        m_app->SetValue(0x27, 10);
    } else {
        m_app->SetString(0xb, g_textAstForces2);
        m_app->SetString(0xc, g_textCncsForces2);
        m_app->SetValue(0x27, 9);
    }
}

/* FUNCTION: HGSHELL 0x100e8f73 */
GotoByPilotAction::GotoByPilotAction(HGApp *app, int tour1, int tour0, int story, int multi1, int multi0)
    : m_app(app), m_tour1(tour1), m_tour0(tour0), m_story(story), m_multi1(multi1), m_multi0(multi0)
{
}

/* FUNCTION: HGSHELL 0x100e9072: story: m_story; tour and multiplayer: by the pilot's faction (1.2 read through a
 * null pilot; then nothing happens) */
void GotoByPilotAction::Run()
{
    ShellPilot *pilot;
    int mode;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    mode = pilot->Mode();
    if (mode == 0)
        m_app->Goto(m_story);
    else if (mode == 1)
        m_app->Goto(pilot->Faction() == 1 ? m_tour1 : m_tour0);
    else if (mode == 2)
        m_app->Goto(pilot->Faction() == 1 ? m_multi1 : m_multi0);
}

/* FUNCTION: HGSHELL 0x100ebab2: the insignia's rectangle is made relative to the panel's corner */
PilotPanelAction::PilotPanelAction(ShellDisplay *display, ShellPairList *list, ShellTextItem *missions,
                                   ShellTextItem *kills, ShellTextItem *rank, ShellTextItem *side,
                                   const ShellRect *rect, int picture, const ShellRect *insigniaRect, int font,
                                   uint8_t color)
    : m_display(display), m_pilot(nullptr), m_list(list), m_missions(missions), m_kills(kills), m_rank(rank),
      m_side(side), m_rect{0, 0, 0, 0}, m_insigniaRect{0, 0, 0, 0}, m_picture(picture), m_font(font),
      m_color(color)
{
    if (rect != nullptr)
        m_rect = *rect;
    if (insigniaRect != nullptr) {
        m_insigniaRect = *insigniaRect;
        Offset(&m_insigniaRect, m_rect.left, m_rect.top);
    }
}

/* FUNCTION: HGSHELL 0x100ebbde: when the list's selected pilot changed: its missions (field 3), kills (field 6), rank
 * (field 2, 0x10254808) and side (North for faction 1, else South) into the text items, empty texts without a pilot;
 * then the panel drawn (Reset). A rank outside the table gives an empty text (1.2 read past it). */
void PilotPanelAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = reinterpret_cast<ShellPilot *>(m_list->DataAt(m_list->Selected()));
    if (m_pilot == pilot)
        return;
    m_pilot = pilot;
    if (m_pilot != nullptr) {
        if (m_missions != nullptr)
            m_missions->SetText(HgString::Number(m_pilot->Field(3)));
        if (m_kills != nullptr)
            m_kills->SetText(HgString::Number(m_pilot->Field(6)));
        if (m_rank != nullptr) {
            int rank = m_pilot->Field(2);

            m_rank->SetText(rank >= 0 && rank < 23 ? g_shellRankNames[rank] : HgString());
        }
        if (m_side != nullptr)
            m_side->SetText(m_pilot->Faction() == 1 ? g_textNorth : g_textSouth);
    } else {
        if (m_missions != nullptr)
            m_missions->SetText(HgString());
        if (m_kills != nullptr)
            m_kills->SetText(HgString());
        if (m_rank != nullptr)
            m_rank->SetText(HgString());
        if (m_side != nullptr)
            m_side->SetText(HgString());
    }
    Reset();
}

/*
 * FUNCTION: HGSHELL 0x100ebf4b: while armed, for a pilot: the panel picture, the insignia of its unit (field 7:
 * picture 0x5e + unit) and, wrapped in the panel, the unit's name, "Requirements:", the unit's requirements, "Perks:"
 * and its perks (0x101aafa0 / 0x101ab9a0, through the text table); then the four text items drawn. A unit outside
 * the 19 draws no panel (1.2 drew an unset picture and read past the tables).
 */
void PilotPanelAction::Reset()
{
    HgString colon(":  ", g_shellLanguage);    /* 0x1022d898 */

    if (m_armed == 0)
        return;
    if (m_pilot != nullptr && m_picture != -1) {
        int unit = m_pilot->Field(7);

        if (unit >= 0 && unit < 19) {
            HgString perks(Text_Lookup(g_shellText, g_shellUnitPerks[unit]), g_shellLanguage);
            HgString perksTitle(Text_Lookup(g_shellText, "Perks"), g_shellLanguage);
            HgString requirements(Text_Lookup(g_shellText, g_unitRequirements[unit]), g_shellLanguage);
            HgString requirementsTitle(Text_Lookup(g_shellText, "Requirements"), g_shellLanguage);
            HgString text;

            m_display->DrawResource(m_picture, &m_rect);
            m_display->DrawResource(0x5e + unit, &m_insigniaRect);
            text = *g_shellUnitNames[unit] + HgString("\n\n", 0) + requirementsTitle + colon + requirements +
                   g_textLineFeed + perksTitle + colon + perks;
            m_display->SetTextColor(m_color);
            m_display->DrawTextInRect(&text, &m_rect, m_font);
            m_display->ResetTextColor();
        }
    }
    if (m_missions != nullptr)
        m_missions->Draw();
    if (m_kills != nullptr)
        m_kills->Draw();
    if (m_rank != nullptr)
        m_rank->Draw();
    if (m_side != nullptr)
        m_side->Draw();
}

/* FUNCTION: HGSHELL 0x100edc85 */
FillSidesAction::FillSidesAction(HGApp *app, ShellSpin *sides, int value) : m_app(app), m_sides(sides), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100edcdd */
void FillSidesAction::Run()
{
    int mode;

    if (m_enabled == 0)
        return;
    mode = m_app->Value(m_value);
    m_sides->Clear();
    if (mode == 0) {
        m_sides->Add(g_textNorth, 1);
    } else {
        m_sides->Add(g_textNorth, 1);
        m_sides->Add(g_textSouth, 0);
    }
}

/* 0x1022d618 / 0x1022d61c: the side and game mode of the last fill. 1.2 started them at -1 with each load of its
 * DLL (each shell run); the port sets them back when popup 8 is built (once per run). */
static int g_unitsSide = -1;
static int g_unitsMode = -1;

/* FUNCTION: HGSHELL 0x100edd82 */
FillUnitsAction::FillUnitsAction(HGApp *app, ShellSpin *sides, ShellPicSpin *units, int value)
    : m_app(app), m_sides(sides), m_units(units), m_value(value)
{
    g_unitsSide = -1;
    g_unitsMode = -1;
}

/* FUNCTION: HGSHELL 0x100edde3: the story: the 67th Harvest Wind; side 1: units 0 .. 3 (the 67th selected), else
 * units 10 .. 12 (the 5th Tin Men selected); each with its insignia (0x5e + unit) */
void FillUnitsAction::Run()
{
    int side;
    int mode;

    if (m_enabled == 0)
        return;
    side = m_sides->CurrentData();
    mode = m_app->Value(m_value);
    if (side == g_unitsSide && mode == g_unitsMode)
        return;
    m_units->Clear();
    g_unitsSide = side;
    g_unitsMode = mode;
    if (mode == 0) {
        m_units->AddPicture(g_text67thHarvestWind, 1, 0x5f);
    } else if (side == 1) {
        m_units->AddPicture(g_text21stBlackJackals, 0, 0x5e);
        m_units->AddPicture(g_text67thHarvestWind, 1, 0x5f);
        m_units->AddPicture(g_text11thProphetSWish, 2, 0x60);
        m_units->AddPicture(g_text29thNorthernStar, 3, 0x61);
        m_units->SelectData(1);
        m_units->Draw();
    } else {
        m_units->AddPicture(g_text17thSandDemons, 10, 0x68);
        m_units->AddPicture(g_text21stGreenHell, 0xb, 0x69);
        m_units->AddPicture(g_text5thTinMen, 0xc, 0x6a);
        m_units->SelectData(0xc);
        m_units->Draw();
    }
}

/* FUNCTION: HGSHELL 0x10015965 */
AnimationModeAction::AnimationModeAction(ShellDisplay *display, int index, int mode)
    : m_display(display), m_index(index), m_mode(mode)
{
}

/* FUNCTION: HGSHELL 0x100159bd */
void AnimationModeAction::Run()
{
    if (m_enabled != 0)
        m_display->SetAnimationMode(m_index, m_mode);
}

/* FUNCTION: HGSHELL 0x10015a09 */
FinishAnimationsGotoAction::FinishAnimationsGotoAction(ShellApp *app, int screen) : m_app(app), m_screen(screen) {}

/* FUNCTION: HGSHELL 0x10015a58 */
void FinishAnimationsGotoAction::Run()
{
    if (m_enabled != 0) {
        m_app->Display()->FinishAnimations();
        m_app->Goto(m_screen);
    }
}

/* FUNCTION: HGSHELL 0x100158a0 */
StartAnimationsAction::StartAnimationsAction(ShellDisplay *display, const int32_t *specs, int count)
    : m_display(display), m_count(count)
{
    memset(m_specs, 0, sizeof(m_specs));
    memcpy(m_specs, specs, count * 0xc);
}

/* FUNCTION: HGSHELL 0x1001590c */
void StartAnimationsAction::Run()
{
    if (m_enabled != 0)
        m_display->StartAnimations(m_specs, m_count);
}

/* FUNCTION: HGSHELL 0x10015051 */
DrawResourceAction::DrawResourceAction(ShellDisplay *display, int resource, const ShellRect *rect)
    : m_display(display), m_resource(resource), m_rect(*rect)
{
}

/* FUNCTION: HGSHELL 0x10015100 */
void DrawResourceAction::Run()
{
    if (m_enabled != 0)
        m_display->DrawResource(m_resource, &m_rect);
}

/* FUNCTION: HGSHELL 0x10016668 */
SetTimerAction::SetTimerAction(ShellDisplay *display, int id, int ms) : m_display(display), m_id(id), m_ms(ms) {}

/* FUNCTION: HGSHELL 0x100166c0: 1.2's SetTimer on the shell's window, the shell's own timer here (display.h) */
void SetTimerAction::Run()
{
    if (m_enabled != 0)
        Shell_SetTimer(m_id, (uint32_t)m_ms);
}

/* FUNCTION: HGSHELL 0x1001671f */
KillTimerAction::KillTimerAction(ShellDisplay *display, int id) : m_display(display), m_id(id) {}

/* FUNCTION: HGSHELL 0x1001676e: 1.2's KillTimer */
void KillTimerAction::Run()
{
    if (m_enabled != 0)
        Shell_KillTimer(m_id);
}

/* FUNCTION: HGSHELL 0x10016472 */
DrawItemAction::DrawItemAction(ShellItem *item) : m_item(item) {}

/* FUNCTION: HGSHELL 0x100164b8 */
void DrawItemAction::Run()
{
    if (m_enabled != 0)
        m_item->Draw();
}

/* FUNCTION: HGSHELL 0x100ff9d0 */
LoadBriefingAction::LoadBriefingAction(HGApp *app, ShellBriefingView *view, int value)
    : m_app(app), m_view(view), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100ffa28: mission 0x22 the application's briefing record, else the mission's briefing (the
 * table's copy 0x101c6800; a mission outside the table reads nothing, 1.2 read past it) */
void LoadBriefingAction::Run()
{
    int mission;

    if (m_enabled == 0)
        return;
    mission = m_app->Value(m_value);
    if (mission == 0x22)
        m_view->SetRecord(m_app->Briefing());
    else if (mission >= 0 && mission < SHELL_MISSION_COUNT)
        m_view->Load(g_shellMissions[mission].briefing);
}

/* FUNCTION: HGSHELL 0x100ffab5 */
BriefingTextAction::BriefingTextAction(ShellBriefingView *view) : m_view(view) {}

/* FUNCTION: HGSHELL 0x100ffafb */
void BriefingTextAction::Run()
{
    if (m_enabled != 0)
        m_view->DrawText();
}

/* FUNCTION: HGSHELL 0x100ffb39 */
BriefingToggleAction::BriefingToggleAction(ShellBriefingView *view) : m_view(view) {}

/* FUNCTION: HGSHELL 0x100ffb7f */
void BriefingToggleAction::Run()
{
    if (m_enabled != 0)
        m_view->Toggle();
}

/* FUNCTION: HGSHELL 0x100df6b3 */
LaunchAction::LaunchAction(ShellApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100df6f9: HGApp::Launch, the mission asked of the sim */
void LaunchAction::Run()
{
    if (m_enabled != 0)
        m_app->Launch();
}

/* ---------------------------------------------------------------- the screens */

/* a centred text item over its picture (the panel's labels of screen 1) */
static ShellTextItem *NewLabel(ShellDisplay *display, int picture, int textPicture)
{
    ShellRect rect = Shell_PictureRect(picture);
    ShellRect textRect = Shell_PictureRect(textPicture);

    return new ShellTextItem(display, picture, &rect, &textRect, 9, 0xfe);
}

/*
 * FUNCTION: HGSHELL 0x101398eb: screen 1, the pilots of tour and multiplayer (B01UNDER, sound loop 6): the panel's
 * four texts (missions, kills, rank, side), the pilot list (the pilots of the mode in value 0x29, the chosen one
 * selected; Up / Down move in it), Delete (the question popup 0x48; on yes the pilot is deleted when the screen comes
 * back), Accept (the pilot chosen, its side names, a random value 0x15, then screen 2 or 9 in tour by its faction,
 * 0x15 in multiplayer), New (value 1 = 1, the new pilot popup 8) and Abort (back to the title). Accept and Delete
 * are enabled while a pilot is selected; the panel follows the selection. Leaving gives the pilots back from the list.
 */
void HGApp::BuildTourPilotsScreen()
{
    ItemScreen *screen;
    ShellTextItem *missions;
    ShellTextItem *kills;
    ShellTextItem *rank;
    ShellTextItem *side;
    ShellTextList *pilots;
    ShellButton *remove;
    ShellButton *accept;
    ShellButton *add;
    ShellButton *abort;
    ShellRect rect, inner, up, down, window, insignia;

    screen = new ItemScreen(this, 0x15, 6, 9, 8);
    m_screens[1] = screen;

    missions = NewLabel(m_display, 0x1d, 0x1e);
    screen->SetItem(0, missions);
    missions->SetCentered(1);
    kills = NewLabel(m_display, 0x1f, 0x20);
    screen->SetItem(1, kills);
    kills->SetCentered(1);
    rank = NewLabel(m_display, 0x21, 0x22);
    screen->SetItem(2, rank);
    rank->SetCentered(1);

    rect = Shell_PictureRect(0x16);
    inner = Shell_PictureRect(0x1c);
    up = Shell_PictureRect(0x17);
    down = Shell_PictureRect(0x19);
    window = Shell_PictureRect(0x1b);
    pilots = new ShellTextList(m_display, 0x16, 0x16, 0x17, 0x18, 0x18, 0x19, 0x1a, 0x1a, &rect, &inner, &up, &down,
                               9, 0xfe, &window);
    screen->SetItem(3, pilots);
    pilots->Select(0);

    rect = Shell_PictureRect(0x2d);
    remove = new ShellButton(2, &rect, m_display, 0x2c, 0x2d, 0x2e, 0x2f, 1);
    remove->SetBinding(0, 8, new SetStringAction(this, 0x13, g_textAreYouSureYouWantToDeleteThisCharacter), 0);
    remove->SetBinding(1, 8, new PushScreenAction(this, 0x48), 0);
    screen->SetItem(4, remove);

    rect = Shell_PictureRect(0x31);
    accept = new ShellButton(5, &rect, m_display, 0x30, 0x31, 0x32, 0x33, 1);
    accept->SetBinding(0, 8, new SelectListPilotAction(this, pilots), 0);
    accept->SetBinding(1, 8, new SideNamesAction(this), 0);
    accept->SetBinding(2, 8, new LoadModelsAction(this), 0);
    accept->SetBinding(3, 8, new RandomValueAction(this, 0x15), 0);
    accept->SetBinding(4, 8, new GotoByPilotAction(this, 2, 9, -1, 0x15, 0x15), 0);
    screen->SetItem(5, accept);

    rect = Shell_PictureRect(0x29);
    add = new ShellButton(2, &rect, m_display, 0x28, 0x29, 0x2a, 0x2b, 1);
    add->SetBinding(0, 8, new SetValueAction(this, 1, 1), 0);
    add->SetBinding(1, 8, new GotoScreenAction(this, 8), 0);
    screen->SetItem(6, add);

    rect = Shell_PictureRect(0x35);
    abort = new ShellButton(1, &rect, m_display, 0x34, 0x35, 0x36, 0x37, 1);
    abort->SetBinding(0, 8, new GotoScreenAction(this, 0), 0);
    screen->SetItem(7, abort);

    side = NewLabel(m_display, 0x24, 0x25);
    side->SetCentered(1);
    screen->SetItem(8, side);

    screen->SetBinding(0, 0, new FillPilotsAction(this, pilots, 0x29), 0);
    screen->SetBinding(1, 1, new DetachListAction(pilots), 0);
    screen->SetBinding(2, 0x13, new ScrollListAction(pilots, 1), 0x26);
    screen->SetBinding(3, 0x13, new ScrollListAction(pilots, 0), 0x28);
    screen->SetBinding(4, 2, new IfValueAction(this, 0x2a, 1, new DeletePilotAction(this, pilots)), 0);
    screen->SetBinding(5, 0x21, new EnableIfSelectedAction(pilots, accept), 0);
    screen->SetBinding(6, 0x21, new EnableIfSelectedAction(pilots, remove), 0);
    rect = Shell_PictureRect(0x26);
    insignia = Shell_PictureRect(0x27);
    screen->SetBinding(7, 0x21, new PilotPanelAction(m_display, pilots, missions, kills, rank, side, &rect, 0x26,
                                                     &insignia, 7, 0xfe), 0);
    screen->SetDefaultFocus(pilots);
}

/*
 * FUNCTION: HGSHELL 0x10145504: screen 8, the new pilot popup of tour and multiplayer (B08UNDER in B08's rectangle,
 * keeping the sound loop): the unit spinner (with the unit's insignia), the side spinner (North, and South outside
 * the story; filled when the popup opens, the units filled again when the side changes), the name field (up to 15
 * bytes, emptied on entering), Accept (the pilot made with its side and unit, written and chosen; back to the screen
 * in value 1; enabled while the name holds more than spaces) and Cancel (back to the screen in value 1).
 */
void HGApp::BuildTourNewPilotScreen()
{
    PopupScreen *screen;
    ShellPicSpin *units;
    ShellSpin *sides;
    ShellProxyItem *sidesProxy;
    ShellEditText *edit;
    ShellButton *accept;
    ShellButton *cancel;
    ShellRect rect, textRect, left, right;

    rect = Shell_PictureRect(0x1f3);
    screen = new PopupScreen(this, &rect, 0x1f2, -1, 6, 2);
    m_screens[8] = screen;

    rect = Shell_PictureRect(0x1f6);
    textRect = Shell_PictureRect(0x1f8);
    left = Shell_PictureRect(0x1fa);
    right = Shell_PictureRect(0x1fe);
    units = new ShellPicSpin(&rect, m_display, 0x1f6, 0x1f6, 0x1f9, 0x1fa, 0x1fb, 0x1fc, 0x1fd, 0x1fe, 0x1ff, 0x200,
                             &textRect, &left, &right, HgString(), HgString(), 7, 0xfe, 7, 0, 0xe3, 0x8c);
    screen->SetItem(0, units);

    rect = Shell_PictureRect(0x201);
    textRect = Shell_PictureRect(0x208);
    left = Shell_PictureRect(0x202);
    right = Shell_PictureRect(0x205);
    sides = new ShellSpin(&rect, m_display, 0x201, 0x201, 0x202, 0x203, 0x204, 0x205, 0x206, 0x207, &textRect, &left,
                          &right, HgString(), HgString(), 9, 0xfe);
    sidesProxy = new ShellProxyItem(sides, 3, &rect, 0);
    sidesProxy->SetBinding(0, 0, new FillSidesAction(this, sides, 0x29), 0);
    sidesProxy->SetBinding(1, 0, new FillUnitsAction(this, sides, units, 0x29), 0);
    sidesProxy->SetBinding(2, 8, new FillUnitsAction(this, sides, units, 0x29), 0);
    screen->SetItem(1, sidesProxy);
    screen->SetItem(2, sides);

    rect = Shell_PictureRect(0x1f4);
    textRect = Shell_PictureRect(0x1f5);
    edit = new ShellEditText(m_display, &rect, &textRect, 0x1f4, 0x1f4, 9, 0xfe, HgString(), 0xf);
    screen->SetItem(3, edit);

    rect = Shell_PictureRect(0x20a);
    accept = new ShellButton(2, &rect, m_display, 0x209, 0x20a, 0x20b, 0x20c, 1);
    accept->SetBinding(0, 8, new AddPilotAction(this, edit, sides, units, 0x29), 0);
    accept->SetBinding(1, 8, new GotoValueAction(this, 1), 0);
    screen->SetItem(4, accept);

    rect = Shell_PictureRect(0x20e);
    cancel = new ShellButton(1, &rect, m_display, 0x20d, 0x20e, 0x20f, 0x210, 1);
    cancel->SetBinding(0, 8, new GotoValueAction(this, 1), 0);
    screen->SetItem(5, cancel);

    screen->SetBinding(0, 0, new ClearEditAction(edit), 0);
    screen->SetBinding(1, 0x21, new EnableIfTextAction(edit, accept), 0);
    screen->SetDefaultFocus(edit);
}

/* a button of the squad screens (and of the base screen 0xf): each picture in its own rectangle */
ShellButton *NewSquadButton(ShellDisplay *display, int bindings, int disabled)
{
    ShellRect rect = Shell_PictureRect(disabled + 2);
    ShellRect disabledRect = Shell_PictureRect(disabled);
    ShellRect normalRect = Shell_PictureRect(disabled + 1);
    ShellRect pressedRect = Shell_PictureRect(disabled + 3);

    return new ShellButton(bindings, &rect, display, disabled, disabled + 1, disabled + 2, disabled + 3,
                           &disabledRect, &normalRect, &rect, &pressedRect, 1);
}

/*
 * FUNCTION: HGSHELL 0x1013a75a: screen 2, the tour's squad screen of faction 1 (B02UNDER, sound loop 4), with its
 * Smacker animations (B02GBSMK, B02GMSMK, B02RNSMK, B02TOSMK, B02MOSMK; display.cpp): three buttons, each
 * setting its animation going, then when the animations are done going to its screen: 3 (value 1 = 2 first), 4, and
 * back to 1.
 */
void HGApp::BuildSquadScreenNorth()
{
    static const int32_t animations[15] = {0x45, 1, 0, 0x46, 1, 0, 0x48, 4, 0, 0x49, 4, 0, 0x47, 4, 0};
    ItemScreen *screen;
    ShellButton *button;

    screen = new ItemScreen(this, 0x38, 4, 3, 1);
    m_screens[2] = screen;

    button = NewSquadButton(m_display, 3, 0x3d);
    button->SetBinding(0, 8, new AnimationModeAction(m_display, 2, 3), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 1, 2), 0);
    button->SetBinding(2, 8, new FinishAnimationsGotoAction(this, 3), 0);
    screen->SetItem(0, button);

    button = NewSquadButton(m_display, 2, 0x41);
    button->SetBinding(0, 8, new AnimationModeAction(m_display, 3, 3), 0);
    button->SetBinding(1, 8, new FinishAnimationsGotoAction(this, 4), 0);
    screen->SetItem(1, button);

    button = NewSquadButton(m_display, 2, 0x39);
    button->SetBinding(0, 8, new AnimationModeAction(m_display, 4, 3), 0);
    button->SetBinding(1, 8, new FinishAnimationsGotoAction(this, 1), 0);
    screen->SetItem(2, button);

    screen->SetBinding(0, 0, new StartAnimationsAction(m_display, animations, 5), 0);
}

/*
 * FUNCTION: HGSHELL 0x10145eff: screen 9, the tour's squad screen of faction 0 (B09UNDER, sound loop 5), with its
 * Smacker animations (B09GWSMK, B09YLSMK, B09DOSMK, B09MOSMK, B09RLSMK; display.cpp): three buttons: to screen 3 (value 1 = 9
 * first), to 4 (resource 0x223 drawn first), and back to 1.
 */
void HGApp::BuildSquadScreenSouth()
{
    static const int32_t animations[15] = {0x21f, 2, 0, 0x222, 1, 0, 0x21e, 4, 0, 0x220, 4, 0, 0x221, 4, 0};
    ItemScreen *screen;
    ShellButton *button;
    ShellRect rect;

    screen = new ItemScreen(this, 0x211, 5, 3, 1);
    m_screens[9] = screen;

    button = NewSquadButton(m_display, 3, 0x216);
    button->SetBinding(0, 8, new AnimationModeAction(m_display, 4, 3), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 1, 9), 0);
    button->SetBinding(2, 8, new FinishAnimationsGotoAction(this, 3), 0);
    screen->SetItem(0, button);

    button = NewSquadButton(m_display, 4, 0x21a);
    rect = Shell_PictureRect(0x223);
    button->SetBinding(0, 8, new DrawResourceAction(m_display, 0x223, &rect), 0);
    button->SetBinding(1, 8, new AnimationModeAction(m_display, 1, 4), 0);
    button->SetBinding(2, 8, new AnimationModeAction(m_display, 2, 3), 0);
    button->SetBinding(3, 8, new FinishAnimationsGotoAction(this, 4), 0);
    screen->SetItem(1, button);

    button = NewSquadButton(m_display, 2, 0x212);
    button->SetBinding(0, 8, new AnimationModeAction(m_display, 3, 3), 0);
    button->SetBinding(1, 8, new FinishAnimationsGotoAction(this, 1), 0);
    screen->SetItem(2, button);

    screen->SetBinding(0, 0, new StartAnimationsAction(m_display, animations, 5), 0);
}

/*
 * FUNCTION: HGSHELL 0x10147d38: screen 0x10, training (B16UNDER, sound loop 2): the territory map (B16_BASE /
 * B16NORTH / B16SOUTH under the B16MAPOV overlay), the briefing view (the text in B16BRIEF's box, the steps over
 * B16MAPBK), the list of the four training missions (0x23 .. 0x26) with the item over it that, on a key or a click,
 * takes the selected mission into value 0x1a, loads its briefing, clears the briefing box and writes the text; Play
 * (the briefing started or stopped), Accept (value 0 = 0x11, string 2 the mission's scene, then Launch) and Back (the
 * title). On entering, the same as a click on the list, and a 200 ms timer (0x16) that redraws the briefing view.
 */
void HGApp::BuildTrainingScreen()
{
    ItemScreen *screen;
    ShellTerritoryMap *map;
    ShellBriefingView *view;
    ShellTextList *missions;
    ShellProxyItem *missionsProxy;
    ShellButton *play;
    ShellButton *accept;
    ShellButton *back;
    ShellRect rect, inner, up, down, window, brief;
    int i;

    screen = new ItemScreen(this, 0x243, 2, 7, 7);
    m_screens[0x10] = screen;

    rect = Shell_PictureRect(0x25a);
    map = new ShellTerritoryMap(m_display, &rect, "B16_BASE", "B16NORTH", "B16SOUTH", 0x25b);
    screen->SetItem(0, map);

    rect = Shell_PictureRect(0x25d);
    brief = Shell_PictureRect(0x24d);
    view = new ShellBriefingView(&rect, m_display, &brief, 0x25c, 0x25b, 0x25d, 9, 0xfe, ShellEngine_Camera(),
                                 ShellEngine_ScreenRect(), ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(),
                                 map);
    screen->SetItem(1, view);

    rect = Shell_PictureRect(0x244);
    inner = Shell_PictureRect(0x24b);
    up = Shell_PictureRect(0x245);
    down = Shell_PictureRect(0x248);
    window = Shell_PictureRect(0x24c);
    missions = new ShellTextList(m_display, 0x244, 0x244, 0x245, 0x246, 0x247, 0x248, 0x249, 0x24a, &rect, &inner,
                                 &up, &down, 9, 0xfe, &window);
    for (i = 0x23; i < 0x27; i++)
        missions->AddItem(new HgString(g_shellMissions[i].title, g_shellLanguage), new int(i));
    missions->Select(0);

    missionsProxy = new ShellProxyItem(missions, 8, &rect, 0);
    missionsProxy->SetBinding(0, 0x13, new ValueFromListAction(this, missions, 0x1a), 0);
    missionsProxy->SetBinding(1, 0x13, new LoadBriefingAction(this, view, 0x1a), 0);
    missionsProxy->SetBinding(2, 0x13, new DrawResourceAction(m_display, 0x24d, &brief), 0);
    missionsProxy->SetBinding(3, 0x13, new BriefingTextAction(view), 0);
    missionsProxy->SetBinding(4, 8, new ValueFromListAction(this, missions, 0x1a), 0);
    missionsProxy->SetBinding(5, 8, new LoadBriefingAction(this, view, 0x1a), 0);
    missionsProxy->SetBinding(6, 8, new DrawResourceAction(m_display, 0x24d, &brief), 0);
    missionsProxy->SetBinding(7, 8, new BriefingTextAction(view), 0);
    screen->SetItem(2, missionsProxy);
    screen->SetItem(3, missions);

    rect = Shell_PictureRect(0x24f);
    play = new ShellButton(2, &rect, m_display, 0x24e, 0x24f, 0x250, 0x251, 1);
    play->SetBinding(0, 8, new DrawResourceAction(m_display, 0x24d, &brief), 0);
    play->SetBinding(1, 8, new BriefingToggleAction(view), 0);
    screen->SetItem(4, play);

    rect = Shell_PictureRect(0x253);
    accept = new ShellButton(3, &rect, m_display, 0x252, 0x253, 0x254, 0x255, 1);
    accept->SetBinding(0, 8, new SetValueAction(this, 0, 0x11), 0);
    accept->SetBinding(1, 8, new MissionSceneAction(this, missions, 2), 0);
    accept->SetBinding(2, 8, new LaunchAction(this), 0);
    screen->SetItem(5, accept);

    rect = Shell_PictureRect(0x257);
    back = new ShellButton(1, &rect, m_display, 0x256, 0x257, 0x258, 0x259, 1);
    back->SetBinding(0, 8, new GotoScreenAction(this, 0), 0);
    screen->SetItem(6, back);

    screen->SetBinding(0, 0, new ValueFromListAction(this, missions, 0x1a), 0);
    screen->SetBinding(1, 0, new LoadBriefingAction(this, view, 0x1a), 0);
    screen->SetBinding(2, 0, new DrawResourceAction(m_display, 0x24d, &brief), 0);
    screen->SetBinding(3, 0, new BriefingTextAction(view), 0);
    screen->SetBinding(4, 0, new SetTimerAction(m_display, 0x16, 200), 0);
    screen->SetBinding(5, 1, new KillTimerAction(m_display, 0x16), 0);
    screen->SetBinding(6, 0x16, new DrawItemAction(view), 0);
}
