/*
 * The cockpit controls (controls.h), ported from HGSHELL 1.2. Deviations:
 *   - no joysticks: joyGetNumDevs is taken as 0 devices, so there are always two device records (keyboard, mouse);
 *     the joystick code that reads a record's capabilities stays, for records a .CCT file can no longer add;
 *   - the .CCT file names are built in a buffer large enough for the 16-byte names the spinner takes plus ".CCT"
 *     (1.2's 20-byte buffer was overrun by the longest names);
 *   - a .CCT file shorter than its record count says reads as zeros past its end (1.2 used whatever its buffers
 *     held);
 *   - the memory 1.2 leaked when the file list was read again is freed.
 */
#include <cstdio>
#include <cstring>
#include <string>

#include "controls.h"
#include "display.h"
#include "hgapp.h"
#include "text.h"

extern "C" {
#include "../platform/plat.h"
}

/* the categories of g_controlActions (1.2 indexed each category's part of the table from its own address) */
const ControlCategory g_controlCategories[CONTROL_CATEGORIES] = {
    {0, 7, 0x194},     /* General: 0x10234ff8 */
    {7, 26, 0x1a9},    /* View: 0x1023531d */
    {33, 37, 0x1f7},   /* Movement: 0x10235ecb */
    {70, 10, 0x266},   /* Targeting: 0x10236f6a */
    {80, 11, 0x284},   /* Weapons: 0x102373e8 */
    {91, 3, 0x2a5},    /* the rest: 0x102378d9 */
};

/* 1.2 0x102467f0 / 0x1024c5e0 "CURRENT" and 0x102463e0 / 0x1024c1d0 "CURRENT.CCT" (static strings made with the
 * language as at load) */
static const HgString &CurrentName()
{
    static HgString name("CURRENT", 0);

    return name;
}

static const HgString &CurrentFile()
{
    static HgString name("CURRENT.CCT", 0);

    return name;
}

static int32_t Get32(const uint8_t *p)
{
    int32_t value;

    memcpy(&value, p, 4);
    return value;
}

static int16_t Get16(const uint8_t *p)
{
    int16_t value;

    memcpy(&value, p, 2);
    return value;
}

static void Put16(uint8_t *p, int16_t value)
{
    memcpy(p, &value, 2);
}

/* the 3-byte entry of action i of category c in a device record */
static uint8_t *Binding(uint8_t *record, int category, int i)
{
    return record + g_controlCategories[category].offset + i * 3;
}

static const ControlAction *Action(int category, int i)
{
    return &g_controlActions[g_controlCategories[category].first + i];
}

/* ---------------------------------------------------------------- the names */

/* FUNCTION: HGSHELL 0x101197b8 */
const char *Control_ModifierName(int modifiers, int none)
{
    switch (modifiers) {
    case 0:
        return none == 0 ? nullptr : "<NONE>";
    case 2:
        return "Control";
    case 4:
        return "Shift";
    case 6:
        return "Shift-Control";
    default:
        return nullptr;
    }
}

/* FUNCTION: HGSHELL 0x1011981a */
const char *Control_KeyName(int key, int none)
{
    key &= 0xff;
    if (key == 0 && none == 0)
        return nullptr;
    if (key < 0x5e)
        return g_controlKeyNames[key].name;
    return nullptr;
}

/* FUNCTION: HGSHELL 0x101198d7 */
const char *Control_MouseButtonName(int button, int none)
{
    if (button == 0 && none == 0)
        return nullptr;
    return g_controlKeyNames[button + 0x85].name;
}

/* FUNCTION: HGSHELL 0x101198b4 */
const char *Control_JoystickButtonName(int button, int none)
{
    if (button == 0 && none == 0)
        return nullptr;
    return g_controlKeyNames[button + 0x5f].name;
}

/* FUNCTION: HGSHELL 0x10119963 */
const char *Control_AxisName(int axis, int none)
{
    axis &= 0xff;
    if (axis == 0 && none == 0)
        return nullptr;
    return g_controlAxisNames[axis].name;
}

/* 0x1011991c / 0x10119931 / 0x1011994b: inputw.map's names of a key, a mouse button, a joystick button */
static const char *KeyMapName(int key) { return g_controlKeyNames[key & 0xff].mapName; }
static const char *MouseMapName(int button) { return g_controlKeyNames[(button & 0xff) + 0x85].mapName; }
static const char *JoystickMapName(int button) { return g_controlKeyNames[(button & 0xff) + 0x5f].mapName; }

/* 0x101199a4 / 0x1011998e: an axis's inputw.map name and sign */
static const char *AxisMapName(int axis) { return g_controlAxisNames[axis & 0xff].mapName; }
static char AxisSign(int axis) { return (char)g_controlAxisNames[axis & 0xff].sign; }

/* FUNCTION: HGSHELL 0x10119708: the held modifiers' lines of inputw.map */
static const char *ModifiersHeld(int modifiers)
{
    switch (modifiers) {
    case 0:
        return "";
    case 2:
        return "\t+ keyboard Control\n";
    case 4:
        return "\t+ keyboard Shift\n";
    case 6:
        return "\t+ keyboard Control\n\t+ keyboard Shift\n";
    default:
        return nullptr;
    }
}

/* FUNCTION: HGSHELL 0x10119760: the released modifiers' lines of inputw.map */
static const char *ModifiersReleased(int modifiers)
{
    switch (modifiers) {
    case 0:
        return "";
    case 2:
        return "\t- keyboard Control\n";
    case 4:
        return "\t- keyboard Shift\n";
    case 6:
        return "\t- keyboard Control\n\t- keyboard Shift\n";
    default:
        return nullptr;
    }
}

/*
 * FUNCTION: HGSHELL 0x1012db50
 * The modifiers to write released for a binding: those it does not hold that another action of the same record
 * uses with the same key (every category, both kinds), until both are found.
 */
static const char *OtherModifiers(uint8_t *record, int modifiers, const uint8_t *binding)
{
    int found = 0;

    if ((modifiers & 6) != 6) {
        int shift = modifiers & 4;
        int control = modifiers & 2;

        for (int c = 0; c < CONTROL_CATEGORIES; c++) {
            for (int i = 0; found != 6 && i < g_controlCategories[c].count; i++) {
                const uint8_t *other = Binding(record, c, i);
                uint16_t held = (uint16_t)Get16(other);

                /* 1.2 had the same test for both kinds */
                if (binding[2] == other[2]) {
                    if (shift == 0 && (held & 4) != 0)
                        found |= 4;
                    if (control == 0 && (held & 2) != 0)
                        found |= 2;
                }
            }
        }
    }
    return ModifiersReleased(found);
}

/* printf's "%s" of a null string, as the C library of 1.2 printed it */
static const char *Printable(const char *text)
{
    return text == nullptr ? "(null)" : text;
}

/*
 * FUNCTION: HGSHELL 0x1012d8e0
 * One action's lines of inputw.map: a key or button pressed (with the modifiers held, and the other uses'
 * modifiers released when flag is set), or an axis of the mouse or a joystick.
 */
static void WriteMapEntry(FILE *file, uint8_t *record, int device, const uint8_t *binding, const char *mapName,
                          int kind, int flag)
{
    int modifiers = Get16(binding);

    if (*mapName == '\0')
        return;
    if (kind == 0) {
        int key = binding[2];

        if (key == 0)
            return;
        fprintf(file, "%s {\n", mapName);
        if (device == 0)
            fprintf(file, "\t+ keyboard %s\n", KeyMapName(key));
        else if (device == 1)
            fprintf(file, "\t+ mouse %s\n", MouseMapName(key));
        else
            fprintf(file, "\t+ joystick%d %s\n", device - 1, JoystickMapName(key));
        fprintf(file, "%s", Printable(ModifiersHeld(modifiers)));
        if (flag != 0 && OtherModifiers(record, modifiers, binding) != nullptr)
            fprintf(file, "%s", OtherModifiers(record, modifiers, binding));
        fprintf(file, "}\n");
    } else if (kind == 1) {
        char axis = (char)binding[2];

        if (axis == 0 || device < 1)
            return;
        fprintf(file, "%s {\n", mapName);
        if (device == 1)
            fprintf(file, "\t%c mouse %s\n", AxisSign(axis), AxisMapName(axis));
        else
            fprintf(file, "\t%c joystick%d %s\n", AxisSign(axis), device - 1, AxisMapName(axis));
        fprintf(file, "%s", Printable(ModifiersHeld(modifiers)));
        if (flag != 0 && OtherModifiers(record, modifiers, binding) != nullptr)
            fprintf(file, "%s", OtherModifiers(record, modifiers, binding));
        fprintf(file, "}\n");
    }
}

/* ---------------------------------------------------------------- the application's part */

/*
 * FUNCTION: HGSHELL 0x1012e114
 * The device records: the keyboard and the mouse, then one per joystick that answers (none: see the top), each
 * zeroed; the keyboard gets every action's default key.
 */
void HGApp::InitDevices()
{
    const int joysticks = 0;    /* joyGetNumDevs (see the top) */
    int c;
    int i;

    m_deviceCount = 2;
    for (i = 0; i < joysticks; i++) {
        /* joyGetPosEx(i) answering: one more record */
    }
    m_devices = new uint8_t[(size_t)m_deviceCount * CONTROL_DEVICE_SIZE];
    memset(m_devices, 0, (size_t)m_deviceCount * CONTROL_DEVICE_SIZE);
    HgString("Keyboard", g_shellLanguage).ToBytes(reinterpret_cast<char *>(m_devices + 4));
    HgString("Mouse", g_shellLanguage).ToBytes(reinterpret_cast<char *>(m_devices + CONTROL_DEVICE_SIZE + 4));
    /* the joysticks' joyGetDevCapsA into records 2.. (none) */
    for (c = 0; c < CONTROL_CATEGORIES; c++) {
        for (i = 0; i < g_controlCategories[c].count; i++)
            memcpy(Binding(m_devices, c, i), Action(c, i)->keys, 3);
    }
}

/* FUNCTION: HGSHELL 0x1012e637 */
void HGApp::GetDisplaySettings(uint8_t *out) const
{
    memcpy(out, m_displaySettings, CFG_DISPLAY_SIZE);
}

/* FUNCTION: HGSHELL 0x1012e6a5 */
void HGApp::SetDisplaySettings(const uint8_t *in)
{
    memcpy(m_displaySettings, in, CFG_DISPLAY_SIZE);
}

/*
 * FUNCTION: HGSHELL 0x1012d4af
 * inputw.map, the sim's key map: every editable action of every device, then the three fixed ones. 1.2 took the
 * "other modifiers released" flag of every category's action i from the General table's action i (the table read
 * as one array), as here.
 */
void HGApp::WriteInputMap()
{
    FILE *file = fopen("inputw.map", "w");

    if (file == nullptr)
        return;
    for (int d = 0; d < m_deviceCount; d++) {
        uint8_t *record = Device(d);

        for (int c = 0; c < CONTROL_CATEGORIES; c++) {
            for (int i = 0; i < g_controlCategories[c].count; i++) {
                const ControlAction *action = Action(c, i);

                if (action->editable != 0)
                    WriteMapEntry(file, record, d, Binding(record, c, i), action->mapName, action->kind,
                                  g_controlActions[i].flag);
            }
        }
    }
    fprintf(file, "%s {\n", "reverse_direction");
    fprintf(file, "\t+ keyboard *BackQuote\n");
    fprintf(file, "}\n");
    fprintf(file, "%s {\n", "torso_pan_reset");
    fprintf(file, "\t+ keyboard Keypad5\n");
    fprintf(file, "}\n");
    fprintf(file, "%s {\n", "torso_tilt_reset");
    fprintf(file, "\t+ keyboard Keypad5\n");
    fprintf(file, "}\n");
    fclose(file);
}

/* ---------------------------------------------------------------- the configuration spinner */

/* FUNCTION: HGSHELL 0x1007c69a */
ShellConfigSpin::ShellConfigSpin(const ShellRect *rect, HGApp *app, int background, int backgroundHover, int left,
                                 int leftHover, int leftPressed, int right, int rightHover, int rightPressed,
                                 const ShellRect *textRect, const ShellRect *leftRect, const ShellRect *rightRect,
                                 int font, uint8_t color)
{
    HgString prefix;
    HgString suffix;

    m_app = app;
    m_display = app->Display();
    SetUp(rect, background, backgroundHover, left, leftHover, leftPressed, right, rightHover, rightPressed,
          textRect, leftRect, rightRect, prefix, suffix, font, color);
    m_cursor = 0;
    m_editing = 0;
    m_edit = HgString();
}

/* FUNCTION: HGSHELL 0x1007c946 */
void ShellConfigSpin::Enter()
{
    ShellSpin::Enter();
    m_edit = HgString();
    m_cursor = 0;
    m_editing = 0;
}

/* FUNCTION: HGSHELL 0x1007d8b8 */
void ShellConfigSpin::StartEditing()
{
    m_edit = HgString();
    m_cursor = 0;
    m_editing = 1;
}

/*
 * FUNCTION: HGSHELL 0x1007d94b
 * A click on an arrow steps (ending a name being typed), on the text starts a new name. Keys: Backspace and Delete
 * remove the character before / at the cursor, Left and Right move it (a name is started by Backspace or Delete);
 * characters are put in at the cursor while the name has fewer than 16 bytes (as 1.2 counted them). 1 when handled
 * (1.2 left the answer unset for a click elsewhere and for the line-end characters).
 */
int ShellConfigSpin::Event(ShellEvent *event)
{
    int handled = 0;

    if (event->type == 8) {
        HitPart((int)((uint32_t)event->data & 0xffff), (int)((uint32_t)event->data >> 16));
        if (m_part == 1 || m_part == 2) {
            m_cursor = 0;
            m_editing = 0;
            handled = ShellSpin::Event(event);
        } else if (m_part == 0 && m_editing == 0) {
            handled = 1;
            m_cursor = 0;
            m_editing = 1;
            m_edit = HgString();
            Draw();
        }
    } else if (event->type == 0x13) {
        switch ((char)event->data) {
        case 8:
            if (m_editing == 0) {
                m_cursor = 0;
                m_edit = HgString();
                m_editing = 1;
            } else if (m_cursor > 0) {
                m_edit = m_edit.Left(m_cursor - 1) + m_edit.Right(m_edit.length - m_cursor);
                m_cursor--;
            }
            break;
        case 0x25:
            if (m_editing != 0 && m_cursor > 0)
                m_cursor--;
            break;
        case 0x27:
            if (m_editing != 0 && m_cursor < m_edit.length)
                m_cursor++;
            break;
        case 0x2e:
            if (m_editing == 0) {
                m_cursor = 0;
                m_edit = HgString();
                m_editing = 1;
            } else if (m_cursor < m_edit.length) {
                m_edit = m_edit.Left(m_cursor) + m_edit.Right(m_edit.length - m_cursor - 1);
            }
            break;
        }
        Draw();
        handled = 1;
    } else if (event->type == 0x14) {
        char c = (char)event->data;

        if (c != 8 && c != 10 && c != 9 && c != 13) {
            if (m_editing == 0) {
                m_cursor = 0;
                m_edit = HgString();
                m_editing = 1;
            }
            if (m_edit.bytes < 0x10) {
                m_edit = m_edit.Left(m_cursor) + HgString::Byte((uint8_t)c) + m_edit.Right(m_edit.length - m_cursor);
                m_cursor++;
                Draw();
            }
            handled = 1;
        }
    } else {
        handled = ShellSpin::Event(event);
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x1007e1df: while a name is typed, it is drawn with a '|' at the cursor and the arrows as the
 * pointer leaves them; else as a spinner */
void ShellConfigSpin::Draw()
{
    if (m_hidden != 0)
        return;
    if (m_editing == 0) {
        ShellSpin::Draw();
        return;
    }
    m_display->DrawResource(m_part == 0 ? m_backgroundHover : m_background, &m_rect);
    {
        int height = m_display->FontHeight(m_font);
        int offset = (m_textRect.bottom - m_textRect.top - height) / 2;
        ShellRect place = {m_textRect.left, m_textRect.top + offset, m_textRect.right, m_textRect.bottom};
        HgString text;

        m_display->SetTextColor(m_color);
        text = m_prefix + m_edit.Left(m_cursor) + HgString("|", g_shellLanguage) +
               m_edit.Right(m_edit.length - m_cursor) + m_suffix;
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

/* FUNCTION: HGSHELL 0x1007e645: the name being typed (also when there are no files), else the current one */
const HgString *ShellConfigSpin::CurrentText()
{
    if (m_entries.Count() == 0 || m_editing != 0)
        return &m_edit;
    return ShellSpin::CurrentText();
}

/* FUNCTION: HGSHELL 0x1007c9dd: the *.CCT files of the current folder, upper-cased without ".CCT"; CURRENT
 * becomes the current one when there is such a file, else the first */
void ShellConfigSpin::ListFiles()
{
    uint8_t found[0x140];
    char pattern[0x20];
    uint32_t find;

    {
        int more = m_entries.First();

        while (more != 0) {     /* 1.2 freed only the nodes (see the top) */
            delete static_cast<ShellSpinEntry *>(m_entries.Get());
            more = m_entries.Next();
        }
    }
    m_entries.Clear();
    HgString("*.CCT", g_shellLanguage).ToBytes(pattern);
    find = Plat_FileFindFirst(pattern, found);  /* _findfirst */
    if (find == PLAT_FILE_INVALID)
        return;
    do {
        char *name = reinterpret_cast<char *>(found + 0x2c);
        char *dot;

        for (char *p = name; *p != '\0'; p++) {     /* _strupr */
            if (*p >= 'a' && *p <= 'z')
                *p = (char)(*p - 'a' + 'A');
        }
        dot = strstr(name, ".CCT");
        if (dot != nullptr)
            *dot = '\0';
        Add(HgString(name, g_shellLanguage), 0);
    } while (Plat_FileFindNext(find, found) != 0);
    Plat_FileFindClose(find);
    if (m_entries.First() != 0) {
        int equal;

        do {
            equal = CurrentName().Equals(static_cast<ShellSpinEntry *>(m_entries.Get())->text);
            if (equal != 0)
                break;
        } while (m_entries.Next() != 0);
        if (equal == 0)
            m_entries.First();
    }
}

/* the writing of 0x1007d66a / 0x1007d1f1: hgsnd.cfg's +0x64 and +0x68, the record count, the records; 0 when
 * the file cannot be made */
int ShellConfigSpin::WriteFile(const char *name)
{
    FILE *file = fopen(name, "wb");
    uint8_t settings[CFG_DISPLAY_SIZE];
    int32_t count;

    if (file == nullptr)
        return 0;
    count = m_app->DeviceCount();
    m_app->GetDisplaySettings(settings);
    fwrite(settings + 0x64, 4, 1, file);
    fwrite(settings + 0x68, 4, 1, file);
    fwrite(&count, 4, 1, file);
    for (int i = 0; i < count; i++)
        fwrite(m_app->Device(i), CONTROL_DEVICE_SIZE, 1, file);
    fclose(file);
    return 1;
}

/* the file name of a configuration (0x1007d783: name + ".CCT", as bytes) */
static std::string FileName(const HgString *name)
{
    HgString full = *name + HgString(".CCT", g_shellLanguage);
    std::string bytes((size_t)full.length * 2 + 1, '\0');

    full.ToBytes(&bytes[0]);
    bytes.resize(strlen(bytes.c_str()));
    return bytes;
}

/* FUNCTION: HGSHELL 0x1007d66a: the configuration written to name (CURRENT.CCT) */
void ShellConfigSpin::SaveAs(const HgString *name)
{
    std::string bytes((size_t)name->length * 2 + 1, '\0');

    name->ToBytes(&bytes[0]);
    bytes.resize(strlen(bytes.c_str()));
    (void)WriteFile(bytes.c_str());
}

/* FUNCTION: HGSHELL 0x1007d1f1: written under the current name, or the name typed, which then joins the ring as
 * its last (and current) name */
void ShellConfigSpin::Save()
{
    std::string name;

    if (m_entries.Count() < 1) {
        if (m_editing == 0)
            return;
        if (m_edit.length < 1)
            return;
    }
    if (m_editing == 0)
        name = FileName(CurrentText());
    else
        name = FileName(&m_edit);
    if (WriteFile(name.c_str()) == 0)
        return;
    if (m_editing != 0) {
        ShellSpinEntry *entry = new ShellSpinEntry;

        entry->text = m_edit;
        entry->data = 0;
        m_entries.Last();
        m_entries.InsertAfter(entry);
        m_entries.Last();
        m_edit = HgString();
        m_cursor = 0;
        m_editing = 0;
    }
    Draw();
}

/*
 * 0x1007ce3d / 0x1007cbfc: the records read: the keyboard's whole, each other one's key map into the device with
 * the same maker and product numbers (the mouse's are 0 in both)
 */
static void ApplyRecord(HGApp *app, int index, const uint8_t *record)
{
    if (index == 0) {
        memcpy(app->Device(0), record, CONTROL_DEVICE_SIZE);
        return;
    }
    for (int j = 1; j < app->DeviceCount(); j++) {
        uint8_t *device = app->Device(j);

        if (Get16(record) == Get16(device) && Get16(record + 2) == Get16(device + 2)) {
            memcpy(device + CONTROL_CAPS_SIZE, record + CONTROL_CAPS_SIZE, CONTROL_MAP_SIZE);
            return;
        }
    }
}

/* FUNCTION: HGSHELL 0x1007ce3d: the current configuration's file read (not while a name is typed) */
void ShellConfigSpin::Load()
{
    uint8_t settings[CFG_DISPLAY_SIZE];
    uint8_t record[CONTROL_DEVICE_SIZE];
    std::string name;
    FILE *file;
    int32_t count = 0;

    if (m_entries.Count() < 1 || m_editing != 0)
        return;
    name = FileName(CurrentText());
    file = fopen(name.c_str(), "rb");
    if (file == nullptr)
        return;
    m_app->GetDisplaySettings(settings);
    if (fread(settings + 0x64, 4, 1, file) != 1)
        memset(settings + 0x64, 0, 4);
    if (fread(settings + 0x68, 4, 1, file) != 1)
        memset(settings + 0x68, 0, 4);
    m_app->SetDisplaySettings(settings);
    if (fread(&count, 4, 1, file) != 1)
        count = 0;
    for (int i = 0; i < count; i++) {
        if (fread(record, CONTROL_DEVICE_SIZE, 1, file) != 1)
            memset(record, 0, sizeof(record));
        ApplyRecord(m_app, i, record);
    }
    fclose(file);
}

/* FUNCTION: HGSHELL 0x1007d803: the current configuration's file deleted and the next one loaded */
void ShellConfigSpin::Delete()
{
    if (m_entries.Count() < 1 || m_editing != 0)
        return;
    Plat_FileDelete(FileName(CurrentText()).c_str());   /* DeleteFileA */
    RemoveCurrent();
    Load();
    Draw();
}

/* FUNCTION: HGSHELL 0x1007cbfc: a configuration from memory, laid out as a file (unused by the ported screens) */
void ShellConfigSpin::LoadFrom(const uint8_t *data)
{
    uint8_t settings[CFG_DISPLAY_SIZE];
    int32_t count;

    if (m_entries.Count() < 1 || m_editing != 0)
        return;
    m_app->GetDisplaySettings(settings);
    memcpy(settings + 0x64, data, 4);
    memcpy(settings + 0x68, data + 4, 4);
    m_app->SetDisplaySettings(settings);
    count = Get32(data + 8);
    data += 12;
    for (int i = 0; i < count; i++) {
        ApplyRecord(m_app, i, data);
        data += CONTROL_DEVICE_SIZE;
    }
}

/* ---------------------------------------------------------------- general actions */

/* FUNCTION: HGSHELL 0x10016ac1 */
IfValueAction::IfValueAction(ShellApp *app, int index, int value, ShellAction *action)
{
    m_app = app;
    m_count = 1;
    m_action = action;
    m_index[0] = index;
    m_index[1] = 0;
    m_value[0] = value;
    m_value[1] = 0;
}

/* FUNCTION: HGSHELL 0x10016b71 */
IfValueAction::~IfValueAction()
{
    if (m_action != nullptr)
        delete m_action;
}

/* FUNCTION: HGSHELL 0x10016be9 */
void IfValueAction::Run()
{
    int match = 1;

    if (m_enabled == 0)
        return;
    for (int i = 0; match != 0 && i < m_count; i++)
        match = m_app->Value(m_index[i]) == m_value[i];
    if (match != 0)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x100161a0 */
SetStringAction::SetStringAction(ShellApp *app, int index, const HgString &text) : m_text(text)
{
    m_app = app;
    m_index = index;
}

/* FUNCTION: HGSHELL 0x10016263 */
void SetStringAction::Run()
{
    if (m_enabled != 0)
        m_app->SetString(m_index, m_text);
}

/* FUNCTION: HGSHELL 0x10014e8f */
PushScreenAction::PushScreenAction(ShellApp *app, int screen)
{
    m_app = app;
    m_screen = screen;
}

/* FUNCTION: HGSHELL 0x10014ede */
void PushScreenAction::Run()
{
    if (m_enabled != 0) {
        m_app->Display()->Present();
        m_app->Push(m_screen);
    }
}

/* FUNCTION: HGSHELL 0x10014f3b */
PopScreenAction::PopScreenAction(ShellApp *app)
{
    m_app = app;
}

/* FUNCTION: HGSHELL 0x10014f81 */
void PopScreenAction::Run()
{
    if (m_enabled != 0)
        m_app->Pop();
}

/* FUNCTION: HGSHELL 0x1002288d */
TextFromStringAction::TextFromStringAction(ShellTextItem *item, ShellApp *app, int index)
{
    m_item = item;
    m_app = app;
    m_index = index;
}

/* FUNCTION: HGSHELL 0x10022926 */
void TextFromStringAction::Run()
{
    if (m_enabled != 0) {
        m_item->SetText(*m_app->String(m_index));
        m_item->Draw();
    }
}

/* FUNCTION: HGSHELL 0x100181c5 */
ValueFromListAction::ValueFromListAction(ShellApp *app, ShellPairList *list, int index)
{
    m_app = app;
    m_list = list;
    m_index = index;
}

/* FUNCTION: HGSHELL 0x1001821d (runs armed or not, as in 1.2). A selection past the list's end (see
 * ShellColumnList::Clear) is skipped; 1.2 read through the null pointer. */
void ValueFromListAction::Run()
{
    int selected = m_list->Selected();

    if (selected != -1 && m_list->DataAt(selected) != nullptr)
        m_app->SetValue(m_index, *m_list->DataAt(selected));
}

/* ---------------------------------------------------------------- the joystick switches of hgsnd.cfg */

/* FUNCTION: HGSHELL 0x10105e42 */
FeedbackFromSpinAction::FeedbackFromSpinAction(HGApp *app, ShellSpin *spin)
{
    m_app = app;
    m_spin = spin;
}

/* FUNCTION: HGSHELL 0x10105e91 */
void FeedbackFromSpinAction::Run()
{
    uint8_t settings[CFG_DISPLAY_SIZE];
    int32_t value;

    if (m_enabled == 0)
        return;
    m_app->GetDisplaySettings(settings);
    value = m_spin->CurrentData();
    memcpy(settings + 0x68, &value, 4);
    m_app->SetDisplaySettings(settings);
}

/* FUNCTION: HGSHELL 0x10105ef2 */
CenteringFromSpinAction::CenteringFromSpinAction(HGApp *app, ShellSpin *spin)
{
    m_app = app;
    m_spin = spin;
}

/* FUNCTION: HGSHELL 0x10105f41 */
void CenteringFromSpinAction::Run()
{
    uint8_t settings[CFG_DISPLAY_SIZE];
    int32_t value;

    if (m_enabled == 0)
        return;
    m_app->GetDisplaySettings(settings);
    value = m_spin->CurrentData();
    memcpy(settings + 0x64, &value, 4);
    m_app->SetDisplaySettings(settings);
}

/* FUNCTION: HGSHELL 0x10105fa2 */
SpinsFromSettingsAction::SpinsFromSettingsAction(HGApp *app, ShellSpin *feedback, ShellSpin *centering)
{
    m_app = app;
    m_centering = centering;
    m_feedback = feedback;
}

/* FUNCTION: HGSHELL 0x10105ffa */
void SpinsFromSettingsAction::Run()
{
    uint8_t settings[CFG_DISPLAY_SIZE];

    if (m_enabled == 0)
        return;
    m_app->GetDisplaySettings(settings);
    m_centering->SelectData(Get32(settings + 0x64));
    m_feedback->SelectData(Get32(settings + 0x68));
    m_centering->Draw();
    m_feedback->Draw();
}

/* FUNCTION: HGSHELL 0x10105ca5 */
KeepSettingsAction::KeepSettingsAction(HGApp *app, int feedbackValue, int centeringValue)
{
    m_app = app;
    m_feedbackValue = feedbackValue;
    m_centeringValue = centeringValue;
}

/* FUNCTION: HGSHELL 0x10105cfd */
void KeepSettingsAction::Run()
{
    uint8_t settings[CFG_DISPLAY_SIZE];

    if (m_enabled == 0)
        return;
    m_app->GetDisplaySettings(settings);
    m_app->SetValue(m_feedbackValue, Get32(settings + 0x68));
    m_app->SetValue(m_centeringValue, Get32(settings + 0x64));
}

/* FUNCTION: HGSHELL 0x10105d6d */
RestoreSettingsAction::RestoreSettingsAction(HGApp *app, int feedbackValue, int centeringValue)
{
    m_app = app;
    m_feedbackValue = feedbackValue;
    m_centeringValue = centeringValue;
}

/* FUNCTION: HGSHELL 0x10105dc5 */
void RestoreSettingsAction::Run()
{
    uint8_t settings[CFG_DISPLAY_SIZE];
    int32_t feedback;
    int32_t centering;

    if (m_enabled == 0)
        return;
    m_app->GetDisplaySettings(settings);
    feedback = m_app->Value(m_feedbackValue);
    centering = m_app->Value(m_centeringValue);
    memcpy(settings + 0x68, &feedback, 4);
    memcpy(settings + 0x64, &centering, 4);
    m_app->SetDisplaySettings(settings);
}

/* ---------------------------------------------------------------- the device records */

/* FUNCTION: HGSHELL 0x10105832 */
ResetControlsAction::ResetControlsAction(HGApp *app)
{
    m_app = app;
}

/*
 * FUNCTION: HGSHELL 0x10105878
 * The keyboard's and the mouse's key maps from their default tables (category by category, which is the whole
 * map); a joystick's emptied, then given the default entries its axes, buttons and capabilities allow.
 */
void ResetControlsAction::Run()
{
    int count;
    uint8_t *record;

    if (m_enabled == 0)
        return;
    count = m_app->DeviceCount();
    record = m_app->Device(0);
    memset(record + CONTROL_CAPS_SIZE, 0, CONTROL_MAP_SIZE);
    for (int c = 0; c < CONTROL_CATEGORIES; c++) {
        int offset = g_controlCategories[c].offset;

        memcpy(record + offset, g_controlKeyboardDefaults + offset - CONTROL_CAPS_SIZE,
               (size_t)g_controlCategories[c].count * 3);
    }
    record = m_app->Device(1);
    memset(record + CONTROL_CAPS_SIZE, 0, CONTROL_MAP_SIZE);
    for (int c = 0; c < CONTROL_CATEGORIES; c++) {
        int offset = g_controlCategories[c].offset;

        memcpy(record + offset, g_controlMouseDefaults + offset - CONTROL_CAPS_SIZE,
               (size_t)g_controlCategories[c].count * 3);
    }
    for (int d = 2; d < count; d++) {
        const uint8_t *defaults = g_controlJoystickDefaults - CONTROL_CAPS_SIZE;
        int32_t xMin, xMax, yMin, yMax, buttons;
        uint32_t caps;

        record = m_app->Device(d);
        memset(record + CONTROL_CAPS_SIZE, 0, CONTROL_MAP_SIZE);
        xMin = Get32(record + 0x24);
        xMax = Get32(record + 0x28);
        yMin = Get32(record + 0x2c);
        yMax = Get32(record + 0x30);
        buttons = Get32(record + 0x3c);
        caps = (uint32_t)Get32(record + 0x60);
        if ((caps & 0x30) != 0) {
            memcpy(record + 0x1cd, defaults + 0x1cd, 3);
            memcpy(record + 0x1d0, defaults + 0x1d0, 3);
            memcpy(record + 0x1d6, defaults + 0x1d6, 3);
            memcpy(record + 0x1d9, defaults + 0x1d9, 3);
        }
        if (xMin != xMax)
            memcpy(record + 0x209, defaults + 0x209, 3);
        if (yMin != yMax)
            memcpy(record + 0x221, defaults + 0x221, 3);
        if (buttons > 0) {
            memcpy(record + 0x287, defaults + 0x287, 3);
            if (buttons > 1) {
                memcpy(record + 0x28a, defaults + 0x28a, 3);
                if (buttons > 2)
                    memcpy(record + 0x269, defaults + 0x269, 3);
            }
        }
        if ((caps & 2) != 0)
            memcpy(record + 0x212, defaults + 0x212, 3);
        if ((caps & 1) != 0)
            memcpy(record + 0x1f7, defaults + 0x1f7, 3);
    }
}

/* FUNCTION: HGSHELL 0x10105c21 */
WriteInputMapAction::WriteInputMapAction(HGApp *app)
{
    m_app = app;
}

/* FUNCTION: HGSHELL 0x10105c67 */
void WriteInputMapAction::Run()
{
    if (m_enabled != 0)
        m_app->WriteInputMap();
}

/* FUNCTION: HGSHELL 0x100fff06 */
FillDevicesAction::FillDevicesAction(HGApp *app, ShellTextList *devices)
{
    m_app = app;
    m_devices = devices;
}

/* FUNCTION: HGSHELL 0x100fff55: each record's name, numbered by its place */
void FillDevicesAction::Run()
{
    int count;

    if (m_enabled == 0)
        return;
    m_devices->Clear();
    count = m_app->DeviceCount();
    for (int i = 0; i < count; i++) {
        uint8_t *record = m_app->Device(i);

        m_devices->AddItem(new HgString(reinterpret_cast<const char *>(record + 4), g_shellLanguage), new int(i));
    }
    m_devices->Select(0);
}

/*
 * FUNCTION: HGSHELL 0x101001b4
 * The action list of the device and category chosen: the action's name, its modifiers and its key, button or axis.
 * The keyboard lists the keys; the mouse and the joysticks their buttons and axes. Category 0 (General) lists all
 * its actions, the others their editable ones.
 */
static void FillActionList(HGApp *app, ShellTextList *devices, ShellTextList *categories, ShellColumnList *actions)
{
    int device = *devices->SelectedData();
    uint8_t *record = app->Device(device);
    int category = *categories->SelectedData();

    actions->Clear();
    if (category < 0 || category >= CONTROL_CATEGORIES)
        return;
    for (int i = 0; i < g_controlCategories[category].count; i++) {
        const ControlAction *action = Action(category, i);
        const uint8_t *binding = Binding(record, category, i);
        const char *key;

        if (category != 0 && action->editable == 0)
            continue;
        if (device == 0) {
            if (action->kind != 0)
                continue;
            key = Control_KeyName(binding[2], 0);
        } else if (action->kind == 0) {
            if (device == 1)
                key = Control_MouseButtonName(binding[2], 0);
            else
                key = Control_JoystickButtonName(binding[2], 0);
        } else if (action->kind == 1) {
            key = Control_AxisName(binding[2], 0);
        } else {
            continue;
        }
        actions->AddRow(new HgString(action->name, g_shellLanguage),
                        new HgString(Control_ModifierName(Get16(binding), 0), g_shellLanguage),
                        new HgString(key, g_shellLanguage), new int(i));
    }
}

/* FUNCTION: HGSHELL 0x1010300b */
FillActionsAction::FillActionsAction(HGApp *app, ShellTextList *devices, ShellTextList *categories,
                                     ShellColumnList *actions)
{
    m_app = app;
    m_actions = actions;
    m_categories = categories;
    m_devices = devices;
}

/* FUNCTION: HGSHELL 0x1010306c */
void FillActionsAction::Run()
{
    if (m_enabled != 0)
        FillActionList(m_app, m_devices, m_categories, m_actions);
}

/* FUNCTION: HGSHELL 0x101030c3 */
UpdateActionRowAction::UpdateActionRowAction(HGApp *app, ShellTextList *devices, ShellTextList *categories,
                                             ShellColumnList *actions)
{
    m_app = app;
    m_actions = actions;
    m_categories = categories;
    m_devices = devices;
}

/* FUNCTION: HGSHELL 0x10103124: the selected row's texts from the record (after the edit popup) */
void UpdateActionRowAction::Run()
{
    int category;
    int device;
    int i;
    const ControlAction *action;
    const uint8_t *binding;
    HgString *modifiers;
    HgString *key;

    if (m_enabled == 0)
        return;
    if (m_actions->SelectedData() == nullptr)
        return;     /* a selection past the list's end: see EditButtonAction::Run */
    category = *m_categories->SelectedData();
    device = *m_devices->SelectedData();
    i = *m_actions->SelectedData();
    if (category < 0 || category >= CONTROL_CATEGORIES)
        return;     /* 1.2 used the texts of no case */
    action = Action(category, i);
    binding = Binding(m_app->Device(device), category, i);
    modifiers = new HgString(Control_ModifierName(Get16(binding), 0), g_shellLanguage);
    if (device == 0)
        key = new HgString(Control_KeyName(binding[2], 0), g_shellLanguage);
    else if (action->kind == 0)
        key = new HgString(device == 1 ? Control_MouseButtonName(binding[2], 0)
                                       : Control_JoystickButtonName(binding[2], 0), g_shellLanguage);
    else
        key = new HgString(Control_AxisName(binding[2], 0), g_shellLanguage);
    m_actions->SetSelectedRow(new HgString(action->name, g_shellLanguage), modifiers, key);
    m_actions->Draw();
}

/* FUNCTION: HGSHELL 0x101000a5 */
RefreshActionsAction::RefreshActionsAction(HGApp *app, ShellTextList *devices, ShellTextList *categories,
                                           ShellColumnList *actions)
{
    m_app = app;
    m_actions = actions;
    m_categories = categories;
    m_devices = devices;
    m_category = -1;
    m_device = nullptr;
}

/* FUNCTION: HGSHELL 0x1010011a */
void RefreshActionsAction::Run()
{
    const uint8_t *device;
    int category;

    if (m_enabled == 0)
        return;
    device = m_app->Device(*m_devices->SelectedData());
    category = *m_categories->SelectedData();
    if (m_device != device || category != m_category) {
        m_category = category;
        m_device = device;
        FillActionList(m_app, m_devices, m_categories, m_actions);
    }
}

/* FUNCTION: HGSHELL 0x1010386e */
EditButtonAction::EditButtonAction(HGApp *app, ShellTextList *devices, ShellTextList *categories,
                                   ShellColumnList *actions, ShellButton *button)
{
    m_app = app;
    m_actions = actions;
    m_categories = categories;
    m_devices = devices;
    m_button = button;
}

/* FUNCTION: HGSHELL 0x101038d8: the edit button disabled for an action that cannot be edited; the action list
 * redrawn (after every event, as in 1.2). The action list keeps its selection when it is filled again
 * (ShellColumnList:Clear): a selection past the end of a shorter list has no action, and 1.2 read through the
 * null pointer there (crashed); here the button is then left as it is. */
void EditButtonAction::Run()
{
    int category;
    int i;

    if (m_enabled == 0)
        return;
    if (m_actions->SelectedData() == nullptr) {
        m_actions->Draw();
        return;
    }
    category = *m_categories->SelectedData();
    i = *m_actions->SelectedData();
    if (category >= 0 && category < CONTROL_CATEGORIES) {
        if (Action(category, i)->editable == 0)
            m_button->Disable(-1);
        else
            m_button->Enable(-1);
    }
    m_actions->Draw();
}

/* ---------------------------------------------------------------- the edit popup's actions */

/* FUNCTION: HGSHELL 0x10103a02 */
FillKeyChoicesAction::FillKeyChoicesAction(HGApp *app, ShellTextList *keys, ShellTextList *modifiers,
                                           int deviceValue, int categoryValue, int actionValue)
{
    m_app = app;
    m_modifiers = modifiers;
    m_keys = keys;
    m_deviceValue = deviceValue;
    m_categoryValue = categoryValue;
    m_actionValue = actionValue;
}

/* one choice of the edit popup's lists */
static void AddChoice(ShellTextList *list, const char *name, int data)
{
    list->AddItem(new HgString(name, g_shellLanguage), new int(data));
}

/*
 * FUNCTION: HGSHELL 0x10103a75
 * The keys the action can take: the keyboard's (but Escape and Pause), the current one selected; the mouse's
 * buttons, or its axes; a joystick's buttons and hat directions, or the axes it has. Then the modifiers, the
 * current ones selected.
 */
void FillKeyChoicesAction::Run()
{
    int device;
    int i;
    int category;
    uint8_t *record;
    const uint8_t *binding;
    int kind;

    if (m_enabled == 0)
        return;
    device = m_app->Value(m_deviceValue);
    i = m_app->Value(m_actionValue);
    record = m_app->Device(device);
    category = m_app->Value(m_categoryValue);
    if (category < 0 || category >= CONTROL_CATEGORIES)
        return;     /* 1.2 read through an unset pointer */
    binding = Binding(record, category, i);
    kind = Action(category, i)->kind;
    m_keys->Clear();
    if (device == 0) {
        for (int key = 0; key < 0x5e; key++) {
            if (key != 0x5d && key != 0x5c)
                AddChoice(m_keys, Control_KeyName(key, 1), key);
        }
        m_keys->Select(binding[2]);
    } else if (device == 1) {
        if (kind == 0) {
            for (int button = 0; button < 4; button++)
                AddChoice(m_keys, Control_MouseButtonName(button, 1), button);
        } else if (kind == 1) {
            AddChoice(m_keys, Control_AxisName(0, 1), 0);
            AddChoice(m_keys, Control_AxisName(3, 1), 3);
            AddChoice(m_keys, Control_AxisName(4, 1), 4);
            AddChoice(m_keys, Control_AxisName(1, 1), 1);
            AddChoice(m_keys, Control_AxisName(2, 1), 2);
        }
    } else if (kind == 0) {
        int buttons = Get32(record + 0x3c);

        for (int button = 0; button <= buttons; button++)
            AddChoice(m_keys, Control_JoystickButtonName(button, 1), button);
        if ((Get32(record + 0x60) & 0x30) != 0) {
            for (int hat = 0x21; hat <= 0x24; hat++)
                AddChoice(m_keys, Control_JoystickButtonName(hat, 1), hat);
        }
    } else if (kind == 1) {
        uint32_t caps = (uint32_t)Get32(record + 0x60);

        AddChoice(m_keys, Control_AxisName(0, 1), 0);
        if (Get32(record + 0x24) != Get32(record + 0x28)) {
            AddChoice(m_keys, Control_AxisName(7, 1), 7);
            AddChoice(m_keys, Control_AxisName(8, 1), 8);
        }
        if (Get32(record + 0x2c) != Get32(record + 0x30)) {
            AddChoice(m_keys, Control_AxisName(5, 1), 5);
            AddChoice(m_keys, Control_AxisName(6, 1), 6);
        }
        if ((caps & 1) != 0) {
            AddChoice(m_keys, Control_AxisName(9, 1), 9);
            AddChoice(m_keys, Control_AxisName(10, 1), 10);
        }
        if ((caps & 2) != 0) {
            AddChoice(m_keys, Control_AxisName(0xb, 1), 0xb);
            AddChoice(m_keys, Control_AxisName(0xc, 1), 0xc);
        }
        if ((caps & 4) != 0) {
            AddChoice(m_keys, Control_AxisName(0xd, 1), 0xd);
            AddChoice(m_keys, Control_AxisName(0xe, 1), 0xe);
        }
        if ((caps & 8) != 0) {
            AddChoice(m_keys, Control_AxisName(0xf, 1), 0xf);
            AddChoice(m_keys, Control_AxisName(0x10, 1), 0x10);
        }
    }
    m_modifiers->Clear();
    AddChoice(m_modifiers, Control_ModifierName(0, 1), 0);
    AddChoice(m_modifiers, Control_ModifierName(4, 1), 4);
    AddChoice(m_modifiers, Control_ModifierName(2, 1), 2);
    AddChoice(m_modifiers, Control_ModifierName(6, 1), 6);
    switch (Get16(binding)) {
    case 0:
        m_modifiers->Select(0);
        break;
    case 2:
        m_modifiers->Select(2);
        break;
    case 4:
        m_modifiers->Select(1);
        break;
    case 6:
        m_modifiers->Select(3);
        break;
    }
}

/* FUNCTION: HGSHELL 0x101055a8 */
StoreKeyChoiceAction::StoreKeyChoiceAction(HGApp *app, ShellTextList *keys, ShellTextList *modifiers,
                                           int deviceValue, int categoryValue, int actionValue)
{
    m_app = app;
    m_modifiers = modifiers;
    m_keys = keys;
    m_deviceValue = deviceValue;
    m_categoryValue = categoryValue;
    m_actionValue = actionValue;
}

/* FUNCTION: HGSHELL 0x1010561b: the modifiers and the key chosen into the action's entry (1.2 had three branches,
 * by device and kind, doing the same) */
void StoreKeyChoiceAction::Run()
{
    int i;
    int device;
    int category;
    uint8_t *binding;

    if (m_enabled == 0)
        return;
    i = m_app->Value(m_actionValue);
    device = m_app->Value(m_deviceValue);
    category = m_app->Value(m_categoryValue);
    if (category < 0 || category >= CONTROL_CATEGORIES)
        return;     /* 1.2 wrote through an unset pointer */
    if (m_modifiers->SelectedData() == nullptr || m_keys->SelectedData() == nullptr)
        return;     /* an empty list (1.2 read through the null pointer) */
    binding = Binding(m_app->Device(device), category, i);
    Put16(binding, (int16_t)*reinterpret_cast<const uint16_t *>(m_modifiers->SelectedData()));
    binding[2] = (uint8_t)*reinterpret_cast<const uint8_t *>(m_keys->SelectedData());
}

/* ---------------------------------------------------------------- the configuration spinner's actions */

/* FUNCTION: HGSHELL 0x1001c7e0 */
void ConfigSaveAction::Run()
{
    if (m_enabled != 0)
        m_spin->Save();
}

/* FUNCTION: HGSHELL 0x1001c86a */
void ConfigSaveCurrentAction::Run()
{
    if (m_enabled != 0)
        m_spin->SaveAs(&CurrentFile());
}

/* FUNCTION: HGSHELL 0x1001c8f9 */
void ConfigLoadAction::Run()
{
    if (m_enabled != 0 && m_spin->Editing() == 0)
        m_spin->Load();
}

/* FUNCTION: HGSHELL 0x1001ca3a */
void ConfigLoadChangedAction::Run()
{
    if (m_enabled == 0 || m_spin->Editing() != 0)
        return;
    if (m_spin->CurrentText()->Differs(m_last)) {
        m_last = *m_spin->CurrentText();
        m_spin->Load();
    }
}

/* FUNCTION: HGSHELL 0x1001cb13 */
void ConfigDeleteAction::Run()
{
    if (m_enabled != 0)
        m_spin->Delete();
}

/* FUNCTION: HGSHELL 0x1001cb9d */
void ConfigListAction::Run()
{
    if (m_enabled != 0)
        m_spin->ListFiles();
}

/* FUNCTION: HGSHELL 0x1001cc19 */
ConfigChangedAction::ConfigChangedAction(ShellApp *app, ShellConfigSpin *spin, int index)
{
    m_spin = spin;
    m_app = app;
    m_index = index;
}

/* FUNCTION: HGSHELL 0x1001cce1 */
void ConfigChangedAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_spin->Editing() == 0 && m_spin->Count() > 0 && m_spin->CurrentText()->Differs(m_last)) {
        m_last = *m_spin->CurrentText();
        m_app->SetValue(m_index, 1);
        return;
    }
    m_app->SetValue(m_index, 0);
}

/* FUNCTION: HGSHELL 0x1001cda0 */
ConfigButtonAction::ConfigButtonAction(ShellConfigSpin *spin, ShellButton *button, int whileTyping)
{
    m_spin = spin;
    m_button = button;
    m_whileTyping = whileTyping;
}

/* FUNCTION: HGSHELL 0x1001cdf8: the button disabled for ACTION, SIM, DEFAULT and CURRENT (and, for the delete
 * button, while a new name is typed), else enabled */
void ConfigButtonAction::Run()
{
    HgString name;

    if (m_enabled == 0)
        return;
    name = *m_spin->CurrentText();
    if ((m_whileTyping == 0 || m_spin->Editing() == 0) && !name.Equals(HgString("ACTION", 0)) &&
        !name.Equals(HgString("SIM", 0)) && !name.Equals(HgString("DEFAULT", 0)) &&
        !name.Equals(HgString("CURRENT", 0))) {
        m_button->Enable(-1);
        return;
    }
    m_button->Disable(-1);
}

/* FUNCTION: HGSHELL 0x1001d036: a new name started when the current configuration is ACTION, "0" (1.2 compared with
 * the number 0's text), DEFAULT or CURRENT */
void ConfigProtectAction::Run()
{
    HgString name;

    if (m_enabled == 0)
        return;
    name = *m_spin->CurrentText();
    if (name.Equals(HgString("ACTION", 0)) || name.Equals(HgString::Number(0)) ||
        name.Equals(HgString("DEFAULT", 0)) || name.Equals(HgString("CURRENT", 0)))
        m_spin->StartEditing();
}
