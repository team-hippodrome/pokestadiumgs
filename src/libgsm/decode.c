#include "global.h"
#include "libgsm/decode.h"

extern void _bzero(void*, s32);

/* Decodes eight quantized Log-Area-Ratio (LARc) values into the active LARpp slot,
 * runs the GSM 06.10 short-term synthesis filter, and toggles frame parity.
 * Matches pokestadium Decoding_of_the_coded_Log_Area_Ratios (src/gsm_decoder.c). */
void Decoding_of_the_coded_Log_Area_Ratios(GsmState* state, GsmLarBlock* lar_c, s32 drp, s32 signal) {
    GsmLarBlock* dst = &state->lar_pp[state->frame_index];

    dst->lar0 = (s16)(((((lar_c->lar0 - 0x20) << 10) * 0x3333 + 0x4000) >> 15) * 2);
    dst->lar1 = (s16)(((((lar_c->lar1 - 0x20) << 10) * 0x3333 + 0x4000) >> 15) * 2);
    dst->lar2 = (s16)(((((lar_c->lar2 - 0x10) << 10) * 0x3333 - 0x0332F000) >> 15) * 2);
    dst->lar3 = (s16)(((((lar_c->lar3 - 0x10) << 10) * 0x3333 + 0x04003C00) >> 15) * 2);
    dst->lar4 = (s16)(((((lar_c->lar4 - 8) << 10) * 0x4B17 - 0x0036E4E4) >> 15) * 2);
    dst->lar5 = (s16)(((((lar_c->lar5 - 8) << 10) * 0x4444 + 0x03BBF800) >> 15) * 2);
    dst->lar6 = (s16)(((((lar_c->lar6 - 4) << 10) * 0x7ADE + 0x0147936C) >> 15) * 2);
    dst->lar7 = (s16)(((((lar_c->lar7 - 4) << 10) * 0x740C + 0x040D6B40) >> 15) * 2);
    Gsm_Short_Term_Synthesis_Filter(state, drp, signal);
    state->frame_index ^= 1;
}

/* Synthesizes one 160-sample GSM 06.10 frame by running RPE decoding and long-term
 * synthesis across four 40-sample subframes, followed by short-term LAR synthesis.
 * Matches pokestadium Gsm_Decoder (src/gsm_decoder.c). */
void Gsm_Decoder(GsmState* state, GsmLarBlock* lar_c, s16* n_cr, s16* b_cr, s16* m_cr, s16* x_max_cr, GsmXmc* x_mc_r,
                 s32 signal) {
    s32 i;
    s16 erp[40];

    for (i = 0; i < 4; i++) {
        Gsm_RPE_Decoding(*x_max_cr, *m_cr, x_mc_r, erp);
        Gsm_Long_term_synthesis_filtering(state, *n_cr, *b_cr, erp);
        x_max_cr++;
        b_cr++;
        n_cr++;
        m_cr++;
        x_mc_r++;
    }

#ifdef CC_CHECK
    Decoding_of_the_coded_Log_Area_Ratios((GsmState*)state, (GsmLarBlock*)lar_c, (s32)state, signal);
#else
    Decoding_of_the_coded_Log_Area_Ratios(state, lar_c, state, signal);
#endif
}

/* Unpacks a standard 33-byte GSM 06.10 frame into LAR and subframe parameters and
 * decodes 160 PCM samples. Unused in retail; matches pokestadium Gsm_Decode (src/gsm_decoder.c). */
s32 Gsm_Decode(GsmState* state, GsmFrameChunk* src, s32 signal) {
    GsmLarBlock lar_c;
    s16 n_cr[4];
    s16 m_cr[4];
    s16 b_cr[4];
    s16 x_max_cr[4];
    GsmXmc x_mc_r[4];
    s32 i;

    lar_c.lar0 = ((src[0].b0 & 0xF) << 2) | ((src[0].b1 >> 6) & 3);
    lar_c.lar1 = src[0].b1 & 0x3F;
    lar_c.lar2 = (src[0].b2 >> 3) & 0x1F;
    lar_c.lar3 = ((src[0].b2 & 7) << 2) | ((src[0].b3 >> 6) & 3);
    lar_c.lar4 = (src[0].b3 >> 2) & 0xF;
    lar_c.lar5 = ((src[0].b3 & 3) << 2) | ((src[0].b4 >> 6) & 3);
    lar_c.lar6 = (src[0].b4 >> 3) & 7;
    lar_c.lar7 = src[0].b4 & 7;
    for (i = 0; i < 4; i++) {
        n_cr[i] = (src[i].b5 >> 1) & 0x7F;
        b_cr[i] = ((src[i].b5 & 1) << 1) | ((src[i].b6 >> 7) & 1);
        m_cr[i] = (src[i].b6 >> 5) & 3;
        x_max_cr[i] = ((src[i].b6 & 0x1F) << 1) | ((src[i + 1].b0 >> 7) & 1);
        x_mc_r[i].xmc0 = (src[i + 1].b0 >> 4) & 7;
        x_mc_r[i].xmc1 = (src[i + 1].b0 >> 1) & 7;
        x_mc_r[i].xmc2 = ((src[i + 1].b0 & 1) << 2) | ((src[i + 1].b1 >> 6) & 3);
        x_mc_r[i].xmc3 = (src[i + 1].b1 >> 3) & 7;
        x_mc_r[i].xmc4 = src[i + 1].b1 & 7;
        x_mc_r[i].xmc5 = (src[i + 1].b2 >> 5) & 7;
        x_mc_r[i].xmc6 = (src[i + 1].b2 >> 2) & 7;
        x_mc_r[i].xmc7 = ((src[i + 1].b2 & 3) << 1) | ((src[i + 1].b3 >> 7) & 1);
        x_mc_r[i].xmc8 = (src[i + 1].b3 >> 4) & 7;
        x_mc_r[i].xmc9 = (src[i + 1].b3 >> 1) & 7;
        x_mc_r[i].xmc10 = ((src[i + 1].b3 & 1) << 2) | ((src[i + 1].b4 >> 6) & 3);
        x_mc_r[i].xmc11 = (src[i + 1].b4 >> 3) & 7;
        x_mc_r[i].xmc12 = src[i + 1].b4 & 7;
    }
    Gsm_Decoder(state, &lar_c, n_cr, b_cr, m_cr, x_max_cr, x_mc_r, signal);
    return 0;
}

#define GSM_STREAM_WORD(state, pos) (((u32*)(state)->bitstream_ring)[((pos) >> 5) & 0x3FF])
#define READ_BITS(dst, n)                                                    \
    if (bits_left > (n)) {                                                   \
        (dst) = window & ((1 << (n)) - 1);                                   \
        window >>= (n);                                                      \
        bits_left -= (n);                                                    \
    } else {                                                                 \
        (dst) = window & ((1 << bits_left) - 1);                             \
        pos += 32;                                                           \
        window = GSM_STREAM_WORD(state, pos);                                \
        if (bits_left != (n)) {                                              \
            (dst) |= (window & ((1 << ((n) - bits_left)) - 1)) << bits_left; \
        }                                                                    \
        window >>= (n) - bits_left;                                          \
        bits_left += 32 - (n);                                               \
    }

/* Decodes one 160-sample frame (either a silence run or a packed GSM 06.10 speech frame)
 * from the streaming channel's circular bitstream buffer. Called by AudioStream_RefillAndDecode.
 * Matches pokestadium Gsm_Decode_Stream (src/gsm_decoder.c). //@src/208A0.c */
s32 Gsm_Decode_Stream(GsmStreamState* state, void* signal) {
    s16 lar_c[8];
    s16 n_cr[4];
    s16 m_cr[4];
    s16 b_cr[4];
    s16 x_max_cr[4];
    GsmXmc x_mc_r[4];
    s32 unused; // FAKE: required for the stack layout to match.
    s32 bits_left;
    s32 i;
    s32 pos;
    u32 window;
    s32 bit_offset;

    pos = state->bit_pos;
    bit_offset = pos & 0x1F;
    window = GSM_STREAM_WORD(state, pos) >> bit_offset;
    bits_left = 32 - bit_offset;

    if ((state->inner.speech_frames_remaining == 0) && (state->inner.silence_frames_remaining == 0)) {
        READ_BITS(i, 1);
        if (i != 0) {
            READ_BITS(state->inner.silence_frames_remaining, 4);
            state->inner.silence_frames_remaining++;
        } else {
            READ_BITS(state->inner.speech_frames_remaining, 7);
            state->inner.speech_frames_remaining++;
        }
    }

    if (state->inner.silence_frames_remaining != 0) {
        _bzero(signal, 160 * sizeof(s16));
        state->inner.silence_frames_remaining--;
    } else {
        READ_BITS(lar_c[0], 6);
        READ_BITS(lar_c[1], 6);
        READ_BITS(lar_c[2], 5);
        READ_BITS(lar_c[3], 5);
        READ_BITS(lar_c[4], 4);
        READ_BITS(lar_c[5], 4);
        READ_BITS(lar_c[6], 3);
        READ_BITS(lar_c[7], 3);

        for (i = 0; i < 4; i++) {
            READ_BITS(n_cr[i], 7);
            READ_BITS(b_cr[i], 2);
            READ_BITS(m_cr[i], 2);
            READ_BITS(x_max_cr[i], 6);
            READ_BITS(x_mc_r[i].xmc0, 3);
            READ_BITS(x_mc_r[i].xmc1, 3);
            READ_BITS(x_mc_r[i].xmc2, 3);
            READ_BITS(x_mc_r[i].xmc3, 3);
            READ_BITS(x_mc_r[i].xmc4, 3);
            READ_BITS(x_mc_r[i].xmc5, 3);
            READ_BITS(x_mc_r[i].xmc6, 3);
            READ_BITS(x_mc_r[i].xmc7, 3);
            READ_BITS(x_mc_r[i].xmc8, 3);
            READ_BITS(x_mc_r[i].xmc9, 3);
            READ_BITS(x_mc_r[i].xmc10, 3);
            READ_BITS(x_mc_r[i].xmc11, 3);
            READ_BITS(x_mc_r[i].xmc12, 3);
        }

        state->inner.speech_frames_remaining--;
        Gsm_Decoder(state, lar_c, n_cr, b_cr, m_cr, x_max_cr, x_mc_r, (s32)signal);
    }

    state->bit_pos = (pos & ~0x1F) - bits_left + 32;
    return 0;
}
