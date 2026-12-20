#include "229E0.h"
#include "25B20.h"
#include "26CC0.h"


/* Returns the volume (0.0-1.0) of music id arg0: byte D_80090137[arg0] / 127, where a byte >= 0x80 redirects to
 * D_800917F8[byte & 0x7F]. Audio_PlayMusic and Audio_PlayMusicImmediate start music id arg0 as sequence arg0 + 0x27 on
 * sequence player 0 (command 0x82000000) and set that player's volume (command 0x41000000) from this value. */
f32 Audio_GetBgmVolume(s32 arg0) {
    u8 value = D_80090137[arg0];
    if (value >= 0x80) {
        value = D_800917F8[value & 0x7F];
        value = (u32)(f32)value;
    }
    return (f32)value / 127.0f;
}

/* mkdraft:Audio_PlayMusic begin */


/* Starts song `arg0` on the music player (0x12C does nothing), resetting the
 * announcer and choosing the song's volume and crossfade. */
void Audio_PlayMusic(s32 arg0) {
    s32 blend;
    s32 index;
    s32 alpha;
    f32 volume;
    u8 entered_3E;
    u8 entered_7;

    alpha = 0;
    entered_3E = 0;
    entered_7 = 0;
    if (arg0 != 0x12C) {
        Announcer_Reset();
        if (D_80090BA8 != 0) {
            func_80025294(0x10014, 0, 0);
            D_80090BA8 = 0;
        }
        switch (arg0) {
        case 0x3E:
        case 0x45:
            break;
        case 0x53:
            D_80090BAC = 0;
            break;
        case 0x55:
            break;
        default:
            D_80090BAC = 3;
        }
        if (arg0 == 0x51) {
            D_800901A8 = 0;
        }
        if (arg0 == 0x64) {
            arg0 = 0x22;
            alpha = 0x11;
        } else if (arg0 == 0x65) {
            arg0 = 0x36;
            alpha = 0x28;
        } else if (arg0 == 0x66) {
            arg0 = 0x3E;
            entered_3E = 1;
        } else if (arg0 == 0x67) {
            arg0 = 7;
            entered_7 = 1;
        } else if (arg0 == 0x68) {
            arg0 = 0x4C;
            alpha = 0x14;
        } else if (arg0 == 0x46) {
            alpha = 4;
        } else if (arg0 == 0x53 && D_800901A8 != 0) {
            arg0 = 0x61;
        }
        switch (arg0) {
        case 0x31:
            Audio_StopSfxChannelForCue(0x41);
            break;
        case 0x57:
            D_80090BA4 = 0;
            break;
        case 0x5A:
            Audio_PlayBattleSfx(3, 0, 0);
            if (D_80090B94 == 0x13) {
                arg0 = 0x42;
            } else if (D_80090B98 == 0x28) {
                arg0 = 0x17;
            } else if (D_80090B94 == 0x10) {
                arg0 = 0x17;
            } else if (D_80090B94 == 0x11) {
                arg0 = 0x17;
            } else {
                blend = D_80090B98;
                if (D_80090B98 == 0xB && (D_80090B94 < 0xA || D_80090B94 >= 0x10)) {
                    blend = 0xA;
                }
                if (D_80090B94 == 0xF) {
                    D_800901A8 = 1;
                } else {
                    D_800901A8 = 0;
                }
                index = func_800265B0(D_80090B94, blend);
                if (index < 0) {
                    index = 0;
                }
                arg0 = D_800900B0[index];
            }
            break;
        }
        if (arg0 != 0x3E) {
            D_8009019C = 0;
        }
        if (arg0 != 7) {
            D_800901A0 = 0;
        }
        if (arg0 != 0x4C) {
            D_800901A4 = 0;
        }
        if ((u8) D_8009019C == 0 && (u8) D_800901A0 == 0 && (u8) D_800901A4 == 0) {
            if ((u32) arg0 >= 0x62) {
                return;
            }
            volume = Audio_GetBgmVolume(arg0);
            AudioThread_QueueCmdS32(((u8) (arg0 + 0x27) << 8) | 0x82000000, 0);
            AudioThread_QueueCmdF32(0x41000000, volume * D_800A2660);
            if (alpha != 0) {
                AudioThread_QueueCmdS32(0x49000000, alpha);
            }
            if (arg0 == 0x3E) {
                D_8009019C = 1;
            }
            if (arg0 == 7) {
                D_800901A0 = 1;
            }
            if (arg0 == 0x4C) {
                D_800901A4 = 1;
            }
        }
        if (arg0 == 0x3E) {
            if (entered_3E == 0) {
                AudioThread_QueueCmdS8(0x08000000, 0);
                AudioThread_QueueCmdS8(0x08000100, 0);
                AudioThread_QueueCmdS8(0x08000200, 0);
                AudioThread_QueueCmdS8(0x08000300, 0);
                AudioThread_QueueCmdS8(0x08000400, 0);
                AudioThread_QueueCmdS8(0x08000800, 1);
                AudioThread_QueueCmdS8(0x08000900, 0);
                AudioThread_QueueCmdS8(0x08000A00, 1);
                AudioThread_QueueCmdS8(0x08000B00, 1);
                AudioThread_QueueCmdS8(0x08000C00, 1);
                AudioThread_QueueCmdS8(0x08000D00, 1);
                AudioThread_QueueCmdS8(0x08000E00, 1);
                AudioThread_QueueCmdS8(0x08000F00, 1);
            } else {
                AudioThread_QueueCmdS8(0x08000000, 1);
                AudioThread_QueueCmdS8(0x08000100, 1);
                AudioThread_QueueCmdS8(0x08000200, 1);
                AudioThread_QueueCmdS8(0x08000300, 1);
                AudioThread_QueueCmdS8(0x08000400, 1);
                AudioThread_QueueCmdS8(0x08000800, 0);
                AudioThread_QueueCmdS8(0x08000900, 1);
                AudioThread_QueueCmdS8(0x08000A00, 0);
                AudioThread_QueueCmdS8(0x08000B00, 0);
                AudioThread_QueueCmdS8(0x08000C00, 0);
                AudioThread_QueueCmdS8(0x08000D00, 0);
                AudioThread_QueueCmdS8(0x08000E00, 0);
                AudioThread_QueueCmdS8(0x08000F00, 0);
            }
        }
        if (arg0 == 7) {
            if (entered_7 == 0) {
                AudioThread_QueueCmdS8(0x08000000, 0);
                AudioThread_QueueCmdS8(0x08000100, 0);
                AudioThread_QueueCmdS8(0x08000200, 0);
                AudioThread_QueueCmdS8(0x08000300, 0);
                AudioThread_QueueCmdS8(0x08000400, 0);
                AudioThread_QueueCmdS8(0x08000500, 0);
                AudioThread_QueueCmdS8(0x08000600, 0);
                AudioThread_QueueCmdS8(0x08000700, 0);
                AudioThread_QueueCmdS8(0x08000800, 0);
                AudioThread_QueueCmdS8(0x08000900, 0);
                AudioThread_QueueCmdS8(0x08000A00, 0);
                AudioThread_QueueCmdS8(0x08000C00, 1);
                AudioThread_QueueCmdS8(0x08000D00, 1);
            } else {
                AudioThread_QueueCmdS8(0x08000000, 1);
                AudioThread_QueueCmdS8(0x08000100, 1);
                AudioThread_QueueCmdS8(0x08000200, 1);
                AudioThread_QueueCmdS8(0x08000300, 1);
                AudioThread_QueueCmdS8(0x08000400, 1);
                AudioThread_QueueCmdS8(0x08000500, 1);
                AudioThread_QueueCmdS8(0x08000600, 1);
                AudioThread_QueueCmdS8(0x08000700, 1);
                AudioThread_QueueCmdS8(0x08000800, 1);
                AudioThread_QueueCmdS8(0x08000900, 1);
                AudioThread_QueueCmdS8(0x08000A00, 1);
                AudioThread_QueueCmdS8(0x08000C00, 0);
                AudioThread_QueueCmdS8(0x08000D00, 0);
            }
        }
        if (arg0 == 0x4C) {
            AudioThread_QueueCmdS32(0x49000000, alpha);
        }
    }
}
/* mkdraft:Audio_PlayMusic end */

/* Fades out the music player over `arg0` * 3 frames and clears the music
 * request state. */
void Audio_FadeOutMusic(s32 arg0) {
    AudioThread_QueueCmdS32(0x83000000U, arg0 * 3, arg0);
    AudioThread_ScheduleProcessCmds();
    D_8009019C = 0;
    D_800901A0 = 0;
    D_800901A4 = 0;
}

/* Starts sequence 1 on sequence player 0, the music player, with no fade-in (command 0x82000100). Both arguments are
 * ignored. Operation fully determined by the body. Sequence 1 is the only sequence using sound font 2 (sequence font table
 * at 0x80086CC0); Audio_ResetCategoryState starts it on sequence player 2 for battles (0x82020100). No static caller. */
void Audio_PlaySeq1OnBgmPlayer(s32 arg0, s32 arg1) {
    AudioThread_QueueCmdS32(0x82000100, 0);
  }

/*
 * Returns the constant 0x61 with no side effects. Called by func_8F500020
 * (//@src/fragments/debug_music_room/fragment73_code.c), which stores the value in D_8F5009A0.unk_0E.
 * pj64 (Dec 20 hunt on a382167, debug menu patch): hit in scene "music room", called from func_8F500020+0x38. */
s32 func_8002263C(void) {
    return 0x61;
}

/* Starts song `arg0` (1..0x61) on the music player at once with its table
 * volume, bypassing the request state. */
void Audio_PlayMusicImmediate(u32 arg0) {
    f32 volume;

    if (arg0 != 0 && arg0 < 0x62) {
        volume = Audio_GetBgmVolume(arg0);
        AudioThread_QueueCmdS32(((u8)(arg0 + 0x27) << 8) | 0x82000000, 0);
        AudioThread_QueueCmdF32(0x41000000, volume * D_800A2664);
    }
}


