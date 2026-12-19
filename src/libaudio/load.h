#ifndef _LIBAUDIO_LOAD_H_
#define _LIBAUDIO_LOAD_H_

#include "global.h"
#include "libaudio/audio_context.h"
// Audio-frame DMA request queued by func_80013A40 and started by func_80013A8C.
typedef struct AudioFrameDmaReq {
    /* 0x00 */ u32 devAddr;
    /* 0x04 */ u8 *ramAddr;
    /* 0x08 */ u32 size;
    /* 0x0C */ s32 medium;
} AudioFrameDmaReq; // size = 0x10

extern AudioFrameDmaReq D_800D13B8[64];


typedef struct { u32 unk_7 : 1; u32 unk_6 : 1; u32 unk_0 : 6; } unk_func_80014AA8;

typedef struct AudioHeapInitSizes {
    /* 0x0 */ s32 heapSize;
    /* 0x4 */ s32 initPoolSize;
    /* 0x8 */ s32 permanentPoolSize;
} AudioHeapInitSizes; // size = 0xC

typedef struct F15E6CEntry { u32 flags; s32 address; u32 unk8; u32 unkC; } F15E6CEntry;

typedef struct F15E6CSlot { u8 type; u8 id; s16 index; s32 field4; s32 source; s32 buffer; s32 current; s32 state; u32 size; u8 *status; F15E6CEntry data; u8 padding[0x34]; } F15E6CSlot;

typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; } unk_func_800160D4;

typedef struct { u8 unknown[2]; s16 unknown_02; } BackgroundCopyHeader;

typedef struct TunedSample {
    /* 0x00 */ Sample *sample;
    /* 0x04 */ f32 tuning;
} TunedSample; // size = 0x8

typedef struct Instrument {
    /* 0x00 */ u8 isRelocated;
    /* 0x01 */ u8 normalRangeLo;
    /* 0x02 */ u8 normalRangeHi;
    /* 0x03 */ u8 adsrDecayIndex;
    /* 0x04 */ void *envelope;
    /* 0x08 */ TunedSample lowPitchTunedSample;
    /* 0x10 */ TunedSample normalPitchTunedSample;
    /* 0x18 */ TunedSample highPitchTunedSample;
} Instrument; // size = 0x20

typedef struct Drum {
    /* 0x00 */ u8 adsrDecayIndex;
    /* 0x01 */ u8 pan;
    /* 0x02 */ u8 isRelocated;
    /* 0x04 */ TunedSample tunedSample;
    /* 0x0C */ void *envelope;
} Drum; // size = 0x10

typedef struct SoundEffect {
    /* 0x00 */ TunedSample tunedSample;
} SoundEffect; // size = 0x8


/* Function prototypes */
void func_80013A8C(void);
void func_80013B54(void);
void * func_80013C40(u32 devAddr, u32 size, s32 arg2, u8 *dmaIndexRef, s32 medium);
void func_80013EF8(s32 numNotes);
s32 func_80014190(s32 arg0);
s32 func_80014208(s32 arg0);
s32 func_80014280(s32 arg0);
void func_800143B8(s32 arg0, s32 arg1);
void func_800143E8(void *arg0, s32 arg1, u16 arg2);
void func_800144E4(s32 arg0, s32 arg1, s32 arg2, OSMesgQueue *arg3);
s32 func_80014638(s32 arg0, s32 arg1, s32 arg2);
void func_80014740(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80014784(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800147C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80014850(s32 arg0);
void func_800149A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80014A18(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014A5C(s32 arg0, s32 arg1, s32 arg2);
void func_800151E0(s32 arg0, u32 *arg1, SampleBankRelocInfo *arg2);
void func_8001565C(void);
void func_80015664(s32 arg0, s32 arg1);
void func_80015A10(s32 arg0);
void func_80015AB8(void *heap, s32 heapSize);
s32 func_80015E6C(s32 arg0, s32 arg1, u8 *arg2);
s32 func_8001603C(s32 arg0, s32 arg1);
void func_8001603C_padding(void);
void func_800160D4(u8 *arg0);
s32 func_80016368(s32 seqId, u8 *ramAddr, s8 *isDone);
void GbApu_ResetSlotFlags(void);
void func_80016748(BackgroundCopyRequest *asyncLoad, s32 resetStatus);
void func_80016754(u8 *async_load);
void BackgroundCopy_ServiceRequest(BackgroundCopyRequest *job, s32 stop_after_receive);
s32 func_80017224(void *arg0, s32 arg1, void **arg2);
s32 func_8001726C(s32 arg0, void **arg1);
void func_800173A0(void *arg0);
void func_80017874(void);
void func_800179B4(void);
void func_800179B4_padding(void);
void func_800179B4_padding2(void);
void func_800179CC(s32 arg0, s32 arg1, s8 *arg2);
void func_80017A38(void);


s32 func_80013A40(u32 devAddr, u8 *ramAddr, u32 size, s32 medium);
void func_800142F8(s32 arg0, s32 arg1);
void func_80014328(s32 arg0, s32 arg1);
void func_80014358(s32 arg0, s32 arg1);
s32 func_80014448(s32 arg0, void *arg1);
s32 func_8001454C(Sample *arg0, s32 arg1);
void func_80014708(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80014900(s32 arg0);
s32 func_80014AA8(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014BD4(s32 arg0);
s32 func_80014C28(s32 arg0, s32 arg1);
s32 func_80014C48(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014D64(s32 arg0);
s32 func_80014E68(s32 arg0, s32 arg1, void *arg2);
s32 func_8001510C(s32 arg0, s32 arg1);
s32 func_80015148(s32 arg0, s32 arg1);
s32 func_8001519C(s32 arg0);
void func_8001544C(u32 arg0, u8 *arg1, u32 arg2, s32 arg3);
void func_80015570(s32 a0, s32 a1, s32 a2, s32 a3);
s32 func_80015584(void *arg0, s32 priority, s32 direction, s32 devAddr, s32 ramAddr, s32 size, void *reqQueue, s32 medium, void *dmaFuncType);
s32 func_80015684(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80015A58(s32 fontId);
void func_80016148(s32 arg0);
void * func_8001647C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void * func_80016500(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80016624(s32 resetStatus);
void func_80016A24(u8 *arg0, s32 arg1);
void func_80016AB4(BackgroundCopyRequest *arg0, s32 arg1);
void func_80016B24(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80016C78(s32 fontId, s32 fontData, SampleBankRelocInfo *sampleBankReloc, s32 isAsync);
s32 func_80017070(s32 resetStatus);
void func_800173F8(s32 fontId, s32 async, SampleBankRelocInfo *sampleBankReloc);

#endif
