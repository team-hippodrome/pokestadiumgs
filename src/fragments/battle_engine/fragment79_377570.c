#include "global.h"
#include "fragment79.h"
#include "641E0.h"
#include "3E40.h"

// One entry per script command: handler and command length in bytes.

void func_84107CE0(void) {
    D_84190170 = NULL;
}

void func_84107CEC(void) {
    D_84190178 = 0;
    D_84190170 += 4;
}

void func_84107D0C(void) {
    D_84190170 += 4;
}

void func_84107D24(void) {
    D_84190174 = NULL;
    D_84190178 = 0;
    D_84190170 += 4;
}

void func_84107D4C(void) {
    unk_D_84190170 *ptr = (unk_D_84190170 *)D_84190170;
    ((void (*)(s32, s32))ptr->unk_04)(ptr->unk_08, ptr->unk_0C);
    D_84190170 += 0x10;
}

// Script command handler: steps the script pointer D_84190170 past this command, then
// skips whole commands (length from the command's D_8416A218 entry) until it reaches
// command 3 or the command 10 whose zero-based occurrence number equals D_8416A210.
void func_84107D90(void) {
    s32 index;
    u8 cmd;

    index = 0;
    D_84190170 += 4;
    while (TRUE) {
        cmd = *D_84190170;
        if (cmd == 10) {
            if (index == D_8416A210) {
                break;
            }
            index++;
        } else if (cmd == 3) {
            break;
        }
        D_84190170 += D_8416A218[cmd].size;
    }
}

void func_84107E08(void) {
    D_84190170 += 4;
}

void func_84107E20(void) {
    u8 cmd;

    D_84190170 += 4;
    while (TRUE) {
        cmd = *D_84190170;
        if (cmd == 3) {
            break;
        }
        if (cmd == 0) {
            break;
        }
        D_84190170 += D_8416A218[cmd].size;
    }
}
extern s16 D_8416A214;
void func_84107E70(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = source->unk_00;
        D_84190174->unk_05 = source->unk_01;
        D_84190174->unk_07 = source->unk_02;
        D_84190174->unk_09 = 0;
        D_84190174->unk_0A = D_8416A214;
    }
    D_84190170 += 8;
}

void func_84107F18(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = source->unk_00;
        D_84190174->unk_05 = source->unk_01;
        D_84190174->unk_07 = source->unk_02;
        D_84190174->unk_09 = 1;
        D_84190174->unk_0A = D_8416A214;
    }
    D_84190170 += 8;
}

void func_84107FC4(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = source->unk_00;
        D_84190174->unk_05 = source->unk_01;
        D_84190174->unk_07 = source->unk_02;
        D_84190174->unk_09 = 7;
    }
    D_84190170 += 8;
}

void func_84108060(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = ((unk_func_84100B3C *)source)->unk_00;
        D_84190174->unk_05 = 0;
        D_84190174->unk_07 = 1;
        D_84190174->unk_09 = 2;
    }
    D_84190170 += 8;
}

void func_841080F8(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = ((unk_func_84100B3C *)source)->unk_00;
        D_84190174->unk_05 = 0;
        D_84190174->unk_07 = 1;
        D_84190174->unk_09 = 4;
    }
    D_84190170 += 8;
}

void func_84108190(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = ((unk_func_84100B3C *)source)->unk_00;
        D_84190174->unk_05 = 0;
        D_84190174->unk_07 = 1;
        D_84190174->unk_09 = 8;
    }
    D_84190170 += 8;
}

void func_84108228(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = ((unk_func_84100DE4 *)source)->unk_00;
        D_84190174->unk_05 = 0;
        D_84190174->unk_07 = 1;
        D_84190174->unk_09 = 5;
    }
    D_84190170 += 8;
}

void func_841082C0(void) {
    unk_D_84190170 *ptr;
    unk_Particle_10 *source;

    ptr = (unk_D_84190170 *)D_84190170;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    D_84190174 = func_84105DD0();
    if (D_84190174 == NULL) {
        D_84190170 = NULL;
    } else {
        D_84190174->unk_00 = source;
        D_84190174->unk_04 = ((unk_func_84100DE4 *)source)->unk_00;
        D_84190174->unk_05 = 0;
        D_84190174->unk_07 = 1;
        D_84190174->unk_09 = 6;
    }
    D_84190170 += 8;
}

void func_84108358(void) {
    s32 index;

    index = func_8411E1F8(D_84190194);
    if (Pokemon_IsShinyDvs(D_84193DD0->sides[index].dvs) == 1) {
        D_8416A210 = 1;
    } else {
        D_8416A210 = 0;
    }
}

void func_841083B0(void) {
    s32 index;

    switch (D_8416A214) {
        case 10:
        case 15:
        case 22:
        case 154:
        case 163:
        case 206:
        case 210:
        case 211:
        case 231:
        case 232:
            D_8416A210 = 0;
            switch (D_84190194->displayObject.modelId) {
                case 0x23:
                case 0x34:
                case 0x42:
                case 0x47:
                case 0x69:
                case 0x7B:
                case 0x86:
                case 0xB0:
                case 0xB5:
                case 0xBE:
                case 0xCD:
                case 0xD1:
                case 0xD4:
                case 0xD9:
                case 0xF8:
                case 0xFA:
                    D_8416A210 = 1;
                    break;
            }
            break;
        case 217:
            if (D_84193DD0->animFlags & 0x40) { D_8416A210 = 1; } else { D_8416A210 = 0; }
            break;
        case 168:
            if (D_84193DD0->animFlags & 0x20) { D_8416A210 = 1; } else { D_8416A210 = 0; }
            break;
        case 173:
            index = func_8411E1F8(D_84190198);
            if ((D_84193DD0->sides[index].status & 7) == 0) {
                D_8416A210 = 0;
            } else if ((D_84193DD0->animFlags & 7) == 1) {
                D_8416A210 = 1;
            } else {
                D_8416A210 = 2;
            }
            break;
        case 274:
        case 290:
        case 292:
        case 298:
        case 299:
            func_84108358();
            break;
    }
    D_84190170 += 4;
}

void func_84108630(void) {
    D_84190178 = 1;
    D_84190170 += 4;
}

void func_84108654(u16 arg0, u16 arg1) {
    u8 *temp_s0;
    ScriptCommand *var_p;

    D_84190170 = D_84182154[arg0];
    D_8416A214 = arg1;
    temp_s0 = D_84190170;
    var_p = D_8416A218;
    if (temp_s0 != NULL) {
        do {
            var_p[*temp_s0].callback();
            temp_s0 = D_84190170;
        } while (temp_s0 != NULL);
    }
}
s32 D_8416A210 = 0;
s16 D_8416A214 = 0;
// Defining the table in this file also makes as1 treat func_841083B0's entry as an
// address-taken label, which retail's delay-slot fill in its outer switch needs.
ScriptCommand D_8416A218[] = {
    { func_84107CE0, 4 },
    { func_84107CEC, 4 },
    { func_84107D0C, 4 },
    { func_84107D24, 4 },
    { func_84107E70, 8 },
    { func_84108060, 8 },
    { func_841080F8, 8 },
    { func_84108228, 8 },
    { func_84107F18, 8 },
    { func_84107D90, 4 },
    { func_84107E08, 4 },
    { func_84107E20, 4 },
    { func_84107D4C, 16 },
    { func_841082C0, 8 },
    { func_84107FC4, 8 },
    { func_84108190, 8 },
    { func_841083B0, 4 },
    { func_84108630, 4 },
    { NULL, 0 },
};
