#include "229E0.h"
#include "35D40.h"


 void func_80035140(s32 value) { D_80094850 = value; }

/* Returns the language mode D_80094850 (set to 1 by Game_ThreadInit through func_80035140). GbText_SelectDefaultCharTable
 * maps 1 to English, 2-3 to French/German and 4-5 to Italian/Spanish Game Boy character tables. */
s32 Game_GetLanguageMode(void) { return (s32)D_80094850; }

