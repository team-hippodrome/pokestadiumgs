#include "global.h"
#include "4AAD0.h"


/*
 * Empty function. Called by Game_ReadInputs (//@src/65820.c).
 */
void func_80049ED0(void) {
}

extern s32 D_801270A8; extern s32 sRepeatController; void Input_SetRepeatController(s32 value) { D_801270A8 = 10; sRepeatController = value; }

s32 Input_GetRepeatedDPad(void) {
    unk_D_801270AC *state=(unk_D_801270AC *)(u32)sRepeatController; u32 flags;
    flags=state->unk_08;
    if(flags&0x800){D_801270A8=10;return 0x800;}if(flags&0x400){D_801270A8=10;return 0x400;}if(flags&0x200){D_801270A8=10;return 0x200;}if(flags&0x100){D_801270A8=10;return 0x100;}
    D_801270A8 -= 1;
    if (D_801270A8 <= 0) {
      D_801270A8=0; flags=state->unk_06;
      if(flags&0x800){D_801270A8=2;return 0x800;}if(flags&0x400){D_801270A8=2;return 0x400;}if(flags&0x200){D_801270A8=2;return 0x200;}if(flags&0x100){D_801270A8=2;return 0x100;}
    }
    return 0;
}
