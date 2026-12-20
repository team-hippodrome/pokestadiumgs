#include "229E0.h"
#include "26850.h"


/* Sends sound output mode `arg0` (0..4, from the saved options at boot) with
 * audio command 0xF0; mode 4 also sets D_80090B90. */
void Audio_SetSoundMode(u32 arg0) {
    if (arg0 < 5U) {
        if (arg0 == 4) {
            D_80090B90 = 1;
        } else {
            D_80090B90 = 0;
        }
        AudioThread_QueueCmdS32(0xF0000000U, arg0);
    }
}

/* Forwards to AudioThread_PreNMIInternal before a reset. */
s32 Audio_PreNMI(void) {
    return AudioThread_PreNMIInternal();
}

/* Disables the audio command queue, then fades out all five sequence players
 * over `arg0` * 3 frames (command 0x83). */
void Audio_FadeOutAll(s32 arg0) {
    s32 temp_s0;

    func_8002B1A0();
    Audio_DisableCommandQueue();
    func_80028140();
    temp_s0 = arg0 * 3;
    AudioThread_QueueCmdS32(0x83000000U, temp_s0);
    AudioThread_QueueCmdS32(0x83010000U, temp_s0);
    AudioThread_QueueCmdS32(0x83020000U, temp_s0);
    AudioThread_QueueCmdS32(0x83030000U, temp_s0);
    AudioThread_QueueCmdS32(0x83040000U, temp_s0);
    D_80090B9C = 0;
}

/* Returns the number of notes playing. Callers wait for 0 before switching
 * modes. */
s32 Audio_GetPlayingNoteCount(void) {
    return AudioThread_GetEnabledNotesCount();
}

/* Mutes every sequence player when arg0 is nonzero (command 0xF1FF0000), otherwise unmutes them all (0xF2FF0000 with
 * data 0, which leaves individual notes alone). Operation fully determined by the body and AudioThread_ProcessGlobalCmd.
 * No static caller. */
void Audio_SetAllSeqPlayersMuted(u8 arg0) {
    if (arg0 != 0) {
        AudioThread_QueueCmdS32(0xF1FF0000U, 0);
    } else {
        AudioThread_QueueCmdS32(0xF2FF0000U, 0);
    }
}

