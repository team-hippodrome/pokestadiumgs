#ifndef _3EA20_H_
#define _3EA20_H_

#include "global.h"
#include "geo.h"


s32 ModelAnim_SetSpeed(S1_unk_D_86002F58_004_000 *arg0, s32 arg1);
void ModelAnim_SetFrame(S1_unk_D_86002F58_004_000 *arg0, s16 value);
s32 ModelAnim_IsFinished(S1_unk_D_86002F58_004_000 *arg0);
void ModelAnim_SetEventFrame(S1_unk_D_86002F58_004_000 *arg0, s16 value);
void func_8003EF60(S1_unk_D_86002F58_004_000 *arg0);
void ModelAnim_ResumeEventTrack(S1_unk_D_86002F58_004_000 *arg0);
s32 ModelAnim_IsEventTrackDone(S1_unk_D_86002F58_004_000 *arg0);

#endif // _3EA20_H_
