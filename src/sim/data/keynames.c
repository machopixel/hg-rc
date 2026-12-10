/* See keynames.h. */
#include "keynames.h"
#include "tables9.h"
LangCharMaps g_langCharMaps = {
    .at_14 = {0x9, 0x0},
    .p_16 = &g_keyNames,
    .p_1a = &g_keyNameList,
    .p_1e = &g_langRecordTable3,
    .at_22 = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x2b, 0x3c, 0x5f, 0x3e, 0x3f, 0x29, 0x21, 0x40, 0x23, 0x24, 0x25, 0x5e, 0x26, 0x2a, 0x28, 0x3a, 0x3a, 0x3e, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}
};
const char * g_keyNameList[125] = {
    &g_keyNameTexts[0x0], &g_keyNameTexts[0x10], &g_keyNameTexts[0x20], &g_keyNameTexts[0x30],
    &g_keyNameTexts[0x40], &g_keyNameTexts[0x50], &g_keyNameTexts[0x60], &g_keyNameTexts[0x70],
    &g_keyNameTexts[0x80], &g_keyNameTexts[0x90], &g_keyNameTexts[0xa0], &g_keyNameTexts[0xb0],
    &g_keyNameTexts[0xc0], &g_keyNameTexts[0xd0], &g_keyNameTexts[0xe0], &g_keyNameTexts[0xe8],
    &g_keyNameTexts[0xf0], &g_keyNameTexts[0xf8], &g_keyNameTexts[0x100], &g_keyNameTexts[0x108],
    &g_keyNameTexts[0x110], &g_keyNameTexts[0x118], &g_keyNameTexts[0x120], &g_keyNameTexts[0x128],
    &g_keyNameTexts[0x130], &g_keyNameTexts[0x138], &g_keyNameTexts[0x150], &g_keyNameTexts[0x168],
    &g_keyNameTexts[0x178], &g_keyNameTexts[0x190], &g_keyNameTexts[0x198], &g_keyNameTexts[0x1a0],
    &g_keyNameTexts[0x1a8], &g_keyNameTexts[0x1b0], &g_keyNameTexts[0x1b8], &g_keyNameTexts[0x1c0],
    &g_keyNameTexts[0x1c8], &g_keyNameTexts[0x1d0], &g_keyNameTexts[0x1d8], &g_keyNameTexts[0x1f0],
    &g_keyNameTexts[0x200], &g_keyNameTexts[0x218], &g_keyNameTexts[0x228], &g_keyNameTexts[0x240],
    &g_keyNameTexts[0x248], &g_keyNameTexts[0x250], &g_keyNameTexts[0x258], &g_keyNameTexts[0x260],
    &g_keyNameTexts[0x268], &g_keyNameTexts[0x270], &g_keyNameTexts[0x278], &g_keyNameTexts[0x288],
    &g_keyNameTexts[0x298], &g_keyNameTexts[0x2a8], &g_keyNameTexts[0x2b8], &g_keyNameTexts[0x2d0],
    &g_keyNameTexts[0x2e0], &g_keyNameTexts[0x2f0], &g_keyNameTexts[0x300], &g_keyNameTexts[0x308],
    &g_keyNameTexts[0x310], &g_keyNameTexts[0x318], &g_keyNameTexts[0x320], &g_keyNameTexts[0x328],
    &g_keyNameTexts[0x330], &g_keyNameTexts[0x338], &g_keyNameTexts[0x340], &g_keyNameTexts[0x348],
    &g_keyNameTexts[0x350], &g_keyNameTexts[0x360], &g_keyNameTexts[0x370], &g_keyNameTexts[0x380],
    &g_keyNameTexts[0x390], &g_keyNameTexts[0x3a0], &g_keyNameTexts[0x3b8], &g_keyNameTexts[0x3c8],
    &g_keyNameTexts[0x3d8], &g_keyNameTexts[0x3e8], &g_keyNameTexts[0x400], &g_keyNameTexts[0x408],
    &g_keyNameTexts[0x418], &g_keyNameTexts[0x428], &g_keyNameTexts[0x438], &g_keyNameTexts[0x448],
    &g_keyNameTexts[0x458], &g_keyNameTexts[0x470], &g_keyNameTexts[0x488], &g_keyNameTexts[0x490],
    &g_keyNameTexts[0x498], &g_keyNameTexts[0x4a8], &g_keyNameTexts[0x4b0], &g_keyNameTexts[0x4b8],
    &g_keyNameTexts[0x4c0], &g_keyNameTexts[0x4c8], &g_keyNameTexts[0x4d8], &g_keyNameTexts[0x4f0],
    &g_keyNameTexts[0x508], &g_keyNameTexts[0x520], &g_keyNameTexts[0x538], &g_keyNameTexts[0x548],
    &g_keyNameTexts[0x560], &g_keyNameTexts[0x578], &g_keyNameTexts[0x588], &g_keyNameTexts[0x598],
    &g_keyNameTexts[0x5a0], &g_keyNameTexts[0x5a8], &g_keyNameTexts[0x5b0], &g_keyNameTexts[0x5b8],
    &g_keyNameTexts[0x5c8], g_keyNameNone, &g_keyNameTexts[0x5d8], &g_keyNameTexts[0x5e8],
    &g_keyNameTexts[0x600], &g_keyNameTexts[0x610], g_keyNameNone, &g_keyNameTexts[0x620],
    &g_keyNameTexts[0x630], &g_keyNameTexts[0x640], &g_keyNameTexts[0x650], &g_keyNameTexts[0x660],
    &g_keyNameTexts[0x670], g_keyNameNone, g_keyNameNone, g_keyNameNone,
    g_keyNameNone};
uint8_t g_langRecordTable3[0x200] = {0};
char g_keyNameTexts[0x680] = "Escape Key\000\000\000\000\000\000Number One\000\000\000\000\000\000Number Two\000\000\000\000\000\000Number Three\000\000\000\000"
    "Number Four\000\000\000\000\000Number Five\000\000\000\000\000Number Six\000\000\000\000\000\000Number Seven\000\000\000\000"
    "Number Eight\000\000\000\000Number Nine\000\000\000\000\000Number Zero\000\000\000\000\000Minus (-) Key\000\000\000"
    "Equal (=) Key\000\000\000Backspace Key\000\000\000Tab Key\000Q Key\000\000\000W Key\000\000\000E Key\000\000\000"
    "R Key\000\000\000T Key\000\000\000Y Key\000\000\000U Key\000\000\000I Key\000\000\000O Key\000\000\000P Key\000\000\000Left Bra"
    "cket ([) Key\000\000\000\000Right Bracket (]) Key\000\000\000Enter (CR) Key\000\000Left Con"
    "trol Key\000\000\000\000\000\000\000\000A Key\000\000\000S Key\000\000\000D Key\000\000\000F Key\000\000\000G Key\000\000\000H Key\000\000\000"
    "J Key\000\000\000K Key\000\000\000L Key\000\000\000Semicolon (;) Key\000\000\000\000\000\000\000Quote (\042) Key\000\000\000"
    "Back Quote (`) Key\000\000\000\000\000\000Left Shift Key\000\000Backslash (\134) Key\000\000\000\000\000\000\000"
    "Z Key\000\000\000X Key\000\000\000C Key\000\000\000V Key\000\000\000B Key\000\000\000N Key\000\000\000M Key\000\000\000Comma (,"
    ") Key\000\000\000Period (.) Key\000\000Slash (/) Key\000\000\000Right Shift Key\000Grey Sta"
    "r (*) Key\000\000\000\000\000\000\000Left Alt Key\000\000\000\000Spacebar\000\000\000\000\000\000\000\000CAPS Lock Key\000\000\000"
    "F1 Key\000\000F2 Key\000\000F3 Key\000\000F4 Key\000\000F5 Key\000\000F6 Key\000\000F7 Key\000\000F8 Key\000\000"
    "F9 Key\000\000F10 Key\000NUM Lock Key\000\000\000\000Scroll Lock Key\000Home Key\000\000\000\000\000\000\000\000"
    "Up Arrow Key\000\000\000\000Page Up Key\000\000\000\000\000Grey Minus (-) Key\000\000\000\000\000\000Left Arr"
    "ow Key\000\000Keypad 5 Key\000\000\000\000Right Arrow Key\000Grey Plus (+) Key\000\000\000\000\000\000\000"
    "End Key\000Down Arrow Key\000\000Page Down Key\000\000\000Insert Key\000\000\000\000\000\000Delete K"
    "ey\000\000\000\000\000\000SYSREQ Key\000\000\000\000\000\000Keypad Enter Key\000\000\000\000\000\000\000\000Left Back Slash "
    "(\134) Key\000F11 Key\000F12 Key\000Grey Slash (/)\000\000PA1 Key\000F13 Key\000F14 Key\000"
    "F15 Key\000Grey Home Key\000\000\000Grey Up Arrow Key\000\000\000\000\000\000\000Grey Page Up Key"
    "\000\000\000\000\000\000\000\000Grey Left Arrow Key\000\000\000\000\000Grey Right Arrow Key\000\000\000\000Grey End"
    " Key\000\000\000\000Grey Down Arrow Key\000\000\000\000\000Grey Page Down Key\000\000\000\000\000\000Grey Ins"
    "ert Key\000Grey Delete Key\000F21 Key\000F22 Key\000F23 Key\000F24 Key\000UNNAMED "
    "Key\000\000\000\000\000Erase EOF Key\000\000\000Copy Play Key\000\000\000Right Control Key\000\000\000\000\000\000\000"
    "Right Alt Key\000\000\000CR Sel Key\000\000\000\000\000\000EX Sel Key\000\000\000\000\000\000UNAMED_2 Key\000\000\000\000"
    "Clear Key\000\000\000\000\000\000\000Shift Key\000\000\000\000\000\000\000Control Key\000\000\000\000\000Any Alt Key\000\000\000\000\000";
char g_keyNameNone[4] = {0};
