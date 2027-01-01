#include "global.h"
#include "208A0.h"
#include "libgsm/decode.h"

typedef struct S1_unk_D_800FCED8_0000 S1_unk_D_800FCED8_0000;
typedef struct S1_unk_D_800FCED8 S1_unk_D_800FCED8;
typedef struct S1_unk_D_800FCED8_01598 S1_unk_D_800FCED8_01598;
typedef struct S1_unk_D_800FCED8_0198 S1_unk_D_800FCED8_0198;

struct S1_unk_D_800FCED8_0000 {
    /* 0x000 */ char unk000[0x166];
    /* 0x166 */ s16 unk_166;
    /* 0x168 */ char unk168[0x22];
    /* 0x18A */ s16 speech_frames_remaining; // GsmStreamInner (libgsm/decode.h)
    /* 0x18C */ s16 silence_frames_remaining;
    /* 0x18E */ s16 unk18E;
};
struct S1_unk_D_800FCED8_01598 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
};
struct S1_unk_D_800FCED8_0198 {
    /* 0x000 */ char unk_0000[0x1400];
};
typedef void (*S1_unk_D_800FCED8_190)(s32, S1_unk_D_800FCED8_01598*, s32, OSMesgQueue*);
struct S1_unk_D_800FCED8 {
    /* 0x0000 */ S1_unk_D_800FCED8_0000 unk_0000;   // AudioStream_OpenChannel: _bzero'd each open, unk_166 set to 0x28
    /* 0x0190 */ S1_unk_D_800FCED8_190 dmaReadFunc; // AudioStream_OpenChannel's dma_read_func callback
    /* 0x0194 */ s32 dmaBaseAddr; // AudioStream_OpenChannel's dma_base_addr; base ROM offset for DMA reads
    /* 0x0198 */ S1_unk_D_800FCED8_0198 pcmBuffer; // decoded PCM ring buffer; Gsm_Decode_Stream's decode destination
    /* 0x1598 */ S1_unk_D_800FCED8_01598
        unk_1598[512];                // 4,096-byte compressed ring; DMA index is (dmaBytesRequested & 0xFFF) >> 3
    /* 0x2598 */ u16 chunksRemaining; // AudioStream_RefillAndDecode: decremented per decoded frame
    /* 0x259A */ u16 unk_259A;        // set from unk_1598[0]'s header once per chunk; never read afterward
    /* 0x259C */ u32
        chunkDwordsRemaining; // AudioStream_RefillAndDecode: decremented by 0x100 as compressed data is DMA'd
    /* 0x25A0 */ OSMesgQueue dmaMsgQueue;
    /* 0x25B8 */ OSMesg dmaMsgBuf;
    /* 0x25BC */ u32 lastChunkOffset;   // set to 0x60 on first chunk; feeds dmaBytesConsumed's (>>3 & ~3) calc
    /* 0x25C0 */ u32 dmaBytesConsumed;  // derived from lastChunkOffset after each decode iteration
    /* 0x25C4 */ u32 dmaBytesRequested; // AudioStream_RefillAndDecode: incremented by 0x400 per DMA read
    /* 0x25C8 */ s32 samplesConsumed;   // AudioStream_ConsumeSamples's playback cursor
    /* 0x25CC */ u32 samplesDecoded;    // AudioStream_RefillAndDecode's decode-produced cursor
    /* 0x25D0 */ s8 dmaPending;         // AudioStream_RefillAndDecode: 0/1, a DMA read is currently in flight
    /* 0x25D1 */ s8 state; // 0=idle,1=loading,2=readyToMark,3=playing,4=aborted/done (AudioStream_MarkLoaded/Abort)
    /* 0x25D2 */ s8 decodeBudget; // AudioStream_RefillAndDecode: caps decode iterations per call
    /* 0x25D3 */ char unk25D3[0x5];
};

/* Resets a GSM audio stream channel and starts loading if dma_base_addr and dma_read_func
 * are both non-zero. Matches pokestadium AudioStream_OpenChannel (src/audio_stream_channel.c). */
void AudioStream_OpenChannel(S1_unk_D_800FCED8* channel, s32 dma_base_addr, S1_unk_D_800FCED8_190 dma_read_func) {
    _bzero(&channel->unk_0000, sizeof(S1_unk_D_800FCED8_0000));

    channel->unk_0000.unk_166 = 0x28;
    channel->dmaReadFunc = dma_read_func;
    channel->dmaBaseAddr = dma_base_addr;

    osCreateMesgQueue(&channel->dmaMsgQueue, &channel->dmaMsgBuf, 1);

    if ((dma_base_addr == 0) || (dma_read_func == 0)) {
        channel->state = 0;
    } else {
        channel->state = 1;
    }

    channel->dmaPending = 0;
    channel->chunksRemaining = channel->chunkDwordsRemaining = channel->unk_259A = 0;
    channel->lastChunkOffset = 0;
    channel->dmaBytesRequested = 0;
    channel->dmaBytesConsumed = 0;
    channel->samplesDecoded = 0;
    channel->samplesConsumed = 0;
    channel->decodeBudget = 2;
}

/* Completes in-flight compressed-stream DMAs, queues the next 0x400-byte refill when space
 * permits, and decodes up to decodeBudget 160-sample GSM frames into pcmBuffer.
 * Matches pokestadium AudioStream_RefillAndDecode (src/audio_stream_channel.c). */
void AudioStream_RefillAndDecode(S1_unk_D_800FCED8* channel) {
    s32 request_bytes;
    s32 budget;
    u32 buffered;

    // Snapshot the signed-byte limit; decrement the budget as a word.
    budget = channel->decodeBudget;
    if (channel->dmaPending != 0 && osRecvMesg(&channel->dmaMsgQueue, NULL, OS_MESG_NOBLOCK) >= 0) {
        if (channel->dmaBytesRequested == 0) {
            channel->chunksRemaining = (channel->unk_1598[0].unk_04 >> 16) & 0xFFFF;
            channel->unk_259A = channel->unk_1598[0].unk_04 & 0xFFFF;
            channel->chunkDwordsRemaining = channel->unk_1598[1].unk_00 & 0xFFFFFF;
            channel->lastChunkOffset = 96;
        }
        channel->dmaBytesRequested += 0x400;
        if (channel->chunkDwordsRemaining >= 257) {
            channel->chunkDwordsRemaining -= 0x100;
        } else {
            channel->chunkDwordsRemaining = 0;
        }
        channel->dmaPending = 0;
    }
    if (channel->dmaPending == 0 && (channel->state == 1 || channel->state == 2 || channel->state == 3)) {
        if (channel->dmaBytesRequested - channel->dmaBytesConsumed < 3073) {
            if (channel->dmaBytesRequested == 0) {
                request_bytes = 0x400;
            } else if (channel->chunkDwordsRemaining >= 257) {
                request_bytes = 0x400;
            } else {
                request_bytes = channel->chunkDwordsRemaining * 4;
            }
            if (request_bytes > 0) {
                channel->dmaPending = 1;
                channel->dmaReadFunc(channel->dmaBaseAddr + channel->dmaBytesRequested,
                                     &channel->unk_1598[(channel->dmaBytesRequested & 0xFFF) >> 3], request_bytes,
                                     &channel->dmaMsgQueue);
            }
        }
    }
    buffered = channel->samplesDecoded - channel->samplesConsumed;
    while (buffered < 2400 && (channel->state == 1 || channel->chunksRemaining > 0) &&
           channel->dmaBytesRequested - channel->dmaBytesConsumed >= 37 && budget > 0) {
        Gsm_Decode_Stream(channel, channel->pcmBuffer.unk_0000 + (((channel->samplesDecoded % 2560) >> 2) * 8));
        channel->dmaBytesConsumed = (channel->lastChunkOffset >> 3) & ~3;
        channel->samplesDecoded += 160;
        channel->chunksRemaining--;
        buffered = channel->samplesDecoded - channel->samplesConsumed;
        budget--;
    }
    if (channel->state == 1 && buffered >= 2240) {
        channel->state = 2;
    }
}

/* Advances the channel's playback cursor by up to count decoded samples when playing
 * (state 3), transitioning to done (state 4) once chunksRemaining hits 0, and returns
 * the sample count consumed. Matches pokestadium AudioStream_ConsumeSamples (src/audio_stream_channel.c). */
u32 AudioStream_ConsumeSamples(u8* channel, u32 count) {
    u32 available;
    u32 consumed;

    if (((S1_unk_D_800FCED8*)channel)->state == 3) {
        available = ((S1_unk_D_800FCED8*)channel)->samplesDecoded - ((S1_unk_D_800FCED8*)channel)->samplesConsumed;
        if (count < available) {
            consumed = count;
        } else {
            consumed = available;
            if (((S1_unk_D_800FCED8*)channel)->chunksRemaining <= 0) {
                ((S1_unk_D_800FCED8*)channel)->state = 4;
            }
        }
        ((S1_unk_D_800FCED8*)channel)->samplesConsumed += consumed;
        return consumed;
    }
    return 0;
}

/* Transitions a primed GSM stream channel from ready (state 2) to playing (state 3).
 * Matches pokestadium AudioStream_MarkLoaded (src/audio_stream_channel.c). */
void AudioStream_MarkLoaded(u8* channel) {
    if (((S1_unk_D_800FCED8*)channel)->state == 2) {
        ((S1_unk_D_800FCED8*)channel)->state = 3;
    }
}

/* Immediately stops a GSM stream channel by forcing its state to aborted/done (state 4).
 * Matches pokestadium AudioStream_Abort (src/audio_stream_channel.c). */
void AudioStream_Abort(u8* channel) {
    ((S1_unk_D_800FCED8*)channel)->state = 4;
}
