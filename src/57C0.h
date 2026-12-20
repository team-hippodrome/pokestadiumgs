#ifndef _57C0_H_
#define _57C0_H_

#include "global.h"



/* Function prototypes */
void Sched_ResetTaskState(u8 *arg0);
s32 Sched_WaitForTaskMessage(u8 *arg0);
s32 Sched_StartTask(S1_UnkStruct80001380 *arg0);
s32 Sched_HandleRspCompletion(u8 *arg0);
void Sched_HandleRdpCompletion(u8 *arg0);
void Sched_PromotePendingTasks(void);
void func_80004FF4(void);
void Sched_NotifyClients(u32 arg0);
void * Sched_TryStartTask(void *arg0);
void Sched_StartPendingTask(void);
s32 Sched_TryYieldActiveTask(void);
void Sched_HandlePreNMI(void);
void Sched_HandleRetrace(void);
void Sched_HandleRspEvent(void);
void Sched_HandleRdpEvent(void);
void Sched_ThreadEntry(void *arg0);
void Thread3_CreateThread(void);


OSMesg Sched_WaitClientQueue(u8 *arg0);
void Sched_SubmitTask(void *arg0, s32 arg1);

#endif // _57C0_H_
