#include "229E0.h"
#include "35D40.h"


 void func_80035140(s32 value) { D_80094850 = value; }

/* Returns the game's language mode D_80094850 (set by func_80035140; 1 in the US ROM). The mode selects the Game Boy
 * character table (1 English, 2-3 French/German, 4-5 Italian/Spanish) and the mail nationality code, and 0 switches the
 * font to its Japanese widths and spacing. The PC port reads the same modes for the European ROMs (diaulos
 * language_rom.cpp). */
s32 Game_GetLanguageMode(void) { return (s32)D_80094850; }

