#include "229E0.h"
#include "23DA0.h"
#include "290C0.h"


/* Plays the sound of move `arg0` (1..251) used by species `arg1` with sound
 * kind `arg2`, after letting the announcer comment on the move. Unown forms
 * map to Unown. */
void Audio_PlayMoveSound(u32 arg0, u32 arg1, u32 arg2) {
    u8 flag;
    u8 v;
    s32 key;
    s32 vol;
    s32 sel;

    flag = 0;
    if (arg1 == 0x117) {
        arg1 = 0x12C;
    }
    if (arg1 >= 0xFE && arg1 < 0x117) {
        arg1 = 0xC9;
    }
    if (arg0 == 0x12C) {
        arg0 = 1;
        flag = 1;
    }
    if (arg0 == 0 || arg0 >= 0xFC) {
        return;
    }
    if ((arg2 == 0 || arg2 == 2) && D_80090B60 != 4 && flag == 0) {
        Announcer_CommentOnMove(D_80091B00, arg0, arg1);
    }
    if (D_80091B00 == 1) {
        if (arg2 == 0 || arg2 == 2) {
            switch (arg0) {
                case 0x31:
                case 0x79:
                case 0xB1:
                case 0xD9:
                case 0xF6:
                case 0xF7:
                    arg2 = 3;
                    break;
                case 0xCD:
                    if (arg1 == 0x4C || arg1 == 0xE8 || arg1 == 0xF1) {
                        arg2 = 0x10;
                    } else {
                        arg2 = 3;
                    }
                    break;
            }
        } else if (arg2 == 1) {
            if (arg0 == 0xB1 || arg0 == 0xF6) {
                arg2 = 4;
            }
        }
    } else if (arg2 == 0 || arg2 == 2) {
        if (arg0 == 0xCD) {
            if (arg1 == 0x4C || arg1 == 0xE8 || arg1 == 0xF1) {
                arg2 = 0xF;
            } else {
                arg2 = 0;
            }
        }
    }
    key = (arg0 - 1) / 10;
    vol = ((arg0 - 1) % 10) * 7;
    if (arg0 == 0xFB) {
        key = key - 1;
        vol = 0x46;
    }
    key += 10;
    D_80090A54 = 0;
    if (key != D_8009022C || D_80090B80 != 2) {
        AudioThread_QueueCmdS32(0x82010000 | ((key & 0xFF) << 8), 0);
        AudioThread_QueueCmdF32(0x41010000, US_JP(0.585f, 0.65f));
        AudioThread_ScheduleProcessCmds();
        AudioThread_QueueCmdS32(0xF8000000, 0);
        AudioThread_QueueCmdS32(0xF8000000, 0);
        AudioThread_QueueCmdS32(0xF8000000, 0);
        D_8009022C = key;
    }
    D_80090B80 = 2;
    switch (arg2) {
        case 0:
            if (Audio_GetSpeciesMaskBit(arg0) == 0) {
                Audio_FadeOutVoiceCue(0x14);
            }
            switch (arg0) {
                case 0x2D:
                case 0x2E:
                    if (arg1 != 0x12C) {
                        Audio_PlayCry(arg1, 0);
                    }
                    v = vol + 1;
                    sel = 0;
                    break;
                case 0x85:
                    Audio_PlayBattleSfx(0x28, 0, 0);
                    return;
                case 0x7A:
                    if (arg1 == 0x2A || arg1 == 0x5A || arg1 == 0x5C || arg1 == 0x5E || arg1 == 0xAD) {
                        v = vol + 2;
                    } else {
                        v = vol + 1;
                    }
                    sel = 0;
                    break;
                default:
                    if (((arg0 - 1) == 0x34 || (arg0 - 1) == 0x52) && arg1 == 6) {
                        v = vol + 7;
                    } else {
                        v = vol + 1;
                    }
                    sel = 0;
                    break;
            }
            break;
        case 1:
            switch (arg0) {
                case 0xD:
                case 0x10:
                case 0x4B:
                case 0x5D:
                case 0x5E:
                case 0x6C:
                case 0x72:
                case 0x7B:
                case 0x7F:
                case 0x81:
                case 0x89:
                case 0x8B:
                case 0x95:
                case 0xAA:
                case 0xB5:
                case 0xC4:
                case 0xF3:
                    Audio_ScheduleMoveSfxFadeOut(0x28, 0xB4);
                    goto common;
                case 0xAD:
                case 0xE5:
                    Audio_ScheduleMoveSfxFadeOut(0x14, 0xB4);
                    goto common;
                case 0xB4:
                    Audio_ScheduleMoveSfxFadeOut(0x5A, 0xB4);
                    goto common;
                case 0xEF:
                case 0xFA:
                    Audio_ScheduleMoveSfxFadeOut(0x37, 0xB4);
                    goto common;
                case 0x12:
                case 0xC1:
                    Audio_ScheduleMoveSfxFadeOut(0x3C, 0xB4);
                    goto common;
                case 0x2B:
                case 0x86:
                case 0xB8:
                    Audio_FadeOutPlayer1(0x5A);
                    return;
                case 0x30:
                case 0x5F:
                case 0x67:
                    Audio_FadeOutPlayer1(0xB4);
                    return;
                default:
                    Audio_SetMoveSfxChannel0Port5();
                case 0xB:
                case 0xC:
                case 0x2E:
                case 0x2F:
                case 0x36:
                case 0x39:
                case 0x4D:
                case 0x4E:
                case 0x4F:
                case 0x78:
                case 0x80:
                case 0x8E:
                case 0x93:
                case 0x99:
                case 0xAB:
                case 0xAE:
                case 0xB1:
                case 0xBA:
                case 0xC3:
                case 0xC9:
                case 0xD4:
                case 0xD9:
                case 0xE6:
                common:
                    sel = 1;
                    v = vol + 4;
                    break;
            }
            break;
        case 2:
            if (Audio_GetSpeciesMaskBit(arg0) == 0) {
                Audio_FadeOutVoiceCue(0x14);
            }
            switch (arg0) {
                case 0x2D:
                case 0x2E:
                    if (arg1 != 0x12C) {
                        Audio_PlayCry(arg1, 0);
                    }
                    v = vol + 1;
                    sel = 0;
                    break;
                case 0x85:
                    Audio_PlayBattleSfx(0x28, 0, 0);
                    return;
                case 0x7A:
                    if (arg1 == 0x2A || arg1 == 0x5A || arg1 == 0x5C || arg1 == 0x5E || arg1 == 0xAD) {
                        v = vol + 2;
                    } else {
                        v = vol + 1;
                    }
                    sel = 0;
                    break;
                default:
                    if (((arg0 - 1) == 0x34 || (arg0 - 1) == 0x52) && arg1 == 6) {
                        v = vol + 7;
                    } else {
                        v = vol + 5;
                    }
                    sel = 0;
                    break;
            }
            break;
        case 15:
            Audio_FadeOutVoiceCue(0x14);
            v = vol + 6;
            sel = 0;
            break;
        case 16:
            Audio_FadeOutVoiceCue(0x14);
            v = vol + 7;
            sel = 0;
            break;
        case 3:
            Audio_FadeOutVoiceCue(0x14);
            v = vol + 2;
            sel = 0;
            break;
        case 4:
            Audio_FadeOutVoiceCue(0x14);
            v = vol + 3;
            sel = 0;
            break;
        case 5:
            AudioThread_QueueCmdF32(0x41010000, US_JP(0.413595f, 0.45955f));
            return;
        case 10:
            if ((arg0 - 1) != 0xB8) {
                return;
            }
            v = vol + 6;
            sel = 0;
            break;
        case 11:
            if ((arg0 - 1) != 0xD8 && (arg0 - 1) != 0xA7) {
                return;
            }
            v = vol + 6;
            sel = 1;
            break;
        default:
            return;
    }
    D_80090220 = 1;
    AudioThread_QueueCmdS8(((sel & 0xFF) << 8) | 0x06010000, (s8)v);
}

/* In audio mode 2, fades out sequence player 1 over 180 frames and forgets its
 * sequence. */
void Audio_FadeOutPlayer1Slow(void) {
    if (D_80090B80 == 2) {
        D_80090220 = 0;
        AudioThread_QueueCmdS32(0x83010000U, 0xB4);
        D_8009022C = -1;
    }
}

/* In audio mode 2, fades out sequence player 1 over `arg0` frames and forgets
 * its sequence. */
void Audio_FadeOutPlayer1(s32 arg0) {
    if (D_80090B80 == 2) {
        D_80090220 = 0;
        AudioThread_QueueCmdS32(0x83010000U, arg0);
        D_8009022C = -1;
    }
}

/* Writes 1 to IO port 5 of channel 0 on sequence player 1 (command 0x06010005). Its only caller, Audio_PlayMoveSound,
 * sends it for the user-side sounds (arg2 1) of moves without their own case, after it has started that move's sound
 * sequence (10 + (move - 1) / 10, sound font 1) on player 1. Seen at runtime during a Free Battle turn (hits.tsv). */
void Audio_SetMoveSfxChannel0Port5(void) {
    AudioThread_QueueCmdS8(0x06010005, 1);
}

u8 Audio_GetSpeciesMaskBit(u32 species) {
    u8 value;
    u8 bit;
    u8 mask;
    value = D_80090200[(u8)((species - 1) >> 3)];
    bit = (species - 1) & 7;
    mask = 1 << (7 - bit);
    value &= mask;
    return value;
}

/* Arms the move-sound fade timer: after arg0 audio updates, Audio_UpdateMoveSfxFadeOutTimer fades sequence player 1
 * (where Audio_PlayMoveSound starts the move sound sequences) out over arg1 frames. D_80090224 = delay, D_80090228 = fade.
 * Only Audio_PlayMoveSound calls it, with delays 0x14-0x5A and fade 0xB4 for moves whose user-side sound lingers. */
void Audio_ScheduleMoveSfxFadeOut(s32 arg0, s32 arg1) {
    D_80090224 = arg0;
    D_80090228 = arg1;
}

/* Per-update countdown of the timer armed by Audio_ScheduleMoveSfxFadeOut: when D_80090224 drops below 0 it fades
 * sequence player 1 out over D_80090228 frames (Audio_FadeOutPlayer1, command 0x83010000) and clears D_80090228. Called on
 * every audio update by Audio_Update (src/226C0.c), which Audio_UpdateFrame runs each frame. */
void Audio_UpdateMoveSfxFadeOutTimer(void) {
    if (D_80090224 >= 0) {
        D_80090224--;
        if (D_80090224 < 0) {
            Audio_FadeOutPlayer1(D_80090228);
            D_80090228 = 0;
        }
    }
}

