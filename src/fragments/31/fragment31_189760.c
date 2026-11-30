#include "global.h"


#ifdef VERSION_US
extern u8 *D_88234564;
extern void Util_Free(void *);
extern void main_pool_pop_state(s32);
extern void func_8821CE40(s32);
extern s32 D_88234560;
extern s32 func_8821BA34(u16, void *);
typedef struct Color88217F70 {
    u8 red;
    u8 green;
    u8 blue;
} Color88217F70;
extern void *func_8004C874(s32, s32);
extern s32 D_8800687C;
extern u8 * D_88234730;
extern s32 D_882346F0;
extern void func_80049064(s32, s32, s32, s32);
extern void func_80047634(s32);
void func_882164E0(void) {
    Util_Free(D_88234564);
    main_pool_pop_state(0x4C495354);
    func_8821CE40(0);
    D_88234560 = 5;
}

extern void func_88200134(s32, s32);
void func_88216520(void) {
    func_88200134(0, 2);
}


/* mkdraft:func_88216544 begin */
extern u8 *D_88234740;
extern u8 D_88006880[];
extern u16 D_88234744;
extern s32 D_889041B4;
extern s32 D_882345CC;
extern s32 D_882345D0;
extern s32 D_880068B4;
extern s32 D_880068B8;
extern u8 D_889041B8;
extern s8 D_88234746;
extern u8 D_8823474C;
extern u8 D_8823474D;
extern u8 D_8823474E;
extern u8 D_8823474F;
extern s16 D_88234748;
extern s16 D_8823474A;
extern u16 D_8800EF42;
extern u16 D_8800EF44;
extern void D_88000E4C(void);
extern void *D_80087200;
extern s32 main_pool_push_state(s32);
extern s32 mem_pool_try_init(s32, s32);
struct MemPool3A00;
extern void *mem_pool_alloc(struct MemPool3A00 *, s32);
extern s32 func_8004C4B0(s32);
extern s32 func_8004C8C0(u16);
extern s32 func_8004C990(s32, s32);
extern s32 func_80049290(s32, s32, const char *);
extern s32 func_80001FF0(void);
extern void func_882011E0(void *);
extern void StorageList_Initialize(struct MemPool3A00 *);
extern void func_88A00D0C(void *);
extern void func_88203744(void *);
extern void func_8821DAC0(void *, void *, void *);
extern void Input_SetRepeatController(void *);
extern void func_88200020(u8);
extern void func_882000AC(u8, s16, s16, u16, u16, s32, s32, u8);
extern s32 func_88227224();
extern void func_882164E0(void);
extern void func_88001C6C(void *, u16, u8, s16, u8, s16, s16, s16, s16, s16, s32);
extern void func_88000288(void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_88005B60(s32, void (*)(void), void (*)(void), void (*)(void));



void func_88216544(void) {
    s32 i;
    struct MemPool3A00 *pool;

    main_pool_push_state(0x4C495354);
    pool = (struct MemPool3A00 *)(u32)mem_pool_try_init(0x20000, 0);
    D_88234740 = mem_pool_alloc(pool, 0x130);
    func_8004C8C0(0xC0);
    func_8004C8C0(0xF3);
    *(s32 *)((u8 *)D_88234740 + 0x9C) = func_8004C990(0xBF, 1);
    *(s32 *)((u8 *)D_88234740 + 0xA0) = func_8004C990(0xC0, 0);
    *(s32 *)((u8 *)D_88234740 + 0xA4) = func_8004C990(0xBF, 0);
    *(s32 *)((u8 *)D_88234740 + 0xA8) = func_8004C990(0xF3, 0);
    func_8004C8C0(0x1C);
    D_882345CC = func_8004C990(0x1C, 1);
    D_882345D0 = func_8004C990(0x1C, 0);
    func_8004C4B0(0x25);
    *(s32 *)((u8 *)D_88234740 + 0x24) = (s32)func_8004C874(0xD, 0x18);
    *(s32 *)((u8 *)D_88234740 + 0x28) = (s32)func_8004C874(0xD, 0x19);
    *(s32 *)((u8 *)D_88234740 + 0x2C) = (s32)func_8004C874(0x25, 4);
    *(s32 *)((u8 *)D_88234740 + 0x30) = (s32)func_8004C874(0xD, 0x12);
    *(s32 *)((u8 *)D_88234740 + 0x34) = (s32)func_8004C874(0xD, 0x13);
    *(s32 *)((u8 *)D_88234740 + 0x40) = (s32)func_8004C874(0xD, 0x1A);
    *(s32 *)((u8 *)D_88234740 + 0x44) = (s32)func_8004C874(0xD, 2);
    *(s32 *)((u8 *)D_88234740 + 0x48) = (s32)func_8004C874(0xD, 3);
    *(s32 *)((u8 *)D_88234740 + 0x4C) = (s32)func_8004C874(0xD, 4);
    *(s32 *)((u8 *)D_88234740 + 0x50) = (s32)func_8004C874(0xD, 6);
    *(s32 *)((u8 *)D_88234740 + 0x54) = (s32)func_8004C874(0xD, 7);
    *(s32 *)((u8 *)D_88234740 + 0x58) = (s32)func_8004C874(0xD, 5);
    for (i = 0; i != 4; i++) {
        *(s32 *)((u8 *)D_88234740 + i * 4 + 0x5C) = (s32)func_8004C874(0x25, i + 5);
    }
    *(s32 *)((u8 *)D_88234740 + 0x78) = (s32)func_8004C874(0xD, 9);
    *(s32 *)((u8 *)D_88234740 + 0x7C) = (s32)func_8004C874(0xD, 0xA);
    *(s32 *)((u8 *)D_88234740 + 0x80) = (s32)func_8004C874(0xD, 0x1B);
    *(s32 *)((u8 *)D_88234740 + 0x84) = (s32)func_8004C874(0xD, 8);
    *(s32 *)((u8 *)D_88234740 + 0x88) = (s32)func_8004C874(0x25, 0x28);
    func_8004C4B0(9);
    func_8004C4B0(0xB);
    func_8004C4B0(0x45);
    func_882011E0(pool);
    StorageList_Initialize(pool);
    func_88A00D0C(pool);
    func_88203744(pool);
    func_8821DAC0(pool, D_88234740 + 0xC4, D_88234740 + 0xF8);
    Input_SetRepeatController(D_80087200);
    func_88200020(1);
    func_882000AC(0, 0x28, 0x48, 0x233, 0x17F, (s32)func_88227224, (s32)func_882164E0, 0);
    D_889041B4 = 0;
    D_88234746 = 0;
    *(s32 *)((u8 *)D_88234740 + 0x0) = 1;
    *(s8 *)(D_88234740 + 0x4) = 1;
    *(s8 *)(D_88234740 + 0x5) = 0x68;
    *(s8 *)(D_88234740 + 0x6) = 0x40;
    *(s8 *)(D_88234740 + 0x7) = 0x40;
    *(s8 *)(D_88234740 + 0x8) = 0x60;
    *(s8 *)(D_88234740 + 0x9) = 0x60;
    *(s8 *)(D_88234740 + 0xC) = 0x30;
    *(s8 *)(D_88234740 + 0xD) = 0x38;
    *(s8 *)(D_88234740 + 0xE) = 0x40;
    *(s8 *)(D_88234740 + 0xF) = 0x40;
    *(s8 *)(D_88234740 + 0x10) = 0x40;
    *(s8 *)(D_88234740 + 0x11) = 0x40;
    *(s8 *)(D_88234740 + 0x12) = 0x40;
    *(s8 *)(D_88234740 + 0x13) = 0x6A;
    *(s8 *)(D_88234740 + 0x14) = 0x6A;
    *(s8 *)(D_88234740 + 0x15) = 0x6A;
    *(s8 *)(D_88234740 + 0x16) = 0x6A;
    *(s8 *)(D_88234740 + 0x1A) = 0x34;
    *(s8 *)(D_88234740 + 0x1B) = 0x58;
    *(s8 *)(D_88234740 + 0x1C) = 0x68;
    *(s8 *)(D_88234740 + 0x1D) = 0x78;
    *(s8 *)(D_88234740 + 0x1E) = 0x3C;
    D_8823474A = 0;
    D_88234748 = D_8823474A;
    D_880068B4 = D_880068B8 = 1;
    D_8823474C = 2;
    D_8823474D = 0;
    D_889041B8 = 0;
    D_8823474E = 0;
    D_8823474F = 0;
    *(s8 *)(D_88234740 + 0x94) = func_80049290(4, 1, "9");
    *(s8 *)(D_88234740 + 0x95) = func_80049290(4, 1, "99");
    *(s8 *)(D_88234740 + 0x96) = func_80049290(4, 1, "999");
    *(s8 *)(D_88234740 + 0x12C) = 0;
    func_88001C6C(D_88006880, D_88234744, 0xE, 0x93, 0x14, 0xA,
                  (s32)(480.0f / (f32)func_80001FF0() + ((480.0f / (f32)func_80001FF0() > 0.0f) ? 0.5f : -0.5f)),
                  0x38, 0x38, 0xF0C, 0x46);
    func_88000288((u8 *)D_88234740 + 0xAC, 0, 0xFF, 0x64, 0,
                  (s32)((f32)10 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)),
                  0,
                  (s32)((f32)10 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)));
    func_88000288((u8 *)D_88234740 + 0xB8, 0, 0xFF, 0, 0,
                  (s32)((f32)10 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)),
                  0,
                  (s32)((f32)10 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)));
    D_8800EF42 = 0x17C;
    D_8800EF44 = 0x11F;
    func_88005B60(0, D_88000E4C, D_88000E4C, D_88000E4C);
}
/* mkdraft:func_88216544 end */

extern u8 *D_88234740;
u8 *func_88216D54(s32 arg0) { switch (arg0) { case 0: case 1: return D_88234740 + 0xC4; case 2: return D_88234740 + 0xF8; } }

// Returns the start of column arg1 for entry arg0: 48, 78, then 168 plus the widths of
// columns 2 through arg1 - 1 (the per-column widths that func_88216E28 returns).
s32 func_88216D98(s8 arg0, s8 arg1) {
    s16 x;
    u32 i;
    u8 *width;

    switch (arg1) {
        case 0:
            x = 48;
            break;
        case 1:
            x = 78;
            break;
        default:
            i = 0;
            x = 168;
            width = D_88234740 + 5 + arg0 * 7;
            // FAKE: guarded do-while; diff score 60 as a multi-line while (i + 2 < arg1) loop.
            if (i + 2 < arg1) {
                do {
                    i++;
                    x += *width;
                    width++;
                } while (i + 2 < arg1);
            }
            break;
    }
    return x;
}

s32 func_88216E28(s8 arg0, s8 arg1) {
    s32 result;
    switch (arg1) {
    case 0:
        result = 0x1E;
        break;
    case 1:
        result = 0x58;
        break;
    default:
        result = ((u8 *)D_88234740)[arg0 * 7 + arg1 + 3];
        break;
    }
    return result;
}

s32 func_88200D04(s32);
s32 func_88201F0C();
s32 func_88228BCC(s32, s32, void (*)());
s32 func_88228F30(s32, s32, void (*)());
s32 func_882295E4(s32, s32, void (*)());

void func_88216E80(void) {
    if (func_88201F0C() != 0) {
        func_88228F30(0x17C, 0x11F, func_88216520);
        return;
    }
    if (func_88200D04(7) != 0) {
        func_882295E4(0x17C, 0x11F, func_88216520);
        return;
    }
    func_88228BCC(0x17C, 0x11F, func_88216520);
}

extern u8 D_88006880[];
extern void *D_80087200;
extern void func_880022B4(void *, s32, s32);
extern void func_88001900(void);
extern void Input_SetRepeatController(void *);
void func_88216EFC(void *arg0) {
    if (*(void **)D_88234740 != arg0) {
        *(void **)D_88234740 = arg0;
        if (arg0 != 0) {
            func_880022B4(D_88006880, 0xF00, 1);
            func_88001900();
        } else {
            func_880022B4(D_88006880, 0xF00, 0);
            Input_SetRepeatController(D_80087200);
        }
    }
}

extern void func_800226C0(s32); extern void *D_80087200; extern u8 *D_88234740; extern s8 D_88234746; extern u8 D_882338A4[];
void func_88216F74(void) { func_800226C0(0x4B); if ((*(u16 *)((u8 *)D_80087200 + 8) & 2) != 0) { D_88234746--; if (D_88234746 < 0) D_88234746 = 3; } else if ((*(u16 *)((u8 *)D_80087200 + 8) & 1) != 0) { D_88234746++; if (D_88234746 >= 4) D_88234746 = 0; } if (D_882338A4[D_88234746] + 1 < ((s8 *)D_88234740)[4]) D_88234740[4] = D_882338A4[D_88234746] + 1; }

extern u8 *D_882345F4;

extern s32 func_88202158(u8 *, s32);

extern void func_8822C374(s32);

extern void func_882033B0(u8 *, u8 *);

extern void func_88003A00(u8 *);

extern void func_880020CC(u8 *);

extern void func_8821C39C(void);

extern void func_882215A8(u8, s16);

extern void func_88221F54(s8, s8);

extern s32 Input_GetRepeatedDPad(void);

extern void func_8822AA9C(void *);

extern s32 func_80063754(u8);

extern s32 func_8800005C(void);

extern s32 func_88203FB4(void);

extern void func_8821E13C(s32);

extern void *Util_Malloc(s32);

extern void func_88903B00(void);

extern void LabPC_OpenMessageDialog(s8 *, s16, s16, s32, u8, u8, u8, u8, u8, s32 *, s32 *, s32 *, void (*)(void));

extern u8 **D_88234750;

extern u8 *D_88234620;

extern u32 D_882347B4;

extern s32 func_88202FD4(u8 *, u8 *);

void func_88217040(void) {
    s32 action;
    u8 *entry;
    s32 first;
    s32 second;
    u8 first_kind;
    u8 second_kind;
    s16 row;
    u32 idle;
    s32 one;
    s32 key;
    s8 *request;
    s16 difference;
    if(D_8823474E) {
        if(--D_8823474E==0)func_8822C374(1);
        return;
    }
    if(D_8823474F) {
        if(--D_8823474F==0) {
            if(func_88202158(D_88234620,1024))action=2;
            else if(func_88202158(D_88234620,2048))action=3;
            else if(func_88202158(D_88234620,4096))action=4;
            else if(func_88202158(D_88234620,8192))action=5;
            else if(func_88202158(D_88234620,16384))action=6;
            else if(func_88202158(D_88234620,32768))action=7;
            func_8822C374(action);
            func_882033B0(D_882345F4,D_88234620);
        }
        return;
    }
    one=1;
    if(*(s32 *)(D_88234564+28)==2 && D_8823474C==0 && D_8823474D==0 && D_880068B4==one) {
        entry=D_88234750[*(s16 *)(D_88006880+8)];
        switch(D_889041B4) {
        case 0:
            if(*(u16 *)((u8 *)D_80087200+8)&0x4000) {
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle) {
                    if(D_882347B4) {func_800226C0(311);func_8821C39C();}
                    else {func_800226C0(72);func_88216E80();}
                } else func_880020CC(D_88006880);
                goto mode0_done;
            }
            if(*(u16 *)((u8 *)D_80087200+8)&3)func_88216F74();
            if(*(s32 *)D_88234740) {
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                    if(D_88234744==0)func_800226C0(73);
                    else {
                        func_800226C0(71);D_882345F4=entry;
                        *(s16 *)(D_88234740+152)=*(s16 *)(D_88006880+8);
                        func_882215A8(entry[8],*(s16 *)(D_88006880+16));
                    }
                    goto mode0_done;
                }
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&16)) {func_800226C0(309);func_88216EFC(NULL);goto mode0_done;}
                idle=(*(s16 *)(D_88006880+8)==0)?one:0; if(idle) {
                    idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x800)) {func_800226C0(309);func_88216EFC(NULL);D_88234740[4]=one;goto mode0_done;}
                }
                func_880020CC(D_88006880);
            } else {
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&32)) {func_800226C0(309);func_88216EFC((void *)1);goto mode0_done;}
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && *(s8 *)(D_88234740+4)==1 && (*(u16 *)((u8 *)D_80087200+8)&0x400)) {
                    func_800226C0(309);func_88216EFC((void *)1);
                    *(s16 *)(D_88006880+16)=*(s16 *)(D_88006880+18);goto mode0_done;
                }
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                    if(*(s8 *)(D_88234740+4)==0) {func_800226C0(72);func_88216E80();}
                    else {func_800226C0(71);func_88221F54(D_88234746,*(s8 *)(D_88234740+4));}
                    goto mode0_done;
                }
                func_880020CC(D_88006880);
                key=Input_GetRepeatedDPad();
                switch(key) {
                case 512:
                    func_800226C0(70);(*(s8 *)(D_88234740+4))--;
                    if(*(s8 *)(D_88234740+4)<0)D_88234740[4]=D_882338A4[D_88234746]+1;
                    goto mode0_done;
                case 256:
                    func_800226C0(70);(*(s8 *)(D_88234740+4))++;
                    if(D_882338A4[D_88234746]+1<*(s8 *)(D_88234740+4))D_88234740[4]=0;
                    goto mode0_done;
                }
            }
            goto mode0_done;
mode0_done:
            goto finish;
        case 1:
            idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x4000)) {func_800226C0(72);func_8822AA9C(NULL);goto mode1_done;}
            idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                if(*(s16 *)(D_88234740+152)==*(s16 *)(D_88006880+8) || (entry[38]&1)) {func_800226C0(73);goto mode1_done;}
                first=func_80063754(D_882345F4[9]);
                second=func_80063754(entry[9]);
                first_kind=(**(u8 ***)D_882345F4)[8];
                second_kind=(**(u8 ***)entry)[8];
                if(func_8800005C()==0 && ((first && second_kind==1) || (second && first_kind==1))) {
                    func_800226C0(71);
                    LabPC_OpenMessageDialog(func_8004C874(31,15),380,287,4,255,170,140,2,1,&D_880068B4,&D_880068B8,(s32 *)func_88903B00,D_88000E4C);
                    goto mode1_done;
                }
                if(func_8800005C()!=0 && ((first && second_kind!=2) || (second && first_kind!=2))) {
                    func_800226C0(71);
                    LabPC_OpenMessageDialog(func_8004C874(31,16),380,287,4,255,170,140,2,1,&D_880068B4,&D_880068B8,(s32 *)func_88903B00,D_88000E4C);
                    goto mode1_done;
                }
                if(func_8800005C()==0 && func_88203FB4()==0 &&
                    ((first_kind==2 && second_kind!=2 && first==0 && second==1) ||
                     (first_kind!=2 && second_kind==2 && first==1 && second==0))) {
                    func_800226C0(71);
                    LabPC_OpenMessageDialog(func_8004C874(31,17),380,287,4,255,170,140,2,1,&D_880068B4,&D_880068B8,(s32 *)func_88903B00,D_88000E4C);
                    goto mode1_done;
                }
                request=Util_Malloc(12);
                *(u8 **)request=D_882345F4;
                *(u8 **)(request+4)=entry;
                difference=*(s16 *)(D_88234740+152)-*(s16 *)(D_88006880+10);
                if(difference>=0 && difference<14)request[8]=difference;else request[8]=-1;
                request[9]=*(s16 *)(D_88006880+8)-*(s16 *)(D_88006880+10);
                func_8822AA9C(request);
                D_882345F4=entry;
            } else func_880020CC(D_88006880);
            goto mode1_done;
mode1_done:
            goto finish;
        case 3:
            idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x4000)) {
                func_800226C0(72);func_8821E13C(0);D_88234740[300]=2;goto mode3_done;
            }
            if(*(u16 *)((u8 *)D_80087200+8)&3)func_88216F74();
            idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                if(func_88202FD4(entry,D_88234620)==0)func_800226C0(73);
                else {func_800226C0(71);D_882345F4=entry;func_8821E13C(1);D_88234740[300]=1;}
            } else func_880020CC(D_88006880);
mode3_done:
            goto finish;
        }
    }
finish:
    func_88003A00(D_88234564);
}
#ifndef M2C_FIELD /* m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

void func_80049628(s32, s32, s32);
void func_88000EC0(s8 *, s16, s32);
s32 func_88216D98(s8, s8);
void func_800495F8(s32, s32, s32, const char *, ...);

void func_88217C90(s8 arg0, s16 arg1, s16 arg2) {
    s8 sp4A;
    M2C_UNK sp48;
    s16 temp_s1;
    s32 temp_s2;
    s32 var_s0;
    s8 *var_s1;
    s8 temp_v0;

    temp_s1 = func_88216E28(1, arg0), var_s0 = func_88216D98(1, arg0);
    temp_s2 = ((s32) M2C_FIELD(D_88234740, u8 *, 0x96) >> 1) + var_s0 + (temp_s1 >> 1);
    if (arg2 < 0) {
        func_800495F8(temp_s2, arg1 + 2, 2, func_8004C874(0x25, 0x82));
        return;
    }
    func_88000EC0((s8 *) &sp48, arg2, 0);
    var_s0 = 2;
    var_s1 = (s8 *) &sp48 + 2;
    do {
        temp_v0 = *var_s1;
        if (temp_v0 >= 0) {
            func_80049628(temp_s2 - M2C_FIELD((D_88234740 + var_s0), u8 *, 0x94), arg1 + 2, temp_v0 + 0x30);
        }
        var_s0 -= 1;
        var_s1 -= 1;
    } while (var_s0 >= 0);
}
extern Color88217F70 D_88233700[];
extern void func_880006E0(Color88217F70 *);
extern void func_8004972C(s32, s32, s32, s32);
extern s32 func_80049290(s32, s32, const char *);
extern s32 func_80048E30(u8 *, s32, s32, const char *, s32);
extern void func_80049628(s32, s32, s32);
extern void *func_8004C874(s32, s32);
extern u8 * D_88234740;
void StorageList_DrawCategoryLabel(s16 x, s16 y, u8 category, u8 ordinal, u8 alpha) {
    const char *text;
    if (alpha == 0) return;
    if (alpha == 255) {
        func_880006E0(&D_88233700[category]);
    } else {
        func_8004972C(D_88233700[category].red, D_88233700[category].green,
                     D_88233700[category].blue, alpha);
    }
    if (category == 0) {
        func_80048E30((u8 *)D_8800687C, x + 11, y + 2, (const char *)func_8004C874(37, 9), 1);
    } else {
        text = (const char *)func_8004C874(37, category + 9);
        x += 11;
        y += 2;
        func_80048E30((u8 *)D_8800687C, x, y, text, 1);
        x += func_80049290(4, 1, text);
        x += func_80049290(4, 1, " ");
        if (ordinal + 1 >= 10) {
            func_80049628(x, y, 49);
            func_80049628(x + D_88234740[148], y, ordinal + 39);
        } else {
            func_80049628(x, y, ordinal + 49);
        }
    }
}

extern Color88217F70 *func_88000510(Color88217F70 *, s8);
extern void func_880006E0(Color88217F70 *);
extern u8 func_80062D98(u8);
extern s32 func_80062CE0(u8);
extern void func_8004972C(s32, s32, s32, s32);
void func_88217F70(s16 x, s16 y, u8 move, u8 alpha) {
    Color88217F70 color;

    if (alpha == 0 || move == 0) {
        return;
    }
    func_88000510(&color, move == 252 ? 0 : func_80062D98(move));
    if (alpha == 255) {
        func_880006E0(&color);
    } else {
        func_8004972C(color.red, color.green, color.blue, alpha);
    }
    func_80048E30((u8 *)D_8800687C, x + 5, y + 2, (const char *)(move == 252 ? func_8004C874(0x45, 0x13) : func_80062CE0(move)), 1);
}

extern s32 D_889041B4;
s32 func_88218064(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    s32 result = 1;
    *arg2 = arg0;
    *arg3 = arg0 + arg1 - 1;
    if (D_889041B4 == 3) {
        if (*arg2 >= 0xFD) {
            result = 0;
        } else if (*arg3 >= 0xFD) {
            *arg3 = 0xFC;
        }
    }
    return result;
}

void func_882180C4(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    *arg2 = arg1;
    *arg3 = arg1 + 0x13;
    if (arg0 == 0) {
        if (*arg2 < 0x93) {
            *arg2 = 0x93;
        }
    } else if (arg0 == 0xE) {
        if (*arg3 >= 0x1AB) {
            *arg3 = 0x1AA;
        }
    }
}

void * Color_SetRGB(void *, u8, u8, u8);
s16 Envelope_Advance(void *);
void GfxRect_DrawTextured(s16, s16, s16, s16, s16, s16, s16, s16, s32);
void func_80044424(s16, s16, s16, s16, s16, s16, s16, s16, s32, s32);
s32 func_80049668(s32);
void func_800496A4(s32, s32);
void func_800498C4(void);
void func_800499EC(void);
void * func_8004B7A4(s32);
s32 func_8004D19C(s32, s32, s32, s32, s32);
s32 func_8004D1FC(void *);
s32 func_8004D27C(void *, s32, s32);
s32 func_8004D334(s32, s32);
void func_8004D40C(s32);
void func_8004D5B8(s32, s32, s32, void *, ...);
void * func_800635E0(u8);
u8 func_8006397C(u8);
u8 func_800639C0(u8);
s32 func_8006456C(s32);
u8 func_8006461C(u8);
void func_880006BC(void *);
void func_880009A8(s32, s16, s16, s16, s16, s16, s16);
void func_88000A5C(s16, s16, u32);
void func_88000C2C(u16, s16, s16, s16, s16, u16, s16, s16, s16, s16);
void func_88001144(s16, s16, s16, s16, s32);
void func_88002BA0(u8, u8, u8);
void func_88002C2C(u8, u8, u8);
void func_88002CB8(s16, s16, u16, u16);
void func_88002EC0(s16, s16, u16, u16, u8);
u8 func_880032C4(void);
void func_88005C7C(void);
s32 func_88005CC0(s32, void *);
void func_88005F08(void);
void func_88200180(u8);
void func_882001E8(void);
void func_8821E174(s32);
extern Gfx D_80094DE0[];
extern Gfx D_80094E38[];
extern Gfx D_80094F50[];
extern Gfx *D_800D0510;
extern s16 D_8800688A;
extern s16 D_880068A2;
extern s32 D_8800ECC0;
extern u8 D_882338A0[];
extern u8 D_88233B60[];
extern Gfx D_80094E00[];
extern u8 D_88005FA0[];
extern s16 D_88006888;
extern u16 D_8800688C;
extern s16 D_88006890;
extern s32 D_8800ECC4;
extern s32 D_8800ECC8;
extern s32 D_8800ECCC;
extern s32 D_8800ECD0;
extern s32 D_8800ECD8;
extern s32 D_8800ECE8;
extern s32 D_8800ECEC;
extern u8 *D_8800ECF4;
extern u8 *D_8800ECF8;
extern s32 D_8800ECFC;
extern s32 D_8800ED00;
extern s32 D_8800ED04;
extern u8 D_8823370C[];
extern u8 D_8823370F[];
extern u8 D_882338A8[];
extern u16 D_88234758;
extern u8 D_8800688E;








#define GX(a, b) { gx = D_800D0510++; gx->words.w0 = (a); gx->words.w1 = (b); }
#define GW(a, b) { Gfx *_g = (Gfx *)(D_800D0510++); _g->words.w0 = (a); _g->words.w1 = (b); }
extern u8 D_88233B6C, D_88233B6D, D_88233B6E, D_88233B6F, D_88233B70, D_88233B71, D_88233B72, D_88233B73, D_88233B74, D_88233B75, D_88233B76, D_88233B77;
#define FILLCOLS(a, b, c) ((((c) >> 2) & 0x3E) | (((a) << 8) & 0xF800) | (((b) << 3) & 0x7C0) | 1)
#define FILLCOLD(k) (((D_88233B60[(k)] << 8) & 0xF800) | ((D_88233B60[(k) + 1] << 3) & 0x7C0) | ((D_88233B60[(k) + 2] >> 2) & 0x3E) | 1)
#define RND(W) ((s32)(func_8004CA10(D_8800ECC4) * 1024.0f / (W) + ((func_8004CA10(D_8800ECC4) * 1024.0f / (W)) > 0.0f ? 0.5f : -0.5f)))
#define RND2(W) ((s32)(1024.0f * func_8004CA10(D_8800ECC4) / (W) + ((func_8004CA10(D_8800ECC4) * 1024.0f / (W)) > 0.0f ? 0.5f : -0.5f)))
#define FILLCOL(c) ((((c)[0] << 8) & 0xF800) | (((c)[1] << 3) & 0x7C0) | (((c)[2] >> 2) & 0x3E) | 1)

#define TRF(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(yh, 0, 12) | (_SHIFTL(G_TEXRECTFLIP, 24, 8) | _SHIFTL(xh, 12, 12))); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); gImmp1(pkt, G_RDPHALF_1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF_2, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }
typedef struct { u8 r, g, b; } Col3;
typedef struct { s16 pad; s16 x; s16 y; } StE4;
typedef struct { u8 *p; s32 pad; u8 idx; } StD0;
typedef struct { u8 *p; u8 idx; } StC4;

typedef struct { s32 active; s8 m; u8 widths[4][7]; u8 pad21[3]; s32 vals[4][7]; u8 pad94[4]; s16 cur; s16 pad9A; s32 x9C; s16 *pA0; s16 *pA4; s16 *pA8; u8 envAC[12]; u8 envB8[12]; } Stage8821;
#define SB ((Stage8821 *)D_88234740)
void func_8821811C(void) {
    s32 y;
    u32 s0;
    s32 i;
    u32 s1;
    u32 s2;
    s32 n;
    s32 s3;
    u8 *s4;
    u8 **pp;
    u8 *s5;
    s32 s6;
    s32 r3;
    s32 r2;
    s32 r0;
    s32 r1;
    s16 sel;
    Gfx *gx;
    s32 w;
    Col3 col;
    s32 c;
    s16 ty;
    s8 buf1DC[8];

    if (D_880068B8 != 0) {
        if (*(s32 *)(D_88234564 + 0x1C) != 2) {
            func_882001E8();
            func_882052F8();
    if (i) { } // FAKE
            gSPDisplayList(D_800D0510++, D_80094E38); func_8004D27C(D_8800ECC0, 0x80, 1);
            func_88002BA0(0xDC, 0xDC, 0xB4);
            func_88200180(0);
            gSPDisplayList(D_800D0510++, D_80094F50);
            return;
        } if ((*(s16 *)(D_88006880 + 0x22)) == 0) {
            n = 0xE;
        } else { n = 0xF;
        }
        gSPDisplayList(D_800D0510++, D_80094DE0); if (D_889041B4 != 4) {
            GX(0xF7000000, 0x10001);
            GX(0xF629C6A8, 0x2981F4); if (D_889041B4 == 3) {
                GX(0xF63F0248, 0xC0244);
            } else {
                gDPFillRectangle(D_800D0510++, 48, 145, 591, 146); }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60) << 16) | FILLCOL(D_88233B60)); if (pp) { } // FAKE
            if (D_889041B4 != 3) {
                if (SB->active == 0 || !(s0 = ((*(s16 *)(D_88006880 + 0xA)) == 0 && (*(s16 *)(D_88006880 + 0x22)) == 0) ? 0 : 1)) { gDPFillRectangle(D_800D0510++, 78, 125, 165, 144);
                }
            }
            if (SB->active != 0) {
                y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
    if (c) { } // FAKE
                for (i = 0; i != n; i++, y += 0x14) {
                    func_882180C4(i, y, &r0, &r1);
    if (c) { } // FAKE
                    if ((((*(s16 *)(D_88006880 + 0xA)) + i) & 1) == 0) {
                        gDPFillRectangle(D_800D0510++, 48, r0, 77, r1);
                    } else {
                        gDPFillRectangle(D_800D0510++, 78, r0, 165, r1);
                    }
                }
            } else {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) { if ((s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144); } s3 += *s4; } }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 3) << 16) | FILLCOL(D_88233B60 + 3));
            if (SB->active != 0) {
                y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
                for (i = 0; i != n; i++, y += 0x14) {
                    func_882180C4(i, y, &r0, &r1);
                    if ((((*(s16 *)(D_88006880 + 0xA)) + i) & 1) == 0) { gDPFillRectangle(D_800D0510++, 78, r0, 165, r1);
                    } else {
                        gDPFillRectangle(D_800D0510++, 48, r0, 77, r1); }
                }
            } else {
                gDPFillRectangle(D_800D0510++, 48, 125, 77, 144);
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) { if (!(s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144);
                    }
                    s3 += *s4;
                }
            }
            gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 6) << 16) | (FILLCOL(D_88233B60 + 6) + c * 0)); // FAKE
            if ((SB->active != 0 && (s0 = (*(s16 *)(D_88006880 + 0xA) == 0 && *(s16 *)(D_88006880 + 0x22) == 0) ? 0 : 1)) || D_889041B4 == 3) {
                gDPFillRectangle(D_800D0510++, 78, 125, 165, 144); }
            if (SB->active != 0) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) { if ((s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144);
                    } s3 += *s4;
                }
            } else {
                y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0; i != n; i++, y += 0x14) {
                    func_882180C4(i, y, &r0, &r1); if ((((*(s16 *)(D_88006880 + 0xA)) + i) & 1) == 0) {
                        gDPFillRectangle(D_800D0510++, 48, r0, 77, r1); } else {
                        gDPFillRectangle(D_800D0510++, 78, r0, 165, r1); }
                }
            } gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 9) << 16) | FILLCOL(D_88233B60 + 9));
            if (SB->active != 0) {
                gDPFillRectangle(D_800D0510++, 48, 125, 77, 144);
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) { if (!(s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144); }
                    s3 += *s4; }
            } else {
                y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0; i != n; i++, y += 0x14) {
                    func_882180C4(i, y, &r0, &r1);
                    if ((((*(s16 *)(D_88006880 + 0xA)) + i) & 1) != 0) {
                        gDPFillRectangle(D_800D0510++, 48, r0, 77, r1); } else {
                        gDPFillRectangle(D_800D0510++, 78, r0, 165, r1); }
                }
            } }
        if (D_889041B4 == 3) {
            func_80006F70(&D_800D0510, 0xA8, 0x93, 0x55, 0x118);
        } else {
            func_80006F70(&D_800D0510, 0xA8, 0x93, 0x1A8, 0x118);
        } gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 12) << 16) | FILLCOL(D_88233B60 + 12));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) {
    if (s3) { } // FAKE
                    if (!(s2 & 1) && !(((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) {
                        func_88001144(s3, y, *s4, 0x14, 0x300000);
                    }
                    s3 += *s4;
                }
            } gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 15) << 16) | FILLCOL(D_88233B60 + 15));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) { s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) { if (!(s2 & 1) && (((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) {
                        func_88001144(s3, y, *s4, 0x14, 0x300000); }
                    s3 += *s4;
                }
            }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 18) << 16) | FILLCOL(D_88233B60 + 18));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) { if ((s2 & 1) && !(((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) {
                        func_88001144(s3, y, *s4, 0x14, 0x300000);
                    } s3 += *s4; } }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 21) << 16) | FILLCOL(D_88233B60 + 21));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = 0xA8; s2 < D_882338A0[D_88234746]; s2++, s4++) {
                    if ((s2 & 1) && (((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) { func_88001144(s3, y, *s4, 0x14, 0x300000);
                    } s3 += *s4; }
            }
        func_80006F70(&D_800D0510, 0, 0, 0x280, 0x1E0); if (D_889041B4 == 1) {
            s3 = func_88216D98(3, 5);
            for (i = 0; i < 2; i++) {
                s16 row;
                s16 cur = SB->cur;

                if (i == 0) {
                    row = cur - (*(s16 *)(D_88006880 + 0xA)); if (row < 0) {
                        continue;
                    }
                    s0 = row; if (!((u32)row < (u32)n)) {
                        continue; }
                    gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, 0x05870587); } else { // FAKE
                    sel = (*(s16 *)(D_88006880 + 0x8)); if (sel == cur) {
                        continue;
                    }
                    row = sel - (*(s16 *)(D_88006880 + 0xA));
                    gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, 0xDED5DED5);
                    s0 = row;
                }
                func_882180C4(s0, row * 20 - (*(s16 *)(D_88006880 + 0x22)) + 0x93, &r0, &r1);
                gDPFillRectangle(D_800D0510++, 78, r0, 165, r1); gDPFillRectangle(D_800D0510++, s3, r0, func_88216E28(3, 5) + s3 - 1, r1);
            }
        }
        func_88005C7C();
        if (D_889041B4 != 4) {
            gSPDisplayList(D_800D0510++, D_80094E38);
            func_8004D1FC(D_8800ECC4);
            func_8004D27C(D_8800ECC0, 0x80, 1);
            func_8004D27C(D_8800ECC8, 0x100, 2); func_88002C2C(0xDC, 0xDC, 0xB4); if (D_8823474C != 0 || D_8823474D != 0) {
                if (D_8823474D != 0) {
                    func_80006F70(&D_800D0510, 0x223, 0x4F, SB->pA0[0], (u16)SB->pA0[1]);
                }
                GfxRect_DrawTextured(0x2D, 0x4D, 0x226, 0x1C, 0, 0, RND2(550.0f), 0, 0);
                if (D_8823474D != 0) {
                    func_80006F70(&D_800D0510, 0, 0, 0x280, 0x1E0);
                } } GfxRect_DrawTextured(0x32, 0x6E, 0x73, 0xD, 0, 0, RND2(115.0f), 0, 0);
            GfxRect_DrawTextured(0xA9, 0x6E, 0x1A5, 0xD, 0, 0, RND2(421.0f), 0, 0);
            GfxRect_DrawTextured(0x32, 0x1AD, 0x73, 0xD, 0, 0, RND2(115.0f), 0, 0);
            if (D_889041B4 == 3) {
                func_80006F70(&D_800D0510, 0xA7, 0x1AB, 0x56, 0x11); }
            GfxRect_DrawTextured(0xA9, 0x1AD, 0x1A5, 0xD, 0, 0, RND2(421.0f), 0, 0);
            if (D_889041B4 == 3) {
                func_80006F70(&D_800D0510, 0, 0, 0x280, 0x1E0);
            } func_88002BA0(0xDC, 0xDC, 0xB4);
            func_88002CB8(0x28, 0x48, 0x233, 0x17F);
            func_88002EC0(0x2D, 0x69, 0x226, 0x156, 3); func_88002EC0(0x30, 0x6C, 0x77, 0x11, 2);
            func_88002EC0(0xA7, 0x6C, 0x1A9, 0x11, 2);
            func_88002EC0(0x30, 0x1AB, 0x77, 0x11, 2); if (D_889041B4 == 3) {
                func_80006F70(&D_800D0510, 0xA7, 0x1AB, 0x56, 0x11); }
            func_88002EC0(0xA7, 0x1AB, 0x1A9, 0x11, 2);
            if (D_889041B4 == 3) { func_80006F70(&D_800D0510, 0, 0, 0x280, 0x1E0);
                func_88002CB8(0xFD, 0x7C, 0x156, 0x146);
            }
            gDPPipeSync(D_800D0510++); gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
            if (D_8823474C != 0) {
                s32 w;

                func_8004D19C(0x37, 0x4F, D_8800ECCC, 0, 0);
                func_8004D1FC((s32)SB->pA4);
                GfxRect_DrawTextured(0x55, 0x52, SB->pA4[0], SB->pA4[1], -0x10, -0x10, 0x400, 0x400, 0); w = func_80049290(8, 1, func_8004C874(0x25, 1));
                TRF(D_800D0510++, (w + 0x6A) << 2, 0x56 << 2,
                                        ((u16)SB->pA4[1] + w + 0x6A) << 2,
                                        ((u16)SB->pA4[0] + 0x56) << 2, 0, 0xFFF0, 0xFFF0, 0x400, 0x400); func_8004D19C((u16)SB->pA4[1] + w + 0x6E, 0x4F, D_8800ECD0, 0, 0);
            } func_8004D19C(0x37, 0x7F, SB->x9C, 0, 0); func_8004D1FC(D_8800ECFC); func_8004D27C(D_8800ED04, 0x20, 1); func_8004D27C(D_8800ED00, 0x40, 2); func_88000C2C((u16)(((*(s16 *)(D_88006880 + 0xA)) == 0 && (*(s16 *)(D_88006880 + 0x22)) == 0) ? 0 : 1), 0x53, 0x70, 0x63, 0x70, (((*(u16 *)(D_88006880 + 0xC)) - (*(u8 *)(D_88006880 + 0xE))) == (*(s16 *)(D_88006880 + 0xA))) ? 0 : 1, 0x63, 0x1AF, 0x75, 0x1AF); gDPPipeSync(D_800D0510++);
            switch (D_889041B4) { case 1: case 2:
                gDPSetEnvColor(D_800D0510++, 100, 100, 100, 255);
                break;
            default: gDPSetEnvColor(D_800D0510++, 255, 255, 0, 255);
                break;
            }
            func_88000A5C(0xAC, 0x70, 4);
            func_88000A5C(0x23D, 0x70, 5);
            func_88000A5C(0xAC, 0x1AF, 4);
            if (D_889041B4 != 3) { func_88000A5C(0x23D, 0x1AF, 5);
            }
            if (D_8823474C != 0 || D_8823474D != 0) { if (D_882347B4 != 0) {
                    gDPPipeSync(D_800D0510++);
                    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
                    GW(0xE200001C, 0x504240);
                    func_8004D19C(0x223, 0x4F, (s32)SB->pA0, 0, 0);
                    gSPDisplayList(D_800D0510++, D_80094E00); func_8004D19C(0x22B, 0x4F, D_8800ECD8, 0, 0x200000); }
                if (D_8823474C != 0) {
                    if (D_882347B4 == 0) { gSPDisplayList(D_800D0510++, D_80094E00);
                    }
                    s0 = func_80049290(8, 1, func_8004C874(0x25, 2)) >> 1;
                    func_8004D19C(0x172 - s0, 0x4F, D_8800ECE8, 2, 0x200000);
                    func_8004D19C(s0 + 0x17A, 0x4F, D_8800ECEC, 0, 0x200000);
                }
            } gSPDisplayList(D_800D0510++, D_80094F50);
        }
        func_800498C4();
        func_880006BC(D_88005FA0);
        if (D_8823474C != 0) {
            func_800496A4(8, 1);
            func_80048E30(D_8800687C, 0x66, 0x51, func_8004C874(0x25, 1), 1); func_80049064(0x176, 0x51, 1, func_8004C874(0x25, 2));
        }
        func_800496A4(4, 1); if (D_889041B4 != 4) {
            func_80049064(0x7A, 0x7F, 1, func_8004C874(0x25, 3));
            s3 = 0xA8; if (D_889041B4 == 3) { func_80006F70(&D_800D0510, 0x30, 0x7D, 0xCD, 0x12E);
            } s4 = SB->widths[D_88234746];
            for (s2 = 0; s2 < D_882338A0[D_88234746]; s2++, s4++) { func_80049064((*s4 >> 1) + s3, 0x7F, 1, SB->vals[D_88234746][s2]);
                s3 += *s4;
            }
        }
        switch (D_889041B4) {
        case 3: func_80006F70(&D_800D0510, 0x30, 0x93, 0xCD, 0x118);
            break;
        case 4:
            func_80006F70(&D_800D0510, 0xA8, 0x93, 0x1A8, 0x118);
            break;
        default:
            func_80006F70(&D_800D0510, 0x30, 0x93, 0x220, 0x118);
            break;
        } if ((u32)n >= D_88234744) {
            n = D_88234744;
        } y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; for (i = 0; i != n; i++, pp++, y += 0x14) { if (r0) { } // FAKE
            s5 = *pp; s2 = 0; s3 = 0xA8;
            if ((*pp)[0x26] & 1) { // FAKE
                s0 = 0xFD; } else { s0 = s5[8];
            } if ((D_889041B4 == 1 && (s5[0x26] & 1)) || (D_889041B4 == 3 && D_88234740[0x12C] == 0 && func_88202FD4(s5, D_88234620) == 0)) { func_880006E0(Color_SetRGB(&col, 150, 150, 150));
            } else if (D_88234758 & 0x20) {
                if (s5[0x25] < ((u8 *)&D_88234758)[0x1C]) { func_880006E0(D_8823370C);
                } else if (((u8 *)&D_88234758)[0x1D] < s5[0x25]) { func_880006E0(D_8823370F);
                } else {
                    func_880006E0(D_88005FA0);
                } } else {
                func_880006E0(D_88005FA0); }
            func_80049668(1);
            s6 = y + 2; func_80048E30(D_8800687C, 0x52, s6, func_8004B7A4(s0), 1); switch (D_88234746) { case 0:
            case 1:
            case 3:
                func_880006E0(D_88005FA0);
                break;
            case 2: func_80049668(0);
                break;
            } s4 = SB->widths[D_88234746];
            for (; s2 < D_882338A0[D_88234746]; s2++, s4++) {
                u8 *q;

                q = s5 + 8;
                switch (D_88234746) {
                case 0: {
                    StE4 stE4; s32 z;

                    switch (s2) { case 0:
                        func_80048E30(D_8800687C, s3 + 0xE, s6, s5 + 0x3C, 1);
                        break; case 1: if (!(q[0x1E] & 1) && q[0] != 0xFC) {
                            s1 = func_80064474(q[0], *(u16 *)(q + 0x16));
                            if (s1 != 0) {
                                func_80049064((*s4 >> 1) + s3, s6, 1, func_8004C874(0xD, s1 + 0x1C));
                            }
                        } break;
                    case 2: { stE4.x = s3; stE4.y = y;
                        if (func_88005CC0(1, &stE4) == 0) {
                            u8 *v0 = *(u8 **)s5;
                            StorageList_DrawCategoryLabel(s3, y, (*(u8 **)v0)[8], v0[4], 0xFF);
                        } break; } case 3:
                        if (q[0x1E] & 1) {
                            break;
                        }
                        if (q[0] == 0xFC) {
                            s1 = 0; } else {
                            s1 = func_8006397C(q[0]); }
                        func_880006E0(func_88000510(&col, (s8)s1)); func_80048E30(D_8800687C, s3 + 0x11, s6, (q[0] == 0xFC) ? func_8004C874(0xC, 9) : func_80063270(s1 & 0xFF), 1); break; case 4:
                        if (!(q[0x1E] & 1) && q[0] != 0xFC) {
                            s1 = func_800639C0(q[0]);
                            if (s1 != func_8006397C(q[0])) {
                                func_880006E0(func_88000510(&col, (s8)s1));
                                func_80048E30(D_8800687C, s3 + 0x11, s6, func_80063270(s1 & 0xFF), 1);
                            } }
                        break;
                    }
                    break; }
                case 1: if (!(q[0x1E] & 1)) {
                        StD0 stD0; s16 val;

                        stD0.p = s5;
                        stD0.idx = s2; if (q[0] == 0xFC) {
                            func_88217C90(s2 + 2, y, -1);
                        } else if (func_88005CC0(0x15, &stD0) == 0) {
                            switch (s2) { case 0:
                                val = q[0x1D];
                                break;
                            case 1:
                                val = *(s16 *)(q + 0x28); break;
                            case 2:
                                val = *(s16 *)(q + 0x2A);
                                break;
                            case 3:
                                val = *(s16 *)(q + 0x2C);
                                break; case 4:
                                val = *(s16 *)(q + 0x30);
                                break;
                            case 5:
                                val = *(s16 *)(q + 0x32); break;
                            case 6: val = *(s16 *)(q + 0x2E);
                                break;
                            }
                            func_88217C90(s2 + 2, y, val);
                        }
                    } break;
                case 2: if (!(q[0x1E] & 1)) { StC4 stC4;

                        if ((q + s2)[2] == 0) { break; }

                        stC4.p = s5; stC4.idx = s2;
                        if (func_88005CC0(0x14, &stC4) == 0) {
                            func_88217F70(s3, y, (q + s2)[2], 0xFF);
                        } }
                    break;
                case 3: switch (s2) {
                    case 1:
                        { s32 t = (q[0x1E] & 1) ? func_8004C874(0x25, 0x29) : (s32)(q + 0x40); func_80048E30(D_8800687C, s3 + 0xF, s6, t, 1); }
                        break; case 2:
                        if (!(q[0x1E] & 1)) { s1 = (u8)(q[0x1C] / 50);
                            func_880006E0(D_882338A8 + s1 * 3); func_80049668(0); func_80048E30(D_8800687C, s3 + 7, s6, func_8004C874(0x25, s1 + 0x42), 1);
                            func_80049668(1);
                        }
                        break;
                    case 3:
                        if (!(q[0x1E] & 1) && q[1] != 0 && func_88005CC0(0xE, s5) == 0) {
                            func_880006E0(D_88005FA0); func_80048E30(D_8800687C, s3 + 5, s6, func_800635E0(q[1]), 1); }
                        break;
                    } break;
                }
                s3 += *s4;
            }
        }
        func_88005F08(); func_800499EC();
        gDPPipeSync(D_800D0510++);
        GX(0xE200001C, 0xF0A7008);
        GW(0xE3000C00, 0);
        if (D_88234746 == 3) {

            f32 f; u8 **pq; Col3 colAC;

            if (func_880032C4() == 0 || D_889041B4 == 1 || D_889041B4 == 2) {
                s3 = Envelope_Advance(SB->envAC) & 0xFF; s0 = Envelope_Advance(SB->envB8) & 0xFF; } else { s3 = SB->envAC[3]; s0 = SB->envB8[3];
            } f = s0 * 120.0f / 255.0f;
            Color_SetRGB(&colAC, s0, (s32)(f + (0.0f < f ? 0.5f : -0.5f)) & 0xFF, 0);
            func_8004D27C(D_8800ECF4, 0x40, 1);
            func_8004D27C(D_8800ECF8, 0x80, 2);
            gDPSetEnvColor(D_800D0510++, s3, s3, 0, 0xFF); y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0, pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; i != n; i++, y += 0x14, pp++) { if (!((*pp)[0x26] & 1) && func_8006456C(*(u16 *)(*pp + 0x1E)) != 0) {
                    func_80044424(0x220, y + 4, *(s16 *)D_8800ECF4, *(s16 *)(D_8800ECF4 + 2), 0, 0, 0x400, 0x400, 0, 1);
                } } if (D_8800ECF4) { } /* FAKE */ gDPPipeSync(D_800D0510++); GW(0xFC309661, 0x552EFF7F); gDPSetPrimColor(D_800D0510++, 0, 0, 255, 120, 0, 255); y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0, pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; i != n; i++, y += 0x14, pp++) { if (!((*pp)[0x26] & 1)) { s32 k = func_8006461C((*pp)[0x28]);

                    switch (k) { case 1: case 2: gDPPipeSync(D_800D0510++); if (k == 1) { gDPSetEnvColor(D_800D0510++, colAC.r, colAC.g, colAC.b, 0xFF);
                        } else {
                            gDPSetEnvColor(D_800D0510++, 0, 0, 0, 255);
                        } func_80044424(0x234, y + 3, *(s16 *)D_8800ECF8, *(s16 *)(D_8800ECF8 + 2), 0, 0, 0x400, 0x400, 0, 2); }
                } }
            gDPPipeSync(D_800D0510++); GW(0xFC129A25, 0xFF37FFFF);
        }
        gDPPipeSync(D_800D0510++); gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
        func_8004D334(0xEF, 0);
        func_8004D27C((s32)SB->pA8, 0x100, 1);
        func_8004D40C(1);
        y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0, pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; i != n; i++, pp++, y += 0x14) { func_88000EC0(buf1DC, (*(s16 *)(D_88006880 + 0xA)) + i + 1, 1);
            ty = y + 3;
            for (c = 2, s3 = 0x32; c >= 0; c--, s3 += 9) {
                GfxRect_DrawTextured(s3, ty, 8, 0xE, (buf1DC[c] * 8) << 5, 0, 0x400, 0x400, 0);
            } if (D_88234746 == 3) {
                if ((*pp)[0x26] & 1) {
                    for (s2 = 0, s3 = 0xAC; s2 != 5; s2++, s3 += 9) {
                        func_80044424(s3, ty, SB->pA8[0], SB->pA8[1], 0, 0, 0x400, 0x400, 0, 1);
                    }
                } else { func_8004D5B8(0xAC, y + 3, 0, "%05d", *(u16 *)(*pp + 0xE));
                }
            }
        }
        func_80006F70(&D_800D0510, 0, 0, 0x280, 0x1E0); if (D_889041B4 != 4) {
            GfxRect_DrawTextured(0x168, 0x6D, 8, 0xE, (D_88234746 * 8 + 8) << 5, 0, 0x400, 0x400, 0);
            GfxRect_DrawTextured(0x172, 0x6D, 8, 0xE, 0xA00, 0, 0x400, 0x400, 0);
            GfxRect_DrawTextured(0x17C, 0x6D, 8, 0xE, 0x400, 0, 0x400, 0x400, 0);
            if (SB->active != 0) {
                s3 = 0x4E + w * 0; // FAKE
                y = (*(s16 *)(D_88006880 + 0x10));
                w = 0x58; } else {
                s8 m = SB->m;

                y = 0x7D;
                switch (m) {
                case 0: s3 = 0x30;
                    w = 0x1E;
                    break; case 1:
                    s3 = 0x4E;
                    w = 0x58;
                    break;
                default:
                    s3 = 0xA8; s4 = SB->widths[D_88234746];
                    for (s2 = 0; s2 < D_882338A0[D_88234746]; s2++, s4++) { if (m == s2 + (0, 2)) { // FAKE
                            w = *s4;
                            if (s2 < D_882338A4[D_88234746] - 1) {
                                break;
                            }
                        } else if (m < s2 + 2) { w += *s4;
                        } else {
                            s3 += *s4;
                        }
                    }

                }
            }
            func_880009A8(D_880068B4, s3, y, w, 0x14, 3, 3);
        }
        if (D_8823474C != 0) {
            D_8823474C = D_8823474C - 1;
        }
        if (D_8823474D != 0) {
            D_8823474D = D_8823474D - 1;
        } if (D_889041B8 != 0 && --D_889041B8 == 0) { D_880068B8 = 0;
            if (D_88234740[0x12C] != 0) {
                switch (D_88234740[0x12C]) {
                case 1:
                    func_8821E174(1); break;
                case 2:
                    func_8821E174(0);
                    break;
                }
                D_88234740[0x12C] = 0;
            }
        }
    }
}


#endif
