/*
 * The combat variables screen's actions (environment.h), ported from HGSHELL 1.2. Deviation: the graphics type spinner
 * is empty in this port (no renderer plugins); where 1.2 read an empty
 * spinner's number through a null pointer (Accept), the graphics type counts as unchanged and hgsnd.cfg's driver
 * (+0x48 / +0x58) is kept.
 */
#include <cctype>
#include <cstring>

#include "cfgfiles.h"
#include "environment.h"
#include "hgapp.h"

/* hgsnd.cfg words */
static int32_t Get32(const uint8_t *data, int offset)
{
    int32_t value;

    memcpy(&value, data + offset, sizeof(value));
    return value;
}

static void Put32(uint8_t *data, int offset, int32_t value)
{
    memcpy(data + offset, &value, sizeof(value));
}

/* _stricmp: compares as lower case */
static int CompareNoCase(const char *a, const char *b)
{
    for (;; a++, b++) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);

        if (x != y || x == 0)
            return x - y;
    }
}

/* FUNCTION: HGSHELL 0x10016506 */
ValueFromToggleAction::ValueFromToggleAction(ShellApp *app, int index, ShellToggle *toggle)
{
    m_app = app;
    m_index = index;
    m_toggle = toggle;
}

/* FUNCTION: HGSHELL 0x1001655e */
void ValueFromToggleAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_toggle->State() == 0);
}

/* FUNCTION: HGSHELL 0x100165ba */
SetToggleAction::SetToggleAction(ShellToggle *toggle, int state)
{
    m_toggle = toggle;
    m_state = state;
}

/* FUNCTION: HGSHELL 0x10016609 */
void SetToggleAction::Run()
{
    if (m_enabled != 0)
        m_toggle->SetState(m_state);
}

/* FUNCTION: HGSHELL 0x1001c2ba */
SpinArrowsAction::SpinArrowsAction(ShellSpin *spin, ShellApp *app, int index)
{
    m_spin = spin;
    m_app = app;
    m_index = index;
}

/* FUNCTION: HGSHELL 0x1001c312 */
void SpinArrowsAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_app->Value(m_index) == 0)
        m_spin->HideArrows();
    else
        m_spin->ShowArrows();
    m_spin->Draw();
}

/* FUNCTION: HGSHELL 0x100169a9 */
IfNonzeroAction::IfNonzeroAction(ShellApp *app, int index, ShellAction *action)
{
    m_app = app;
    m_index = index;
    m_action = action;
}

/* FUNCTION: HGSHELL 0x100169e5 */
IfNonzeroAction::~IfNonzeroAction()
{
    if (m_action != nullptr)
        delete m_action;
}

/* FUNCTION: HGSHELL 0x10016a5d */
void IfNonzeroAction::Run()
{
    if (m_enabled != 0 && m_app->Value(m_index) != 0)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x100e752e */
GraphicsChangedAction::GraphicsChangedAction(HGApp *app, int index, ShellSpin *spin)
{
    m_app = app;
    m_spin = spin;
    m_index = index;
}

/* FUNCTION: HGSHELL 0x100e761a (an empty spinner counts as unchanged: see the top) */
void GraphicsChangedAction::Run()
{
    uint8_t settings[CFG_DISPLAY_SIZE];
    int32_t saved;
    int chosen;

    if (m_enabled == 0)
        return;
    m_app->GetDisplaySettings(settings);
    saved = Get32(settings, 0x58);
    chosen = m_spin->Count() == 0 ? -1 : m_spin->CurrentData();
    if (saved == -1 || saved == -2 || chosen == -1 || chosen == -2 || chosen == saved)
        m_app->SetValue(m_index, 0);
    else
        m_app->SetValue(m_index, 1);
}

/* FUNCTION: HGSHELL 0x100e76b6 */
DetailDefaultsAction::DetailDefaultsAction(ShellSpin *particles, ShellSpin *shadows, ShellSpin *lights,
                                           ShellSpin *textures, ShellSpin *sky, ShellSpin *filter,
                                           ShellSpin *speakers)
{
    m_particles = particles;
    m_shadows = shadows;
    m_lights = lights;
    m_textures = textures;
    m_sky = sky;
    m_filter = filter;
    m_speakers = speakers;
}

/* FUNCTION: HGSHELL 0x100e7962: the processor's speed as Cfg_ReadDisplay takes it (166 for a processor that is not
 * Intel's, 200 from the Pentium Pro on, else the measured speed), the fastest row it reaches, its detail words into
 * the spinners, which are then drawn */
void DetailDefaultsAction::Run()
{
    int type;
    int mhz;
    int best = 0;
    int row = 0;
    const int32_t *detail;

    if (m_enabled == 0)
        return;
    type = Shell_CpuType() & 0xffff;
    if ((type & 0x8000) == 0) {     /* 1.2 tests its "not Intel" flag 0x102fd300, which sets this bit */
        if (type < 6)
            mhz = Shell_CpuMhz(0);
        else
            mhz = 200;
    } else {
        mhz = 0xa6;
    }
    for (int i = 0; g_cpuDefaults[i].mhz != 0; i++) {
        if (g_cpuDefaults[i].mhz <= mhz && best < g_cpuDefaults[i].mhz) {
            best = g_cpuDefaults[i].mhz;
            row = i;
        }
    }
    detail = g_cpuDefaults[row].detail;
    m_textures->SelectData((detail[0] != 0) + 0xd);
    m_particles->SelectData((detail[1] != 0) + 7);
    m_lights->SelectData((detail[2] != 0) + 0xb);
    m_shadows->SelectData((detail[3] != 0) + 9);
    m_sky->SelectData((detail[4] != 0) + 0x13);
    m_filter->SelectData((detail[5] != 0) + 0x15);
    if (detail[6] >= 0 && detail[6] <= 5)
        m_speakers->SelectData(0x17 + detail[6]);
    m_textures->Draw();
    m_particles->Draw();
    m_lights->Draw();
    m_shadows->Draw();
    m_sky->Draw();
    m_filter->Draw();
    m_speakers->Draw();
}

/* FUNCTION: HGSHELL 0x100e3bae */
StoreCombatAction::StoreCombatAction(HGApp *app, const CombatSpins &spins)
{
    m_app = app;
    m_spins = spins;
}

/*
 * FUNCTION: HGSHELL 0x100e3c57: the graphics type's driver name (mcga.dll for -1, else vesa480.dll) and number,
 * the difficulty bytes 1, 0 and 5 (5 kept for a number outside 0 .. 2), the detail words (+0x14 into +0x18 and
 * +0x34 too) and the speakers (kept for a number outside 23 .. 28); hgdif.cfg's record then hgsnd.cfg's put back.
 * An empty graphics type spinner keeps the driver (see the top).
 */
void StoreCombatAction::Run()
{
    uint8_t difficulty[CFG_DIFFICULTY_SIZE];
    uint8_t settings[CFG_DISPLAY_SIZE];
    ShellSpin *const *spin = m_spins.spin;
    int32_t textures;
    int value;

    if (m_enabled == 0)
        return;
    m_app->GetDifficulty(difficulty);
    m_app->GetDisplaySettings(settings);
    if (spin[0]->Count() != 0) {
        int32_t driver = spin[0]->CurrentData();

        Put32(settings, 0x58, driver);
        strcpy((char *)settings + 0x48, driver == -1 ? "mcga.dll" : "vesa480.dll");
    }
    difficulty[1] = spin[2]->CurrentData() == 4;
    difficulty[0] = spin[3]->CurrentData() == 6;
    value = spin[1]->CurrentData();
    if (value == 0)
        difficulty[5] = 0;
    else if (value == 1)
        difficulty[5] = 1;
    else if (value == 2)
        difficulty[5] = 2;
    textures = spin[7]->CurrentData() == 0xe;
    Put32(settings, 0x14, textures);
    Put32(settings, 0x34, textures);
    Put32(settings, 0x18, textures);
    Put32(settings, 0x28, spin[4]->CurrentData() == 8);
    Put32(settings, 0x2c, spin[6]->CurrentData() == 0xc);
    Put32(settings, 0x30, spin[5]->CurrentData() == 10);
    Put32(settings, 0x38, spin[8]->CurrentData() == 0x14);
    Put32(settings, 0x3c, spin[9]->CurrentData() == 0x16);
    value = spin[10]->CurrentData();
    if (value >= 0x17 && value <= 0x1c)
        Put32(settings, 0x40, value - 0x17);
    m_app->SetDifficulty(difficulty);
    m_app->SetDisplaySettings(settings);
}

/* FUNCTION: HGSHELL 0x100e3ed0 */
LoadCombatAction::LoadCombatAction(HGApp *app, const CombatSpins &spins)
{
    m_app = app;
    m_spins = spins;
}

/* FUNCTION: HGSHELL 0x100e3f79: the reverse of 0x100e3c57 (the graphics type -1 unless the driver is
 * vesa480.dll, then +0x58's number), then every spinner drawn */
void LoadCombatAction::Run()
{
    uint8_t difficulty[CFG_DIFFICULTY_SIZE];
    uint8_t settings[CFG_DISPLAY_SIZE];
    ShellSpin *const *spin = m_spins.spin;
    char driver[0x10];
    int32_t speakers;

    if (m_enabled == 0)
        return;
    m_app->GetDifficulty(difficulty);
    m_app->GetDisplaySettings(settings);
    memcpy(driver, settings + 0x48, sizeof(driver));
    driver[sizeof(driver) - 1] = '\0';
    if (CompareNoCase(driver, "mcga.dll") == 0)
        spin[0]->SelectData(-1);
    else if (CompareNoCase(driver, "vesa480.dll") == 0)
        spin[0]->SelectData(Get32(settings, 0x58));
    else
        spin[0]->SelectData(-1);
    spin[2]->SelectData((difficulty[1] != 0) + 3);
    spin[3]->SelectData((difficulty[0] != 0) + 5);
    if (difficulty[5] == 0)
        spin[1]->SelectData(0);
    else if (difficulty[5] == 1)
        spin[1]->SelectData(1);
    else if (difficulty[5] == 2)
        spin[1]->SelectData(2);
    spin[7]->SelectData((Get32(settings, 0x14) != 0) + 0xd);
    spin[4]->SelectData((Get32(settings, 0x28) != 0) + 7);
    spin[6]->SelectData((Get32(settings, 0x2c) != 0) + 0xb);
    spin[5]->SelectData((Get32(settings, 0x30) != 0) + 9);
    spin[8]->SelectData((Get32(settings, 0x38) != 0) + 0x13);
    spin[9]->SelectData((Get32(settings, 0x3c) != 0) + 0x15);
    speakers = Get32(settings, 0x40);
    if (speakers >= 0 && speakers <= 5)
        spin[10]->SelectData(0x17 + speakers);
    spin[0]->Draw();
    spin[2]->Draw();
    spin[3]->Draw();
    spin[1]->Draw();
    spin[7]->Draw();
    spin[4]->Draw();
    spin[6]->Draw();
    spin[5]->Draw();
    spin[8]->Draw();
    spin[9]->Draw();
    spin[10]->Draw();
}
