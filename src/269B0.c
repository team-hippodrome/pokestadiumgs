#include "229E0.h"
#include "269B0.h"


/* mkdraft:Audio_BuildGbStreamInstrument begin */
#include "global.h"
extern u8 D_800D1910;

// Bitfield view of the packed state word at D_800D1930. Big-endian bit order
// puts top at bit 31, mode at bits 28..30, clr at 26..27, en0 at 25, en1 at 24
// and low at bits 0..23.


/* Fills the instrument D_800D1910 that func_80025E7C installs as instrument 0 of sound font 7 (command 0xE2000700):
 * sample D_800D1930 (codec 4, 0x200 bytes, loop D_800D1940 to 0x10000) at tuning 0.5 with envelope D_800D1980 (32000
 * after 1 tick, then hold). Sound font 7 is used only by sequence 3, which Audio_InitializeBufferMemory starts on sequence
 * player 3 to play the output of the Game Boy-style cry synthesizer (//@src/340C0.c, GbAudio_RenderBuffer, 32000 Hz),
 * which the Pokedex, quiz and Academy use for Pokemon cries (Audio_PlayGbCry). Seen in the Pokemon Lab (hits.tsv). */
void Audio_BuildGbStreamInstrument(void)
{
    /* The four bitfield stores fold into one read-modify-write chain over
       byte 0: mode=4 clears bits 28..30 and sets bit 30, clr=0 clears bits
       26..27, en0=1 sets bit 25, en1=1 sets bit 24.  low=0x200 is lowered
       to a whole-word store that keeps bits 24..31 and forces bit 9. */
    ((unk_D_800D1980 *)D_800D1980)->unk_00 = 1;
    ((unk_D_800D1980 *)D_800D1980)->unk_02 = 32000;
    ((unk_D_800D1980 *)D_800D1980)->unk_06 = 0;
    ((unk_D_800D1980 *)D_800D1980)->unk_04 = -1;
    ((unk_D_800D1910 *)&D_800D1910)->unk_00 = 1;
    ((unk_D_800D1910 *)&D_800D1910)->unk_01 = 0;
    ((unk_D_800D1910 *)&D_800D1910)->unk_02 = 127;
    ((unk_D_800D1910 *)&D_800D1910)->unk_03 = 240;
    ((unk_D_800D1910 *)&D_800D1910)->unk_04 = (&D_800D1980);
    ((unk_D_800D1910 *)&D_800D1910)->unk_10 = (&D_800D1930);
    ((unk_D_800D1940 *)D_800D1940)->unk_04 = 0x10000;
    ((unk_D_800D1930 *)D_800D1930)->mode = 4;
    ((unk_D_800D1930 *)D_800D1930)->clr = 0;
    ((unk_D_800D1930 *)D_800D1930)->en0 = 1;
    ((unk_D_800D1910 *)&D_800D1910)->unk_14 = 0.5f;
    ((unk_D_800D1930 *)D_800D1930)->en1 = 1;
    ((unk_D_800D1940 *)D_800D1940)->unk_00 = 0;
    ((unk_D_800D1940 *)D_800D1940)->unk_08 = 1;
    ((unk_D_800D1930 *)D_800D1930)->low = 0x200;
    ((unk_D_800D1930 *)D_800D1930)->unk_04 = 0;
    ((unk_D_800D1930 *)D_800D1930)->unk_08 = (&D_800D1940);
    ((unk_D_800D1930 *)D_800D1930)->unk_0C = 0;
}
/* mkdraft:Audio_BuildGbStreamInstrument end */

void func_80025E7C(void) {
    Audio_BuildGbStreamInstrument();
    AudioThread_QueueCmdS32(0xE2000700U, &D_800D1910);
}

s32 Audio_RenderNextBuffer(s32 arg0, s32 samples, s32 initialize, s32 arg3) {
    s32 result;
    s16 *buffer;
    if ((s8)D_80090B8C == 0) { return 0; }
    buffer = D_800D1990[D_80090AC0];
    if (initialize == 1) {
        GbAudio_InitSynth(32000, D_800D198C);
    }
    result = GbAudio_RenderBuffer(buffer, samples);
    D_80090AC0++;
    D_80090AC0 %= 3;
    if ((s8)D_80090B8C == 0) { return 0; }
    if (result == -1) { return result; }
    return (s32)buffer;
}

void Audio_InitializeBufferMemory(void *buffer) {
    u32 aligned = ((u32)buffer + 0xF) & ~0xF;
    u32 mask;
    D_800D198C = (void *)aligned;
    D_800D1990[0] = (s16 *)((u8 *)D_800D198C + 0x2380);
    D_800D1990[1] = (s16 *)((u8 *)D_800D1990[0] + 0x2000);
    D_800D1990[2] = (s16 *)((u8 *)D_800D1990[1] + 0x2000);
    GbAudio_InitSynth(32000, D_800D198C);
    AudioThread_QueueCmdS32(0x82030300, 0);
    AudioThread_ScheduleProcessCmds();
    func_80025E7C();
    AudioThread_QueueCmdS8(0x06030000, 0);
    func_80034DD0();
    mask = osSetIntMask(1);
    D_80090B8C = 1;
    osSetIntMask(mask);
}

 void func_8002602C(void) { s32 mask; AudioThread_QueueCmdS32(0x83030000, 0); mask = osSetIntMask(1); D_80090B8C = 0; osSetIntMask(mask); }

/* If arg0 is nonzero and below 0xFC, plays the cry of species arg0 with the Game Boy-style cry synthesizer in //@src/340C0.c
 * (GbAudio_PlayPokemonCry with arg0 - 1 as both arguments). Otherwise does nothing. Audio_PlayCry plays the sampled battle cries instead.
 * Called by Pokedex and minigame fragments: func_88300B48 (//@src/fragments/pokedex/fragment32_1B1330.c),
 * func_88305CA8 (//@src/fragments/pokedex/fragment32_1B6E40.c), func_8840104C
 * (//@src/fragments/pokedex_model_viewer/fragment33_code.c), func_88900F54
 * (//@src/fragments/lab_widget_tree/fragment38_1D5610.c), func_8AB016E4
 * (//@src/fragments/pokemon_quiz/fragment45_2251A0.c) and func_8AF03878
 * (//@src/fragments/earls_pokemon_academy/fragment44_1F1850.c).
 * pj64 (Dec 20 hunt on a382167): hit when a Pokedex entry played its cry, called from func_88305CA8+0x194. */
void Audio_PlayGbCry(u32 arg0) {
    s32 temp_a1;

    if (arg0 != 0) {
        temp_a1 = arg0 - 1;
        if (arg0 < 0xFCU) {
            GbAudio_PlayPokemonCry(temp_a1 & 0xFFFF, temp_a1);
        }
    }
}

 void func_80026098(void) { GbAudio_GetActiveChannelMask(); }

