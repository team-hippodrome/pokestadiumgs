#ifndef _3EA20_H_
#define _3EA20_H_

#include "global.h"


s32 ModelAnim_SetSpeed(u8 *arg0, s32 arg1);
void ModelAnim_SetFrame(u8 *arg0, s16 value);
s32 ModelAnim_IsFinished(Func3EC34 *arg0);
void ModelAnim_SetEventFrame(u8 *arg0, s16 value);
void func_8003EF60(u8 *arg0);
void func_8003EF70(u8 *arg0);
s32 ModelAnim_IsEventTrackDone(u8 *arg0);

#endif // _3EA20_H_
