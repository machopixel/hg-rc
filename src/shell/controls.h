/*
 * The cockpit controls (HGSHELL 1.2): the input devices and their key maps, the action and key-name tables, the
 * control configurations (*.CCT files), inputw.map, and the items and actions of the cockpit controls screens
 * (0x41, 0x42, screens_controls.cpp).
 *
 * A device record is 0x2ae bytes, as 1.2 keeps them (and writes them to the .CCT files): Windows' JOYCAPSA
 * (0x194 bytes: maker and product at +0 / +2, the name at +4, the axes' ranges from +0x24, the buttons at +0x3c,
 * the capabilities at +0x60) then the key map (0x11a bytes from +0x194): three bytes per action, the modifiers
 * (16 bits: 2 Control, 4 Shift) and the key, button or axis. Record 0 is the keyboard, 1 the mouse, then one per
 * joystick (none in this port: joysticks are not supported).
 *
 * The tables (controls_tables.cpp) were taken from HGSHELL.DLL 1.2 with a one-off script reading the addresses
 * given there.
 */
#ifndef HG_SHELL_CONTROLS_H
#define HG_SHELL_CONTROLS_H

#include <cstdint>

#include "framework.h"
#include "lists.h"

class HGApp;
class ShellButton;

enum {
    CONTROL_ACTIONS = 0x5e,
    CONTROL_KEY_NAMES = 0x8a,
    CONTROL_AXIS_NAMES = 0x12,
    CONTROL_CAPS_SIZE = 0x194,
    CONTROL_MAP_SIZE = 0x11a,
    CONTROL_DEVICE_SIZE = 0x2ae,
    CONTROL_CATEGORIES = 6
};

/* An action of the cockpit (0x73 bytes in 1.2, one table of 94 from 0x10234ff8). */
struct ControlAction {
    const char *name;        /* +0x00 shown in the list */
    const char *mapName;     /* +0x32 inputw.map's name; empty: not written */
    int32_t editable;        /* +0x64 listed (but in "General") and its key may be changed */
    int32_t flag;            /* +0x68 inputw.map: the modifiers the key's other uses take are written released */
    int32_t kind;            /* +0x6c 0 a key or button, 1 an axis */
    uint8_t keys[3];         /* +0x70 the keyboard's default (modifiers, key) */
};

/* A key, joystick button or mouse button name (0x68 bytes in 1.2). */
struct ControlKeyName {
    const char *name;        /* +0x00 */
    const char *mapName;     /* +0x2c */
};

/* An axis name (0x69 bytes in 1.2). */
struct ControlAxisName {
    const char *name;        /* +0x00 */
    const char *mapName;     /* +0x2c */
    uint8_t sign;            /* +0x68 '+' or '-' */
};

/* the actions' categories: the first action, the count and the place in a device's record */
struct ControlCategory {
    int first;
    int count;
    int offset;
};

extern const ControlAction g_controlActions[CONTROL_ACTIONS];
extern const ControlKeyName g_controlKeyNames[CONTROL_KEY_NAMES];
extern const ControlAxisName g_controlAxisNames[CONTROL_AXIS_NAMES];
extern const uint8_t g_controlKeyboardDefaults[CONTROL_MAP_SIZE];
extern const uint8_t g_controlMouseDefaults[CONTROL_MAP_SIZE];
extern const uint8_t g_controlJoystickDefaults[CONTROL_MAP_SIZE];
extern const ControlCategory g_controlCategories[CONTROL_CATEGORIES];

/* the names (0x101197b8 .. 0x101199a4); "none" asks for "<None>" for 0, else 0 gives a null name */
const char *Control_ModifierName(int modifiers, int none);   // 0x101197b8
const char *Control_KeyName(int key, int none);              // 0x1011981a
const char *Control_MouseButtonName(int button, int none);   // 0x101198d7
const char *Control_JoystickButtonName(int button, int none); // 0x101198b4
const char *Control_AxisName(int axis, int none);            // 0x10119963

/*
 * A spinner of the control configurations, the *.CCT files (0x1007c69a, method table 0x101a9dd0, 0xd2 bytes): a
 * click on its text starts a new name, typed in place; save, load and delete work on the current one.
 */
class ShellConfigSpin : public ShellSpin {
public:
    /* 0x1007c69a */
    ShellConfigSpin(const ShellRect *rect, HGApp *app, int background, int backgroundHover, int left, int leftHover,
                    int leftPressed, int right, int rightHover, int rightPressed, const ShellRect *textRect,
                    const ShellRect *leftRect, const ShellRect *rightRect, int font, uint8_t color);
    void Enter() override;                                   // slot 0x04, 0x1007c946
    int CanFocus() override { return 1; }                    // slot 0x18, 0x1007c9cd
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x1007d94b
    void Draw() override;                                    // slot 0x20, 0x1007e1df
    const HgString *CurrentText() override;                  // slot 0x50, 0x1007e645
    virtual void ListFiles();                                // slot 0x58, 0x1007c9dd
    virtual void SaveAs(const HgString *name);               // slot 0x5c, 0x1007d66a
    virtual void Save();                                     // slot 0x60, 0x1007d1f1
    virtual void Load();                                     // slot 0x64, 0x1007ce3d
    virtual void Delete();                                   // slot 0x68, 0x1007d803
    virtual void LoadFrom(const uint8_t *data);              // slot 0x6c, 0x1007cbfc

    int Editing() const { return m_editing; }                // 0x1007d937
    void StartEditing();                                     // 0x1007d8b8

private:
    int WriteFile(const char *name);                         // the writing of 0x1007d66a / 0x1007d1f1

    HGApp *m_app;                // +0xb6
    HgString m_edit;             // +0xba the new name being typed
    int m_cursor;                // +0xca
    int m_editing;               // +0xce
};

/* ---- the actions of the controls screens ---- */

/* Runs an action when the application's value index holds value (0x10016ac1, method table 0x101a7160, 0x28 bytes;
 * 1.2 has room for two conditions, the screens give one). */
class IfValueAction : public ShellAction {
public:
    IfValueAction(ShellApp *app, int index, int value, ShellAction *action); // 0x10016ac1
    ~IfValueAction() override;                               // 0x10016b71
    void Run() override;                                     // 0x10016be9

private:
    ShellApp *m_app;             // +0x0c
    int m_index[2];              // +0x10
    int m_value[2];              // +0x18
    int m_count;                 // +0x20
    ShellAction *m_action;       // +0x24
};

/* Sets one of the application's strings (0x100161a0, method table 0x101a70a0, 0x24 bytes). */
class SetStringAction : public ShellAction {
public:
    SetStringAction(ShellApp *app, int index, const HgString &text); // 0x100161a0
    void Run() override;                                     // 0x10016263

private:
    ShellApp *m_app;             // +0x0c
    int m_index;                 // +0x10
    HgString m_text;             // +0x14
};

/* Shows a popup screen over the current one (0x10014e8f, method table 0x101a6f70). */
class PushScreenAction : public ShellAction {
public:
    PushScreenAction(ShellApp *app, int screen);             // 0x10014e8f
    void Run() override;                                     // 0x10014ede

private:
    ShellApp *m_app;             // +0x0c
    int m_screen;                // +0x10
};

/* Closes the popup screen (0x10014f3b, method table 0x101a6f80). */
class PopScreenAction : public ShellAction {
public:
    explicit PopScreenAction(ShellApp *app);                 // 0x10014f3b
    void Run() override;                                     // 0x10014f81

private:
    ShellApp *m_app;             // +0x0c
};

/* Shows one of the application's strings in a text item (0x1002288d, method table 0x101a7c98). */
class TextFromStringAction : public ShellAction {
public:
    TextFromStringAction(ShellTextItem *item, ShellApp *app, int index); // 0x1002288d
    void Run() override;                                     // 0x10022926

private:
    ShellTextItem *m_item;       // +0x0c
    ShellApp *m_app;             // +0x10
    int m_index;                 // +0x14
};

/* Sets a value to the number of a list's selected entry (0x100181c5, method table 0x101a7260). */
class ValueFromListAction : public ShellAction {
public:
    ValueFromListAction(ShellApp *app, ShellPairList *list, int index); // 0x100181c5
    void Run() override;                                     // 0x1001821d

private:
    ShellApp *m_app;             // +0x0c
    ShellPairList *m_list;       // +0x10
    int m_index;                 // +0x14
};

/* hgsnd.cfg's +0x68 (the force feedback spinner, B65FF) from the spinner (0x10105e42, method table 0x101aea28) */
class FeedbackFromSpinAction : public ShellAction {
public:
    FeedbackFromSpinAction(HGApp *app, ShellSpin *spin);    // 0x10105e42
    void Run() override;                                     // 0x10105e91

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_spin;           // +0x10
};

/* hgsnd.cfg's +0x64 (the B65AC spinner) from the spinner (0x10105ef2, method table 0x101aea38) */
class CenteringFromSpinAction : public ShellAction {
public:
    CenteringFromSpinAction(HGApp *app, ShellSpin *spin);   // 0x10105ef2
    void Run() override;                                     // 0x10105f41

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_spin;           // +0x10
};

/* The two spinners from hgsnd.cfg's +0x68 and +0x64 (0x10105fa2, method table 0x101aea48). */
class SpinsFromSettingsAction : public ShellAction {
public:
    SpinsFromSettingsAction(HGApp *app, ShellSpin *feedback, ShellSpin *centering); // 0x10105fa2
    void Run() override;                                     // 0x10105ffa

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_centering;      // +0x10
    ShellSpin *m_feedback;       // +0x14
};

/* Keeps hgsnd.cfg's +0x68 and +0x64 in two values (0x10105ca5, method table 0x101aea08). */
class KeepSettingsAction : public ShellAction {
public:
    KeepSettingsAction(HGApp *app, int feedbackValue, int centeringValue); // 0x10105ca5
    void Run() override;                                     // 0x10105cfd

private:
    HGApp *m_app;                // +0x0c
    int m_feedbackValue;         // +0x10
    int m_centeringValue;        // +0x14
};

/* Puts back hgsnd.cfg's +0x68 and +0x64 from the two values (0x10105d6d, method table 0x101aea18). */
class RestoreSettingsAction : public ShellAction {
public:
    RestoreSettingsAction(HGApp *app, int feedbackValue, int centeringValue); // 0x10105d6d
    void Run() override;                                     // 0x10105dc5

private:
    HGApp *m_app;                // +0x0c
    int m_feedbackValue;         // +0x10
    int m_centeringValue;        // +0x14
};

/* Every device's keys back to the defaults (0x10105832, method table 0x101ae9e8). */
class ResetControlsAction : public ShellAction {
public:
    explicit ResetControlsAction(HGApp *app);                // 0x10105832
    void Run() override;                                     // 0x10105878

private:
    HGApp *m_app;                // +0x0c
};

/* Writes inputw.map (0x10105c21, method table 0x101ae9f8). */
class WriteInputMapAction : public ShellAction {
public:
    explicit WriteInputMapAction(HGApp *app);                // 0x10105c21
    void Run() override;                                     // 0x10105c67

private:
    HGApp *m_app;                // +0x0c
};

/* The device list from the device records (0x100fff06, method table 0x101ae978). */
class FillDevicesAction : public ShellAction {
public:
    FillDevicesAction(HGApp *app, ShellTextList *devices);  // 0x100fff06
    void Run() override;                                     // 0x100fff55

private:
    HGApp *m_app;                // +0x0c
    ShellTextList *m_devices;    // +0x10
};

/* The action list from the device and category chosen (0x1010300b, method table 0x101ae998). */
class FillActionsAction : public ShellAction {
public:
    FillActionsAction(HGApp *app, ShellTextList *devices, ShellTextList *categories, ShellColumnList *actions); // 0x1010300b
    void Run() override;                                     // 0x1010306c

private:
    HGApp *m_app;                // +0x0c
    ShellColumnList *m_actions;  // +0x10
    ShellTextList *m_categories; // +0x14
    ShellTextList *m_devices;    // +0x18
};

/* The selected action's row from its device record (0x101030c3, method table 0x101ae9a8). */
class UpdateActionRowAction : public ShellAction {
public:
    UpdateActionRowAction(HGApp *app, ShellTextList *devices, ShellTextList *categories, ShellColumnList *actions); // 0x101030c3
    void Run() override;                                     // 0x10103124

private:
    HGApp *m_app;                // +0x0c
    ShellColumnList *m_actions;  // +0x10
    ShellTextList *m_categories; // +0x14
    ShellTextList *m_devices;    // +0x18
};

/* The action list again when the device or the category changed (0x101000a5, method table 0x101ae988). */
class RefreshActionsAction : public ShellAction {
public:
    RefreshActionsAction(HGApp *app, ShellTextList *devices, ShellTextList *categories, ShellColumnList *actions); // 0x101000a5
    void Run() override;                                     // 0x1010011a

private:
    HGApp *m_app;                // +0x0c
    ShellColumnList *m_actions;  // +0x10
    ShellTextList *m_categories; // +0x14
    ShellTextList *m_devices;    // +0x18
    int m_category;              // +0x1c last seen (-1 none)
    const uint8_t *m_device;     // +0x20 last seen
};

/* The edit button enabled for an editable action (0x1010386e, method table 0x101ae9b8). */
class EditButtonAction : public ShellAction {
public:
    EditButtonAction(HGApp *app, ShellTextList *devices, ShellTextList *categories, ShellColumnList *actions,
                     ShellButton *button);                   // 0x1010386e
    void Run() override;                                     // 0x101038d8

private:
    HGApp *m_app;                // +0x0c
    ShellColumnList *m_actions;  // +0x10
    ShellTextList *m_categories; // +0x14
    ShellTextList *m_devices;    // +0x18
    ShellButton *m_button;       // +0x1c
};

/* The edit popup's lists from the action being edited (0x10103a02, method table 0x101ae9c8). */
class FillKeyChoicesAction : public ShellAction {
public:
    FillKeyChoicesAction(HGApp *app, ShellTextList *keys, ShellTextList *modifiers, int deviceValue,
                         int categoryValue, int actionValue);  // 0x10103a02
    void Run() override;                                     // 0x10103a75

private:
    HGApp *m_app;                // +0x0c
    ShellTextList *m_modifiers;  // +0x10
    ShellTextList *m_keys;       // +0x14
    int m_deviceValue;           // +0x18
    int m_categoryValue;         // +0x1c
    int m_actionValue;           // +0x20
};

/* The edit popup's choice into the device record (0x101055a8, method table 0x101ae9d8). */
class StoreKeyChoiceAction : public ShellAction {
public:
    StoreKeyChoiceAction(HGApp *app, ShellTextList *keys, ShellTextList *modifiers, int deviceValue,
                         int categoryValue, int actionValue);  // 0x101055a8
    void Run() override;                                     // 0x1010561b

private:
    HGApp *m_app;                // +0x0c
    ShellTextList *m_modifiers;  // +0x10
    ShellTextList *m_keys;       // +0x14
    int m_deviceValue;           // +0x18
    int m_categoryValue;         // +0x1c
    int m_actionValue;           // +0x20
};

/* The configuration spinner's actions (0x1001c79a .. 0x1001cff0, method tables 0x101a7bd8 .. 0x101a7c58). */
class ConfigSaveAction : public ShellAction {           // 0x1001c79a: slot 0x60
public:
    explicit ConfigSaveAction(ShellConfigSpin *spin) : m_spin(spin) {}
    void Run() override;                                     // 0x1001c7e0

private:
    ShellConfigSpin *m_spin;     // +0x0c
};

class ConfigSaveCurrentAction : public ShellAction {    // 0x1001c824: slot 0x5c with CURRENT.CCT
public:
    explicit ConfigSaveCurrentAction(ShellConfigSpin *spin) : m_spin(spin) {}
    void Run() override;                                     // 0x1001c86a

private:
    ShellConfigSpin *m_spin;     // +0x0c
};

class ConfigLoadAction : public ShellAction {           // 0x1001c8b3: slot 0x64 while no name is typed
public:
    explicit ConfigLoadAction(ShellConfigSpin *spin) : m_spin(spin) {}
    void Run() override;                                     // 0x1001c8f9

private:
    ShellConfigSpin *m_spin;     // +0x0c
};

class ConfigLoadChangedAction : public ShellAction {    // 0x1001c984: slot 0x64 when the current name changed
public:
    explicit ConfigLoadChangedAction(ShellConfigSpin *spin) : m_spin(spin) {}
    void Run() override;                                     // 0x1001ca3a

private:
    ShellConfigSpin *m_spin;     // +0x0c
    HgString m_last;             // +0x10
};

class ConfigDeleteAction : public ShellAction {         // 0x1001cacd: slot 0x68
public:
    explicit ConfigDeleteAction(ShellConfigSpin *spin) : m_spin(spin) {}
    void Run() override;                                     // 0x1001cb13

private:
    ShellConfigSpin *m_spin;     // +0x0c
};

class ConfigListAction : public ShellAction {           // 0x1001cb57: slot 0x58
public:
    explicit ConfigListAction(ShellConfigSpin *spin) : m_spin(spin) {}
    void Run() override;                                     // 0x1001cb9d

private:
    ShellConfigSpin *m_spin;     // +0x0c
};

class ConfigChangedAction : public ShellAction {        // 0x1001cc19: a value to 1 when the current name changed
public:
    ConfigChangedAction(ShellApp *app, ShellConfigSpin *spin, int index); // 0x1001cc19
    void Run() override;                                     // 0x1001cce1

private:
    ShellConfigSpin *m_spin;     // +0x0c
    ShellApp *m_app;             // +0x10
    int m_index;                 // +0x14
    HgString m_last;             // +0x18
};

class ConfigButtonAction : public ShellAction {         // 0x1001cda0: a button disabled for the fixed names
public:
    ConfigButtonAction(ShellConfigSpin *spin, ShellButton *button, int whileTyping); // 0x1001cda0
    void Run() override;                                     // 0x1001cdf8

private:
    ShellConfigSpin *m_spin;     // +0x0c
    ShellButton *m_button;       // +0x10
    int m_whileTyping;           // +0x14
};

class ConfigProtectAction : public ShellAction {        // 0x1001cff0: a new name asked for a fixed configuration
public:
    explicit ConfigProtectAction(ShellConfigSpin *spin) : m_spin(spin) {}
    void Run() override;                                     // 0x1001d036

private:
    ShellConfigSpin *m_spin;     // +0x0c
};

#endif
