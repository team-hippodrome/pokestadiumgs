#include "global.h"
#include "66B50.h"
#include "517E0.h"
#include "dp_intro.h"
#include "3280.h"
#include "35D60.h"
#include "4F800.h"
#include "65820.h"




extern void Fragment_Load(s32, void *, void *);
extern s32 Fragment_LoadAndCall(s32, void *, void *, s32, void *);
extern void func_80055948(s32);
extern void Display_ClearFramebufferLine(s32);
extern void func_8005777C(void);
extern void func_8005ADD8(s32);
extern void func_8005A364(s32);
extern void func_80051D64(s32, s32);
extern void func_80054E48(s32);


void func_80065F50(void) {
    Struct_80065F50_sp40 sp40;
    Struct_80065F50_sp38 sp38;
    Struct_80065F50_sp30 sp30;
    s32 s0;

    main_pool_push_state(0x656D736C);
    Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment12_ROM_START);
    Fragment_Load((((u32)D_81800000 & 0x0FF00000) >> 20) - 0x10, fragment4_ROM_START, fragment5_ROM_START);

    sp30.unk0 = 0;
    sp30.unk4 = (void *)0x826E0400;
    sp30.unk2 = 0;

    s0 = Fragment_LoadAndCall((((u32)D_82800000 & 0x0FF00000) >> 20) - 0x10, fragment10_ROM_START, fragment11_ROM_START, 0, &sp30);
    main_pool_pop_state(0x656D736C);

    if (s0 >= 0 && s0 < 4) {
        func_80064C94(s0);
        Audio_EnableModeFlag();
        Audio_ResetRequestId();
        main_pool_push_state(0x656D626B);
        func_80055948(3);
        Save_GetGbTowerSettings(&sp38);

        sp40.unk2 = sp38.unk0;
        sp40.unk3 = sp38.unk1;
        sp40.unk0 = sp38.unk4;
        sp40.unk4 = (sp38.unk2 & 1) != 0;

        main_pool_pop_state(0x656D626B);
        main_pool_push_state(0x656D756C);
        Audio_WaitForPendingTasks();
        Display_ClearFramebufferLine(1);
        Display_WaitForFrames(3);
        Audio_SetProcessingEnabled(1);
        func_80050994(&sp40);
        s0 = GbTower_RecvExitMesg();
        func_80050B40(&sp40);
        Display_ClearFramebufferLine(1);
        Display_WaitForFrames(3);
        Audio_SetProcessingEnabled(0);

        if (s0 != 0) {
            Game_ShutdownAndLoadFragment(func_80064C88(), s0);
        }
        main_pool_pop_state(0x656D756C);
        main_pool_push_state(0x656D626B);

        for (s0 = 0; s0 != 16; s0++) {
            func_8005777C();
        }

        for (s0 = 0; s0 < 4; s0++) {
            if (func_80064C88() == s0) {
                func_8005ADD8(func_80064C88());
            } else {
                func_8005A364(s0);
            }
        }

        func_80055948(3);
        Save_GetGbTowerSettings(&sp38);

        sp38.unk0 = sp40.unk2;
        sp38.unk1 = sp40.unk3;
        sp38.unk4 = sp40.unk0;
        Save_SetGbTowerSettings(&sp38);

        func_80051D64(0x14, 0);
        func_80054E48(3);
        main_pool_pop_state(0x656D626B);
    }

    Game_SetState(3);
}
