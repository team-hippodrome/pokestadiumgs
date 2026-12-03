#include "global.h"
#include "gb_tower_emulator.h"

// Still owned by the fragment's asm data, rodata and bss segments.
extern s32 D_815125C0; // set by func_8150E028, cleared by func_8150E038
extern s32 D_81512624; // write-timestamp span of one output buffer at normal speed
extern f32 D_81512628; // divisor that turns a channel frequency into a phase step
extern s32 D_8151262C; // noise loop start
extern s32 D_81512630; // noise loop end
extern f32 D_8152E810; // 1500.0f
extern f32 D_8152E814; // 1500.0f
extern s32 D_815310C8; // write-timestamp span of one output buffer

void func_8150E020(void) {
}

void func_8150E028(void) {
    D_815125C0 = 1;
}

void func_8150E038(void) {
    D_815125C0 = 0;
}

void func_8150E044(void) {
}

// double_speed is the CGB KEY1 current-speed flag; double speed packs twice as many CPU
// cycles into each output buffer.
void func_8150E04C(s32 double_speed) {
    if (double_speed == 0) {
        D_815310C8 = D_81512624;
        D_81512628 = D_8152E810;
        return;
    }
    D_815310C8 = D_81512624 * 2;
    D_81512628 = D_8152E814;
}

void func_8150E0A0(s32 start, s32 end) {
    D_8151262C = start;
    D_81512630 = end;
}

// Wave channel: 65536 / (2048 - period) Hz -> 16.16 phase step.
u32 func_8150E0B4(u16 period) {
    u32 temp;

    if (period == 0) {
        return 0;
    }
    temp = ((65536.0f / (0x800 - period)) / D_81512628) * 65536;
    return temp;
}

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150E190.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150E2BC.s")

void func_8150E38C(void) {
}

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150E394.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150E470.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150E75C.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150E958.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150EAF4.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150ED68.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150F55C.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150F93C.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150FAB0.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150FB5C.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150FC18.s")

void func_8150FD60(void) {
}

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150FD68.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_8150FE44.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_81510128.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_81510134.s")

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/gb_tower_emulator/gb_tower_emulator_15957C0/func_81510140.s")
