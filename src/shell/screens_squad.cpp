/*
 * The squad briefing (screen 5) and the territory screen (0x3e), their items and actions (screens_squad.h), ported
 * from HGSHELL 1.2. Screen 5 is reached from the base 0xf's Briefing and the tour's screen 4's Accept
 * (screens_tourmission.cpp); its Launch writes USERSTAR.BWD with the squadmates and asks the sim for the mission.
 *
 * Values used: 0x1a the mission; 0x19 the gear marker's region; 1 the screen to come back to from 0x3e (5); 0 the
 * screen to come back to after the mission (6); 0x13 / 0x14 the squadmates (-2 / -1 none); 5 (1, for screen 7).
 * Strings: 5 the player's gear's name, 6 its file.
 *
 * Deviations (the gear view's 3D model: "Shell 3D engine"): the
 * reads of a null chosen pilot, of a squadmate number outside 0 .. 9 and of an empty spinner, which 1.2 made,
 * do nothing; the periodic actions' clock is the platform's millisecond clock (1.2: ftime).
 */
#include <cstdio>
#include <cstring>

#include "display.h"
#include "engine.h"
#include "gear.h"
#include "hgapp.h"
#include "missions.h"
#include "pilot.h"
#include "rescache.h"
#include "screens_briefing.h"
#include "screens_squad.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "text.h"

extern "C" {
#include "../platform/plat.h"
}

/* 0x100e7e82 .. 0x100e8109: the squadmates' names (0x10255290, 0x10254fa0) and "No squad-mate available"
 * (0x10254b80), made at start with the language then (0) */
const HgString g_shellMatesNorth[10] = {
    HgString("Janus", 0), HgString("Reeves", 0), HgString("Warlock", 0), HgString("Lucky", 0),
    HgString("Statistic", 0), HgString("Eagle", 0), HgString("Lynx", 0), HgString("Spike", 0),
    HgString("Nihilist", 0), HgString("Tagger", 0),
};
const HgString g_shellMatesSouth[10] = {
    HgString("Sabre", 0), HgString("Viper", 0), HgString("Stinger", 0), HgString("Hector", 0),
    HgString("Templar", 0), HgString("Mouse", 0), HgString("Pyro", 0), HgString("Gator", 0),
    HgString("Devil", 0), HgString("Raven", 0),
};
static const HgString g_textNoMateAvailable("No squad-mate available", 0);

/* 0x10094ab7: the gear view's warning (0x1024db40), made at start with language 0 */
static const HgString g_textPriorityTooLow("Your combat priority is too low to use this gear.", 0);

/* _stricmp */
static int StrICmp(const char *a, const char *b)
{
    for (;; a++, b++) {
        int ca = (unsigned char)*a;
        int cb = (unsigned char)*b;

        if (ca >= 'A' && ca <= 'Z')
            ca += 'a' - 'A';
        if (cb >= 'A' && cb <= 'Z')
            cb += 'a' - 'A';
        if (ca != cb || ca == 0)
            return ca - cb;
    }
}

static int ValidMate(int mate)
{
    return mate >= 0 && mate < 10;
}

/* ---------------------------------------------------------------- the gear list */

/* FUNCTION: HGSHELL 0x1009a07f: the spinner's fields (no prefix or suffix), the shell's display, the pilot's
 * priority not known yet */
ShellGearList::ShellGearList(const ShellRect *rect, HGApp *app, int background, int backgroundHover, int left,
                             int leftHover, int leftPressed, int right, int rightHover, int rightPressed,
                             const ShellRect *textRect, const ShellRect *leftRect, const ShellRect *rightRect,
                             int font, uint8_t color, int all)
    : m_app(app), m_all(all), m_limit(-1)
{
    m_display = app->Display();
    SetUp(rect, background, backgroundHover, left, leftHover, leftPressed, right, rightHover, rightPressed, textRect,
          leftRect, rightRect, HgString(), HgString(), font, color);
}

/* FUNCTION: HGSHELL 0x1009a28c: the gears freed, then the spinner's end (its list is empty by then) */
ShellGearList::~ShellGearList()
{
    FreeEntries();
}

/* the gears freed and the list emptied (0x1009a28c / 0x1009a38b) */
void ShellGearList::FreeEntries()
{
    if (m_entries.First() == 0)
        return;
    do {
        ShellGearEntry *entry = static_cast<ShellGearEntry *>(m_entries.Swap(nullptr));

        if (entry != nullptr) {
            delete entry->file;
            delete entry->name;
            delete entry;
        }
    } while (m_entries.Next() != 0);
    m_entries.Clear();
}

/*
 * FUNCTION: HGSHELL 0x1009b0ca: hidden, nothing; disabled, the background only; else the background (its "under the
 * pointer" picture over the text), the gear's name centred in the text rectangle's height, and both arrows (pressed
 * or under the pointer) even with a single gear.
 */
void ShellGearList::Draw()
{
    ShellGearEntry *entry;

    if (m_hidden != 0)
        return;
    if (m_enabled == 0) {
        m_display->DrawResource(m_background, &m_rect);
        return;
    }
    m_display->DrawResource(m_part == 0 ? m_backgroundHover : m_background, &m_rect);
    entry = static_cast<ShellGearEntry *>(m_entries.Get());
    if (entry != nullptr) {
        int height = m_display->FontHeight(m_font);
        int offset = (m_textRect.bottom - m_textRect.top - height) / 2;
        ShellRect place = {m_textRect.left, m_textRect.top + offset, m_textRect.right, m_textRect.bottom};
        HgString text;

        m_display->SetTextColor(m_color);
        text = m_prefix + HgString(entry->name) + m_suffix;
        m_display->DrawTextCentered(&text, &place, m_font);
        m_display->ResetTextColor();
    }
    if (m_part == 1)
        m_display->DrawResource(m_pressed == 0 ? m_leftHover : m_leftPressed, &m_leftRect);
    else
        m_display->DrawResource(m_left, &m_leftRect);
    if (m_part == 2)
        m_display->DrawResource(m_pressed == 0 ? m_rightHover : m_rightPressed, &m_rightRect);
    else
        m_display->DrawResource(m_right, &m_rightRect);
}

/* FUNCTION: HGSHELL 0x1009ab04 */
HgString ShellGearList::File()
{
    ShellGearEntry *entry;

    if (m_entries.Count() == 0)
        return HgString();
    entry = static_cast<ShellGearEntry *>(m_entries.Get());
    return HgString(*entry->file);
}

/* FUNCTION: HGSHELL 0x1009ab6c */
HgString ShellGearList::Name()
{
    ShellGearEntry *entry;

    if (m_entries.Count() == 0)
        return HgString();
    entry = static_cast<ShellGearEntry *>(m_entries.Get());
    return HgString(*entry->name);
}

/* a gear of the folder or the pack taken into the list when it has a model, is the pilot's side's and the pilot has
 * its combat priority (or the list takes them all) (the two loops of 0x1009a38b) */
static void Gears_Add(ShellList *list, const ShellGdf *gdf, const char *file, int stock, uint32_t side, int limit,
                      int all)
{
    int priority;

    if (gdf->Side() != side || gdf->extra == nullptr)
        return;
    priority = Gdf_CombatPriority(gdf);
    if (priority <= limit || all == 1) {
        ShellGearEntry *entry = new ShellGearEntry;
        char name[0x1d];

        memset(name, 0, sizeof(name));
        memcpy(name, gdf->Name(), sizeof(name) - 1);    /* +0x90 .. +0xac */
        entry->file = new HgString(file, g_shellLanguage);
        entry->name = new HgString(name, g_shellLanguage);
        entry->priority = priority;
        entry->stock = stock;
        list->InsertAfter(entry);
    }
}

/*
 * FUNCTION: HGSHELL 0x1009a38b: the list emptied, then filled for the chosen pilot (its side: faction 1 takes the
 * gears of side 0, the others side 1; its combat priority): the 25 stock gears from the pack (0x10188c86), then the
 * *.GDF files of the game's folder that are neither USERGEAR.GDF nor a stock gear's; the first gear is the current
 * one when the folder has any *.GDF file, else the last stock gear taken, as in 1.2. A gear file is freed whatever
 * its side (1.2 kept the other side's). Without a chosen pilot the list stays empty (1.2 read through it).
 */
void ShellGearList::Fill()
{
    ShellPilot *pilot;
    uint32_t side;
    uint8_t found[0x140];
    char pattern[0x20];
    uint32_t find;

    FreeEntries();
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    side = pilot->Faction() != 1 ? 1u : 0u;
    m_limit = pilot->CombatPriority(0);
    for (int i = 0; i < SHELL_STOCK_GEARS; i++) {
        char key[9];
        char ext[] = "GDF";
        char ext2[] = "GDF";
        char ext3[] = "GDF";
        uint32_t size = 0;
        void *data;
        ShellGdf *gdf;

        strncpy(key, g_shellStockGears[i], 8);
        key[8] = '\0';
        data = ShellRes_LoadPacked(key, ext, &size);
        gdf = Gdf_Parse(static_cast<const uint8_t *>(data), size);  /* 1.2 passed an unset size (gear.cpp) */
        ShellRes_Release(key, ext2);
        ShellRes_Drop(key, ext3);
        if (gdf != nullptr) {
            Gears_Add(&m_entries, gdf, key, 1, side, m_limit, m_all);
            Gdf_Free(gdf);
        }
    }
    HgString("*.GDF", g_shellLanguage).ToBytes(pattern);
    find = Plat_FileFindFirst(pattern, found);  /* _findfirst */
    if (find == PLAT_FILE_INVALID)
        return;
    do {
        const char *name = reinterpret_cast<const char *>(found + 0x2c);
        int differs = StrICmp(name, "USERGEAR.GDF");

        for (int i = 0; differs != 0 && i < SHELL_STOCK_GEARS; i++)
            differs = StrICmp(name, g_shellStockGears[i]);
        if (differs != 0) {
            ShellGdf *gdf = Gdf_Load(name);

            if (gdf != nullptr) {
                Gears_Add(&m_entries, gdf, name, 0, side, m_limit, m_all);
                Gdf_Free(gdf);
            }
        }
    } while (Plat_FileFindNext(find, found) != 0);
    Plat_FileFindClose(find);
    m_entries.First();
}

/* FUNCTION: HGSHELL 0x1009abd5 */
int ShellGearList::Priority()
{
    if (m_entries.Count() == 0)
        return -1;
    return static_cast<ShellGearEntry *>(m_entries.Get())->priority;
}

/* FUNCTION: HGSHELL 0x1009ac10: 1 when the current gear's combat priority is above the limit (0 without one) */
int ShellGearList::AboveLimit()
{
    if (m_entries.Count() == 0)
        return 0;
    return m_limit < static_cast<ShellGearEntry *>(m_entries.Get())->priority;
}

/* FUNCTION: HGSHELL 0x1009ac58 */
int ShellGearList::IsStock()
{
    if (m_entries.Count() == 0)
        return 0;
    return static_cast<ShellGearEntry *>(m_entries.Get())->stock;
}

/* FUNCTION: HGSHELL 0x1009b039: the gear with that file made the current one and the list drawn; the current one
 * kept when there is none */
void ShellGearList::SelectFile(const HgString &file)
{
    ShellListNode *saved = m_entries.Cursor();
    int found = 0;

    if (m_entries.First() == 0)
        return;
    do {
        if (static_cast<ShellGearEntry *>(m_entries.Get())->file->Differs(file) == 0) {
            found = 1;
            break;
        }
    } while (m_entries.Next() != 0);
    if (found == 0)
        m_entries.SetCursor(saved);
    else
        Draw();
}

/* FUNCTION: HGSHELL 0x1009af12: the gear with that file taken out and freed, the list drawn when it was the current
 * one; as in 1.2 the cursor is not set back after taking out another gear (it is where the removal leaves it) */
void ShellGearList::RemoveFile(const HgString &file)
{
    ShellListNode *saved = m_entries.Cursor();
    ShellGearEntry *entry = nullptr;
    int found = 0;

    if (m_entries.First() == 0)
        return;
    do {
        entry = static_cast<ShellGearEntry *>(m_entries.Get());
        if (entry->file->Differs(file) == 0) {
            found = 1;
            break;
        }
    } while (m_entries.Next() != 0);
    if (found == 0) {
        m_entries.SetCursor(saved);
        return;
    }
    {
        ShellListNode *removed = m_entries.Cursor();

        m_entries.Remove();
        delete entry->file;
        delete entry->name;
        delete entry;
        if (saved == removed)
            Draw();
    }
}

/* FUNCTION: HGSHELL 0x1009ac92: the gear of that file put before the current one when it has a model and the chosen
 * pilot has its combat priority (or the list takes them all); its side is not checked, as in 1.2. Nothing without a
 * chosen pilot (1.2 read through it). */
void ShellGearList::AddFile(const HgString &file)
{
    char name[0x14];
    ShellGdf *gdf;

    file.ToBytes(name);     /* 0x1002655e into 20 bytes, as 1.2 */
    gdf = Gdf_Load(name);
    if (gdf == nullptr)
        return;
    if (gdf->extra != nullptr && m_app->Pilot() != nullptr) {
        int limit = m_app->Pilot()->CombatPriority(0);
        int priority = Gdf_CombatPriority(gdf);

        if (priority <= limit || m_all == 1) {
            ShellGearEntry *entry = new ShellGearEntry;

            entry->file = new HgString(file);
            char text[0x1d];

            memset(text, 0, sizeof(text));
            memcpy(text, gdf->Name(), sizeof(text) - 1);   /* +0x90 .. +0xac */
            entry->name = new HgString(text, g_shellLanguage);
            entry->priority = priority;
            entry->stock = 0;
            m_entries.InsertBefore(entry);
        }
    }
    Gdf_Free(gdf);
}

/* ---------------------------------------------------------------- the squadmate spinner */

/* FUNCTION: HGSHELL 0x10076b6f: the picture spinner's fields, the side colours, and the spinner put in the ring of
 * link (before link), or alone in a ring of its own */
ShellMateSpin::ShellMateSpin(const ShellRect *rect, HGApp *app, ShellDisplay *display, int background,
                             int backgroundHover, int picture5, int left, int leftHover, int leftPressed,
                             int picture9, int right, int rightHover, int rightPressed, const ShellRect *textRect,
                             const ShellRect *leftRect, const ShellRect *rightRect, const HgString &prefix,
                             const HgString &suffix, int font, uint8_t color, uint8_t northColor, uint8_t southColor,
                             int pictureLeft, int pictureTop, int pictureRight, int pictureBottom,
                             ShellMateSpin *link)
    : ShellPicSpin(rect, display, background, backgroundHover, picture5, left, leftHover, leftPressed, picture9, right,
                   rightHover, rightPressed, textRect, leftRect, rightRect, prefix, suffix, font, color, pictureLeft,
                   pictureTop, pictureRight, pictureBottom),
      m_northColor(northColor), m_southColor(southColor), m_app(app)
{
    if (link == nullptr) {
        m_next = this;
    } else {
        ShellMateSpin *spin = link;

        m_next = link;
        while (spin->m_next != m_next)
            spin = spin->m_next;
        spin->m_next = this;
    }
}

/* whether another spinner of the ring shows the squadmate data (1.2 read an empty one's entry through null) */
int ShellMateSpin::OthersShow(int data)
{
    for (ShellMateSpin *spin = m_next; spin != this; spin = spin->m_next) {
        ShellSpinEntry *entry = static_cast<ShellSpinEntry *>(spin->m_entries.Get());

        if (entry != nullptr && entry->data == data)
            return 1;
    }
    return 0;
}

/* FUNCTION: HGSHELL 0x10077156: as the spinner's (0x10012ab6), the arrows stepping past the squadmates the others
 * show; with the arrows shown the arrow keys step too (drawn before the step, as in 1.2) */
int ShellMateSpin::Event(ShellEvent *event)
{
    int handled = 0;
    int x = (int)((uint32_t)event->data & 0xffff);
    int y = (int)((uint32_t)event->data >> 16);

    if (m_enabled == 0)
        return 0;
    switch (event->type) {
    case 5:
    case 6:
    case 7:
        HitPart(x, y);
        DrawArrows();
        break;
    case 8:
        HitPart(x, y);
        handled = 1;
        if (m_part == 1) {
            m_pressed = 1;
            StepPrev();
            Draw();
        } else if (m_part == 2) {
            m_pressed = 1;
            StepNext();
            Draw();
        }
        break;
    case 9:
        m_pressed = 0;
        Draw();
        break;
    case 0x13:
        if (m_arrows != 0) {
            switch (event->data) {
            case 0x25:
            case 0x28:
                Draw();
                StepPrev();
                handled = 1;
                break;
            case 0x26:
            case 0x27:
                Draw();
                StepNext();
                handled = 1;
                break;
            }
        }
        break;
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x10077393: disabled, nothing; else the picture spinner's drawing, its text in the side's colour
 * (faction 1 the north's) when the squadmate has a portrait */
void ShellMateSpin::Draw()
{
    ShellSpinEntry *entry;
    uint8_t saved;

    if (m_enabled == 0)
        return;
    entry = static_cast<ShellSpinEntry *>(m_entries.Get());
    saved = m_color;
    if (entry != nullptr && entry->picture >= 0) {
        ShellPilot *pilot = m_app->Pilot();

        m_color = pilot != nullptr && pilot->Faction() == 1 ? m_northColor : m_southColor;
    }
    ShellPicSpin::Draw();
    m_color = saved;
}

/* FUNCTION: HGSHELL 0x10076e2e: the squadmate data made the current one unless it is missing or another spinner
 * shows it */
void ShellMateSpin::SelectData(int data)
{
    ShellListNode *saved = m_entries.Cursor();
    ShellSpinEntry *entry;

    if (m_entries.First() == 0)
        return;
    do {
        entry = static_cast<ShellSpinEntry *>(m_entries.Get());
        if (entry->data == data)
            break;
    } while (m_entries.Next() != 0);
    if (entry->data != data || OthersShow(data))
        m_entries.SetCursor(saved);
}

/* FUNCTION: HGSHELL 0x10076f1a: round the ring of entries to the next squadmate no other spinner shows (back to the
 * same one when there is none) */
void ShellMateSpin::StepNext()
{
    ShellListNode *saved;

    if (m_entries.Count() < 2)
        return;
    saved = m_entries.Cursor();
    do {
        if (m_entries.Next() == 0)
            m_entries.First();
        if (!OthersShow(static_cast<ShellSpinEntry *>(m_entries.Get())->data))
            return;
    } while (saved != m_entries.Cursor());
}

/* FUNCTION: HGSHELL 0x10076ff7: the same backwards */
void ShellMateSpin::StepPrev()
{
    ShellListNode *saved;

    if (m_entries.Count() < 2)
        return;
    saved = m_entries.Cursor();
    do {
        if (m_entries.Prev() == 0)
            m_entries.Last();
        if (!OthersShow(static_cast<ShellSpinEntry *>(m_entries.Get())->data))
            return;
    } while (saved != m_entries.Cursor());
}

/* FUNCTION: HGSHELL 0x1007741d: plain arrows when no other squadmate can be stepped to, else the spinner's */
void ShellMateSpin::DrawArrows()
{
    if (m_hidden != 0 || m_enabled == 0 || m_arrows == 0)
        return;
    if (m_entries.Count() < 2) {
        m_display->DrawResource(m_left, &m_leftRect);
        m_display->DrawResource(m_right, &m_rightRect);
        return;
    }
    {
        ShellListNode *saved = m_entries.Cursor();

        StepPrev();
        if (saved == m_entries.Cursor()) {
            m_display->DrawResource(m_left, &m_leftRect);
            m_display->DrawResource(m_right, &m_rightRect);
        } else {
            ShellSpin::DrawArrows();
            m_entries.SetCursor(saved);
        }
    }
}

/* ---------------------------------------------------------------- the gear view */

/* FUNCTION: HGSHELL 0x1008f28f (its base 0x100be960, view3d.cpp; the part list made) */
ShellGearView::ShellGearView(HGApp *app, const ShellRect *rect, int background, void *camera, void *screenRect,
                             void *options, void *sizes, float x, float y, float z, int font, uint8_t color,
                             uint8_t blinkColor)
    : m_gdf(nullptr), m_font(font), m_color(color), m_blinkColor(blinkColor), m_priority(0), m_pilotPriority(0),
      m_blink(0)
{
    m_rect = *rect;
    m_background = background;
    m_parts = new ShellList();
    m_app = app;
    m_display = app->Display();
    m_camera = camera;
    m_screenRect = screenRect;
    m_options = options;
    m_screenSizes = sizes;
    memcpy(&m_place[0], &x, 4);
    memcpy(&m_place[1], &y, 4);
    memcpy(&m_place[2], &z, 4);
}

/* 0x10094b00 (the gear file is freed: 1.2 left a loaded one when the view went) */
ShellGearView::~ShellGearView()
{
    Gdf_Free(m_gdf);
}

/* FUNCTION: HGSHELL 0x1008f4c3: shown, with the chosen pilot's combat priority (0 without one; 1.2 read through
 * it) */
void ShellGearView::Enter()
{
    ShellPilot *pilot;

    ShellItem::Enter();
    pilot = m_app->Pilot();
    m_pilotPriority = pilot != nullptr ? pilot->CombatPriority(0) : 0;
}

/*
 * FUNCTION: HGSHELL 0x1008f502: the 3D view (0x100c5013: the background, the model, the picked part), the camera's
 * light level 5 meanwhile (a dark gear) when the gear needs more combat priority than the pilot has; then, with a
 * gear loaded: in that case the warning centred in the view (the blink colour while blinking), else its weapons'
 * names (parts of kind 5 .. 10, each through the text table) one under the other, closer together when they would
 * not fit.
 */
void ShellGearView::Draw()
{
    int16_t level = 0;

    if (m_pilotPriority < m_priority) {
        const int16_t dark = 5;

        memcpy(&level, static_cast<uint8_t *>(m_camera) + 0x2a, 2);
        memcpy(static_cast<uint8_t *>(m_camera) + 0x2a, &dark, 2);
    }
    ShellView3D::Draw();
    if (m_pilotPriority < m_priority)
        memcpy(static_cast<uint8_t *>(m_camera) + 0x2a, &level, 2);
    if (m_gdf == nullptr)
        return;
    if (m_pilotPriority < m_priority) {
        HgString text = g_textPriorityTooLow;

        m_display->SetTextColor(m_blink == 0 ? m_color : m_blinkColor);
        m_display->DrawTextCentered(&text, &m_rect, m_font);
    } else {
        int count = m_gdf->PartCount();
        ShellRect rect = m_rect;
        int line = m_display->FontHeight(m_font);
        int weapons = 0;
        int height;

        m_display->SetTextColor(m_color);
        for (int i = 0; i < count; i++) {
            int type = m_gdf->PartType(i);

            if (type >= 0 && type < SHELL_PART_TYPES && g_shellPartTypes[type].kind > 4 &&
                g_shellPartTypes[type].kind < 0xb)
                weapons++;
        }
        height = m_rect.bottom - m_rect.top + 1;
        if (weapons * line - height != 0 && height <= weapons * line)
            line = height / weapons;
        for (int i = 0; i < count; i++) {
            int type = m_gdf->PartType(i);

            if (type >= 0 && type < SHELL_PART_TYPES && g_shellPartTypes[type].kind > 4 &&
                g_shellPartTypes[type].kind < 0xb) {
                HgString text(Text_Lookup(g_shellText, g_shellPartTypes[type].name), g_shellLanguage);

                m_display->DrawTextInRect(&text, &rect, m_font);
                rect.top += line;
            }
        }
    }
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x1008f4f3 */
int ShellGearView::HitTest(int x, int y)
{
    (void)x;
    (void)y;
    return 0;
}

/* FUNCTION: HGSHELL 0x1008f81d: the gear of the file (cut at its '.') loaded, its combat priority kept and its model
 * built (0x100c0a61) */
void ShellGearView::Load(const HgString *file)
{
    char name[0x20];
    char *dot;
    ShellGdf *gdf;

    Unload();
    memset(name, 0, sizeof(name));
    strncpy(name, file->ToBytes(), sizeof(name) - 1);   /* 1.2: the whole string into 32 bytes */
    dot = strchr(name, '.');
    if (dot != nullptr)
        *dot = '\0';
    gdf = Gdf_Load(name);
    if (gdf != nullptr) {
        m_priority = Gdf_CombatPriority(gdf);
        BuildModel(gdf);
        m_gdf = gdf;
    }
}

/* FUNCTION: HGSHELL 0x1008f8a9: the model dropped (0x100c0c6a), the gear freed, the warning not blinking */
void ShellGearView::Unload()
{
    ShellView3D::Unload();
    if (m_gdf != nullptr) {
        Gdf_Free(m_gdf);
        m_gdf = nullptr;
    }
    m_blink = 0;
}

/* ---------------------------------------------------------------- the Launch button */

/* FUNCTION: HGSHELL 0x10094b70 (its base 0x1000f610 with the button's fields; no present on a press) */
ShellLaunchButton::ShellLaunchButton(int bindings, const ShellRect *rect, ShellDisplay *display, int disabledPicture,
                                     int normalPicture, int hoverPicture, int pressedPicture, ShellGearView *view,
                                     int timer, int period)
    : ShellButton(bindings, rect, display, disabledPicture, normalPicture, hoverPicture, pressedPicture, 0),
      m_view(view), m_timer(timer), m_period(period), m_timerOn(0)
{
}

/* FUNCTION: HGSHELL 0x10094ce6: its timer stopped (1.2 KillTimer on the shell's window, the shell's own here) */
void ShellLaunchButton::Leave()
{
    if (m_timerOn != 0) {
        Shell_KillTimer(m_timer);
        m_timerOn = 0;
    }
    ShellBoundItem::Leave();
}

/* FUNCTION: HGSHELL 0x10094d2e: enabled, a button; disabled, the pointer coming over starts its timer, leaving
 * stops it and the gear view's blinking, and each timer event blinks the gear view's warning */
int ShellLaunchButton::Event(ShellEvent *event)
{
    int handled = 0;

    if (m_shown == 0)
        return 0;
    if (m_enabled == 0) {
        if (event->type == 5) {
            m_hover = 1;
            Shell_SetTimer(m_timer, (uint32_t)m_period);
            m_timerOn = 1;
        } else if (event->type == 7) {
            m_hover = 0;
            Shell_KillTimer(m_timer);
            m_view->SetBlink(0);
            m_timerOn = 0;
        } else if (event->type == m_timer) {
            m_view->ToggleBlink();
        }
    } else {
        handled = ShellButton::Event(event);
    }
    return handled;
}

/* ---------------------------------------------------------------- actions */

/* FUNCTION: HGSHELL 0x100e8d0a */
GotoByModeAction::GotoByModeAction(HGApp *app, int tour, int story, int multi)
    : m_app(app), m_tour(tour), m_story(story), m_multi(multi)
{
}

/* FUNCTION: HGSHELL 0x100e8df7: story, tour or multiplayer's screen. Nothing without a chosen pilot (1.2 read
 * through it), nor for a screen below 0 (multiplayer's -1 here: 1.2 read before its screen table) */
void GotoByModeAction::Run()
{
    ShellPilot *pilot;
    int screen;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    switch (pilot->Mode()) {
    case 0:
        screen = m_story;
        break;
    case 1:
        screen = m_tour;
        break;
    case 2:
        screen = m_multi;
        break;
    default:
        return;
    }
    if (screen >= 0)
        m_app->Goto(screen);
}

/* FUNCTION: HGSHELL 0x10016e4a */
FlushClicksAction::FlushClicksAction(ShellDisplay *display) : m_display(display) {}

/* FUNCTION: HGSHELL 0x10016e90 */
void FlushClicksAction::Run()
{
    if (m_enabled != 0)
        Shell_FlushClicks();
}

/* FUNCTION: HGSHELL 0x100ffbc3 */
BriefingStopAction::BriefingStopAction(ShellBriefingView *view) : m_view(view) {}

/* FUNCTION: HGSHELL 0x100ffc09 */
void BriefingStopAction::Run()
{
    if (m_enabled != 0)
        m_view->Stop();
}

/* FUNCTION: HGSHELL 0x100e9290 */
TerritoryAction::TerritoryAction(HGApp *app, ShellTerritoryMap *map, int value)
    : m_app(app), m_map(map), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100e939f: 0x10112935 (ShellPilot::Territory, then the map's SetControl); nothing without a
 * chosen pilot (1.2 read through it) */
void TerritoryAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot != nullptr)
        m_map->SetControl(pilot->Territory(m_app->Value(m_value)));
}

/* FUNCTION: HGSHELL 0x10106ac0 */
MarkerAction::MarkerAction(HGApp *app, int value, ShellTerritoryMap *map) : m_app(app), m_value(value), m_map(map)
{
}

/* FUNCTION: HGSHELL 0x10106b18 */
void MarkerAction::Run()
{
    if (m_enabled != 0)
        m_map->SetMarker(m_app->Value(m_value));
}

/* FUNCTION: HGSHELL 0x10106b69 */
ModeGateAction::ModeGateAction(HGApp *app, int mode, int want, ShellAction *action)
    : m_app(app), m_mode(mode), m_action(action), m_want(want)
{
}

/* FUNCTION: HGSHELL 0x10106bae */
ModeGateAction::~ModeGateAction()
{
    delete m_action;
}

/* FUNCTION: HGSHELL 0x10106c26 (nothing without a chosen pilot; 1.2 read through it) */
void ModeGateAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot != nullptr && (pilot->Mode() == m_mode ? 1 : 0) == m_want)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x1010eaef (pairNode; 0x1010e420) */
PeriodicAction::PeriodicAction(int period, ShellAction *action)
    : m_period(period), m_seconds(0), m_ms(0), m_running(0), m_action(action)
{
}

/* FUNCTION: HGSHELL 0x1010eb2c */
PeriodicAction::~PeriodicAction()
{
    delete m_action;
}

/* FUNCTION: HGSHELL 0x1010eba4: while started, the action run when more than the period has gone since the last
 * run (1.2: ftime's seconds and milliseconds; the platform's millisecond clock here, kept in m_ms) */
void PeriodicAction::Run()
{
    uint32_t now;

    if (m_enabled == 0 || m_running == 0)
        return;
    now = Plat_TicksMs();
    if (m_period < (int32_t)(now - (uint32_t)m_ms)) {
        m_action->Run();
        m_ms = (int32_t)now;
    }
}

/* FUNCTION: HGSHELL 0x1010e48f */
void PeriodicAction::Start()
{
    m_running = 1;
    m_ms = (int32_t)Plat_TicksMs();
}

/* FUNCTION: HGSHELL 0x1010e4cb */
void PeriodicAction::Stop()
{
    m_running = 0;
}

/* FUNCTION: HGSHELL 0x1010e547 */
StartPeriodicAction::StartPeriodicAction(PeriodicAction *first, PeriodicAction *second)
    : m_actions{first, second, nullptr, nullptr}
{
}

/* FUNCTION: HGSHELL 0x1010e635 (run whether enabled or not, as in 1.2) */
void StartPeriodicAction::Run()
{
    for (PeriodicAction *action : m_actions)
        if (action != nullptr)
            action->Start();
}

/* FUNCTION: HGSHELL 0x1010e58e */
StartPeriodicAction::StartPeriodicAction(PeriodicAction *first, PeriodicAction *second, PeriodicAction *third)
    : m_actions{first, second, third, nullptr}
{
}

/* FUNCTION: HGSHELL 0x1010e7d2 */
StopPeriodicAction::StopPeriodicAction(PeriodicAction *first, PeriodicAction *second)
    : m_actions{first, second, nullptr, nullptr}
{
}

/* FUNCTION: HGSHELL 0x1010e819 */
StopPeriodicAction::StopPeriodicAction(PeriodicAction *first, PeriodicAction *second, PeriodicAction *third)
    : m_actions{first, second, third, nullptr}
{
}

/* FUNCTION: HGSHELL 0x1010e8c0 */
void StopPeriodicAction::Run()
{
    for (PeriodicAction *action : m_actions)
        if (action != nullptr)
            action->Stop();
}

/* FUNCTION: HGSHELL 0x100f095e */
FillGearsAction::FillGearsAction(ShellGearList *list) : m_list(list) {}

/* FUNCTION: HGSHELL 0x100f09a4 */
void FillGearsAction::Run()
{
    if (m_enabled != 0)
        m_list->Fill();
}

/* FUNCTION: HGSHELL 0x100f0d6a */
PilotGearStringAction::PilotGearStringAction(HGApp *app, int string) : m_app(app), m_string(string) {}

/* FUNCTION: HGSHELL 0x100f0db9 (nothing without a chosen pilot; 1.2 read through it) */
void PilotGearStringAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot != nullptr)
        m_app->SetString(m_string, *pilot->Name2());
}

/* FUNCTION: HGSHELL 0x100fbfaf */
SelectGearAction::SelectGearAction(HGApp *app, int string, ShellGearList *list)
    : m_app(app), m_string(string), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fc007 */
void SelectGearAction::Run()
{
    if (m_enabled != 0 && m_app->HasString(m_string))
        m_list->SelectFile(*m_app->String(m_string));
}

/* FUNCTION: HGSHELL 0x100f13e5 */
TurnGearAction::TurnGearAction(ShellGearView *view, int a, float b, int c) : m_view(view), m_a(a), m_b(b), m_c(c)
{
}

/* FUNCTION: HGSHELL 0x100f1446 */
void TurnGearAction::Run()
{
    if (m_enabled != 0)
        m_view->Turn(m_a, m_b, m_c);
}

/* FUNCTION: HGSHELL 0x100efa17 */
MateGearAction::MateGearAction(HGApp *app, ShellMateSpin *spin, ShellGearList *list)
    : m_app(app), m_spin(spin), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100efa6f: no squadmate (-2 / -1): the list disabled and drawn; else enabled, showing the
 * squadmate's gear, which becomes the list's current one when the squadmate has none yet. A squadmate number
 * outside 0 .. 9, an empty spinner or no chosen pilot (1.2 read through them) change nothing more. */
void MateGearAction::Run()
{
    ShellPilot *pilot;
    int mate;
    HgString gear;

    if (m_enabled == 0 || m_spin->Count() == 0)
        return;
    mate = m_spin->CurrentEntryData();
    if (mate == -2 || mate == -1) {
        m_list->Disable();
        m_list->Draw();
        return;
    }
    m_list->Enable();
    pilot = m_app->Pilot();
    if (pilot == nullptr || !ValidMate(mate))
        return;
    gear = *pilot->MateGear(mate);
    if (gear.Length() == 0) {
        gear = m_list->File();
        pilot->SetMateGear(mate, gear);
    }
    m_list->SelectFile(gear);
}

/* FUNCTION: HGSHELL 0x100efbb3 */
StoreMateGearAction::StoreMateGearAction(HGApp *app, ShellMateSpin *spin, ShellGearList *list)
    : m_app(app), m_spin(spin), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100efc0b (see MateGearAction for what 1.2 read through) */
void StoreMateGearAction::Run()
{
    ShellPilot *pilot;
    int mate;

    if (m_enabled == 0 || m_spin->Count() == 0)
        return;
    mate = m_spin->CurrentEntryData();
    pilot = m_app->Pilot();
    if (mate != -2 && mate != -1 && pilot != nullptr && ValidMate(mate))
        pilot->SetMateGear(mate, m_list->File());
}

/* FUNCTION: HGSHELL 0x100ef4f6 */
FillMatesAction::FillMatesAction(HGApp *app, ShellMateSpin *spin1, ShellMateSpin *spin2, ShellGearList *list1,
                                 ShellGearList *list2)
    : m_app(app), m_spin1(spin1), m_spin2(spin2), m_list1(list1), m_list2(list2), m_lastPilot(nullptr),
      m_lastMask(0)
{
}

/*
 * FUNCTION: HGSHELL 0x100ef574: when the chosen pilot or the briefing's squadmate bits (+0x2316) changed since the
 * last fill, both spinners emptied and filled:
 *   - no bits: "No squad-mate available" in both (numbers -2 and -1), both disabled;
 *   - bit 0 (none can be chosen): "No squadmate" (-2, -1) first in each, then the squadmates;
 *   - a single squadmate bit: the north's name and portrait of that squadmate in the first (whatever the side, as
 *     in 1.2), "No squadmate" (-1) in the second;
 *   - else the squadmates whose bit is set and whose record (ShellPilot::MateRecord) allows them, by side (north's
 *     names and portraits 0x11d / 0x128 + n for faction 1, south's 0x133 / 0x13e + n); a spinner left empty gets
 *     "No squad-mate available" and is disabled.
 * Without bit 0 each spinner then steps to a squadmate the other does not show and its gear list shows that
 * squadmate's gear; with it both start on "none". Nothing without a chosen pilot, and a gear list is not set for a
 * number outside 0 .. 9 (1.2 read through both).
 */
void FillMatesAction::Run()
{
    const uint8_t *briefing;
    ShellPilot *pilot;
    uint32_t mask;
    int faction;
    int single;

    if (m_enabled == 0)
        return;
    briefing = m_app->Briefing();
    pilot = m_app->Pilot();
    memcpy(&mask, briefing + 0x2316, 4);
    if (m_lastPilot == pilot && m_lastMask == mask)
        return;
    m_lastPilot = pilot;
    m_lastMask = mask;
    if (pilot == nullptr)
        return;
    faction = pilot->Faction();
    m_spin1->Clear();
    m_spin2->Clear();
    if (mask == 0) {
        m_spin1->AddPicture(g_textNoMateAvailable, -2, -1);
        m_spin2->AddPicture(g_textNoMateAvailable, -1, -1);
        m_spin1->Disable();
        m_spin2->Disable();
    } else {
        single = 0;
        if ((mask & 1) == 0) {
            if ((mask & (mask - 1)) == 0) {
                int n = 0;

                for (; mask != 2; mask >>= 1)
                    n++;
                if (ValidMate(n))
                    m_spin1->AddPicture(g_shellMatesNorth[n], n, n + 0x11d);
                else    /* a bit past the ten squadmates: 1.2 read past the names */
                    m_spin1->AddPicture(g_textNoMateAvailable, -2, -1);
                m_spin2->AddPicture(HgString("No squadmate", g_shellLanguage), -1, -1);
                single = 1;
            }
        } else {
            m_spin1->AddPicture(HgString("No squadmate", g_shellLanguage), -2, -1);
            m_spin2->AddPicture(HgString("No squadmate", g_shellLanguage), -1, -1);
        }
        m_spin1->Enable();
        m_spin2->Enable();
        if (single == 0) {
            for (int i = 0; i < 10; i++) {
                int32_t record[5];

                if ((mask & (1u << (i + 1))) == 0)
                    continue;
                pilot->MateRecord(i, record);
                if (record[0] == 0)
                    continue;
                if (faction == 1) {
                    m_spin1->AddPicture(g_shellMatesNorth[i], i, i + 0x11d);
                    m_spin2->AddPicture(g_shellMatesNorth[i], i, i + 0x128);
                } else {
                    m_spin1->AddPicture(g_shellMatesSouth[i], i, i + 0x133);
                    m_spin2->AddPicture(g_shellMatesSouth[i], i, i + 0x13e);
                }
            }
            if (m_spin1->Count() == 0) {
                m_spin1->AddPicture(g_textNoMateAvailable, -2, -1);
                m_spin1->Disable();
            }
            if (m_spin2->Count() == 0) {
                m_spin2->AddPicture(g_textNoMateAvailable, -1, -1);
                m_spin2->Disable();
            }
        }
    }
    if ((mask & 1) == 0) {
        int mate;

        m_spin1->StepNext();
        m_spin2->StepNext();
        mate = m_spin1->Count() != 0 ? m_spin1->CurrentEntryData() : -2;
        if (ValidMate(mate))
            m_list1->SelectFile(*pilot->MateGear(mate));
        mate = m_spin2->Count() != 0 ? m_spin2->CurrentEntryData() : -1;
        if (ValidMate(mate))
            m_list2->SelectFile(*pilot->MateGear(mate));
    } else {
        m_spin1->SelectData(-2);
        m_spin2->SelectData(-1);
    }
}

/* FUNCTION: HGSHELL 0x100fcae1 */
LaunchCheckAction::LaunchCheckAction(HGApp *app, ShellGearList *list, ShellButton *launch)
    : m_app(app), m_list(list), m_launch(launch)
{
}

/* FUNCTION: HGSHELL 0x100fcb39 (disabled without a chosen pilot; 1.2 read through it) */
void LaunchCheckAction::Run()
{
    ShellPilot *pilot;
    int priority;

    if (m_enabled == 0)
        return;
    priority = m_list->Priority();
    pilot = m_app->Pilot();
    if (priority != -1 && pilot != nullptr && priority <= pilot->CombatPriority(0)) {
        m_launch->Enable(-1);
        return;
    }
    m_launch->Disable(-1);
}

/* FUNCTION: HGSHELL 0x100fbe4d */
StockCheckAction::StockCheckAction(ShellGearList *list, ShellButton *button) : m_list(list), m_button(button) {}

/* FUNCTION: HGSHELL 0x100fbe9c */
void StockCheckAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_list->IsStock() == 0)
        m_button->Enable(-1);
    else
        m_button->Disable(-1);
}

/* FUNCTION: HGSHELL 0x100f0871 */
PilotGearAction::PilotGearAction(HGApp *app, ShellGearList *list) : m_app(app), m_list(list) {}

/* FUNCTION: HGSHELL 0x100f08c0 (nothing without a chosen pilot; 1.2 read through it) */
void PilotGearAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot != nullptr)
        pilot->SetName2(m_list->File());
}

/* FUNCTION: HGSHELL 0x100fbbb8 */
GearNameStringAction::GearNameStringAction(HGApp *app, int string, ShellGearList *list)
    : m_app(app), m_string(string), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fbc10 */
void GearNameStringAction::Run()
{
    if (m_enabled != 0)
        m_app->SetString(m_string, m_list->Name());
}

/* FUNCTION: HGSHELL 0x100fbcae */
GearFileStringAction::GearFileStringAction(HGApp *app, int string, ShellGearList *list)
    : m_app(app), m_string(string), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fbd06 */
void GearFileStringAction::Run()
{
    if (m_enabled != 0)
        m_app->SetString(m_string, m_list->File());
}

/* FUNCTION: HGSHELL 0x100fbda4 */
RemoveGearAction::RemoveGearAction(HGApp *app, int string, ShellGearList *list)
    : m_app(app), m_string(string), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100fbdfc (nothing without the string; 1.2 read through it) */
void RemoveGearAction::Run()
{
    if (m_enabled != 0 && m_app->HasString(m_string))
        m_list->RemoveFile(*m_app->String(m_string));
}

/* FUNCTION: HGSHELL 0x100fbf06 */
DeleteGearFileAction::DeleteGearFileAction(HGApp *app, int string) : m_app(app), m_string(string) {}

/* FUNCTION: HGSHELL 0x100fbf55: DeleteFileA of the string (Plat_FileDelete; nothing without the string, 1.2 read
 * through it) */
void DeleteGearFileAction::Run()
{
    if (m_enabled != 0 && m_app->HasString(m_string))
        Plat_FileDelete(m_app->String(m_string)->ToBytes());
}

/* FUNCTION: HGSHELL 0x100f16ae */
LoadGearAction::LoadGearAction(HGApp *app, ShellView3D *view, int string)
    : m_app(app), m_view(view), m_string(string)
{
}

/* FUNCTION: HGSHELL 0x100f1706 */
void LoadGearAction::Run()
{
    if (m_enabled != 0 && m_app->HasString(m_string))
        m_view->Load(m_app->String(m_string));
}

/* FUNCTION: HGSHELL 0x100f17ab */
ReloadGearAction::ReloadGearAction(HGApp *app, ShellView3D *view, int string)
    : m_app(app), m_view(view), m_string(string)
{
}

/* FUNCTION: HGSHELL 0x100f1873: the string gone, the view emptied (when it held a gear); else the view loads the
 * string's gear when it differs from the last; the view drawn either way it changed */
void ReloadGearAction::Run()
{
    if (m_enabled == 0)
        return;
    if (!m_app->HasString(m_string)) {
        HgString empty;

        if (m_last.Differs(empty) != 0) {
            m_last = empty;
            m_view->Unload();
            m_view->Draw();
        }
    } else if (m_last.Differs(*m_app->String(m_string)) != 0) {
        m_last = *m_app->String(m_string);
        m_view->Load(&m_last);
        m_view->Draw();
    }
}

/* FUNCTION: HGSHELL 0x1001c505 */
SpinValueAction::SpinValueAction(ShellApp *app, ShellSpin *spin, int value) : m_app(app), m_spin(spin), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x1001c55d (nothing for an empty spinner; 1.2 read through its null entry) */
void SpinValueAction::Run()
{
    if (m_enabled != 0 && m_spin->Count() != 0)
        m_app->SetValue(m_value, m_spin->CurrentData());
}

/* FUNCTION: HGSHELL 0x100e962d */
BriefingLabelsAction::BriefingLabelsAction(HGApp *app, int value, int font, uint8_t color, int left, int top,
                                           int width, int height, int draw)
    : m_app(app), m_font(font), m_value(value), m_color(color), m_left(left), m_top(top), m_height(height),
      m_width(width), m_draw(draw)
{
}

/* FUNCTION: HGSHELL 0x100e9747: the mission's briefing read (the random mission 0x22 keeps the record), then drawn
 * (Reset); nothing when it cannot be read or the mission is outside the table (1.2 read past it) */
void BriefingLabelsAction::Run()
{
    int mission;

    if (m_enabled == 0)
        return;
    mission = m_app->Value(m_value);
    if (mission != 0x22) {
        if (mission < 0 || mission >= SHELL_MISSION_COUNT)
            return;
        if (Briefing_Read(g_shellMissions[mission].briefing, m_app->Briefing()) == 0)
            return;
    }
    Reset();
}

/*
 * FUNCTION: HGSHELL 0x100e97ee: the briefing's title (+0x1f16) in its rectangle (+0x1f06 .. +0x1f12, fractions of the
 * area), then each map label (+0x1d04 of them, 0x33 bytes from +0x1d08: x and y fractions, the SHP picture's name at
 * +8, the text at +0x15) drawn: its picture with its corner at the point (fractions of the area's size, without
 * its corner, as in 1.2), the text after the picture, its foot on the picture's. The fractions are taken as 1.2's
 * x87 did (the int times the float, then truncated). Labels past the record's ten are not read (1.2 read on).
 */
void BriefingLabelsAction::Reset()
{
    ShellDisplay *display;
    const uint8_t *briefing;
    float f[4];
    ShellRect rect;
    int32_t count;

    if (m_armed == 0)
        return;
    display = m_app->Display();
    briefing = m_app->Briefing();
    memcpy(f, briefing + 0x1f06, sizeof(f));
    rect.left = m_left + (int32_t)((double)m_width * (double)f[0]);
    rect.top = m_top + (int32_t)((double)m_height * (double)f[1]);
    rect.right = m_left + (int32_t)((double)m_width * (double)f[2]);
    rect.bottom = m_top + (int32_t)((double)m_height * (double)f[3]);
    display->SetTextColor(m_color);
    if (m_draw != 0) {
        HgString title(reinterpret_cast<const char *>(briefing + 0x1f16), g_shellLanguage);

        display->DrawTextInRect(&title, &rect, m_font);
    }
    memcpy(&count, briefing + 0x1d04, 4);
    if (count > (0x1f06 - 0x1d08) / 0x33)
        count = (0x1f06 - 0x1d08) / 0x33;
    for (int i = 0; i < count; i++) {
        const uint8_t *label = briefing + 0x1d08 + i * 0x33;
        char name[0xe];
        float x, y;
        int32_t point[2];
        int width = 0;
        int height = 0;
        int textWidth;
        int fontHeight;

        memcpy(&x, label, 4);
        memcpy(&y, label + 4, 4);
        point[0] = (int32_t)((double)m_width * (double)x);
        point[1] = (int32_t)((double)m_height * (double)y);
        memset(name, 0, sizeof(name));
        memcpy(name, label + 8, sizeof(name) - 1);
        display->DrawPictureAt(name, "SHP", point);
        display->PictureSize(name, "SHP", &width, &height);
        {
            char textBytes[0x1f];
            HgString text;

            memset(textBytes, 0, sizeof(textBytes));
            memcpy(textBytes, label + 0x15, sizeof(textBytes) - 1);
            text = HgString(textBytes, g_shellLanguage);     /* 0x100263e7 */
            textWidth = display->TextWidth(m_font, &text);
            fontHeight = display->FontHeight(m_font);
            rect.left = point[0] + width + 1;
            rect.top = point[1] + height - fontHeight;
            rect.right = point[0] + width + 2 + textWidth;
            rect.bottom = point[1] + height;
            if (m_draw != 0)
                display->DrawTextInRect(&text, &rect, m_font);
        }
    }
    display->ResetTextColor();
}

/* ---------------------------------------------------------------- the screens */

/*
 * FUNCTION: HGSHELL 0x1013c185: screen 5, the squad briefing (B05UNDER, sound loop 2, 20 items, 23 bindings):
 *   - the gear view (0xd5) with the player's gear; the player's gear list (0x100, all the gears the pilot may use)
 *     with Delete (0x118, a gear file of the folder only) and the two squadmates' spinners (0xea, 0xf5) and gear
 *     lists (0x108, 0x110);
 *   - the territory map (0x148) and the briefing view (0x14b, its text in 0x14f) with Play (0xe2), and Map (0xe6:
 *     value 1 = 5, screen 0x3e);
 *   - Back (0xda: the base 0xf in the story, the tour's screen 4), Gear (0xd6: values 1 = 5, 5 = 1, screen 7, the
 *     gear editor, screens_editor.cpp) and Launch (0xde, enabled while the pilot has the gear's combat priority:
 *     value 0 = 6, the pilot's gear, the squadmates into values 0x13 / 0x14, USERSTAR.BWD written, the pilot's
 *     mission set, then the mission asked of the sim).
 * On entering: the lists filled, the spinners filled for the briefing, the player's gear (string 6, string 5 its
 * name) chosen and loaded, the briefing loaded and its text drawn, the territory shown, the gear view redrawn at
 * every pass of the loop (and turned), the briefing view at every timer 0x16 event.
 */
void HGApp::BuildSquadBriefingScreen()
{
    ItemScreen *screen;
    ShellGearView *view;
    ShellGearList *mateGears1;
    ShellGearList *mateGears2;
    ShellGearList *gears;
    ShellProxyItem *mateGears1Proxy;
    ShellProxyItem *mateGears2Proxy;
    ShellProxyItem *gearsProxy;
    ShellMateSpin *mates1;
    ShellMateSpin *mates2;
    ShellProxyItem *mates1Proxy;
    ShellProxyItem *mates2Proxy;
    ShellButton *button;
    ShellButton *remove;
    ShellLaunchButton *launch;
    ShellTerritoryMap *map;
    ShellBriefingView *briefing;
    ShellBoundItem *timer;
    PeriodicAction *turn;
    PeriodicAction *redraw;
    ShellRect rect, text, left, right, empty = {0, 0, 0, 0};

    screen = new ItemScreen(this, 0xd4, 2, 0x14, 0x17);
    m_screens[5] = screen;

    rect = Shell_PictureRect(0xd5);
    view = new ShellGearView(this, &rect, 0xd5, ShellEngine_Camera(), ShellEngine_ScreenRect(),
                             ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(), 0.0f, 50.0f, 500.0f, 9, 0xfe, 7);
    screen->SetItem(0, view);

    rect = Shell_PictureRect(0x108);
    text = Shell_PictureRect(0x109);
    left = Shell_PictureRect(0x10a);
    right = Shell_PictureRect(0x10d);
    mateGears1 = new ShellGearList(&rect, this, 0x108, 0x108, 0x10a, 0x10b, 0x10c, 0x10d, 0x10e, 0x10f, &text, &left,
                                   &right, 9, 0xfe, 0);
    mateGears1Proxy = new ShellProxyItem(mateGears1, 1, &rect, 0);

    rect = Shell_PictureRect(0x110);
    text = Shell_PictureRect(0x111);
    left = Shell_PictureRect(0x112);
    right = Shell_PictureRect(0x115);
    mateGears2 = new ShellGearList(&rect, this, 0x110, 0x110, 0x112, 0x113, 0x114, 0x115, 0x116, 0x117, &text, &left,
                                   &right, 9, 0xfe, 0);
    mateGears2Proxy = new ShellProxyItem(mateGears2, 1, &rect, 0);

    rect = Shell_PictureRect(0xea);
    text = Shell_PictureRect(0xec);
    left = Shell_PictureRect(0xee);
    right = Shell_PictureRect(0xf2);
    mates1 = new ShellMateSpin(&rect, this, m_display, 0xea, 0xea, 0xed, 0xee, 0xef, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4,
                               &text, &left, &right, HgString(), HgString(), 9, 0xfe, 0xfe, 0xfe, 6, 4, 0x8a, 0x5a,
                               nullptr);
    mates1Proxy = new ShellProxyItem(mates1, 1, &rect, 0);
    mates1Proxy->SetBinding(0, 8, new MateGearAction(this, mates1, mateGears1), 0);

    rect = Shell_PictureRect(0xf5);
    text = Shell_PictureRect(0xf7);
    left = Shell_PictureRect(0xf9);
    right = Shell_PictureRect(0xfd);
    mates2 = new ShellMateSpin(&rect, this, m_display, 0xf5, 0xf5, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff,
                               &text, &left, &right, HgString(), HgString(), 9, 0xfe, 0xfe, 0xfe, 6, 4, 0x8a, 0x5a,
                               mates1);
    mates2Proxy = new ShellProxyItem(mates2, 1, &rect, 0);
    mates2Proxy->SetBinding(0, 8, new MateGearAction(this, mates2, mateGears2), 0);

    mateGears1Proxy->SetBinding(0, 8, new StoreMateGearAction(this, mates1, mateGears1), 0);
    mateGears2Proxy->SetBinding(0, 8, new StoreMateGearAction(this, mates2, mateGears2), 0);
    screen->SetItem(1, mateGears1Proxy);
    screen->SetItem(2, mateGears1);
    screen->SetItem(3, mateGears2Proxy);
    screen->SetItem(4, mateGears2);
    screen->SetItem(5, mates1Proxy);
    screen->SetItem(6, mates1);
    screen->SetItem(7, mates2Proxy);
    screen->SetItem(8, mates2);

    rect = Shell_PictureRect(0xdb);
    button = new ShellButton(1, &rect, m_display, 0xda, 0xdb, 0xdc, 0xdd, 1);
    button->SetBinding(0, 8, new GotoByModeAction(this, 4, 0xf, -1), 0);
    screen->SetItem(9, button);

    rect = Shell_PictureRect(0x148);
    map = new ShellTerritoryMap(m_display, &rect, "B05_BASE", "B05NORTH", "B05SOUTH", 0x149);
    screen->SetItem(10, map);

    rect = Shell_PictureRect(0x14b);
    text = Shell_PictureRect(0x14f);
    briefing = new ShellBriefingView(&rect, m_display, &text, 0x14a, 0x149, 0x14b, 9, 0xfe, ShellEngine_Camera(),
                                     ShellEngine_ScreenRect(), ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(),
                                     map);
    screen->SetItem(0xb, briefing);

    rect = Shell_PictureRect(0xe3);
    button = new ShellButton(1, &rect, m_display, 0xe2, 0xe3, 0xe4, 0xe5, 1);
    button->SetBinding(0, 8, new BriefingToggleAction(briefing), 0);
    screen->SetItem(0xc, button);

    rect = Shell_PictureRect(0xe7);
    button = new ShellButton(2, &rect, m_display, 0xe6, 0xe7, 0xe8, 0xe9, 1);
    button->SetBinding(0, 8, new SetValueAction(this, 1, 5), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 0x3e), 0);
    screen->SetItem(0xd, button);

    rect = Shell_PictureRect(0x100);
    text = Shell_PictureRect(0x101);
    left = Shell_PictureRect(0x102);
    right = Shell_PictureRect(0x105);
    gears = new ShellGearList(&rect, this, 0x100, 0x100, 0x102, 0x103, 0x104, 0x105, 0x106, 0x107, &text, &left,
                              &right, 9, 0xfe, 0);
    rect = Shell_PictureRect(0xdf);
    launch = new ShellLaunchButton(7, &rect, m_display, 0xde, 0xdf, 0xe0, 0xe1, view, 0x17, 400);
    rect = Shell_PictureRect(0x119);
    remove = new ShellButton(0xb, &rect, m_display, 0x118, 0x119, 0x11a, 0x11b, 1);
    rect = Shell_PictureRect(0x100);
    gearsProxy = new ShellProxyItem(gears, 7, &rect, 0);
    gearsProxy->SetBinding(0, 8, new LaunchCheckAction(this, gears, launch), 0);
    gearsProxy->SetBinding(1, 8, new StockCheckAction(gears, remove), 0);
    gearsProxy->SetBinding(2, 8, new PilotGearAction(this, gears), 0);
    gearsProxy->SetBinding(3, 8, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(4, 8, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(5, 8, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(6, 8, new FlushClicksAction(m_display), 0);
    screen->SetItem(0xe, gearsProxy);
    screen->SetItem(0xf, gears);

    remove->SetBinding(0, 8, new GearFileStringAction(this, 6, gears), 0);
    remove->SetBinding(1, 8, new RemoveGearAction(this, 6, gears), 0);
    remove->SetBinding(2, 8, new RemoveGearAction(this, 6, mateGears1), 0);
    remove->SetBinding(3, 8, new RemoveGearAction(this, 6, mateGears2), 0);
    remove->SetBinding(4, 8, new DeleteGearFileAction(this, 6), 0);
    remove->SetBinding(5, 8, new PilotGearAction(this, gears), 0);
    remove->SetBinding(6, 8, new GearNameStringAction(this, 5, gears), 0);
    remove->SetBinding(7, 8, new GearFileStringAction(this, 6, gears), 0);
    remove->SetBinding(8, 8, new LoadGearAction(this, view, 6), 0);
    remove->SetBinding(9, 8, new LaunchCheckAction(this, gears, launch), 0);
    remove->SetBinding(10, 8, new StockCheckAction(gears, remove), 0);
    screen->SetItem(0x10, remove);

    launch->SetBinding(0, 8, new SetValueAction(this, 0, 6), 0);
    launch->SetBinding(1, 8, new PilotGearAction(this, gears), 0);
    launch->SetBinding(2, 8, new SpinValueAction(this, mates1, 0x13), 0);
    launch->SetBinding(3, 8, new SpinValueAction(this, mates2, 0x14), 0);
    launch->SetBinding(4, 8, new WriteUnitsAction(this, 0x13, 0x14, mateGears1, mateGears2), 0);
    launch->SetBinding(5, 8, new PilotMissionAction(this, 0x1a, 0x17), 0);
    launch->SetBinding(6, 8, new LaunchAction(this), 0);
    screen->SetItem(0x11, launch);

    rect = Shell_PictureRect(0xd7);
    button = new ShellButton(3, &rect, m_display, 0xd6, 0xd7, 0xd8, 0xd9, 1);
    button->SetBinding(0, 8, new SetValueAction(this, 1, 5), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 5, 1), 0);
    button->SetBinding(2, 8, new GotoScreenAction(this, 7), 0);
    screen->SetItem(0x12, button);

    timer = new ShellBoundItem(3, &empty);
    timer->SetBinding(0, 0, new SetTimerAction(m_display, 0x16, 200), 0);
    timer->SetBinding(1, 1, new KillTimerAction(m_display, 0x16), 0);
    timer->SetBinding(2, 0x16, new DrawItemAction(briefing), 0);
    screen->SetItem(0x13, timer);

    screen->SetBinding(0, 0, new FillGearsAction(mateGears1), 0);
    screen->SetBinding(1, 0, new FillGearsAction(mateGears2), 0);
    screen->SetBinding(2, 0, new FillMatesAction(this, mates1, mates2, mateGears1, mateGears2), 0);
    screen->SetBinding(3, 0, new PilotGearStringAction(this, 6), 0);
    screen->SetBinding(4, 0, new FillGearsAction(gears), 0);
    screen->SetBinding(5, 0, new SelectGearAction(this, 6, gears), 0);
    screen->SetBinding(6, 0, new PilotGearAction(this, gears), 0);
    screen->SetBinding(7, 0, new GearNameStringAction(this, 5, gears), 0);
    screen->SetBinding(8, 0, new GearFileStringAction(this, 6, gears), 0);
    screen->SetBinding(9, 0, new LoadGearAction(this, view, 6), 0);
    screen->SetBinding(10, 1, new BriefingStopAction(briefing), 0);
    screen->SetBinding(0xb, 0, new LoadBriefingAction(this, briefing, 0x1a), 0);
    screen->SetBinding(0xc, 0, new BriefingTextAction(briefing), 0);
    screen->SetBinding(0xd, 0, new TerritoryAction(this, map, 0x1a), 0);
    screen->SetBinding(0xe, 0, new LaunchCheckAction(this, gears, launch), 0);
    turn = new PeriodicAction(0, new TurnGearAction(view, 0, 7.0f, 0));
    screen->SetBinding(0xf, 0x20, turn, 0);
    redraw = new PeriodicAction(0, new DrawItemAction(view));
    screen->SetBinding(0x10, 0x20, redraw, 0);
    screen->SetBinding(0x11, 0, new StartPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x12, 1, new StopPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x13, 0, new MateGearAction(this, mates1, mateGears1), 0);
    screen->SetBinding(0x14, 0, new MateGearAction(this, mates2, mateGears2), 0);
    screen->SetBinding(0x15, 0, new StockCheckAction(gears, remove), 0);
    screen->SetBinding(0x16, 0, new MarkerAction(this, 0x19, map), 0);
}

/*
 * FUNCTION: HGSHELL 0x10162f23: screen 0x3e, the territory (B62UNDER, the sound loop kept): the territory map
 * (0x552, composed from B62_BASE / B62NORTH / B62SOUTH) with the mission's territory and, outside the story, the gear
 * marker; the briefing's title and map labels over the whole screen; a key or a click goes back to the screen in
 * value 1.
 */
void HGApp::BuildTerritoryScreen()
{
    ItemScreen *screen;
    ShellTerritoryMap *map;
    ShellBoundItem *labels;
    ShellRect rect;
    ShellRect empty = {0, 0, 0, 0};

    screen = new ItemScreen(this, 0x551, -1, 2, 4);
    m_screens[0x3e] = screen;

    rect = Shell_PictureRect(0x552);
    map = new ShellTerritoryMap(m_display, &rect, "B62_BASE", "B62NORTH", "B62SOUTH");
    screen->SetItem(0, map);

    labels = new ShellBoundItem(1, &empty);
    labels->SetBinding(0, 0, new BriefingLabelsAction(this, 0x1a, 7, 0xfe, 0, 0, 0x280, 0x1e0, 1), 0);
    screen->SetItem(1, labels);

    screen->SetBinding(0, 0, new TerritoryAction(this, map, 0x1a), 0);
    screen->SetBinding(1, 0x13, new GotoValueAction(this, 1), 0);
    screen->SetBinding(2, 8, new GotoValueAction(this, 1), 0);
    screen->SetBinding(3, 0, new ModeGateAction(this, 0, 0, new MarkerAction(this, 0x19, map)), 0);
}
