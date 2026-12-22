#include "229E0.h"
#include "25B20.h"
#include "libaudio/thread.h"
#include "audio_cue_dispatch.h"


void func_80024F20(u32 arg0, s32 arg1, s32 arg2) {
    u8 *enabled = &D_80090A9C;
    s8 preset;
    u8 channel;
    s32 command;
    switch (arg0) {
    case 100:
        switch (arg1) {
        case 3: func_80024F20(0x10007, 0, 0); break;
        case 2: func_80024F20(0x10008, 0, 0); break;
        case 1: func_80024F20(0x10009, 0, 0); break;
        case 0: func_80024F20(0x1000A, 0, 0); break;
        }
        *enabled = 0;
        return;
    case 101:
        if (*enabled == 0) {
            func_80024F20(0x10001, 0, 0);
            *enabled = 1;
        }
        if (arg1 >= 6) func_80024F20(0x10002, 0, 0);
        else if (arg1 >= 3) func_80024F20(0x10003, 0, 0);
        else if (arg1 > 0) func_80024F20(0x10004, 0, 0);
        else if (arg1 == 0) func_80024F20(0x10005, 0, 0);
        return;
    case 0x10005:
        *enabled = 0;
        break;
    case 102:
        AudioThread_QueueCmdS8(0x06040405, 1);
        AudioThread_QueueCmdS8(0x06040505, 1);
        AudioThread_QueueCmdS8(0x06040605, 1);
        *enabled = 0;
        return;
    }
    switch (arg0 & 0xFFFF0000) {
    case 0:
        if (arg1 < 4 && arg1 >= 0) {
            arg2 = arg2 == 4 ? 1 : 0;
            preset = D_80090A94[arg2][arg1];
            command = arg1 & 0xFF;
            command <<= 8;
            command |= 0x06040000;
            AudioThread_QueueCmdS8(command, channel = arg0);
            AudioThread_QueueCmdS8(command | 1, preset);
        }
        break;
    case 0x10000:
        switch (arg0) {
        case 0x10001:
        case 0x10005:
        case 0x1000F:
        case 0x10010:
            channel = 6;
            break;
        case 0x1000C:
        case 0x1000D:
            channel = 7;
            break;
        default:
            channel = D_80090A90 + 4;
            D_80090A90 ^= 1;
            break;
        }
        AudioThread_QueueCmdS8(0x06040000 | ((channel & 0xFF) << 8), arg0);
        break;
    }
}

void func_800251F8(s32 arg0) {
    switch (arg0) {
    case 0:
        AudioThread_QueueCmdS32(0x82040700U, 0);
        AudioThread_QueueCmdF32(0x41040000, US_JP(0.63f, 0.7f));
        return;
    case 1:
        AudioThread_QueueCmdS32(0x83040000U, 0);
        return;
    case 2:
        AudioThread_QueueCmdS32(0x83040000U, 0);
        AudioThread_QueueCmdS32(0x82040700U, 0);
        AudioThread_QueueCmdF32(0x41040000, US_JP(0.63f, 0.7f));
        return;
    default:
        return;
    }
}

extern u8 D_80090AA0;



void func_80025294(u32 arg0, s32 arg1, s32 arg2) {
    s16 pan = -1;
    s16 volume = -1;
    f32 pitch;
    unk_D_80090AA0 *audio_state = (unk_D_80090AA0 *)&D_80090AA0;
    switch (arg0) { case 40: if (arg0 == audio_state->unk_08) {

        AudioThread_QueueCmdS8(((audio_state->unk_00 & 0xFF) << 8) | 0x06020000U | 5, 1);
    }
    break; }
    if (arg0 == 107) D_80090BA8 = 1;
    switch (arg0) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 44:
    case 46:
    case 47:
    case 48:
    case 49:
    case 59:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 80:
    case 81:
    case 82:
    case 87:
    case 89:
    case 90:
    case 93:
    case 94:
    case 103:
    case 104:
    case 106:
    case 107:
    case 108:
    case 119:
    case 120:
    case 121:
    case 122:
    case 123:
    case 124:
        audio_state->unk_00 ^= 1;
        AudioThread_QueueCmdS8(((audio_state->unk_00 & 0xFF) << 8) | 0x06020000U, (s8)arg0);

        AudioThread_QueueCmdF32(((audio_state->unk_00 & 0xFF) << 8) | 0x04020000U, 1.0f);
        break;
    case 95:
        audio_state->unk_00 ^= 1;
        if ((AudioThread_NextRandom() % 3) == 0) arg0 = 94;
        pitch = (f32)(AudioThread_NextRandom() % 10) / 100.0f + 0.95f;

        AudioThread_QueueCmdS8(((audio_state->unk_00 & 0xFF) << 8) | 0x06020000U, (s8)arg0);

        AudioThread_QueueCmdF32(((audio_state->unk_00 & 0xFF) << 8) | 0x04020000U, pitch);
        break;
    case 66:
    case 67:
    case 68:
    case 69:
        Audio_PlayCue(163);
        audio_state->unk_00 ^= 1;
        AudioThread_QueueCmdS8(((audio_state->unk_00 & 0xFF) << 8) | 0x06020000U, (s8)arg0);
        break;
    case 88:
        Audio_PlayCue(3);
        audio_state->unk_00 ^= 1;
        AudioThread_QueueCmdS8(((audio_state->unk_00 & 0xFF) << 8) | 0x06020000U, (s8)arg0);
        break;
    case 45:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
    case 102:
    case 105:
    case 109:
    case 110:
    case 111:
    case 112:
        audio_state->unk_04 = (u8)(audio_state->unk_04 + 1) % 3;
        AudioThread_QueueCmdS8((((audio_state->unk_04 + 3) & 0xFF) << 8) | 0x06020000U, (s8)arg0);
        audio_state->unk_10 = audio_state->unk_04 + 3;
        break;
    case 10:
    case 70:
        audio_state->unk_04 = (u8)(audio_state->unk_04 + 1) % 2;
        AudioThread_QueueCmdS8((((audio_state->unk_04 + 3) & 0xFF) << 8) | 0x06020000U, (s8)arg0);
        break;
    case 65537:
    case 65538:
    case 65539:
    case 65540:
    case 65541:
    case 65542:
    case 65543:
    case 65544:
    case 65545:
    case 65546:
    case 65547:
    case 65548:
    case 65549:
    case 65550:
    case 65551:
    case 65552:
    case 65553:
    case 65554:
    case 65555:
    case 65556:
    case 65557:
        arg0 &= ~0x10000;
        AudioThread_QueueCmdS8(0x06020600U, (s8)arg0);
        break;
    case 42:
        AudioThread_QueueCmdS8(0x06020000U, (s8)arg0);
        break;
    case 43:
        AudioThread_QueueCmdS8(0x06020100U, (s8)arg0);
        break;
    case 18:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 125:
    case 126:
    case 127:
        AudioThread_QueueCmdS8(0x06020200U, (s8)arg0);
        break;
    case 60:
        AudioThread_QueueCmdS8(0x06020200U, (s8)arg0);
        audio_state->unk_0C = 0;
        break;
    case 62:
        if (audio_state->unk_0C == 0) {
            AudioThread_QueueCmdS8(0x06020300U, (s8)arg0);
            audio_state->unk_0C = 1;
        } else {
            AudioThread_QueueCmdF32(0x04020300U, 1.2f);
        }
        break;
    case 61:
        Audio_StopSfxChannelForCue(62);
        AudioThread_QueueCmdS8(0x06020200U, (s8)arg0);
        AudioThread_QueueCmdF32(0x04020300U, 1.0f);
        audio_state->unk_0C = 0;
        break;
    case 63:
    case 64:
    case 65:
    case 91:
        AudioThread_QueueCmdS8(0x06020400U, (s8)arg0);
        break;
    case 78:
    case 79:
    case 92:
        Audio_StopSfxChannelForCue(78);
        AudioThread_QueueCmdS8(0x06020500U, (s8)arg0);
        break;
    case 83:
    case 85:
        AudioThread_QueueCmdS8(0x06020400U, (s8)arg0);
        break;
    case 84:
    case 86:
        AudioThread_QueueCmdS8(0x06020500U, (s8)arg0);
        break;
    default:
        return;
    }
    audio_state->unk_08 = arg0;
    switch (arg0) {
    case 102:
        pan = arg1 == 0 ? 10 : 117;
        switch (arg2) {
        case 0: volume = 127; break;
        case 1: volume = 80; break;
        case 2: volume = 35; break;
        default: volume = 0;
        }
        break;
    case 101:
        pan = arg1 == 0 ? 10 : 117;
        volume = 127;
        break;
    }
    if (pan != -1) AudioThread_QueueCmdS8(0x03020000U | ((audio_state->unk_10 & 0xFF) << 8), (s8)pan);
    if (volume != -1) AudioThread_QueueCmdF32(0x02020000U | ((audio_state->unk_10 & 0xFF) << 8), volume / 127.0f);
}
/* Writes 1 to IO port 5 of the sequence player 2 channel that sound cue arg0 plays on (42 -> channel 0, 18/113-115
 * -> 2, 62 -> 3, 65 -> 4, 78/92 -> 5), which stops that cue. The cue dispatchers pair it with the start of the same cue:
 * audio_cue_dispatch.c starts cue 18 for event 100 and stops it with this for event 101; func_80025294 stops the
 * looping cue 62 for cue 61 and stops channel 5 before restarting it (cues 78, 79, 92). Seen in Battle Now (hits.tsv). */
void Audio_StopSfxChannelForCue(s32 arg0) {
    switch (arg0) {
    case 42:
        AudioThread_QueueCmdS8(0x06020005, 1);
        return;
    case 18:
    case 113:
    case 114:
    case 115:
        AudioThread_QueueCmdS8(0x06020205, 1);
        return;
    case 62:
        AudioThread_QueueCmdS8(0x06020305, 1);
        return;
    case 65:
        AudioThread_QueueCmdS8(0x06020405, 1);
        return;
    case 78:
    case 92:
        AudioThread_QueueCmdS8(0x06020505, 1);
        return;
    }
}

/* mkdraft:func_800258F4 begin */

// Flips bit 0 of the byte at 0x80090AB4, then sends that byte in bits 8-15 of
// command 0x0604xxxx for arg0 1..18 (18 cases, all reaching one shared body).
// FAKE: D_80090AB0[4], D_80090AB4 and D_80090AAC[8] are three spellings of the same
// byte; the linker resolves all three to 0x80090AB4 (build/pokestadiumgs-us.map). One
// spelling makes uopt CSE the address into a single register and reuse it, which drops
// the per-access reload: with D_80090AB4 everywhere this file scores 745 (rscore 1485).


void func_800258F4(s32 arg0) {
    D_80090AB0[4] = D_80090AB4 ^ 1;
    switch (arg0) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18:
        AudioThread_QueueCmdS8(((D_80090AAC[8] & 0xFF) << 8) | 0x06040000, arg0);
        break;
    }
}
/* mkdraft:func_800258F4 end */

void Audio_ApplyCommandPreset(s32 preset) {
    s32 first;
    s32 second = 0;
    s32 third = 0;
    s32 fourth = 0;
    switch (preset) {
    case 10:
        first = 22;
        break;
    case 1:
        first = 1;
        second = 4;
        fourth = 3;
        AudioThread_QueueCmdS8(0x06020400, 21);
        break;
    case 2:
        first = 1;
        second = 6;
        third = 7;
        fourth = 5;
        break;
    case 3:
        first = 1;
        second = 9;
        fourth = 8;
        break;
    case 4:
        first = 1;
        second = 11;
        fourth = 10;
        break;
    case 5:
        first = 1;
        second = 13;
        third = 14;
        fourth = 12;
        break;
    case 6:
        first = 1;
        fourth = 15;
        break;
    case 7:
        first = 1;
        second = 17;
        third = 18;
        fourth = 16;
        break;
    case 8:
        first = 1;
        second = 20;
        fourth = 19;
        break;
    default:
        return;
    }
    AudioThread_QueueCmdS8(0x06020000, (s8)first);
    AudioThread_QueueCmdS8(0x06020100, (s8)second);
    AudioThread_QueueCmdS8(0x06020200, (s8)third);
    AudioThread_QueueCmdS8(0x06020300, (s8)fourth);
}

/* Stops the sounds that Audio_ApplyCommandPreset started for presets 1-8 on sequence player 2: writes 2 to channel 0
 * port 0 and 1 to IO port 5 (the port that stops a channel's cue) of channels 1-3, and of channel 4 for preset 7. Other
 * values do nothing. The demo scenes (fragment 67) call it with a scene record's preset; seen at boot (hits.tsv). */
void Audio_StopCommandPreset(s32 arg0) {
    switch (arg0) {
    case 7:
        AudioThread_QueueCmdS8(0x06020405, 1);
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
        AudioThread_QueueCmdS8(0x06020000, 2);
        AudioThread_QueueCmdS8(0x06020105, 1);
        AudioThread_QueueCmdS8(0x06020205, 1);
        AudioThread_QueueCmdS8(0x06020305, 1);
        return;
    }
}

void Audio_SetPreset(s32 preset) {
    u32 bank;
    s32 sound;
    switch (preset) {
    case 1:
        D_80090BA4 = 1;
        bank = 0;
        sound = 1;
        break;
    case 2:
        bank = 1;
        sound = 2;
        break;
    case 3:
        bank = 1;
        sound = 3;
        break;
    case 4:
        bank = 2;
        sound = 4;
        break;
    case 5:
        bank = 2;
        sound = 5;
        break;
    case 6:
        bank = 0;
        sound = 6;
        break;
    case 7:
        bank = 1;
        sound = 7;
        break;
    case 8:
        bank = 1;
        sound = 8;
        break;
    case 9:
        bank = 2;
        sound = 9;
        break;
    case 10:
        bank = 2;
        sound = 10;
        break;
    case 11:
        bank = 2;
        sound = 11;
        break;
    case 12:
        bank = 1;
        sound = 12;
        break;
    default:
        return;
    }
    AudioThread_QueueCmdS8(0x06030000 | ((u8)bank << 8), (s8)sound);
}

