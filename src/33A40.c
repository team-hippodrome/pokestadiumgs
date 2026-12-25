#include "33A40.h"
// include/229E0.h declares these four audio register wrappers with s32 formals
// (a spelling that exists so the `s32 *p = &arg0;` masks in src/340C0.c compile).
// The retail wrappers take u8: GbAudio_WriteChannelRegisters's switch passes a u8 local and the
// targets mask with `andi a0,a1,0xFF` only under a u8 formal. Renaming the four
// identifiers during the include keeps the header's s32 declarations out of
// this TU; nothing else in this file calls them.
#define GbAudio_UpdateChannel2 func_8003364C_s32decl
#define func_800337D8 func_800337D8_s32decl
#define func_80033864 func_80033864_s32decl
#define GbAudio_UpdateChannel4 func_8003386C_s32decl
#include "229E0.h"
#undef GbAudio_UpdateChannel2
#undef func_800337D8
#undef func_80033864
#undef GbAudio_UpdateChannel4


/* Clears every field of Game Boy music channel record `arg0`. */
void GbAudio_ClearChannel(u8 arg0) {
    GbAudioStreamRecord *p = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    p->unk_00 = 0; p->unk_02 = 0; p->flags_03 = 0; p->flags_04 = 0; p->unk_05 = 0;
    p->unk_08 = NULL; p->unk_0C = NULL; p->unk_10 = 0;
    p->flags_14 = 0; p->unk_15 = 0; p->unk_16 = 0; p->unk_17 = 0; p->unk_18 = 0;
    p->unk_1A = 0; p->unk_1B = 0; p->unk_1C = 0; p->unk_1D = 0; p->unk_1E = 0; p->unk_1F = 0; p->unk_20 = 0; p->unk_22 = 0;
    p->unk_24 = 0; p->unk_25 = 0; p->unk_26 = 0; p->unk_27 = 0;
    p->unk_28[0] = 0; p->unk_28[1] = 0; p->unk_28[2] = 0; p->unk_28[3] = 0;
    p->unk_28[4] = 0; p->unk_28[5] = 0; p->unk_28[6] = 0; p->unk_28[7] = 0;
    p->unk_30 = 0; p->unk_32[0] = 0; p->unk_32[1] = 0; p->unk_32[2] = 0; p->unk_32[3] = 0;
    p->unk_36 = 0; p->unk_37[0] = 0; p->unk_37[1] = 0; p->unk_37[2] = 0;
}

void GbAudio_ResetState(void) {
    OSIntMask saved_mask;
    u32 index;

    saved_mask = osSetIntMask(OS_IM_NONE);
    func_800331C8();
    osSetIntMask(saved_mask);
    for (index = 0; index < 4; index++) {
        GbAudio_QueueRegisterWrite(index * 5 + 0xFF10, 0, 0);
        GbAudio_QueueRegisterWrite(index * 5 + 0xFF11, 0, 0);
        GbAudio_QueueRegisterWrite(index * 5 + 0xFF12, 8, 0);
        GbAudio_QueueRegisterWrite(index * 5 + 0xFF13, 0, 0);
        GbAudio_QueueRegisterWrite(index * 5 + 0xFF14, 0x80, 0);
    }
    GbAudio_QueueRegisterWrite(0xFF24, 0, 0);
    GbAudio_QueueRegisterWrite(0xFF25, 0, 0);
    GbAudio_QueueRegisterWrite(0xFF26, 0x80, 0);
    for (index = 0; index != 8; index++) {
        GbAudio_ClearChannel(index);
    }
    D_800D2B40 = 0;
    D_800D2B42 = 0;
    D_800D2B43 = 0;
    D_800D2B44 = 0;
    D_800D2B46 = 0;
    D_800D2B47 = 0;
    D_800D2B48 = 0;
    D_800D2B4A = 0;
    D_800D2B4B = 0;
    D_800D2B4C = 0;
    D_800D2B4E = 0;
    D_800D2B50 = 0;
    D_800D2B54 = 0;
    D_800D2B55 = 0;
    D_800D2B56 = 0;
    D_800D2B57 = 0;
    D_800D2B58 = 0;
    D_800D2B59 = 0;
    D_800D2B5A = 0;
    D_800D2B5C = 0;
    D_800D2B5E = 0;
    D_800D2B5F = 0;
    D_800D2B60 = 0;
    D_800D2B62 = 0;
    D_800D2B64 = 0;
    D_800D2B66 = 0;
    D_800D2B68 = 0;
    D_800D2B69 = 0;
    D_800D2B6A = 0;
    D_800D2B6B = 0;
    D_800D2B6C = 0;
    D_800D2B6D = 0;
    D_800D2B6E = 0;
    D_800D2B6F = 0;
    D_800D2B70[0] = 0;
    D_800D2B70[1] = 0;
    D_800D2B70[2] = 0;
    D_800D2B73 = 0;
    D_800D2B49 = 0x77;
    saved_mask = osSetIntMask(OS_IM_NONE);
    func_800331B8();
    osSetIntMask(saved_mask);
}

/* Runs GbAudio_ResetState (pokecrystal's _InitSound) but keeps the u16 D_800D2B5C, the music id to fade in to
 * (pokecrystal wMusicFadeID). Port of pokecrystal's MusicFadeRestart (audio/engine.asm). The variable layout follows
 * pokecrystal's audio wram: GbAudio_ResetState sets D_800D2B49 (wVolume) to 0x77 like _InitSound. No static caller. */
void GbAudio_MusicFadeRestart(void) {
    u16 sp1E;

    sp1E = D_800D2B5C;
    GbAudio_ResetState();
    D_800D2B5C = sp1E;
}

 void func_800331B8(void) { D_800D2B41 = 1; }

 void func_800331C8(void) { D_800D2B41 = 0; }

/* mkdraft:GbAudio_UpdateChannels begin */

// D_800D2B78 holds eight 0x3C-byte GbAudioStreamRecord entries; the record
// checks below address them through this base.
#define REC(i) (((GbAudioStreamRecord *)&D_800D2B78)[i])


/* Per-tick update of the eight Game Boy music channels (four music, four sound
 * effect): advances each active channel's stream, applies its effects, writes
 * its sound registers when no sound effect overrides it, then writes NR50 and
 * NR51 (0xFF24, 0xFF25). */
void GbAudio_UpdateChannels(void) {
    u32 i;
    u8 channel;

    if (D_800D2B41 != 0) {
        D_800D2B4A = 0;
        for (i = 0; i != 8; i++) {
            if (REC(i).flags_03 & 1) {
                channel = i;
                if (REC(i).unk_1D < 2) {
                    REC(i).unk_26 = REC(i).unk_27;
                    REC(i).flags_04 &= ~2;
                    GbAudio_ProcessChannelStream(channel);
                } else {
                    REC(i).unk_1D--;
                }
                func_80033BF4(channel);
                D_800D2B42 = REC(i).unk_16;
                D_800D2B43 = REC(i).unk_17;
                D_800D2B44 = REC(i).unk_18;
                GbAudio_UpdateChannelEffects(channel);
                func_80033C48(channel & 0xFF);
                if (D_800D2B6A != 0 && i < 4 &&
                        ((REC(4).flags_03 & 1) || (REC(5).flags_03 & 1) ||
                         (REC(6).flags_03 & 1) || (REC(7).flags_03 & 1))) {
                    REC(i).flags_14 |= 0x20;
                }
                if (i >= 4 || !(REC(4).flags_03 & 1)) {
                    GbAudio_WriteChannelRegisters(channel);
                    D_800D2B4A |= REC(i).unk_24;
                }
                REC(i).flags_14 = 0;
            }
        }
        GbAudio_QueueRegisterWrite(0xFF24, D_800D2B49, 0);
        GbAudio_QueueRegisterWrite(0xFF25, D_800D2B4A, 0);
    }
}
/* mkdraft:GbAudio_UpdateChannels end */

/* mkdraft:GbAudio_WriteChannelRegisters begin */
extern void GbAudio_UpdateChannelIfEnabled(u8 arg0);
extern void GbAudio_UpdateSquare1Registers(u8 arg0);
extern void GbAudio_UpdateSquare2Registers(u8 arg0);
extern void GbAudio_UpdateNoiseRegisters(u8 arg0);
extern void GbAudio_UpdateChannel2(u8 arg0);
extern void func_800337D8(u8 arg0);
extern void func_80033864(u8 arg0);
extern void GbAudio_UpdateChannel4(u8 arg0);
// No FAKE construct in this body. The u8 formals above are the real types: every
// callee masks its own argument (andi a0,a0,0xff in its jal delay slot), and a
// u8-parameter definition of the wrappers reproduces retail 9/9 (t36.py), while
// the s32 spelling declared in include/229E0.h needs an "s32 *p = &arg0;" hack
// to get there. The header types are the artifact, not this code.
// TU consequence: include/229E0.h declares GbAudio_UpdateChannel2/337D8/33864/3386C with
// s32, so these u8 externs conflict with it (hard cfe error) unless the TU hides
// those four names with a #define/#undef pair around the #include -- which is
// what the top of this file does. No other function in this file calls them.


/* Writes the sound registers of channel `arg0` through the handler for its
 * hardware channel (`arg0` & 7). */
void GbAudio_WriteChannelRegisters(u8 arg0) {
    u8 v;
    v = arg0 & 7;
    switch (v) {
    case 0: GbAudio_UpdateChannelIfEnabled(v); break;
    case 1: GbAudio_UpdateChannel2(v); break;
    case 2: func_800337D8(v); break;
    case 3: GbAudio_UpdateChannel4(v); break;
    case 4: GbAudio_UpdateSquare1Registers(v); break;
    case 5: GbAudio_UpdateSquare2Registers(v); break;
    case 6: func_80033864(v); break;
    case 7: GbAudio_UpdateNoiseRegisters(v); break;
    }
}
/* mkdraft:GbAudio_WriteChannelRegisters end */

void GbAudio_UpdateChannelIfEnabled(u8 channel) {
    if (!(D_800D2B58 & 0x80)) {
        GbAudio_UpdateSquare1Registers(channel);
    }
}

