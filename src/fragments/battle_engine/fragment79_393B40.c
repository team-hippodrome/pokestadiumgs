#include "global.h"
#include "fragment79.h"


void func_841242B0(u8 *arg0, s32 arg1, s32 arg2) {}

void func_841242C0(void) {
}

void func_841242C8(ActivePokemon *arg0) {}

void func_841242D0(ActivePokemon *arg0) {}

void func_841242D8(void) {
    s16 mode;
    D_84191208->unk_7EC |= 1;
    D_8419120C->unk_7EC |= 1;
    mode = D_84193FA0->unk_80;
    if (mode == 0)
        goto call_d0;
    if (mode != 1)
        goto finish;
    goto call_c8;
call_d0:
    func_841242D0(D_84191208);
    goto finish;
call_c8:
    func_841242C8(D_84191208);
finish:
    ;
}
