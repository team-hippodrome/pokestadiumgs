#include "global.h"
#include "6AA10.h"
#include "3280.h"
#include "65820.h"
extern void _bzero(void *, s32);


void func_80069E10(void) {}
void func_80069E10_padding(void) {}
void func_80069E10_padding2(void) {}
void func_80069E10_padding3(void) {}
void func_80069E10_padding4(void) {}

void Game_State18_Run(void) {
    u8 sp1C[0x7C];
    _bzero(sp1C, 0x1F);
    main_pool_push_state(0x62747063);
    main_pool_pop_state(0x62747063);
    Game_SetState(2);
}
