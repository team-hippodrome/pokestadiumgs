#include "global.h"
#include "fragment79.h"

/* Empty debug controller input stub called by BattleScene_UpdateDebugStepFrame. */
void func_841242B0(u8 *arg0, s32 arg1, s32 arg2) {}

/* Empty retail debug hook called during actor model refreshes in fragment79_380A00.c. */
void func_841242C0(void) {
}

/* Empty retail debug actor hook invoked for debug mode 1 by BattleDebug_DispatchActorMode. */
void func_841242C8(ActivePokemon *arg0) {}

/* Empty retail debug actor hook invoked for debug mode 0 by BattleDebug_DispatchActorMode. */
void func_841242D0(ActivePokemon *arg0) {}

/* Sets debug flag bit 0 on both active Pokémon (unk_7EC) and dispatches side 0 to stub func_841242D0 (mode 0) or func_841242C8 (mode 1) based on sBattleSceneDebugState->unk_80. */
void BattleDebug_DispatchActorMode(void) {
    s16 mode;
    sSide0BattleActor->unk_7EC |= 1;
    sSide1BattleActor->unk_7EC |= 1;
    mode = sBattleSceneDebugState->unk_80;
    if (mode == 0)
        goto call_d0;
    if (mode != 1)
        goto finish;
    goto call_c8;
call_d0:
    func_841242D0(sSide0BattleActor);
    goto finish;
call_c8:
    func_841242C8(sSide0BattleActor);
finish:
    ;
}
