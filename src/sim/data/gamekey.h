/* The game-key map's tables, named: the actions a gamekey.map line may name and the key names a key sequence may
   use (Input_LoadGameKeys). */
#ifndef HG_SIM_DATA_GAMEKEY_H
#define HG_SIM_DATA_GAMEKEY_H

#include <stdint.h>

#pragma pack(push, 1)
/* an action: its name and the code a key sequence is bound to (5 bytes, as the original packs them) */
#pragma pack(pop)   /* GameKeyAction is not packed */
typedef struct GameKeyAction {
    const char *name;
    uint8_t code;
} GameKeyAction;
#pragma pack(push, 1)
/* a key name and the value it adds to a sequence's sum (6 bytes) */
#pragma pack(pop)   /* GameKeyModifier is not packed */
typedef struct GameKeyModifier {
    const char *name;
    int16_t value;
} GameKeyModifier;

#define GAMEKEY_ACTIONS 0xc4
#define GAMEKEY_MODIFIERS 0x1b
extern const GameKeyAction g_gameKeyActions[GAMEKEY_ACTIONS];  /* (was 0x1013ff00) */
extern const GameKeyModifier g_gameKeyModifiers[GAMEKEY_MODIFIERS];  /* (was 0x101402d8) */

#endif
