#include "229E0.h"
#include "25080.h"


extern u16 D_80091B10;

/* Plays the cry of species `channel` with cry kind `kind`, which sets its volume and delay; kind 3 also
 * plays battle sound 1 and kinds 1 and 4 can play battle sound 2 (the crowd). Unown forms use Unown's cry;
 * 300 is a special cry. */
void Audio_PlayCry(s32 channel, s32 kind) {
    u8 volume;
    s32 flag;
    u8 sv;
    s32 delay;

    delay = 0;
    flag = 0;
    if (kind != 10) {
        if ((u32)channel >= 254 && (u32)channel < 279) {
            channel = 201;
        }
    }
    if (channel == 279) {
        channel = 300;
    }
    if (channel == 300) {
        flag = 1;
    } else if (channel == 0 || (u32)channel >= 252) {
        if (kind != 10) {
            return;
        }
    }
    switch (kind) {
    case 0:
        if (flag) {
            channel = 257;
        }
        sv = 127;
        break;
    case 7:
        if (flag) {
            channel = 257;
        }
        sv = 48;
        delay = 3;
        break;
    case 8:
        if (flag) {
            channel = 257;
        }
        sv = 80;
        delay = 7;
        break;
    case 2:
        if (flag) {
            channel = 257;
            delay = 20;
        } else {
            delay = D_8009065E[channel][0];
        }
        sv = 96;
        break;
    case 3:
        if (flag) {
            channel = 257;
            delay = 20;
        } else {
            delay = D_8009065E[channel][0];
        }
        sv = 104;
        Audio_PlayBattleSfx(1, 0, 0);
        break;
    case 4:
        if (flag) {
            channel = 256;
            delay = 27;
        } else {
            delay = D_8009065E[channel][0];
        }
        sv = 127;
        if (D_80090BA4 == 0) {
            Audio_PlayBattleSfx(2, 0, 0);
        }
        break;
    case 5:
        if (!flag) {
            return;
        }
        if (D_80091B10 == 46 || D_80091B10 == 18) {
            return;
        }
        channel = 254;
        delay = 3;
        if ((u32)D_80090A80 < 2) {
            return;
        }
        sv = 127;
        break;
    case 6:
        if (!flag) {
            return;
        }
        channel = 255;
        delay = 3;
        if ((u32)D_80090A80 < 2) {
            return;
        }
        sv = 127;
        break;
    case 1:
        if (flag) {
            channel = 252;
            delay = 3;
            sv = 127;
        } else {
            sv = 112;
            delay = D_8009065F[channel][0];
        }
        Audio_PlayBattleSfx(2, 0, 0);
        break;
    case 10:
        sv = 127;
        switch (channel) {
        case 252:
            delay = 12;
            break;
        case 253:
            delay = 10;
            break;
        case 254:
            delay = 17;
            break;
        case 255:
            delay = 17;
            break;
        case 256:
            delay = 19;
            break;
        case 257:
            delay = 23;
            break;
        case 258:
            break;
        case 259:
            delay = 10;
            break;
        case 260:
            delay = 5;
            break;
        case 261:
            delay = 3;
            break;
        case 262:
            delay = 5;
            break;
        case 263:
            delay = 26;
            break;
        case 264:
            break;
        case 265:
            delay = 16;
            break;
        default:
            delay = 10;
            break;
        }
        break;
    default:
        if (flag) {
            channel = 257;
        }
        sv = 112;
        break;
    }
    sv = sv * US_JP(0.81f, 0.9f);
    Audio_QueueDeferredSound(--channel, delay, sv);
}

/* Returns 1 while layer 0 of channel 0 on sequence player 4 still has samples left to play
 * (AudioThread_GetSamplePosUntilEnd(4, 0, 0)), else 0. Audio_PlayCry queues Pokemon cries through Audio_QueueDeferredSound,
 * which plays sound ids below 266 on that channel; ids from 266 (the announcer's lines) go to channel 1, which
 * Announcer_IsSpeaking checks the same way (diaulos subtitles.c relies on that check). No static caller.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 Audio_IsCryPlaying(void) {
    if (AudioThread_GetSamplePosUntilEnd(4, 0, 0) != 0) {
        return 1;
    }
    return 0;
}

