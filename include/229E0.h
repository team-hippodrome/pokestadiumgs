#ifndef CORE_229E0_H
#define CORE_229E0_H

#include "global.h"
#include "geo.h"

/* Node creators and child-list helpers (//@src/38A00.c) */
S1_GraphNode *GeoNode_CreateOrtho(S1_MainPoolState *arg0, S1_GraphNode *arg1, s16 arg2);
S1_GraphNode *GeoNode_CreatePerspective(S1_MainPoolState *arg0, S1_GraphNode *arg1, s16 arg2);
void GeoLight_SetPointLight(SceneDirectionalLight *arg0, S1_Vec3s *arg1, u8 arg2, u8 arg3, u8 arg4);
void GeoLight_SetDirection(SceneDirectionalLight *arg0, s16 arg1, s16 arg2);
void GeoCamera_SetEyeAtUp(S1_unk_D_86002F34_00C *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u16 arg7);
void GraphNode_AppendChild(S1_GraphNode *arg0, S1_GraphNode *arg1);
void GraphNode_RemoveChild(S1_GraphNode *root, S1_GraphNode *node);
S1_GraphNode *GraphNode_GetChildAtIndex(S1_GraphNode *arg0, s32 arg1);

extern void Audio_PlayMusic(s32);
extern u8 D_800D2B58;
extern void GbAudio_UpdateSquare1Registers(u8);
/* Stadium 1 transfer helper: allocates a typed block from the supplied pool. */
extern void *MainPool_AllocAligned(void *, size_t, s32);
extern Vtx *GeoOverlay_BuildRotatingQuad();

extern unsigned char D_80090137[0x100];
extern unsigned char D_800917F8[0x100];
f32 Audio_GetBgmVolume(s32 arg0) ;

extern s32 AudioThread_ScheduleProcessCmds(void);
extern s8 D_8009019C;
extern s8 D_800901A0;
extern s8 D_800901A4;
extern void AudioThread_QueueCmdS32(u32, ...);

void Audio_FadeOutMusic(s32 arg0) ;

void Audio_PlaySeq1OnBgmPlayer(s32 arg0, s32 arg1) ;

s32 func_8002263C(void) ;

extern s8 D_80090220;
extern s32 D_8009022C;
extern s8 D_80090B80;
void Audio_FadeOutPlayer1Slow(void) ;

void Audio_FadeOutPlayer1(s32 arg0) ;

extern void AudioThread_QueueCmdS8(s32, s8);
void Audio_SetMoveSfxChannel0Port5(void) ;

extern u8 D_80090200[];
/* Returns the selected mask bit, not a normalized boolean. */
u8 Audio_GetSpeciesMaskBit(u32 species) ;

extern s32 D_80090224, D_80090228;

void Audio_ScheduleMoveSfxFadeOut(s32 arg0, s32 arg1) ;

void Audio_UpdateMoveSfxFadeOutTimer(void) ;

extern s32 D_8009061C[][4];
s32 func_80023A10(u8 arg0, u8 arg1) ;

void Audio_EndJingle(u32 arg0, s32 arg1) ;

s32 Audio_IsCryPlaying(void) ;

extern u32 D_800D1900;
extern u8 D_154F190[];
extern void func_80035068(u32 rom, u8 *destination, u32 remaining);

void Audio_LoadVoiceCueTable(void) ;

void func_800248EC(void *arg0) ;

extern s8 D_80090A54;

void Audio_FadeOutAnimationCry(s32 arg0) ;

extern s32 D_80090A50;
extern u8 D_80090A74[2];
extern s8 D_80090A78;

void Audio_ResetVoiceCues(void) ;

extern s32 Audio_FindCachedResourceSlot(u32);
extern u8 D_80090A7C;
typedef struct {
    u8 ids[2];
    u8 unknown02[2];
    s8 active;
    u8 unknown05[3];
    u8 lastSlot;
    u8 unknown09[3];
} AudioResourceCacheView;
s32 Audio_GetOrCacheResourceId(u32 id) ;

/* Original unreachable jr/nop tail at 0x80024E28. */
void func_80024D6C_padding(void) ;

s32 Audio_FindCachedResourceSlot(u32 arg0) ;

extern s32 D_80090A80;
extern void Audio_PlayCry(s32, s32);

void func_80024E8C(s32 arg0) ;

extern void AudioThread_QueueCmdF32(s32, f32);
void func_800251F8(s32 arg0) ;

void Audio_StopSfxChannelForCue(s32 arg0) ;

void Audio_ApplyCommandPreset(s32 preset) ;

void Audio_StopCommandPreset(s32 arg0) ;

extern u8 D_80090BA4;
void Audio_SetPreset(s32 preset) ;

extern s8 D_80090B90;
void Audio_SetSoundMode(u32 arg0) ;

extern s32 AudioThread_PreNMIInternal(void);
s32 Audio_PreNMI(void) ;

void Audio_DisableCommandQueue(void);
extern u8 D_80090B9C;
void func_8002B1A0(void);
extern void func_80028140(void);

void Audio_FadeOutAll(s32 arg0) ;

extern s32 AudioThread_GetEnabledNotesCount(void);

s32 Audio_GetPlayingNoteCount(void) ;

void Audio_SetAllSeqPlayersMuted(u8 arg0) ;

extern void Audio_BuildGbStreamInstrument();
extern u8 D_800D1910;

void func_80025E7C(void) ;

extern u8 D_80090B8C;
extern u32 D_80090AC0;
extern s16 *D_800D1990[3];
extern void *D_800D198C;
extern void GbAudio_InitSynth(s32, void *);
extern s32 GbAudio_RenderBuffer(s16 *, s32);
s32 Audio_RenderNextBuffer(s32 arg0, s32 samples, s32 initialize, s32 arg3) ;

extern void func_80034DD0(void);
void Audio_InitializeBufferMemory(void *buffer) ;

extern void AudioThread_QueueCmdS32(u32, ...); extern u8 D_80090B8C; void func_8002602C(void) ;

extern void GbAudio_PlayPokemonCry(s32, s32);

void func_80026068(u32 arg0) ;

extern u8 GbAudio_GetActiveChannelMask(void); void func_80026098(void) ;

s32 func_80018ACC();
extern u8 D_80090B64;
s32 Audio_IsModeChangeDone(void) ;

extern s32 D_80090B60;
extern u8 D_80090B68;
extern s16 D_80090B6C;
extern s16 D_80090B70;
void Audio_ResetCategoryState(void) ;

s32 Audio_GetEventConfigIndex(s32 category, u32 request) ;

typedef struct Color_80026938 {
    u8 first;
    u8 second;
    u8 third;
} Color_80026938;
extern u8 D_80090B3C[];
extern Color_80026938 D_80090AD0[];
void Audio_SelectStageAudioConfig(u16 arg0) ;

extern u16 D_800D19A0[];
extern f32 Audio_GetRandomScale(u8);
void Audio_DebugSampleHistogram(u8 mode) ;

#pragma pack(1)
typedef struct { s32 w0; s32 w4; } PackedRecord;
#pragma pack(0)
extern PackedRecord D_80090C84[];
extern PackedRecord D_80090CFC;
typedef struct AudioChannelEvent {
    u8 bank;
    u8 unknown01;
    u16 sound;
    u8 slot;
    u8 kind;
    u16 mask;
    u8 count;
    u8 unknown09[3];
    void *resource;
    f32 scale;
    u8 unknown14[4];
} AudioChannelEvent;
extern void Audio_ReleaseEventSlot(u8);
extern u8 Audio_SetupEventVoice(AudioChannelEvent *, u8);
extern s32 Audio_NextChannelIndex(u8);

extern u8 D_800918E8;
extern s32 Audio_ConfigureEventChannel(AudioChannelEvent *, u8);
extern void Audio_UpdateEventVoiceParameters(void *, u8, u8);
void Audio_ProcessChannelEvent(AudioChannelEvent *event, s32 arg1) ;

s32 Audio_ConfigureEventChannel(AudioChannelEvent *event, u8 request) ;

void Audio_ReleaseEventSlot(u8 arg0) ;

extern s32 Audio_SelectEventChannel(void *, u8);
extern u8 D_80090BC1[];
extern u8 D_80090D28[][16];
u8 Audio_SetupEventVoice(AudioChannelEvent *arg0, u8 request) ;

typedef struct { u8 unknown00[6]; u16 mask; } AudioChannelMask;
typedef struct { s32 w0; s32 w4; s32 w8; } Candidate27F7CRecord;
// 16 sound effect channel records (12 bytes each), indexed by channel; Audio_ResetSoundSlots resets each to D_80090C78.
extern Candidate27F7CRecord sSfxChannelRecords[];
extern Candidate27F7CRecord D_80090C78;
typedef struct { AudioChannelMask channels; u8 count; } AudioChannelGroup;
typedef struct AudioVoiceParameters {
    u8 unknown00[2];
    u16 sound;
    u8 unknown04[8];
    s8 *pan;
    f32 pitch;
    u8 balance;
} AudioVoiceParameters;
void Audio_UpdateEventVoiceParameters(void *arg0, u8 channel, u8 reset) ;

extern s8 AudioThread_GetChannelIO(s32, s32, s32);
extern u8 Audio_FindEnabledChannel(AudioChannelMask *, u8, u8);
extern u8 Audio_FindLowestPriorityChannel(AudioChannelGroup *, u8);
s32 Audio_SelectEventChannel(void *arg0, u8 request) ;

u8 Audio_FindEnabledChannel(AudioChannelMask *state, u8 channel, u8 advance) ;

s32 Audio_NextChannelIndex(u8 channel) ;

u8 Audio_FindLowestPriorityChannel(AudioChannelGroup *state, u8 channel) ;

extern f32 D_80090BBC[][3];
typedef struct Candidate275E8State {
    u8 unk0;
    u8 flags;
    u8 pad02[0x3A];
    f32 value;
} Candidate275E8State;
typedef struct Candidate275E8Bits {
    u8 unk0;
    unsigned char active : 1;
    unsigned char other : 7;
    u8 pad02[0x3A];
    f32 value;
} Candidate275E8Bits;
s32 func_800275E8(u8 arg0, Candidate275E8Bits *arg1) ;

typedef AudioChannelEvent ResourceContext_80027774;
extern void Audio_BuildAndDispatchSoundEvent(u16, s32, ResourceContext_80027774 *);
extern u8 D_80090D04[];
void Audio_PlaySoundWithKind(u16 arg0, u8 arg1) ;

extern void Audio_PlaySoundForPlayer(u16 resource_id, u8 mode, ...);
void func_800277C4(u16 resource_id, u8 mode) ;

void Audio_PlaySoundWithResource(u16 resource_id, void *context) ;

void Audio_PlayDefaultSound(u16 id) ;

extern const u8 D_800A3990[];
extern u8 D_80090D31[];
// Decode the request, adjust its channel mask, and dispatch nonempty events.
void Audio_BuildAndDispatchSoundEvent(u16 encoded, s32 offset, ResourceContext_80027774 *event) ;

extern void Audio_StartSoundEngine(void);
extern void Audio_StopSoundEngine(void);

// credit to https://decomp.me/scratch/eFWz0
void Audio_HandleEngineCommand(u16 arg0) ;

extern void Audio_ResetSoundSlots();
extern s8 D_80090BB0;

void Audio_ResetSoundSlots(void) ;

extern u8 D_8011F300;
extern void Audio_HandleEngineCommand(u16);
extern void Audio_PlayDefaultSound(u16);

void func_80028014(void) ;

extern u16 D_800D2B44;
extern s16 D_800D2BA8;
extern u8 D_800D2B78;
s32 Audio_GetCurrentBgmId(void) ;

void Audio_UnmuteMusic(void) ;

void Audio_SuspendSfxAndMusic(void) ;

void Audio_ResumeSfxAndMusic(void) ;

extern u8 D_80090BB4;
void Audio_RequestTempoRamp(u8 arg0) ;

extern s32 D_800D1A70[2];
extern s32 D_800D1A78[2];
extern s8 D_800D1A80[2];
extern s8 D_800D1A82[2];

// Select a request channel and leave its state for Audio_UpdateDeferredSounds.
void Audio_QueueDeferredSound(s32 sound, s32 delay, u8 parameter) ;

void Audio_CancelDeferredSounds(void) ;

// Count down two pending requests and submit their channel commands when due.
void Audio_UpdateDeferredSounds(void) ;
// Preserve the original two zero words of inter-function alignment.

extern u8 D_8009210C[];
u8 Audio_LookupScaledRatio(u16 numerator, u16 denominator) ;

void Audio_SwapSoundCandidates(u8 *arg0, u8 *arg1) ;

extern u32 D_800D1AD8[24];
u16 Audio_FilterRecentSoundId(u16 arg0) ;

void Audio_RemoveRecentSoundAt(u16 arg0) ;

extern void Audio_QueueCommand(s32);
// The first halfword's low byte counts the following 16-bit sound IDs.
//@asm/us/nonmatchings/229E0/Announcer_SelectLineAvoidingRecent.s
extern s32 Announcer_SelectLineAvoidingRecent(const void *sound_candidates);
void Announcer_QueueLineAvoidingRecent(const void *sound_candidates);
void func_80028CA8_padding(void) ;
void func_80028CA8_padding2(void) ;

s32 Audio_GetListNode(void *arg0, s32 arg1) ;

extern u8 D_800D2660[];
s32 Audio_TestAndSetMoveUsed(u32 arg0)
;

void func_80028EA8(void) ;

// Ten-word sound command queue at 0x800D1A90; Audio_UpdateCommandQueue consumes it.
//@src/290C0.c
extern s32 gAudioCommandQueue[10];

// Battle event queue and its response snapshots at 0x800D1AB8, directly after
// gAudioCommandQueue; Announcer_QueueTurnEvent appends to event_queue and Announcer_CommentOnTurnResult drains it.
// The queue is its own symbol: Announcer_CommentOnTurnResult walks it with a pointer that starts at
// 0x800D1AB8 (displacement 0), which a field at offset 40 of a larger struct does not
// produce. Legacy address labels refer to the fields through linker_scripts/us/aliases.ld.
//@src/290C0.c
typedef struct {
    u16 event_queue[10];
    u8 unk_14[2];
    u8 unk_16[2];
    u8 unk_18[2];
    u8 result_code;
    s32 hp_delta;
} AudioQueuedState;
extern AudioQueuedState gAudioQueuedState;
void Audio_ClearCommandQueue(void);

extern s32 D_800D1A90[10];
extern u8 D_800D2660[32];
extern u32 D_80091A24;
extern u32 D_80091A28;
void Audio_ResetQueueAndBitmap(void) ;

extern u16 D_80090BA0;
extern u8 D_800D2650[];
void Announcer_SetBattleCategory(s32 arg0, s32 arg1) ;

extern s8 D_80091A0C;

void Announcer_SetEnabled(s32 arg0) ;

extern s8 D_80091A10;

void Announcer_SetActive(s32 arg0) ;

extern s32 D_800D2630;

void func_8002A9C0(s32 arg0) ;

extern s32 D_800D2634;

void func_8002A9CC(s32 arg0) ;

extern u8 *D_800D1B78[];
extern u8 *D_800D1B80[];
void Announcer_DebugPrintParties(void) ;

extern s8 D_80091A18;
void Announcer_SetSplitTeamMode(u8 arg0) ;

extern void Announcer_Reset();
extern void Audio_EndJingle();

extern void Audio_PlayJingle(s32, s32, s32);
extern void Announcer_UpdateBattleState(s32);

void Announcer_CommentOnTimeUp(void) ;

extern s32 D_80091B08, D_80091B0C;
void Announcer_SetBattleTimerProgress(s32 arg0, s32 arg1) ;

extern u8 D_80091AC8;
extern u8 D_800D1B3B;
extern u32 D_800D2640[];
extern u8 D_800D269E[];
extern u8 D_80091F00[];
extern u8 D_80091EF8[];
extern u8 D_80091EEC[];
void Audio_RequestSlot(u8 slot) ;

extern u32 D_80091A2C;
void Announcer_QueueTurnEvent(unsigned short arg0)
;

extern s32 D_800D1A90[];
void Audio_QueueCommand(s32 arg0) ;

void Audio_QueueDelay(u16 a) ;

void func_80031530_padding(void) ;

extern u8 D_80091A1C;
extern u32 D_80091A20;
extern u32 D_80091A30;
extern u8 D_80091A34;
extern u8 D_80091A44;
typedef struct { u8 unk00[38]; u16 unk26; u16 unk28; } unk_D_800D1B88;
extern unk_D_800D1B88 *D_800D1B88[2];
extern s32 AudioThread_GetSamplePosUntilEnd(s32, s32, s32);
// Service queued sound/wait commands and the enabled timed command sequence.
void Audio_UpdateCommandQueue(void) ;

extern u8 D_800D1B90[];
void Announcer_SetSelectedMove(s32 arg0, s32 arg1) ;

void Audio_QueueSoundVariant(s32 arg0, s32 arg1) ;

s32 Announcer_IsSpeaking(void) ;

typedef struct { u8 *ptr; u8 value; u8 pad; u16 limit; } Func31Entry;
// Ring of 100 delayed GB sound register writes: GbAudio_QueueRegisterWrite appends, GbAudio_ApplyQueuedWrites applies those due.
extern Func31Entry sGbRegQueue[];
// Registers 0xFF10 through 0xFF3F alternate value and write-flag bytes.
// GbAudio_QueueRegisterWrite marks the byte following each written value.
typedef struct {
    u8 unk00; u8 unk01; u8 unk02; u8 unk03;
    u8 unk04; u8 unk05; u8 unk06; u8 unk07;
    u8 unk08; u8 unk09; u8 unk0A; u8 unk0B;
    u8 unkC; u8 unkD; u8 unkE; u8 unkF;
    u8 unk10; u8 unk11; u8 unk12; u8 unk13;
    u8 unk14; u8 unk15; u8 unk16; u8 unk17;
    u8 unk18; u8 unk19; u8 unk1A; u8 unk1B;
    u8 unk1C; u8 unk1D; u8 unk1E; u8 unk1F;
    u8 unk20; u8 unk21; u8 unk22; u8 unk23;
    u8 unk24; u8 unk25; u8 unk26; u8 unk27;
    u8 unk28; u8 unk29; u8 unk2A; u8 unk2B;
    u8 unk2C; u8 unk2D;
    u8 unk2E[50];
} AudioConfig;
extern AudioConfig D_800D2760;
extern u32 D_800D2AE4;
extern u8 D_800D2AD8[];
void GbAudio_QueueRegisterWrite(u16 address, u8 value, u16 delay) ;

u8 GbAudio_GetRegisterValue(u16 arg0)
;

typedef struct {
    u32 unk0;
    s16 unk4;
    s16 unk6;
    u32 unk8;
    u32 unkC;
    u16 duty_ticks[2];
    s16 unk14;
    u8 unk16;
    u8 unk17;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u8 unk24;
} AudioState;
extern AudioState D_800D26E8;
extern u32 D_800D275C;

extern s32 D_800D2AE0;
void GbAudio_ApplyQueuedWrites(u16 arg0) ;

// GB sound-register mirror: each register value is followed by a dirty byte.
#define GB_PULSE2_REG(n) (((u8 *)&D_800D2760)[(n) * 2])
#define GB_PULSE2_DIRTY(n) (((u8 *)&D_800D2760)[(n) * 2 + 1])
s16 GbAudio_RenderPulse2(void) ;

void GbAudio_ClearChannel(u8 arg0) ;

extern u8 D_800D2B40;
extern u8 D_800D2B46;
extern u8 D_800D2B47;
extern u8 D_800D2B48;
extern u8 D_800D2B4A;
extern u8 D_800D2B4E;
extern u8 D_800D2B54;
extern u8 D_800D2B55;
extern u8 D_800D2B56;
extern u8 D_800D2B57;
extern u8 D_800D2B59;
extern u8 D_800D2B5A;
extern u8 D_800D2B5E;
extern u8 D_800D2B5F;
extern u8 D_800D2B62;
extern u8 D_800D2B68;
extern u8 D_800D2B69;
extern u8 D_800D2B6A;
extern u8 D_800D2B6B;
extern u8 D_800D2B6C;
extern u8 D_800D2B6D;
extern u8 D_800D2B6E;
extern u8 D_800D2B6F;
extern u8 D_800D2B73;
extern u16 D_800D2B4C;
extern u16 D_800D2B5C;
extern u16 D_800D2B60;
extern u16 D_800D2B64;
extern u16 D_800D2B66;
extern s8 D_800D2B42;
extern u8 D_800D2B43;
extern s8 D_800D2B4B;
extern u32 D_800D2B50;
extern u8 D_800D2B70[3];
extern u8 D_800D2B49;
extern void func_800331C8(void);
extern void func_800331B8(void);
extern void GbAudio_ClearChannel(u8);
// Reset hardware registers and software channels while frame updates are disabled.
void GbAudio_ResetState(void) ;

void GbAudio_MusicFadeRestart(void) ;

extern u8 D_800D2B41; void func_800331B8(void) ;

extern u8 D_800D2B41; void func_800331C8(void) ;

typedef struct GbAudioStreamRecord {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 flags_03;
    /* 0x04 */ u8 flags_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 pad_06[2];
    /* 0x08 */ u8 *unk_08;
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 flags_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 pad_21;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u8 unk_32[4];
    /* 0x36 */ u8 unk_36;
    /* 0x37 */ u8 unk_37[5];
} GbAudioStreamRecord;

typedef struct unk_func_80034CA0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ u8 *unk_04;
} unk_func_80034CA0;

void GbAudio_UpdateChannelIfEnabled(u8 channel) ;

extern void GbAudio_QueueRegisterWrite(u16, u8, u16);
extern u8 GbAudio_GetRegisterValue(u16);
extern void GbAudio_QueueChannelReset(u16);
void GbAudio_UpdateSquare1Registers(u8 channel) ;

extern void GbAudio_UpdateSquare2Registers(u8);
extern void func_80033864(s32);
extern void GbAudio_UpdateNoiseRegisters(u8);
void GbAudio_UpdateChannel2(s32 arg0) ;

extern u8 D_800D2B8C;
void GbAudio_UpdateSquare2Registers(u8 channel)
;

void func_800337D8(s32 arg0) ;

void GbAudio_LoadWaveform(void) ;

void func_80033864(s32 arg0) ;

void GbAudio_UpdateChannel4(s32 arg0) ;

void GbAudio_UpdateNoiseRegisters(u8 channel) ;

void GbAudio_LoadNote(u8 arg0) ;

void func_800339E4(void) ;

extern void GbAudio_ApplyVibrato(u8);
extern void GbAudio_RotateDutyPattern(u8 arg0);
extern void GbAudio_ApplyPitchOffset(u8 arg0);
void GbAudio_UpdateChannelEffects(u8 arg0) ;

extern void func_80033C40(s32);
void func_80033BF4(u8 index) ;

void func_80033C40(s32 arg0) ;

void func_80033C48(s32 arg0) ;

void func_80033C50(s32 arg0) ;

void func_80033C58(u8 arg0) ;

extern u8 D_800D2C6B;
extern u8 GbAudio_ReadStreamByte(u8);
extern void GbAudio_DispatchCommand(u8, u8);
extern void GbAudio_ReadChannelParameters(u8, u8);
extern void GbAudio_GetNoiseSample(void);
extern void GbAudio_SetNoteDuration(u8, u8);
extern s32 GbAudio_GetNoteFrequency(u8, u8, u8);
extern void GbAudio_LoadNote(u8);
void GbAudio_ProcessChannelStream(u8 channel) ;

extern u8 GbAudio_ReadStreamByte(u8 arg0);
void GbAudio_ReadChannelParameters(u8 channel, u8 value) ;

extern void (*D_800921E4[])(u8, u8);
void GbAudio_DispatchCommand(u8 a, u8 b) ;

void func_80033F14(s32 arg0, s32 arg1) ;

void GbAudio_CmdReturn(u8 arg0, u8 arg1) ;

void func_80033F5C(s32 arg0, s32 arg1) ;

void func_80033F68(s32 arg0, s32 arg1) ;

extern u8 D_800D2B8D;

void func_80034058(u8 arg0, s32 arg1) ;

void func_80034098(s32 arg0, s32 arg1) ;

void func_800340A4(s32 arg0, s32 arg1) ;

void func_800340B0(s32 arg0, s32 arg1) ;

void func_800340C8(u8 arg0, s32 arg1) ;

void GbAudio_ReadPackedChannelParameters(u8 channel, u8 high) ;

void func_800341BC(s32 arg0, s32 arg1) ;

typedef struct {
    u8 prefix[4];
    u8 flags;
    u8 unknown05[0x2B];
    u16 value;
    u8 unknown32[0xA];
} ChannelWordRecord;
void AudioSeq_ReadWordParameter(u8 channel, s32 unused) ;

void func_80034238(unsigned char arg0, s32 arg1)
;

void GbAudio_CmdDutyCyclePattern(u8 index, s32 unused) ;

void func_800342F4(char arg0, s32 arg1)
;

void GbAudio_CmdToggleSfx(u8 arg0, s32 arg1) ;

void GbAudio_CmdToggleNoise(u8 arg0, s32 arg1) ;

void GbAudio_CmdSfxToggleNoise(u8 arg0, s32 arg1) ;

extern void GbAudio_CmdVolumeEnvelope(u8, s32);
extern u8 D_800D2BAE[];
void GbAudio_CmdNoteType(u8 arg0, u8 arg1) ;

void GbAudio_CmdPitchSweep(u8 arg0, s32 arg1) ;

extern u8 D_800D2B8E;
void GbAudio_CmdDutyCycle(u8 arg0, s32 arg1)
;

extern u8 D_800D2B8F;

void GbAudio_CmdVolumeEnvelope(u8 arg0, s32 arg1) ;

extern void GbAudio_SetGroupTempo(u8, u16);
void GbAudio_CmdTempo(u8 arg0, s32 arg1) ;

extern u8 D_800D2B93[];
void GbAudio_CmdOctave(s32 arg0, s32 arg1) ;

extern u8 D_800D2B94;

void GbAudio_CmdTranspose(u8 arg0, s32 arg1) ;

extern u8 D_80092520;
extern void GbAudio_CmdForceStereoPanning(u8, u8);
void GbAudio_CmdStereoPanning(u8 arg0, u8 arg1) ;

void GbAudio_CmdForceStereoPanning(u8 arg0, u8 arg1) ;

void GbAudio_CmdVolume(u8 arg0, s32 arg1) ;

extern u16 D_800D2B9A;
void GbAudio_CmdAddTempoDelta(u8 arg0, s32 arg1) ;

void GbAudio_CmdSfxPriorityOn(s32 arg0, s32 arg1) ;

void GbAudio_CmdSfxPriorityOff(s32 arg0, s32 arg1) ;

void func_800347D0(s32 arg0, s32 arg1) ;

void func_800347DC(s32 arg0, s32 arg1) ;

extern u8 GbAudio_LoadStreamByte(const u8 *);

void GbAudio_SetNoteDuration(u8 arg0, u8 arg1)
;

void GbAudio_SetGroupTempo(u8 arg0, u16 arg1) ;

extern void GbAudio_ResetChannelPanning(u8);
void GbAudio_StartChannel(u8 arg0) ;

extern u8 D_800D2B9C[];
extern u8 * func_80034DA0(void);
void GbAudio_ResetChannelPanning(u8 arg0) ;

void GbAudio_SetMusicIdAndPause(u16 arg0) ;

extern const u8 *D_80094454[];
extern u8 GbAudio_StartSequenceChannel(const u8 *command);
extern u8 GbAudio_ReadByte(const u8 *arg0);
void GbAudio_StartSequence(u16 sequence, u16 parameter, u16 volume)
;

void func_80034C48(s32 arg0) ;

void func_80034C50(s32 arg0) ;

void GbAudio_QueueChannelReset(u16 address) ;

u8 GbAudio_LoadStreamByte(const u8 *arg0) ;

extern u8 D_80092520; extern u8 D_800925E4[]; extern u8 D_800925E8[]; u8 *func_80034DA0(void) ;

extern void GbAudio_ResetState(void); void func_80034DD0(void) ;

extern void GbAudio_UpdateChannels(void); void func_80034DF0(void) ;

u8 func_80034E10(const u8 *arg0, s32 unused) ;

void GbAudio_PlayMusic(u16 arg0) ;

typedef struct Func80034E5CRecord {
    u8 unk0;
    u8 pad1;
    u16 unk2;
    u16 unk4;
} Func80034E5CRecord;
extern Func80034E5CRecord D_80092620[];
extern void GbAudio_StartSequence(u16, u16, u16);
void GbAudio_PlayPokemonCry(s32 arg0, s32 arg1)
;

void GbAudio_SetMasterVolumeMax(void) ;

void func_80034EB4(void) ;

extern u8 D_800D2B49; void func_80034EC4(void) ;

void func_80034ED0(void) ;

void func_80034EE0(void) ;

void GbAudio_RunTicks(s32 arg0)
;

u8 GbAudio_GetActiveChannelMask(void) ;

extern s32 D_80094570;

void GbAudio_Tick(void) ;

extern OSMesgQueue D_800D2D60;
extern OSPiHandle *D_800D2D78;
extern void *D_800D2D7C;
void Rom_InitDevice(s32 arg0) ;

void Audio_ReadRomBlocking(u32 rom, u8 *destination, u32 remaining) ;

extern s32 D_80094850; void func_80035140(s32 value) ;

s32 Game_GetLanguageMode(void) ;

extern s32 D_80094870[];
s32 func_80035160(s32 index) ;

typedef struct {
    OSMesg message;
    OSMesgQueue queue;
    u16 unknown1C;
    u16 unknown1E;
    OSTask task;
    u8 unknown60[8];
} AudioThreadTaskBuffer;
extern AudioThreadTaskBuffer D_80122A48[2];
extern OSThread D_80122B20;
extern s32 D_80122A40;
extern s32 D_80122B18;
extern s32 D_8009486C;
extern void Sched_InitClientQueue(void *, s32, s32);
extern void Sched_AddClient(void *);
extern OSMesg Sched_WaitClientQueue(u8 *);
extern void profiler_log_thread4_time(void);
extern void Audio_InitializeTaskState(void);
extern s32 Audio_BuildSchedulerTask(void);
extern void Sched_SubmitTask(void *, s32);
extern OSMesgQueue D_80122A4C;
extern OSMesgQueue D_80122AB4;
extern OSMesg D_80122AB0;

void Audio_ThreadMain(void *unused) ;

extern void Audio_ThreadMain(void *);
extern s32 D_80124D00[19];
void Thread4_CreateThread(void) ;

extern void Audio_UpdateMusic(void);
void Audio_UpdateFrame(void) ;

s32 Audio_StopProcessing(void) ;

s32 Audio_WaitForPendingTasks(void) ;

extern void *StageContext_GetCurrent();
void Audio_FadeOutAllForStage(s32 arg0) ;

void Audio_SetProcessingEnabled(s32 enabled) ;

extern s32 D_80094860;
void Audio_ResetModeSelector(void) ;

extern s32 D_80094868;
void Audio_EnableModeFlag(void) ;

extern void Audio_StartModeChange(s32, s32, s32);
extern void func_800262F0(void);
s32 Audio_SetModeBlocking(s32 mode, s32 arg1, s32 arg2) ;

extern s32 D_80094864;
void Audio_ResetRequestId(void) ;

s32 Audio_RequestIfChanged(s32 requestId) ;

s32 RomTable_GetArchiveAddress(s32 arg0) ;

extern u32 D_80124D50;
void Math_SeedLcg(u32 seed) ;

u32 Math_NextLcg(void) ;

Color_RGBA8 *Color_SetRGB(Color_RGBA8 *arg0, u8 r, u8 g, u8 b) ;

Color_RGBA8 *Color_SetRGBA(Color_RGBA8 *arg0, u8 r, u8 g, u8 b, u8 a) ;

Vec3f *Vec3f_SetComponents(Vec3f *arg0, f32 x, f32 y, f32 z) ;

typedef Vec3f Vec3f357A8;
Vec3f357A8 *Vec3f_SetComponentsDuplicate(Vec3f357A8 *arg0, f32 x, f32 y, f32 z) ;

Vec3f *Vec3f_AddInPlace(Vec3f *arg0, Vec3f *arg1) ;

Vec3f *Vec3f_Add(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) ;

Vec3f *Vec3f_SubtractInPlace(Vec3f *arg0, Vec3f *arg1) ;

Vec3f *Vec3f_Subtract(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) ;

Vec3f *Vec3f_FromVec3s(Vec3f *arg0, Vec3s *arg1) ;

Vec3f *Vec3f_CrossProductFromPoints(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3) ;

typedef Vec3f Vec3f359A0;

Vec3f359A0 *Vec3f_CrossProduct(Vec3f359A0 *out, Vec3f359A0 *a, Vec3f359A0 *b) ;

typedef Vec3f Vec3f35A10;
Vec3f35A10 *Vec3f_Normalize(Vec3f35A10 *arg0) ;

void *Vec3s_SetComponents(void *arg0, s16 arg1, s16 arg2, s16 arg3) ;

Vec3s *Vec3s_AddInPlace(Vec3s *arg0, Vec3s *arg1) ;

Vec3s *Vec3s_Add(Vec3s *arg0, Vec3s *arg1, Vec3s *arg2) ;

Vec3s *Vec3s_SubtractInPlace(Vec3s *arg0, Vec3s *arg1) ;

Vec3s *Vec3s_Subtract(Vec3s *arg0, Vec3s *arg1, Vec3s *arg2) ;

#define ROUND_MAX(x) ((x) + ((x) > 0.0f ? 0.5f : -0.5f))
Vec3s *Vec3s_FromVec3f(Vec3s *arg0, Vec3f *arg1) ;

void MtxF_Copy(u32 *dest, u32 *src) ;

void MtxF_Identity(f32 *arg0) ;

void MtxF_SetTranslation(f32 *dest, f32 *source) ;

void MtxF_SetLookAt(MtxF *matrix, S1_Vec3f *from, S1_Vec3f *to, s16 view_angle) ;

void MtxF_SetRotationTranslation(f32 matrix[4][4], Vec3s *position, Vec3s *rotation) ;

void MtxF_SetRotationTranslationF(f32 matrix[4][4], Vec3f *position, Vec3s *rotation) ;

void MtxF_SetRotationAndTransformTranslation(f32 matrix[4][4], Vec3f *position, Vec3s *rotation) ;

void MtxF_SetRotationScaleTranslation(MtxF *matrix, S1_Vec3f *position, S1_Vec3s *rotation, S1_Vec3f *scale) ;

void MtxF_SetRotationAndScaledTranslation(MtxF *matrix, S1_Vec3f *position, S1_Vec3s *rotation, S1_Vec3f *scale) ;

void MtxF_ApplyScaleTransform(void *a0,s32 a1,s32 a2,s32 a3,f32 a4);

void MtxF_SetOrthonormalBasis(f32 matrix[4][4], Vec3f *up_direction, Vec3f *position, s32 rotation_y) ;

extern void *Util_ConvertAddrToVirtAddr();
extern Vtx *GeoOverlay_BuildFadeQuad(S1_unk_D_86002F34_00C_0CC *, S1_unk_D_86002F34_00C_040 *);
extern Mtx D_80094890;
void MtxF_Multiply(MtxF* arg0, MtxF* arg1, MtxF* arg2) ;

void MtxF_ScaleRows(MtxF* dest, MtxF* mtx, S1_Vec3f* s) ;

void MtxF_GetAxisScales(f32 *arg0, f32 *arg1) ;

void MtxF_TransformVec3s(MtxF* arg0, S1_Vec3s* arg1) ;

void MtxF_ToFixed(void *destination, MtxF *source) ;

extern void MtxF_ApplyScaleTransform(void *, s32, s32, s32, f32);
void MtxF_BuildTransform(MtxF *arg0, S1_Vec3f *arg1, S1_Vec3s *arg2, S1_Vec3f *arg3, MtxF *arg4, MtxF *arg5) ;

extern s16 MathUtil_Atan2s(f32 y, f32 x);
void Vec3f_CalculateDistanceAngles(S1_Vec3f *arg0, S1_Vec3f *arg1, f32 *arg2, s16 *arg3, s16 *arg4) ;

void Camera_ComputeEyeFromAngles(S1_Vec3f *from, S1_Vec3f *to, f32 dist, s16 pitch, s16 yaw) ;

s16 Math_StepToS(s16 current, s16 target, s16 inc) ;

s32 Math_StepToS32(s32 current, s32 target, s32 inc, s32 dec) ;

f32 Math_StepToF(f32 current, f32 target, f32 inc, f32 dec) ;

s16 PackedBits_ReadSigned(s16* arg0, s32 arg1, s32 arg2) ;

void Color_RGBToHSV(f32 arg0, f32 arg1, f32 arg2, S1_Vec3f* arg3) ;

void Color_RGBA8ToHSV(S1_Color_RGBA8_u32 arg0, S1_Vec3f* arg1) ;

void Color_RGB5551ToHSV(u16 arg0, S1_Vec3f* arg1) ;

f32 Color_HSVInterpolate(f32 arg0, f32 arg1, f32 arg2) ;

void Color_HSVToRGB(f32* arg0, f32* arg1, f32* arg2, S1_Vec3f* arg3) ;

u16 Color_HSVToRGB5551(S1_Vec3f* arg0) ;

S1_Color_RGBA8_u32* Color_HSVToRGBA8(S1_Color_RGBA8_u32* arg0, S1_Vec3f* arg1, s32 arg2) ;

extern u16 D_80095120[16][256];
extern const f32 D_800A42B0;
u16 Color_AdjustRGB5551(u16 color, S1_arg1_func_80010CA8 adjustment) ;

extern const f32 D_800A42B4;
u32 Color_AdjustRGBA8(u32 word, S1_arg1_func_80010CA8 adjustment) ;

void GeoNode_Init(S1_GraphNode* arg0, u8 arg1) ;

void GeoNode_SetCallback(S1_GraphNode* arg0, S1_func_D_86002F34_000_010 arg1, void* arg2) ;

S1_GraphNode* GeoNode_CreateContainer(S1_MainPoolState* arg0, S1_GraphNode* arg1) ;

S1_unk_D_86002F34_alt2* GeoNode_CreateWithReference(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt2* arg1, S1_GraphNode* arg2) ;

extern void GeoCamera_SetViewport(S1_unk_D_86002F34_00C *, s16, s16, s16, s16);
extern void GeoCamera_SetPerspective(S1_unk_D_86002F34_00C *, f32, f32, f32);
extern void GeoCamera_SetBackground(S1_unk_D_86002F34_00C *, s16, s16, u8, u8, u8);
S1_unk_D_86002F34_00C *GeoNode_CreateCamera(S1_MainPoolState *pool, S1_unk_D_86002F34_00C *node, s16 x, s16 y, s16 width, s16 height) ;

S1_unk_D_86002F34_alt13* GeoNode_CreateType3(S1_MemoryBlock* arg0, S1_unk_D_86002F34_alt13* arg1, s16 arg2) ;

S1_unk_D_86002F34_alt1* GeoNode_CreateType4(S1_MemoryBlock* arg0, S1_unk_D_86002F34_alt1* arg1, s16 arg2) ;

S1_unk_D_86002F34_alt16* GeoNode_CreateBackground(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt16* arg1, u8 arg2, u8 arg3, u8 arg4) ;

s32 GeoNode_CreateClearDepth(s32 arg0, s32 arg1) ;

S1_unk_D_8690A610* GeoNode_CreateFog(s32 arg0, S1_unk_D_8690A610* arg1, s16 arg2, s16 arg3, u8 r, u8 g, u8 b, u8 a) ;

void *GeoNode_CreateLight(S1_MainPoolState *pool, void *storage, s16 pitch, s16 yaw, u8 red, u8 green, u8 blue, u8 alpha) ;

typedef struct Candidate38390Node {
    u8 pad00[0x20];
    S1_Vec3s vector;
    u8 pad26[2];
    u8 red;
    u8 green;
    u8 blue;
    u8 enabled;
} Candidate38390Node;
typedef struct Candidate38390UnsignedVector {
    u16 x;
    u16 y;
    u16 z;
} Candidate38390UnsignedVector;

S1_unk_D_86002F34_alt19* GeoNode_CreateAmbientLight(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt19* arg1, u8 r, u8 g, u8 b) ;

s32 GeoNode_CreateUpdateLights(s32 arg0, s32 arg1) ;

S1_GraphNode *GeoNode_CreateShadowContext(void *arg0, S1_GraphNode *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u16 arg8) ;

S1_unk_D_86002F34_alt12* GeoNode_CreateShadow(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt12* arg1, s16 arg2, s16 arg3, s16 arg4,
                                    s16 arg5) ;

S1_unk_D_86002F34_alt20* GeoNode_CreateCullDistance(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt20* arg1, s16 arg2, s16 arg3) ;

S1_unk_D_86002F34_alt21* GeoNode_CreateSwitchCase(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt21* arg1, s16 arg2, s16 arg3) ;

S1_unk_D_86002F34_alt5* GeoNode_CreateTranslateRotate(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt5* arg1, S1_Vec3f* arg2, S1_Vec3s* arg3) ;

S1_unk_D_86002F34_alt22* GeoNode_CreateTranslate(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt22* arg1, S1_Vec3f* arg2) ;

S1_unk_D_86002F34_alt6* GeoNode_CreateAnimatedPart(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt6* arg1, s16 arg2, s16 arg3, s16 arg4,
                                   S1_Vec3s* arg5, S1_Vec3s* arg6, S1_Vec3f* arg7) ;

S1_unk_D_86002F34_alt7* GeoNode_CreateDisplayListPart(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt7* arg1, s32 arg2, Gfx* arg3, s16 arg4) ;

S1_unk_D_86002F58_004_000 *GeoNode_CreateModelPart(S1_MainPoolState *pool, void *storage, s16 model, S1_Vec3f *position, S1_Vec3s *rotation, S1_Vec3f *scale) ;

void *GeoNode_CreateDisplayListMatrix(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) ;

extern void *GeoNode_CreateDisplayListMatrix(s32, s32, s32, s32, void *);
void *GeoNode_CreateDisplayListMatrixFromTransform(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) ;

S1_unk_D_86002F34_alt9* GeoNode_CreateScale(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt9* arg1, s32 arg2, Gfx* arg3, S1_Vec3f* arg4,
                                   f32 arg5) ;

S1_unk_func_80011B94* GeoNode_CreateDisplayList(S1_MainPoolState* arg0, S1_unk_func_80011B94* arg1, s32 arg2, Gfx* arg3) ;

S1_unk_D_86002F34_alt10* GeoNode_CreateShadowTexture(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt10* arg1, s16 arg2, s16 arg3, Gfx* arg4,
                                    s16 arg5, s16 arg6, u8 r, u8 g, u8 b, u8 a) ;

S1_unk_D_86002F34_alt23* GeoNode_CreateAnchor(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt23* arg1, s16 arg2) ;

S1_unk_D_86002F34_alt24* GeoNode_CreateGroup(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt24* arg1, s32 arg2, s16 arg3, s16 arg4,
                                    s16 arg5, s16 arg6, s16 arg7, s16 arg8, s32 arg9, u8 r, u8 g, u8 b, u8 a) ;

void GeoCamera_SetViewport(S1_unk_D_86002F34_00C* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) ;

void GeoCamera_SetPerspective(S1_unk_D_86002F34_00C* arg0, f32 arg1, f32 arg2, f32 arg3) ;

void GeoCamera_SetBackground(S1_unk_D_86002F34_00C* arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5) ;

extern Gfx *Gfx_AllocDisplayList(s32);
extern void MtxF_ToFixed(void *, MtxF *);
void GeoRender_InitMatrixStack(s32 arg0) ;

void GeoRender_CommitMatrix(Mtx *fixed) ;

Mtx *GeoRender_SetMatrix(MtxF *matrix, Mtx *fixed) ;

void GeoRender_PushMultipliedMatrix(MtxF *matrix, Mtx *fixed) ;

Mtx *GeoRender_PushScaledMatrix(S1_Vec3f *scale, Mtx *fixed) ;

void *GeoRender_GetRelativeMatrix(s32 arg0) ;

void *GeoRender_GetMatrix(s32 arg0) ;

extern u8 D_800948E4[];
void GeoRender_ResetTransformStack(void) ;

void GeoRender_PushScale(S1_Vec3f *arg0) ;

extern void Gfx_SetVertexAttributes(Vtx *, s16, s16, s16, s16, s16, u8, u8, u8, u8);
// Allocate the four projection-plane corners used by GeoOverlay_DrawFadeQuad.
Vtx *GeoOverlay_BuildFadeQuad(S1_unk_D_86002F34_00C_0CC *overlay, S1_unk_D_86002F34_00C_040 *projection) ;

void GeoOverlay_DrawFadeQuad(S1_unk_D_86002F34_00C_0CC* arg0, S1_unk_D_86002F34_00C_040* arg1) ;

extern s32 D_80039808_alpha_hint_0;
#define COSS(x) D_80088E50[(u16)(x) >> 4]
#define SINS(x) D_80087E50[(u16)(x) >> 4]
void GeoOverlay_SetRotatedVertex(Vtx* arg0, S1_unk_D_86002F34_00C_0CC* arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7) ;

Vtx *GeoOverlay_BuildRotatingQuad(S1_unk_D_86002F34_00C_0CC *arg0) ;

void GeoOverlay_DrawRotatingQuad(S1_unk_D_86002F34_00C_0CC* arg0, UNUSED S1_unk_D_86002F34_00C_040* arg1) ;

void GeoOverlay_Draw(S1_unk_D_86002F34_00C_0CC* arg0, S1_unk_D_86002F34_00C_040* arg1) ;

extern s32 D_80124D60;

void Geo_ProcessNodeChildren(void *root) ;

extern void Geo_PrepareTranslate(s32);
extern void Geo_PrepareAnimatedPart(s32);
void Geo_PrepareShadowChildren(s32 root) ;

extern void Geo_ProcessNodeChildren(void *);
void Geo_NodeReference(S1_unk_D_86002F34_alt2 *arg0) ;

/* mkdraft:Geo_NodeCamera begin */
extern void Gfx_ApplyScissorRect(void **);
extern void func_80077DC0(Mtx *, u16 *, f32, f32, f32, f32, f32);
extern void func_8003A2C8(void *);

void Geo_NodeCamera(S1_GraphNode *arg0) ;
/* mkdraft:Geo_NodeCamera end */

void Geo_NodeType3Pass(s32 arg0) ;

extern void ModelAnim_ResetCurveContext(void);
extern void ModelAnim_ResetEventContext(void);
void Geo_NodeModelRoot(void *root) ;

extern void GeoRender_InitMaterialState(s32, s32);
extern void GeoRender_FlushMaterialSlots(void);
void Geo_NodeModelPartRoot(void *root) ;

extern void Geo_NodeModelPartRoot(void *);

void Geo_NodeOrtho(void *root) ;

void Geo_NodePerspective(void *root) ;

extern void GfxImage_FillRectangle(Gfx **, s16, s16, s16, s16, s32);
void Geo_NodeBackground(S1_unk_D_86002F34_alt16 *arg0) ;

extern void GfxImage_ClearDepthRectangle(void *, s32, s32, s32, s32);
void Geo_NodeClearDepth(s32 arg0) ;

void func_8003AC84(s32 arg0) ;

void Geo_NodeFog(S1_GraphNode *root) ;

typedef union {
    Light directional;
    struct {
        u32 color;
        u32 colorCopy;
        S1_Vec3s position;
        u8 quadratic;
        u8 padF;
    } point;
} SceneLightRecord;
void Geo_NodeLight(S1_GraphNode *root) ;

void func_8003B03C(s32 arg0) ;

typedef struct {
    S1_GraphNode node;
    S1_Color_RGBA8_u32 color;
} SceneAmbientLightNode;
void Geo_NodeAmbientLight(void *root) ;

void Geo_NodeUpdateLights(S1_GraphNode *root) ;

void Geo_NodeCullDistance(S1_GraphNode *root) ;

void Geo_NodeSwitchCase(S1_GraphNode *root) ;

extern void GeoRender_PushMultipliedMatrix(MtxF *, Mtx *);
void Geo_NodeTranslateRotate(S1_unk_D_86002F34_alt5 *arg0) ;

extern s32 D_8009499C;
extern Mtx *GeoRender_PushScaledMatrix(S1_Vec3f *, Mtx *);
void Geo_NodeTranslate(S1_unk_D_86002F34_alt22 *arg0) ;

extern void Geo_PrepareShadowChildren(s32);

void Geo_PrepareTranslate(s32 arg0) ;

extern void ModelAnim_EvaluateJointTransform(S1_Vec3f *, S1_Vec3s *, S1_Vec3f *, s32);
extern void MtxF_SetRotationScaleTranslation(MtxF *, S1_Vec3f *, S1_Vec3s *, S1_Vec3f *);
extern void MtxF_SetRotationAndScaledTranslation(MtxF *, S1_Vec3f *, S1_Vec3s *, S1_Vec3f *);
extern void GeoRender_PushScale(S1_Vec3f *);
extern s32 D_80124D68[];

void Geo_NodeAnimatedPart(s32 root) ;

void Geo_PrepareAnimatedPart(s32 root) ;

extern void GeoRender_SubmitMaterial(s16, Mtx *);
extern void GeoRender_SubmitDisplayList(s32, s32);
void Geo_NodeDisplayListPart(S1_unk_D_86002F34_alt7 *arg0) ;

extern void ModelAnim_BeginCurveContext(S1_unk_D_86002F58_004_000_040_raw *, u16, s32);
extern void ModelAnim_BeginEventContext(S1_unk_D_86002F58_004_000_054 *, u16, s32);
extern void ModelAnim_EndCurveContext(void);
extern void ModelAnim_EndEventContext(void);
extern void GeoRender_SetMaterialParams(S1_Color_RGBA8_u32, u8, u32);
extern void ModelRenderer_AdvanceFrame(void *);
extern void func_80070860(s32);
void Geo_NodeModelPart(void *root) ;

void Geo_NodeDisplayListMatrix(S1_unk_D_86002F34_alt8 *arg0) ;

extern Mtx *GeoRender_SetMatrix(MtxF *, Mtx *);

void Geo_NodeScale(S1_unk_D_86002F34_alt9 *arg0) ;

void Geo_NodeDisplayList(S1_unk_func_80011B94 *arg0) ;

extern void ModelAnim_GetEventAtFrame(s32 *, s32, s32);
extern void GeoRender_SetMaterialTexture(s32, S1_Color_RGBA8_u32, void *, void *, s32);
void Geo_NodeShadowTexture(void *root) ;

void GeoRender_RecordAnchorPosition(s32 id) ;

extern void GeoRender_RecordAnchorPosition(s32);
void Geo_NodeAnchor(S1_unk_D_86002F34_alt23 *arg0) ;

extern void Geo_ProcessNodeChildren(void *); void Geo_NodeGroup(void *arg0) ;

extern u8 D_1000C80[];
extern u8 D_1000D08[];
// Project the model shadow onto y = 0 and fade it with height.
void Geo_NodeShadow(S1_unk_D_86002F34_alt12 *node) ;

extern void FrameCounter_Update(void);
void Geo_RenderRootNode(u8 *node) ;

void Geo_ProcessCallbacks(S1_GraphNode *root, s32 event) ;

void func_8003C964(s32 value) ;

void GeoRender_AdvanceFrameCounter(void) ;

s32 GeoRender_IsS1_unk_D_86002F34_alt1Current(void) ;

S1_Vec3f *GeoRender_FindAnchorPosition(S1_unk_D_86002F58_004_000 *object, s16 id, S1_Vec3f *out) ;
/* Preserve the two zero words at the end of the original assembly owner. */

typedef struct S1_arg1_func_81407874_014_000_010 S1_arg1_func_81407874_014_000_010;
struct S1_arg1_func_81407874_014_000_010 {
      u8 unk_00;
      u8 unk_01;
      u8 unk_02;
      u8 unk_03;
      u8 unk_04;
      u8 unk_05;
      u8 unk_06;
      u8 unk_07;
      u8 unk_08;
      u8 unk_09;
      u8 unk_0A;
      u8 unk_0B;
      u8 unk_0C;
      u8 unk_0D;
      u8 unk_0E;
      u8 unk_0F;
};
void GeoRender_SetCombineMode(Gfx* arg0, S1_arg1_func_81407874_014_000_010* arg1) ;

extern S1_arg1_func_81407874_014_000_010 D_80094AAC[];
void GeoRender_SetCombineModeFromTable(Gfx *arg0, u8 arg1, u8 arg2) ;

extern s32 D_801261A8;
void GeoRender_SyncMaterialState(void) ;

typedef struct SceneMaterialState {
    s32 unknown00;
    void *unknown04;
    void *unknown08;
    void *unknown0C;
    S1_Color_RGBA8_u32 primitiveColor;
    S1_Color_RGBA8_u32 fogColor;
    void *unknown18;
    void *unknown1C;
    void *unknown20;
    u8 unknown24;
    u8 combineMode;
    u8 primitiveLevel;
    u8 unknown27;
} SceneMaterialState;
extern SceneMaterialState *D_801263A8; // current entry of D_801261C8, selected by GeoRender_SelectMaterialSlot
extern s32 D_801261A0;
extern s32 D_801261A4;
extern s32 D_800949A4[][11];
void GeoRender_SetRenderMode(void) ;

s32 GeoRender_IsUntexturedMode(s32 arg0) ;

void GeoRender_ApplyMaterialState(void) ;

typedef struct {
    u8 mode;
    u8 level;
    u8 unknown02;
    u8 textureVariant;
    S1_Color_RGBA8_u32 primitiveColor;
    S1_Color_RGBA8_u32 fogColor;
    void *texture;
    void *material;
    Gfx *displayList;
} SceneMaterialParameters;
void GeoRender_SetFogColor(SceneMaterialParameters *node) ;

extern void GeoRender_SetRenderMode();

void GeoRender_RestoreRenderMode(s32 arg0) ;

typedef struct {
    u8 mode;
    u8 level;
    u8 unknown02;
    u8 unknown03;
    S1_Color_RGBA8_u32 color;
} ScenePrimitiveColor;
void GeoRender_SetPrimitiveColor(ScenePrimitiveColor *node) ;

extern void func_8003D188_batch_decl_marker(void);
void GeoRender_SetCombineTableEntry(u8 *arg0) ;

void GeoRender_DisableTexture(s32 arg0) ;

typedef struct {
    u8 format;
    u8 size;
    s16 width;
    s16 height;
    s16 numTexels;
    void *image;
} SceneBoundTexture;
typedef struct {
    u8 unknown00[8];
    Gfx *displayList;
} SceneBoundPalette;
extern s16 D_80094B9C[];
void GeoRender_BindTexture(SceneMaterialParameters *node) ;

extern u8 D_1000000[];
extern u8 D_10019D0[];
void GeoRender_EnableTextureGeneration(SceneMaterialParameters *node) ;

extern s32 D_801263AC;
extern SceneMaterialState D_801261C8[];
void GeoRender_SelectMaterialSlot(s16 slot) ;

extern SceneMaterialParameters D_801261B0;
void GeoRender_SetTextureMode(s16 arg0) ;

s16 GeoRender_NormalizeTextureFormat(s16 arg0) ;

extern s32 D_800949A0;
extern void GeoRender_SelectMaterialSlot(s16);
extern void GeoRender_SetFogColor(SceneMaterialParameters *);
extern void GeoRender_BindTexture(SceneMaterialParameters *);
void GeoRender_SubmitMaterial(s16 format, Mtx *matrix) ;

extern u32 Memmap_GetFragmentVaddr(Gfx **);
void GeoRender_SubmitDisplayList(s32 arg0, s32 arg1) ;

void GeoRender_SetMaterialParams(S1_Color_RGBA8_u32 color, u8 level, u32 flags) ;

void GeoRender_SetMaterialTexture(s32 arg0, S1_Color_RGBA8_u32 arg1, void *arg2, void *arg3, s32 arg4) ;

void GeoRender_InitMaterialState(s32 mode, s32 flags) ;

f32 ModelAnim_EvaluateTranslationChannel(S1_unk_D_800ABCC0* arg0, s32 arg1) ;

s16 ModelAnim_EvaluateRotationChannel(S1_unk_D_800ABCC0* arg0, s32 arg1) ;

f32 ModelAnim_EvaluateScaleChannel(S1_unk_D_800ABCC0* arg0, s32 arg1) ;

f32 ModelAnim_InterpolateKeyframe(S1_Vec3s* arg0, s16 arg1, s16 arg2) ;

f32 ModelAnim_InterpolateKeyframeTangent(S1_unk_func_80016B30_arg0* arg0, s16 arg1, s16 arg2) ;

f32 ModelAnim_EvaluateTranslationCurve(S1_unk_D_800ABCC0* arg0, s32 arg1) ;

s16 ModelAnim_EvaluateRotationCurve(S1_unk_D_800ABCC0* arg0, s32 arg1) ;

f32 ModelAnim_EvaluateScaleCurve(S1_unk_D_800ABCC0* arg0, s32 arg1) ;

s32 ModelAnim_AdvanceCurveFrame(S1_unk_D_86002F58_004_000_040_raw* arg0, u16 arg1) ;

extern s32 D_801263E0; void ModelAnim_ResetCurveContext(void) ;

void ModelAnim_BeginCurveContext(S1_unk_D_86002F58_004_000_040_raw *arg0, u16 arg1, s32 arg2) ;

extern s32 D_801263E0; void ModelAnim_EndCurveContext(void) ;

extern S1_unk_D_800ABCC0 D_801263B0[2];
void ModelAnim_EvaluateJointTransform(S1_Vec3f *arg0, S1_Vec3s *arg1, S1_Vec3f *arg2, s32 arg3) ;

void ModelAnim_ClearTransformChannel(S1_unk_D_86002F58_004_000 *arg0) ;

s32 ModelAnim_BindTransformCurve(S1_unk_D_86002F58_004_000* arg0, s16 arg1, void* arg2, s32 arg3) ;

s32 ModelAnim_SetSpeed(S1_unk_D_86002F58_004_000 *arg0, s32 arg1) ;

void ModelAnim_SetFrame(S1_unk_D_86002F58_004_000 *arg0, s16 value) ;

s32 ModelAnim_HasCrossedFrame(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) ;

s32 ModelAnim_IsAnimationDone(S1_unk_D_86002F58_004_000 *arg0) ;

s32 ModelAnim_IsFinished(S1_unk_D_86002F58_004_000 *arg0) ;

s32 ModelAnim_GetFrame(S1_unk_D_86002F58_004_000 *arg0) ;

typedef struct { u16 keyCount; u16 baseIndex; } EventIndex;
s32 ModelAnim_ResolveEventIndex(s32 arg0, EventIndex* arg1, s32 arg2) ;

s16 ModelAnim_AdvanceEventFrame(S1_unk_D_86002F58_004_000_054* arg0, u16 arg1) ;

extern s32 D_80126410; void ModelAnim_ResetEventContext(void) ;

extern u8 D_801263F0[];
typedef struct {
    u8 active;
    u8 unknown01;
    s16 frame;
    S1_unk_D_86002F58_004_000_054_004 *data;
    EventIndex *indices;
    u8 *values;
} SceneEventContext;
void ModelAnim_BeginEventContext(S1_unk_D_86002F58_004_000_054 *state, u16 renderFrame, s32 advance) ;

extern s32 D_80126410; void ModelAnim_EndEventContext(void) ;

void ModelAnim_GetEventAtFrame(s32 *arg0, s32 arg1, s32 arg2) ;

void ModelAnim_ClearEventTrack(S1_unk_D_86002F58_004_000 *arg0) ;

s16 ModelAnim_BindEventTrack(S1_unk_D_86002F58_004_000* arg0, s16 arg1, s32 arg2) ;

void ModelAnim_SetEventFrame(S1_unk_D_86002F58_004_000 *arg0, s16 value) ;

void func_8003EF60(S1_unk_D_86002F58_004_000 *arg0) ;

void ModelAnim_ResumeEventTrack(S1_unk_D_86002F58_004_000 *arg0) ;

s32 ModelAnim_IsEventFrame(S1_unk_D_86002F58_004_000 *arg0, s16 value) ;

s32 ModelAnim_IsEventTrackNearEnd(S1_unk_D_86002F58_004_000 *arg0) ;

s32 ModelAnim_IsEventTrackDone(S1_unk_D_86002F58_004_000 *arg0) ;

extern S1_GraphNode* GeoNode_CreateContainer(S1_MainPoolState*, S1_GraphNode*);

extern u8 D_80126438[];
void ModelRenderer_InitDisplayRoots(void) ;

extern void ModelRenderer_AttachDisplayObjectTo(s32, S1_unk_D_86002F58_004_000 *);
void ModelRenderer_AttachDisplayObject(s32 arg0) ;

extern S1_unk_D_86002F58_004_000 *GeoNode_CreateModelPart(S1_MainPoolState *, void *, s16, S1_Vec3f *, S1_Vec3s *, S1_Vec3f *);
void ModelRenderer_AttachDisplayObjectTo(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) ;

void ModelRenderer_AttachSecondaryDisplayObject(void *arg0) ;

extern void ModelRenderer_ResetModelState(void *);
extern void func_8006D430(s32);
void Model_InitDisplayObject(S1_unk_D_86002F58_004_000 *node, s16 animation, s16 model, void *data) ;

extern void func_8006D438();

void ModelRenderer_ClearDisplayObject(S1_unk_D_86002F58_004_000 *arg0) ;

typedef SceneAnimationBank *(*SceneAnimationBankGetter)(s32, s32);
typedef struct {
    S1_GraphNode node;
    u8 unknown18[0x14];
    SceneAnimationBankGetter getAnimationBank;
} SceneAnimationAsset;
s32 ModelAnim_SetAnimation(S1_unk_D_86002F58_004_000 *object, s32 animation) ;

extern s32 PokeIcon_GetAnimationBufferIndex(u8 *);
typedef struct {
    u16 first;
    u16 second;
} SceneAnimationTransfer;

s32 ModelAnim_SetResourceAnimation(SceneLoadContext *resource, S1_unk_D_86002F58_004_000 *object, s32 animation) ;

s32 ModelAnim_SetEventTrack(S1_unk_D_86002F58_004_000 *arg0, s32 arg1) ;

void Model_SetMaterialColor(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) ;

void Model_SetMaterialColor2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) ;

void SceneObject_SetMaterialAlpha(S1_unk_D_86002F58_004_000 *arg0, u8 value) ;

void Model_SetMaterialTextureMode(S1_unk_D_86002F58_004_000 *arg0, u8 value) ;

s32 ModelAnim_GetAnimationRecord(S1_unk_D_86002F58_004_000 *arg0, s32 arg1) ;

void *ModelAnim_GetAnimatedModelState(S1_unk_D_86002F58_004_000 *arg0) ;

extern void _bzero(void *arg0, s32 arg1);
void PokeIcon_InitBackgroundRequest(SceneBackgroundRequest *arg0, SceneLoadContext *arg1) ;

void func_8003F84C(SceneBackgroundRequest *arg0, u32 value1, u32 value2) ;

void func_8003F864(SceneBackgroundRequest *arg0) ;

void PokeIcon_RequestBackgroundForObject(SceneBackgroundRequest *request) ;

void PokeIcon_PollBackgroundForObject(SceneBackgroundRequest *arg0) ;

s32 func_8003F954(u16 value) ;

s32 SceneObject_GetModelVariant(s32 arg0, u16 arg1) ;

s32 SceneObject_SetModelVariant(S1_unk_D_86002F58_004_000 *object, s32 kind, u16 value) ;

extern s16 D_8012651A;
extern s32 D_80126458[];
extern s16 D_8012651E;
extern s16 D_80126518;
extern s32 D_80126520;
void geo_layout_cmd_branch_and_link(void)
;

void geo_layout_cmd_2A(void) ;

void geo_layout_cmd_end(void) ;

void geo_layout_cmd_jump(void) ;

void geo_layout_cmd_branch(void) ;

void geo_layout_cmd_27(void)
;

void geo_layout_cmd_return(void) ;

extern s32 D_80126498[];
void geo_layout_cmd_open_node(void) ;

void geo_layout_cmd_close_node(void) ;

extern void *D_80126454;
void register_graph_node(void *arg0) ;

extern S1_MainPoolState *D_80126450;
extern void register_graph_node(void *);
void geo_layout_cmd_attach_node(void) ;

void geo_layout_cmd_set_callback(void) ;

extern S1_GraphNode *func_80037E9C(S1_MainPoolState *, S1_GraphNode *);
void geo_layout_cmd_create_container(void) ;

void geo_layout_cmd_create_reference(void) ;

extern S1_unk_D_86002F34_00C *GeoNode_CreateCamera(S1_MainPoolState *, S1_unk_D_86002F34_00C *, s16, s16, s16, s16);
extern void Camera_ComputeEyeFromAngles(S1_Vec3f *, S1_Vec3f *, f32, s16, s16);
void geo_layout_cmd_create_camera(void) ;

void geo_layout_cmd_create_type3(void) ;

void geo_layout_cmd_create_type4(void) ;

void geo_layout_cmd_create_ortho(void) ;

void geo_layout_cmd_create_perspective(void) ;

void geo_layout_cmd_create_background(void) ;

extern s32 GeoNode_CreateClearDepth(s32, s32);
void geo_layout_cmd_create_clear_depth(void) ;

void geo_layout_cmd_noop(void) ;

void geo_layout_cmd_create_fog(void) ;

extern void *GeoNode_CreateLight(S1_MainPoolState *, void *, s16, s16, u8, u8, u8, u8);
void geo_layout_cmd_create_light(void) ;

void geo_layout_cmd_28(void) ;

s32 GeoNode_CreateUpdateLights(s32, s32);

void geo_layout_cmd_29(void) ;

extern s32 D_80126520; void geo_layout_cmd_skip(void) ;

typedef struct S1_unk_D_800ABE00_cmd10 S1_unk_D_800ABE00_cmd16;
void geo_layout_cmd_create_ambient_light(void) ;

void geo_layout_cmd_17(void) ;

void geo_layout_cmd_create_shadow(void) ;

void geo_layout_cmd_create_cull_distance(void) ;

void geo_layout_cmd_create_switch_case(void) ;

void geo_layout_cmd_create_translate_rotate(void) ;

void geo_layout_cmd_create_translate(void) ;

void geo_layout_cmd_create_animated_part(void) ;

void geo_layout_cmd_create_display_list_part(void) ;

void geo_layout_cmd_create_model_part(void) ;

void geo_layout_cmd_create_display_list_matrix(void) ;

void geo_layout_cmd_create_scale(void) ;

void geo_layout_cmd_create_display_list(void) ;

void geo_layout_cmd_create_shadow_texture(void) ;

void geo_layout_cmd_create_anchor(void) ;

void geo_layout_cmd_set_node_flag4(void) ;

void geo_layout_cmd_create_group(void) ;

extern void (*D_80094BB4[])(void);
void *process_geo_layout(S1_MemoryBlock *pool, void *script) ;

typedef struct {
    u8 mode;
    u8 type;
    s16 width;
    s16 height;
    s16 numTexels;
    void *texture;
} SceneTextureData;
typedef struct {
    s32 count;
    u16 *colors;
    u32 unknown08;
} ScenePaletteData;
typedef struct {
    S1_GraphNode node;
    SceneTextureData *textures;
    ScenePaletteData *palettes;
    Vtx *vertices;
    u8 textureCount;
    u8 paletteCount;
    s16 unknown26;
    void *callback;
} SceneTextureModel;
extern u16 Color_AdjustRGB5551(u16, S1_arg1_func_80010CA8);
extern u32 Color_AdjustRGBA8(u32, S1_arg1_func_80010CA8);
void Model_AdjustTextureColors(SceneTextureModel *model, S1_arg1_func_80010CA8 adjustment) ;

typedef struct { s32 unused0; s32 unused1; s32 offset; s32 size; } CandidateJpegHeader;
extern s32 Jpeg_DecodeImage(u32, s32, u8 *);
extern void MainPool_ResetStateToOffset(void *, s32);
void *Jpeg_AllocAndDecodeFragment(void *arg0, void *arg1, s32 arg2, CandidateJpegHeader *arg3) ;

extern void Yay0_DecompressAndRelocate(u8 *, u8 *);
u8 *Yay0_AllocAndDecompressFragment(void *arg0, u8 *arg1, s32 arg2, u8 *arg3) ;

extern void Util_Memcpy(u32 *, const u32 *, s32);
void *Asset_AllocAndCopyFragment(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4) ;

extern void Dma_WriteChunks(u8 *, u8 *, u8 *, s32);
s32 Fragment_LoadResourceFromRomRange(s32 pool, s32 destination, s32 start, s32 end, s32 buffer, s32 capacity) ;

#define RELOCATIONS_SIZE 1
typedef struct S1_Fragment S1_Fragment;
struct S1_Fragment {
      u32 inst[2];
      char magic[8];
      u32 headerSize;
      u32 relocOffset;
      u32 sizeInRom;
      u32 sizeInRam;
      char data[RELOCATIONS_SIZE];
};
void Fragment_RelocateAndCommitResource(S1_MainPoolState* arg0, u32 arg1, S1_Fragment* arg2) ;

extern s32 Fragment_LoadResourceFromRomRange(s32, s32, s32, s32, s32, s32);
s32 BinArchive_LoadEntryFromRom(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 arg4, s32 arg5) ;

s32 BinArchive_LoadFileToPool(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) ;

typedef struct SceneProcessedModel SceneProcessedModel;
typedef SceneProcessedModel *(*SceneModelEntry)(s32, s32);
struct SceneProcessedModel {
    u16 species;
    u8 format;
    u8 geometryCount;
    u8 transformCount;
    u8 eventCount;
    u8 unknown06[2];
    void **geometry;
    void *transformTracks;
    void *eventTracks;
    SceneModelEntry entry;
};
typedef struct {
    S1_GraphNode node;
    u8 unknown18[0x14];
    SceneModelEntry entry;
} SceneGeometryNode;
extern void *process_geo_layout(S1_MemoryBlock *, void *);
// K&R definition (no prototype): this file's caller of the narrowed `u8 format`
// formal must forward the cached s16 format word as a full lw; a prototyped
// form narrows it to lbu at the call. The callee reads lbu either way.
SceneProcessedModel *Fragment_ProcessGeoLayout();

void Fragment_ProcessGeoLayoutList(S1_MemoryBlock* arg0, S1_arg1_func_80019420* arg1) ;

/* mkdraft:PokeIcon_LoadModelArchive begin */
typedef struct { s16 kind; s16 id; s16 buffer; s8 variant; u8 unknown07; OSMesgQueue *reply; void *data; s32 source; u8 *destination; s32 size; S1_arg1_func_80010CA8 adjustment; } SceneWorkerMessageLoad;
extern u8 *MainPool_InitState(u8 *, s32);
extern void MainPool_FinalizeAllocation(S1_MemoryBlock *);
extern OSThread D_80126530;

void PokeIcon_LoadModelArchive(SceneWorkerMessageLoad *message) ;
/* mkdraft:PokeIcon_LoadModelArchive end */

typedef struct {
    s16 kind;
    s16 id;
    s16 buffer;
    s8 variant;
    u8 unknown07;
    OSMesgQueue *reply;
    void *data;
    s32 source;
    u8 *destination;
    s32 size;
    S1_arg1_func_80010CA8 adjustment;
} SceneWorkerMessage;
void PokeIcon_LoadResourceList(SceneWorkerMessageLoad *message) ;

s32 BinArchive_LoadFileToPool(s32, s32, s32, s32, s32, s32);
void PokeIcon_LoadImage(void *arg0) ;

// Dispatcher passes an OSMesg (void*) that this handler reads as a
// SceneWorkerMessageLoad (the typedef above PokeIcon_LoadModelArchive's splice).
extern void PokeIcon_LoadModelArchive(SceneWorkerMessageLoad *);
extern void PokeIcon_LoadAnimation(void *);
extern OSMesgQueue D_80126F00;
void PokeIcon_ThreadMain(void *arg0) ;

void PokeIcon_ThreadMain(void *);
extern void *D_80126EE0;
void PokeIcon_StartThread(void) ;

void PokeIcon_InitLoadContext(SceneLoadContext *context, s32 flags, s32 modelBufferSize) ;

extern s32 main_pool_alloc(s32, s32);
SceneLoadContext *PokeIcon_AllocLoadContext(u32 flags) ;

SceneLoadContext *PokeIcon_AllocSpecialModelContext(u16 modelId) ;

extern s32 BinArchive_Open(s32, s32, s32, s32);
typedef void (*SceneFragmentEntry)(void);
extern SceneFragmentEntry Fragment_Load(s32, u8 *, u8 *);
extern u8 D_81000000[];
extern u8 fragment26_ROM_START[];
extern u8 fragment27_ROM_START[];
void PokeIcon_InitResourceArchives(void) ;

extern s32 D_80126F28;
extern s32 D_80126F2C;
void PokeIcon_OpenImageArchive(void) ;

extern s16 D_8009F428[];
s32 PokeIcon_IsEffectSpeciesListEntry(s16 *arg0) ;

typedef Func80041FA0State Func80041FA0Packed;
s32 PokeIcon_RequestFrameLoadWithVariant(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3) ;
void func_80041FA0(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2) ;

extern void *Util_Malloc(s32);
s32 PokeIcon_RequestBackgroundLoad(SceneLoadContext *arg0, s32 arg1, s32 arg2) ;

s32 PokeIcon_RequestAnimationLoad(SceneLoadContext *arg0, s32 arg1, u16 arg2, u16 arg3) ;

s32 PokeIcon_RequestImageLoad(SceneLoadContext *arg0, s32 arg1) ;

u32 Model_FindLowestTextureAddress(SceneTextureModel *model) ;

typedef struct {
    s16 kind;
    s16 id;
    s16 buffer;
    s8 variant;
    u8 unknown07;
    OSMesgQueue *reply;
    void *data;
    s32 source;
    void *destination;
    s32 size;
    S1_arg1_func_80010CA8 adjustment;
} SceneLoadResult;
extern void Util_Free(void *);
s32 PokeIcon_ApplyResourceLoadResult(SceneLoadContext *context, SceneLoadResult *message) ;

extern s32 PokeIcon_ApplyResourceLoadResult(SceneLoadContext *, SceneLoadResult *);

s32 PokeIcon_PollFrameLoad(SceneLoadContext *arg0) ;

s32 PokeIcon_PollBackgroundLoad(SceneLoadContext *arg0) ;

s32 PokeIcon_PollAnimationLoad(SceneLoadContext *arg0) ;

s32 PokeIcon_PollImageLoad(SceneLoadContext *arg0) ;

void PokeIcon_WaitFrameLoad(SceneLoadContext *arg0) ;

void PokeIcon_WaitBackgroundLoad(SceneLoadContext *arg0) ;

void PokeIcon_WaitAnimationLoad(SceneLoadContext *arg0) ;

void PokeIcon_WaitImageLoad(SceneLoadContext *arg0) ;

s32 func_80042A64(s32 arg0) ;

extern void *BinArchive_GetFile(s32 arg0, s32 arg1);
extern S1_MemoryBlock *MainPool_AllocState(s32 arg0, s32 arg1);
extern s32 main_pool_get_available(void);
extern void MainPool_FinalizeAllocation(S1_MemoryBlock *arg0);
extern s32 D_80126F24;
S1_arg1_func_80019420 *BattleAnim_LoadResourceTable(s32 arg0) ;

s32 PokeIcon_GetAnimationBufferIndex(u8 *arg0) ;

typedef struct unk_func_8003A3EC {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ S1_GraphNode *unk_18;
} unk_func_8003A3EC;

typedef struct unk_func_8003ABA0 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s32 unk_18;
} unk_func_8003ABA0;

typedef struct unk_func_8003BC48 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 unk_1C;
} unk_func_8003BC48;

typedef struct unk_func_8003BEF0 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ MtxF unk_1C;
} unk_func_8003BEF0;

typedef struct unk_func_8003BF9C {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ S1_Vec3f unk_1C;
    /* 0x28 */ f32 unk_28;
} unk_func_8003BF9C;

typedef struct unk_func_8003C38C {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s16 unk_18;
} unk_func_8003C38C;

#endif // CORE_229E0_H
