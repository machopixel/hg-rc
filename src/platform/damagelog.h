#ifndef HG_DAMAGELOG_H
#define HG_DAMAGELOG_H

/*
 * The damage log (debug.log, always on): the game's own debug print 0x10083495 was empty; the damage routine still
 * calls it after every hit with its damage format (0x10145344), and this prints exactly that message.
 */

/* The game's damage format (the only text logged); set when the sim is loaded. */
void Debug_DamageLogSetFormat(const char *format);

/* The game's debug print: logs the damage message, ignores every other text. */
void __cdecl Debug_DamageLogPrint(const char *fmt, ...);

/* The debug text screen (80 columns of character / attribute pairs,
   `rows` rows) to debug.log: every row whose characters changed since the last call, as "MONO nn: text". */
void Debug_MonoScreen(const unsigned char *cells, int rows);

/* Hits logged so far. */
extern unsigned long g_damageLines;

#endif
