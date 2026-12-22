#include "229E0.h"
#include "24610.h"
#include "23DA0.h"


/*
 * Returns the byte at D_8009061C[arg0][arg1] (two-dimensional u8 table lookup, no bounds check).
 * No caller found in code or data statically (only the header prototype in include/229E0.h).
 */
s32 func_80023A10(u8 arg0, u8 arg1) {
    return D_8009061C[arg0][arg1];
}

/* Plays battle sound effect `arg0` on sequence player 2, which holds the battle sound sequence: crowd
 * noise, Poke Ball throws and release, landing and faint thuds by species weight (D_8009022C), weather and
 * status loops, menu sounds. Case 21 forwards to Audio_PlayMoveSound(0xC9, 1, 1). */
void Audio_PlayBattleSfx(s32 arg0, s32 arg1, s32 arg2) {
    u8 kind;
    u8 idx;

    switch ((u32)arg0) {
        case 0:
            kind = 0;
            if (*(u8 *)&D_80090B90 != 0) {
                switch (D_80090BA0) {
                    case 1: idx = 7; break;
                    case 2: idx = 8; break;
                    case 3: idx = 0x3E; break;
                    case 4: idx = 0x3F; break;
                    case 5: idx = 0x40; break;
                    case 6: idx = 0x41; break;
                    case 7: idx = 0x42; break;
                    case 8: idx = 0x43; break;
                    case 9: idx = 0x44; break;
                    default: return;
                }
            } else {
                switch (D_80090BA0) {
                    case 1: idx = 1; break;
                    case 2: idx = 2; break;
                    case 3: idx = 0x3E; break;
                    case 4: idx = 0x3F; break;
                    case 5: idx = 0x40; break;
                    case 6: idx = 0x41; break;
                    case 7: idx = 0x42; break;
                    case 8: idx = 0x43; break;
                    case 9: idx = 0x44; break;
                    default: return;
                }
            }
            break;
        case 1:
            kind = 1;
            if (D_80090BA0 == 1) {
                idx = 3;
            } else if (D_80090BA0 == 2) {
                idx = 4;
            } else {
                return;
            }
            break;
        case 2:
            kind = 0;
            if (D_80090BA0 == 1) {
                idx = 5;
            } else if (D_80090BA0 == 2) {
                idx = 6;
            } else {
                return;
            }
            if (*(u8 *)&D_80090B90 != 0) {
                if (D_80090BA0 == 1) {
                    idx = 9;
                } else if (D_80090BA0 == 2) {
                    idx = 0xA;
                } else {
                    return;
                }
            }
            break;
        case 3:
            kind = 0;
            if (*(u8 *)&D_80090B90 != 0) {
                switch (D_80090BA0) {
                    case 1: idx = 0x36; break;
                    case 2: idx = 0x37; break;
                    case 3: idx = 0x3E; break;
                    case 4: idx = 0x3F; break;
                    case 5: idx = 0x40; break;
                    case 6: idx = 0x41; break;
                    case 7: idx = 0x42; break;
                    case 8: idx = 0x43; break;
                    case 9: idx = 0x44; break;
                    default: return;
                }
            } else {
                switch (D_80090BA0) {
                    case 1: idx = 0x34; break;
                    case 2: idx = 0x35; break;
                    case 3: idx = 0x3E; break;
                    case 4: idx = 0x3F; break;
                    case 5: idx = 0x40; break;
                    case 6: idx = 0x41; break;
                    case 7: idx = 0x42; break;
                    case 8: idx = 0x43; break;
                    case 9: idx = 0x44; break;
                    default: return;
                }
            }
            break;
        case 4:
            if (arg1 == 0) {
                kind = 2;
                idx = 0xB;
            } else {
                kind = 1;
                idx = 0xC;
            }
            break;
        case 5: kind = 2; idx = 0xD; break;
        case 6: kind = 2; idx = 0xE; break;
        case 60: kind = 2; idx = 0x48; break;
        case 61: kind = 2; idx = 0x4D; break;
        case 7:
            if (arg1 == 0x12C) {
                arg1 = 0x19;
            }
            if (arg1 >= 0xFE && arg1 < 0x117) {
                arg1 = 0xC9;
            }
            if (arg1 == 0x117) {
                arg1 = 0x19;
            }
            if (arg1 <= 0 || arg1 >= 0xFC) {
                return;
            }
            switch (((u8 *)&D_8009022C)[arg1 * 4]) {
                case 0: idx = 0x11; kind = 1; break;
                case 1: idx = 0x10; kind = 1; break;
                case 2: idx = 0xF; kind = 1; break;
                default: return;
            }
            break;
        case 8: kind = 1; idx = 0x12; break;
        case 9: kind = 1; idx = 0x13; break;
        case 10: kind = 1; idx = 0x14; break;
        case 11: kind = 1; idx = 0x15; break;
        case 13: kind = 1; idx = 0x1A; break;
        case 12:
            if (arg1 == 0x12C || arg1 == 0x117) {
                kind = 1;
                idx = 0x19;
                break;
            }
            if (arg1 >= 0xFE && arg1 < 0x117) {
                arg1 = 0xC9;
            }
            if (arg1 <= 0 || arg1 >= 0xFC) {
                return;
            }
            switch (((u8 *)&D_8009022C)[arg1 * 4 + 1]) {
                case 0: idx = 0x18; kind = 1; break;
                case 1: idx = 0x17; kind = 1; break;
                case 2: idx = 0x16; kind = 1; break;
                default: return;
            }
            break;
        case 14: kind = 1; idx = 0x1B; break;
        case 15: kind = 1; idx = 0x1C; break;
        case 16: kind = 1; idx = 0x1D; break;
        case 40: kind = 1; idx = 0x1E; break;
        case 17: kind = 1; idx = 0x1F; break;
        case 18: kind = 1; idx = 0x20; break;
        case 19: kind = 1; idx = 0x22; break;
        case 20: kind = 1; idx = 0x23; break;
        case 21:
            Audio_PlayMoveSound(0xC9, 1, 1);
            return;
        case 22: kind = 1; idx = 0x25; break;
        case 23: kind = 1; idx = 0x26; break;
        case 24: kind = 1; idx = 0x27; break;
        case 25: kind = 1; idx = 0x28; break;
        case 47: kind = 1; idx = 0x4F; break;
        case 26: kind = 0; idx = 0x29; break;
        case 27: kind = 0; idx = 0x2A; break;
        case 28: kind = 0; idx = 0x2B; break;
        case 41: kind = 0; idx = 0x46; break;
        case 42: kind = 0; idx = 0x47; break;
        case 29: kind = 1; idx = 0x2C; break;
        case 30: kind = 1; idx = 0x2D; break;
        case 31: kind = 1; idx = 0x2E; break;
        case 32: kind = 1; idx = 0x2F; break;
        case 38:
            kind = 1;
            idx = 0x21;
            D_80090650[0] = 0;
            break;
        case 39:
            kind = 2;
            idx = 0x30;
            D_80090650[0] = 1;
            break;
        case 33: kind = 1; idx = 0x31; break;
        case 34: kind = 1; idx = 0x32; break;
        case 35: kind = 1; idx = 0x33; break;
        case 36: kind = 1; idx = 0x49; break;
        case 37: kind = 1; idx = 0x4A; break;
        case 46: kind = 1; idx = 0x4E; break;
        case 50:
            kind = 2;
            if (D_80090650[0] == 0) {
                idx = 0x38;
                break;
            }
            D_80090650[0] = 0;
            return;
        case 51:
            kind = 1;
            switch (arg1) {
                case 10: idx = 0x39; break;
                case 3: idx = 0x3A; break;
                case 2: idx = 0x3B; break;
                case 1: idx = 0x3C; break;
                case 0: idx = 0x3D; break;
                default: return;
            }
            break;
        case 52: kind = 2; idx = 0x45; break;
        case 70: kind = 2; idx = 0x4B; break;
        case 45: kind = 2; idx = 0x4C; break;
        case 100: kind = 0; idx = 0x3E; break;
        case 101: kind = 0; idx = 0x3F; break;
        case 102: kind = 0; idx = 0x40; break;
        case 103: kind = 0; idx = 0x41; break;
        case 104: kind = 0; idx = 0x42; break;
        case 105: kind = 0; idx = 0x43; break;
        case 106: kind = 0; idx = 0x44; break;
        default: break;
    }
    AudioThread_QueueCmdS8(((kind & 0xFF) << 8) | 0x06020000, idx);
}

/* Stops a looping battle sound effect on sequence player 2 by setting a channel IO port 5 to 1
 * (channel 0 for crowd/weather ids 0, 26-28, 100-106; channel 1 for 30 and 35). */
void Audio_StopBattleSfx(u32 arg0, s32 arg1) {
    switch (arg0) {
    case 0:
    case 26:
    case 27:
    case 28:
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
        AudioThread_QueueCmdS8(0x06020005, 1);
        return;
    case 30:
    case 35:
        AudioThread_QueueCmdS8(0x06020105, 1);
        return;
    }
}

extern struct {
    u8 pad[US_JP(0x9C4, 0x964)];
    u8 unk_9C4;
} *D_800D1B70;
extern f32 __cosf(f32);
extern f32 __sinf(f32);

/* Sets the stereo pan and volume of positional sound slot `arg0` from angle
 * `arg1` and distance `arg2` (silent at 30000); a negative distance resets it to
 * centered. */
void Audio_SetSoundPosition(s32 arg0, f32 arg1, s32 arg2) {
    s32 left;
    s32 right;
    f32 angle;
    f32 ratio;
    s32 pad; // FAKE

    if (arg2 < 0) {
        D_8009061C[arg0][0] = 0;
        D_8009061C[arg0][1] = 63;
        D_8009061C[arg0][2] = 0;
        D_8009061C[arg0][3] = 0;
        return;
    }
    arg1 -= 16384.0f;
    angle = (D_8009064C / 32768.0f) * arg1;
    left = __cosf(angle) * 64.0f + 64.0f;
    if (left >= 128) {
        left = 127;
    }
    right = 64.0f - __sinf(angle) * 64.0f;
    if (right >= 128) {
        right = 127;
    }
    if (arg2 > 30000) {
        arg2 = 30000;
    }
    D_8009061C[arg0][0] = 1;
    D_8009061C[arg0][1] = left;
    D_8009061C[arg0][2] = right;
    ratio = (f32)(30000 - arg2) / 30000.0f;
    D_8009061C[arg0][3] = (u32)(ratio * 32768.0f);
    if (arg0 == 2 && D_80090BA0 == 9 && D_800D1B70 != NULL) {
        // 1U keeps IDO from reusing the s32 1 stored above for this u8 compare.
        if (D_800D1B70->unk_9C4 != 1U && D_800D1B70->unk_9C4 != 3) {
            AudioThread_QueueCmdS8(0x03020000, left);
            AudioThread_QueueCmdS8(0x12020000, right);
            AudioThread_QueueCmdF32(0x01020000, ratio);
        }
    }
}

