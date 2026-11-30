#include "global.h"
#include "fragment26.h"


#ifdef VERSION_US
extern Func81003CC0Global *D_8009491C;

void DisplayList_SetFlagInRange(s32 arg0, Func81003CC0State *arg1) {
    s32 temp_a2;
    s32 var_v1;
    Func81003CC0Range *temp_v0;
    Func81003CC0Flag *temp_v0_2;

    if (arg0 == 2) {
        temp_v0 = arg1->range;
        var_v1 = 0;
        if (D_8009491C->unk_40 == temp_v0->unk_00) {
            temp_a2 = ((s32) D_8009491C->unk_48 >> 16) & 0xFFFF;
            if ((temp_a2 >= (s32) temp_v0->unk_02) && ((s32) temp_v0->unk_04 >= temp_a2)) {
                var_v1 = 1;
            }
        }
        if (var_v1 == 1) {
            temp_v0_2 = arg1->flag;
            temp_v0_2->unk_01 |= 1;
            return;
        }
        temp_v0_2 = arg1->flag;
        temp_v0_2->unk_01 &= 0xFFFE;
    }
}

void DisplayList_SetFlagOutOfRange(s32 arg0, Func81003CC0State *arg1) {
    s32 temp_a2;
    s32 var_v1;
    Func81003CC0Range *temp_v0;
    Func81003CC0Flag *temp_v0_2;

    if (arg0 == 2) {
        temp_v0 = arg1->range;
        var_v1 = 1;
        if (D_8009491C->unk_40 == temp_v0->unk_00) {
            temp_a2 = ((s32) D_8009491C->unk_48 >> 16) & 0xFFFF;
            if ((temp_a2 >= (s32) temp_v0->unk_02) && ((s32) temp_v0->unk_04 >= temp_a2)) {
                var_v1 = 0;
            }
        }
        if (var_v1 == 1) {
            temp_v0_2 = arg1->flag;
            temp_v0_2->unk_01 |= 1;
            return;
        }
        temp_v0_2 = arg1->flag;
        temp_v0_2->unk_01 &= 0xFFFE;
    }
}

extern s32 ModelAnim_ResolveEventIndex();
void func_81003D50(Func81003D50StateAlt *arg0, s32 arg1, Func81003D50TableAlt *arg2) {
    arg0->unk_20 = -1;
    arg0->unk_1C = *(u8 *)(ModelAnim_ResolveEventIndex(arg1, arg2->unk_0C, arg0->unk_14) + arg2->unk_10);
}

extern Func81003DACGlobalAlt *D_80094920;
void func_81003DAC(s32 arg0, Func81003DACStateAlt *arg1) {
    Func81003DACStateAlt *state = arg1;
    s32 frame;
    Func81003DACEntryAlt *entry;

    switch (arg0) {
        case 0:
            state->unk_14 = (void *)(s32)state->unk_20;
            break;
        case 2:
            if ((D_8009491C != NULL) && (D_80094920 != NULL)) {
                frame = *(s8 *)((u8 *)D_8009491C + 0xA6);
                entry = *(Func81003DACEntryAlt **)((Func81003DACResultAlt *)D_80094920->callback(0, 0))->unk_10;
                if (frame < 0 || frame >= entry->unk_0A) {
                    frame = 0;
                }
                func_81003D50(state, frame, entry);
            }
            break;
        default:
            break;
    }
}
#endif
