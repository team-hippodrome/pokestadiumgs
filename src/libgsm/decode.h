#ifndef _LIBGSM_DECODE_H_
#define _LIBGSM_DECODE_H_

#include "global.h"

/* Eight coded Log-Area-Ratio (LAR) parameters for one 20 ms GSM 06.10 frame. */
typedef struct {
    /* 0x00 */ s16 lar0;
    /* 0x02 */ s16 lar1;
    /* 0x04 */ s16 lar2;
    /* 0x06 */ s16 lar3;
    /* 0x08 */ s16 lar4;
    /* 0x0A */ s16 lar5;
    /* 0x0C */ s16 lar6;
    /* 0x0E */ s16 lar7;
} GsmLarBlock; // size = 0x10

/* GSM 06.10 decoder state subset holding the double-buffered LARpp history and frame parity. */
typedef struct {
    /* 0x000 */ char pad[0x168];
    /* 0x168 */ GsmLarBlock lar_pp[2];
    /* 0x188 */ s16 frame_index;
} GsmState; // size = 0x18A

/* Thirteen 3-bit quantized RPE pulse amplitudes (xMc[0..12]) for one GSM 06.10 subframe. */
typedef struct {
    /* 0x00 */ s16 xmc0;
    /* 0x02 */ s16 xmc1;
    /* 0x04 */ s16 xmc2;
    /* 0x06 */ s16 xmc3;
    /* 0x08 */ s16 xmc4;
    /* 0x0A */ s16 xmc5;
    /* 0x0C */ s16 xmc6;
    /* 0x0E */ s16 xmc7;
    /* 0x10 */ s16 xmc8;
    /* 0x12 */ s16 xmc9;
    /* 0x14 */ s16 xmc10;
    /* 0x16 */ s16 xmc11;
    /* 0x18 */ s16 xmc12;
} GsmXmc; // size = 0x1A

/* Seven-byte view of a packed 33-byte GSM 06.10 frame read by Gsm_Decode. */
typedef struct {
    /* 0x00 */ u8 b0;
    /* 0x01 */ u8 b1;
    /* 0x02 */ u8 b2;
    /* 0x03 */ u8 b3;
    /* 0x04 */ u8 b4;
    /* 0x05 */ u8 b5;
    /* 0x06 */ u8 b6;
} GsmFrameChunk; // size = 0x07

/* Stream decoder prefix holding GSM state plus run-length speech/silence frame counters. */
typedef struct {
    /* 0x000 */ char pad[0x18A];
    /* 0x18A */ s16 speech_frames_remaining;
    /* 0x18C */ s16 silence_frames_remaining;
    /* 0x18E */ s16 unk_18E;
} GsmStreamInner; // size = 0x190

/* Stream channel view read by Gsm_Decode_Stream (matches AudioStreamChannel prefix + ring buffer). */
typedef struct {
    /* 0x0000 */ GsmStreamInner inner;
    /* 0x0190 */ char pad_190[0x1408];
    /* 0x1598 */ u32 bitstream_ring[0x400];
    /* 0x2598 */ char pad_2598[0x24];
    /* 0x25BC */ u32 bit_pos;
} GsmStreamState; // size = 0x25C0

/* Handwritten assembly functions in src/libgsm/libgsm.s */
void Gsm_RPE_Decoding(s16 x_max_cr, s16 m_cr, GsmXmc* x_mc_r, s16* erp);
void Gsm_Long_term_synthesis_filtering(GsmState* state, s16 n_cr, s16 b_cr, s16* erp);
void Gsm_Short_Term_Synthesis_Filter(void* state, s32 drp, s32 signal);

/* Function prototypes */
void Decoding_of_the_coded_Log_Area_Ratios(GsmState* state, GsmLarBlock* lar_c, s32 drp, s32 signal);
void Gsm_Decoder(GsmState* state, GsmLarBlock* lar_c, s16* n_cr, s16* b_cr, s16* m_cr, s16* x_max_cr, GsmXmc* x_mc_r,
                 s32 signal);
s32 Gsm_Decode(GsmState* state, GsmFrameChunk* src, s32 signal);
s32 Gsm_Decode_Stream(GsmStreamState* state, void* signal);

#endif // _LIBGSM_DECODE_H_
