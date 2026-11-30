#ifndef _57C0_H_
#define _57C0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct S1_UnkStruct80001380 {
    OSMesg mesg;
    OSMesgQueue queue;
    u16 state;
    u16 notifyFlag;
    OSTask task;
} S1_UnkStruct80001380;

#endif


/* Function prototypes */
#ifdef VERSION_US
void Sched_ResetTaskState(u8 *arg0);
s32 func_80004BEC(u8 *arg0);
s32 func_80004C14(S1_UnkStruct80001380 *arg0);
s32 Sched_HandleRspCompletion(u8 *arg0);
void Sched_HandleRdpCompletion(u8 *arg0);
void Sched_PromotePendingTasks(void);
#endif
void func_80004FF4(void);
#ifdef VERSION_US
void Sched_NotifyClients(u32 arg0);
void * Sched_TryStartTask(void *arg0);
void Sched_StartPendingTask(void);
s32 Sched_TryYieldActiveTask(void);
void Sched_HandlePreNMI(void);
void func_800051B0(void);
void Sched_HandleRspEvent(void);
void Sched_HandleRdpEvent(void);
void func_800053D4(void *arg0);
void Thread3_CreateThread(void);
#endif

#endif // _57C0_H_
