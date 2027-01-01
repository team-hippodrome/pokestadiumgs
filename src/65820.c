#include "global.h"
#include <PR/os_internal_reg.h>
#include "65820.h"
#include "36220.h"
#include "4AAD0.h"
#include "517E0.h"
#include "56F90.h"
#include "65E20.h"
#include "6670.h"
#include "667B0.h"
#include "66990.h"
#include "66B50.h"
#include "66DF0.h"
#include "672F0.h"
#include "674C0.h"
#include "674D0.h"
#include "67F00.h"
#include "68F90.h"
#include "69650.h"
#include "69F70.h"
#include "6AA10.h"
#include "6DEC0.h"
#include "72C30.h"
#include "dp_intro.h"
#include "3280.h"
#include "35D60.h"
#include "47580.h"
#include "4C2E0.h"
#include "585D0.h"


/* Returns `arg0`, or -16 (no valid state) when the cartridge halfword at ROM
 * offset 0xE38 is not 0x828A while the PI is idle. Game_Thread passes every
 * game state through it. */
s32 Game_CheckRomSignature(s32 arg0) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    if (!(IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY))) {
        if ((IO_READ(PI_DOM1_ADDR2 + 0xE38) & 0xFFFF) != 0x828A) {
            arg0 = -16;
        }
    }
    osSetIntMask(mask);
    return arg0;
}

/* Returns the active Transfer Pak port D_80128BE0 (0-3), or -1 when none is set. Shared by every mode
 * that reads a Game Boy cartridge (Pokemon Lab, Trade Machine, Mystery Gift, GB Tower). Stadium 1 has the
 * same pair as GbSave_GetActivePort/SetActivePort. */
s32 GbSave_GetActivePort(void) {
    return D_80128BE0;
}

/* Sets the active Transfer Pak port D_80128BE0 to `value` (0-3); returns 0 for an out-of-range port.
 * Counterpart of GbSave_GetActivePort. */
s32 GbSave_SetActivePort(s32 value) { s32 result = 0; if (value >= 0 && value < 4) { D_80128BE0 = value; result = 1; } return result; }


/* Stores `arg0` in D_80128BE8 (read back by func_80064CC4). Game_State02_Run sets it from the area select result (+0x02) before entering state 14;
 * func_80068B78 sets 0. While it is 0, BattleSetup_BuildPrepArgs (mode kinds 0x200/0x500, and 0x700 with +0x1B == 3) copies D_80128BEA into its output
 * at +0xC, otherwise it writes -1; Game_State14_BattleNow turns it into -1 (0) or 1. Its meaning is not established.
 * pj64: not called on the Poke Cup path into battle, so it is not a hook for every route into state 14. */
void func_80064CB8(s32 arg0) {
    D_80128BE8 = arg0;
}


/*
 * Returns the s16 global D_80128BE8.
 * Called by Game_State14_BattleNow (//@src/69F70.c) and BattleSetup_BuildPrepArgs (//@src/6AA80.c).
 */
s16 func_80064CC4(void) {
    return D_80128BE8;
}


/* Stores `arg0` in D_80128BEA (read back by func_80064CDC). Game_State02_Run sets it from the area select result (+0x04) before entering state 14;
 * func_80068B78 sets it from a 2-bit setup field (bf_05). BattleSetup_BuildPrepArgs copies it to its output at +0xC while D_80128BE8 is 0.
 * Its meaning is not established.
 * pj64: not called on the Poke Cup path into battle. */
void func_80064CD0(s32 arg0) {
    D_80128BEA = arg0;
}


/*
 * Returns the s16 global D_80128BEA.
 * Called by BattleSetup_BuildPrepArgs (//@src/6AA80.c).
 */
s16 func_80064CDC(void) {
    return D_80128BEA;
}

s32 Fragment_LoadAndCall(s32 arg0, u8* romStart, u8* romEnd, u32 arg3, u32 arg4) {
    s32 result;
    S1_FragmentEntry func;

    func = Fragment_Load(arg0, romStart, romEnd);

    result = func(arg3, arg4);

    main_pool_try_free(func);

    return result;
}

/* Starts a controller read, waits for it and updates the controller states. */
void Game_ReadInputs(void) { Cont_StartReadInputs(); Cont_ReadInputs(); func_80049ED0(); }

extern void Display_ClearFramebufferLine(s32);
extern s32 Fragment_LoadAndCall(s32, u8 *, u8 *, u32, u32);
void Game_ShutdownAndLoadFragment(s32 arg0, s32 arg1) {
    osViBlack(1U);
    GbTower_PowerOffAllPaks();
    Audio_StopProcessing();
    func_80064DF4();
    Display_ClearFramebufferLine(1);
    Display_ApplyPendingVideoMode();
    Display_WaitForFrames(0xA);
    main_pool_pop_state(0x47414D45);
    Fragment_LoadAndCall((((u32) &D_82A00000 & 0x0FF00000) >> 20) - 0x10,
        fragment23_ROM_START, fragment24_ROM_START, (u32) arg0, (u32) arg1);
}

/* Empty. Called before a shutdown by Game_ShutdownAndLoadFragment and the pre-NMI handler. In Stadium 1
 * the same call site reset the 64DD drive.
 * pj64 (Dec 20 hunt on a382167): hit in scene "soft reset prenmi", called from Sched_HandlePreNMI+0x44. */
void func_80064DF4(void) {
}

s32 Game_SetState(s32 value) { s32 result = 0; if (value != D_8009DE94) { D_80128BE4 = D_8009DE94; D_8009DE94 = value; result = 1; } return result; }


s32 Game_GetState(void) {
    return D_8009DE94;
}


/* Returns D_80128BE4, the game state that Game_SetState replaced at its last change. Game_State02_Run checks it for state 1. */
s32 Game_GetPreviousState(void) {
    return D_80128BE4;
}

extern u8 fragment22_ROM_START;
void Game_State11_Options(void) {
    s32 sp24;

    main_pool_push_state(0x6F70746E);
    sp24 = Fragment_LoadAndCall(((u32) ((s32) &D_82700000 & 0x0FF00000) >> 0x14) - 0x10, &fragment22_ROM_START, fragment23_ROM_START, 0U, 0U);
    main_pool_pop_state(0x6F70746E);
    if (sp24 == 0) {
        Game_SetState(2);
        return;
    }
    Game_SetState(1);
}

extern void Cont_SetupControllers();
void func_80035140(s32 value);
void ResourceManager_LoadBootText(void);
void SceneLoader_StartThread(void);
void func_8006D240(void);
void Game_ThreadInit(void) {
    __osSetFpcCsr(0x01000C01);
    Cont_SetupControllers();
    func_80035140(US_JP(1, 0));
    RomTable_Load();
    ResourceManager_LoadBootText();
    Font_LoadAnkTables();
    SceneLoader_StartThread();
    func_8006D240();
    Game_SetState(0x11);
    D_80128BE0 = -1;
    D_8009DE90 = 0;
    main_pool_push_state(0x47414D45);
}

/* On the first call only: initializes the save data and scans every
 * Transfer Pak port for Game Boy saves. */
void Game_InitSavesOnce(void) {
    if (D_8009DE90 == 0) {
        D_8009DE90 = 1;
        SpeciesModel_LoadTable();
        Save_InitAtBoot();
        main_pool_push_state(0x4750414B);
        GbSave_ScanAllPorts();
        main_pool_pop_state(0x4750414B);
    }
}

extern void Audio_RequestIfChanged(s32);
void Game_Thread(s32 arg0) {
    s32 state;

    Game_ThreadInit();
loop:
    state = Game_CheckRomSignature(D_8009DE94);
    switch (state) {
    case 17: Audio_SetModeBlocking(0, 0, 0); Game_State17_Boot(); break;
    case 1: Game_State01_TitleLoop(); break;
    case 2: Audio_SetModeBlocking(2, 0, 0); Audio_RequestIfChanged(0x25); Game_State02_Run(); break;
    case 3: Audio_SetModeBlocking(2, 0, 0); Audio_RequestIfChanged(0x25); Game_State03_StadiumSelect(); break;
    case 4: Game_State04_GbTower(); break;
    case 5: Audio_SetModeBlocking(3, 0, 0); Audio_RequestIfChanged(8); Game_State05_Run(); Game_SetState(3); break;
    case 6: Game_State06_Academy(); break;
    case 7: Audio_SetModeBlocking(5, 0, 0); Audio_RequestIfChanged(0x29); Game_State07_MyRoom(); break;
    case 8: Game_State08_Stadium(); break;
    case 9: Game_State09_GymLeaderCastle(); break;
    case 10: Audio_SetModeBlocking(6, 0, 0); Game_State10_MiniGames(0); Game_SetState(3); Audio_ResetRequestId(); break;
    case 11: Audio_SetModeBlocking(2, 0, 0); Audio_RequestIfChanged(0x2A); Game_State11_Options(); break;
    case 12: Audio_SetModeBlocking(0x1E, 0, 0); Game_State12_Nop(); break;
    case 13: Game_State13_EventBattle(); break;
    case 14: Game_State14_BattleNow(); break;
    case 15: Game_State15_Run(); break;
    case 16: Game_State16_FreeBattle(); break;
    case 18: Game_State18_Run(); break;
    case 19: Audio_RequestIfChanged(0x44); Game_State19_Run(); Game_SetState(2); break;
    default: break;
    }
    goto loop;
}

/*
 * Empty function. No caller found in code or data statically.
 */
void func_80065210(s32 arg0) { }
