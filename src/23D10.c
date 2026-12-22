#include "229E0.h"
#include "23D10.h"
#include "26CC0.h"



extern void func_80025294();
/*
 * Plays a sound effect selected by arg0. arg0 0 plays 0x66 and arg0 1 plays 0x65 through
 * func_80025294. arg0 340 (0x154) reads entry arg1 (0-61) of the signed table D_800901BC and,
 * when the entry is not negative, plays entry + 0x1000D. Callers pass a third argument that the
 * two-parameter definition ignores.
 * Called by battle_order_select fragment12_E7C00.c (func_81403938, func_81403B7C)
 * (//@src/fragments/battle_order_select/fragment12_E7C00.c) and by func_88B00020
 * (//@src/fragments/mystery_gift/fragment40_1DC1F0.c, arg0 0x154).
 */
void func_80023110(s32 arg0, s32 arg1) {
    s32 sound;

    switch (arg0) {
        case 0:
            func_80025294(0x66);
            return;
        case 1:
            func_80025294(0x65);
            return;
        case 340:
            if ((arg1 >= 0) && (arg1 < 62)) {
                sound = D_800901BC[arg1];
                if (sound >= 0) {
                    func_80025294(sound + 0x1000D, 0, 0);
                }
            }
            return;
    }
}

