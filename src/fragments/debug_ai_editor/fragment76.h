#ifndef _FRAGMENT76_H_
#define _FRAGMENT76_H_

#include "global.h"


typedef struct F76MenuEntry {
    u8 kind, bank, column, row;
    s32 minimum, maximum;
    char label[32];
    void* value;
} F76MenuEntry;


/* Function prototypes */
void func_8F700020(void);
void func_8F700028(void* opaque);
void func_8F700538(volatile u8 arg0);
void func_8F7005D8(void* opaque, s32* result);
void func_8F700624(void* opaque, s32* value, u8 action);
void func_8F7006F0(void* opaque, s32 value);
s32 func_8F700858(void *arg0);
void func_8F700A54(void);
void func_8F700B78(void);
void func_8F700CA4(void);
void func_8F700DC8(void);
void func_8F700EF4(void);
void func_8F700F48(void);
void func_8F700F90(void);
void func_8F700FD8(void);
void func_8F70104C(void);
void func_8F7011C8(void);
void func_8F701224(void);
s32 fragment76_main(s32 arg0, s32 arg1);


void func_8F700420(void);
void func_8F70058C(u8 arg0);
void func_8F7007B8(u8 arg0);
void func_8F70107C(void);

#endif // _FRAGMENT76_H_
