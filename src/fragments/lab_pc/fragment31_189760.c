#include "global.h"
#include "fragment31.h"
#include "47580.h"
#include "3E40.h"
#include "3280.h"
#include "3A00.h"
#include "638E0.h"
#include "44E70.h"
#include "dp_intro.h"
#include "4AAD0.h"
#include "36300.h"
#include "4C2E0.h"
#include "controller.h"
#include "fragment30_globals.h"


extern void func_8821CE40(s32);
extern s32 func_8821BA34(u16, void *);
extern void *Text_GetString(s32, s32);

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
extern s32 D_882345CC;

extern u8 D_8823474D;

struct MemPool3A00;
extern s32 func_8004C4B0(s32);
extern s32 ResourceManager_LoadTextureFile(u16);
extern s32 ResourceManager_GetTexture(s32, s32);
extern s32 Font_MeasureString(s32, s32, const char *);
extern void func_882011E0(void *);
extern void StorageList_Initialize(struct MemPool3A00 *);
extern void func_88A00D0C(void *);
extern void func_88203744(void *);
extern void func_8821DAC0(void *, void *, void *);
extern void Input_SetRepeatController(void *);
extern void func_88200020(u8);
extern void func_882000AC(u8, s16, s16, u16, u16, s32, s32, u8);
extern s32 func_88227224();
extern void func_88001C6C(void *, u16, u8, s16, u8, s16, s16, s16, s16, s16, s32);
extern void func_88000288(void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_88005B60(s32, void (*)(void), void (*)(void), void (*)(void));


void func_88216544(void) {
    s32 i;
    struct MemPool3A00 *pool;

    main_pool_push_state(0x4C495354);
    pool = (struct MemPool3A00 *)(u32)mem_pool_try_init(0x20000, 0);
    D_88234740 = mem_pool_alloc(pool, 0x130);
    ResourceManager_LoadTextureFile(0xC0);
    ResourceManager_LoadTextureFile(0xF3);
    D_88234740->unk_9C = ResourceManager_GetTexture(0xBF, 1);
    D_88234740->unk_A0 = ResourceManager_GetTexture(0xC0, 0);
    D_88234740->unk_A4 = ResourceManager_GetTexture(0xBF, 0);
    D_88234740->unk_A8 = ResourceManager_GetTexture(0xF3, 0);
    ResourceManager_LoadTextureFile(0x1C);
    D_882345CC = ResourceManager_GetTexture(0x1C, 1);
    D_882345D0 = ResourceManager_GetTexture(0x1C, 0);
    func_8004C4B0(0x25);
    D_88234740->unk_24 = (s32)Text_GetString(0xD, 0x18);
    D_88234740->unk_28 = (s32)Text_GetString(0xD, 0x19);
    D_88234740->unk_2C = (s32)Text_GetString(0x25, 4);
    D_88234740->unk_30 = (s32)Text_GetString(0xD, 0x12);
    D_88234740->unk_34 = (s32)Text_GetString(0xD, 0x13);
    D_88234740->unk_40 = (s32)Text_GetString(0xD, 0x1A);
    D_88234740->unk_44 = (s32)Text_GetString(0xD, 2);
    D_88234740->unk_48 = (s32)Text_GetString(0xD, 3);
    D_88234740->unk_4C = (s32)Text_GetString(0xD, 4);
    D_88234740->unk_50 = (s32)Text_GetString(0xD, 6);
    D_88234740->unk_54 = (s32)Text_GetString(0xD, 7);
    D_88234740->unk_58 = (s32)Text_GetString(0xD, 5);
    for (i = 0; i != 4; i++) {
        *(s32 *)((u8 *)D_88234740 + i * 4 + 0x5C) = (s32)Text_GetString(0x25, i + 5);
    }
    D_88234740->unk_78 = (s32)Text_GetString(0xD, 9);
    D_88234740->unk_7C = (s32)Text_GetString(0xD, 0xA);
    D_88234740->unk_80 = (s32)Text_GetString(0xD, 0x1B);
    D_88234740->unk_84 = (s32)Text_GetString(0xD, 8);
    D_88234740->unk_88 = (s32)Text_GetString(0x25, 0x28);
    func_8004C4B0(9);
    func_8004C4B0(0xB);
    func_8004C4B0(0x45);
    func_882011E0(pool);
    StorageList_Initialize(pool);
    func_88A00D0C(pool);
    func_88203744(pool);
    func_8821DAC0(pool, ((u8 *)D_88234740) + 0xC4, ((u8 *)D_88234740) + 0xF8);
    Input_SetRepeatController(D_80087200);
    func_88200020(1);
    func_882000AC(0, 0x28, 0x48, 0x233, 0x17F, (s32)func_88227224, (s32)func_882164E0, 0);
    D_889041B4 = 0;
    D_88234746 = 0;
    D_88234740->unk_00 = 1;
    D_88234740->unk_04 = 1;
    D_88234740->unk_05 = US_JP(0x68, 0x70);
    D_88234740->unk_06 = 0x40;
    D_88234740->unk_07 = 0x40;
    D_88234740->unk_08 = 0x60;
    D_88234740->unk_09 = 0x60;
    D_88234740->unk_0C = 0x30;
    D_88234740->unk_0D = US_JP(0x38, 0x40);
    D_88234740->unk_0E = 0x40;
    D_88234740->unk_0F = 0x40;
    D_88234740->unk_10 = 0x40;
    D_88234740->unk_11 = 0x40;
    D_88234740->unk_12 = 0x40;
    D_88234740->unk_13 = US_JP(0x6A, 0x6C);
    D_88234740->unk_14 = US_JP(0x6A, 0x6C);
    D_88234740->unk_15 = US_JP(0x6A, 0x6C);
    D_88234740->unk_16 = US_JP(0x6A, 0x6C);
    D_88234740->unk_1A = 0x34;
    D_88234740->unk_1B = 0x58;
    D_88234740->unk_1C = 0x68;
    D_88234740->unk_1D = US_JP(0x78, 0x80);
    D_88234740->unk_1E = 0x3C;
    D_8823474A = 0;
    D_88234748 = D_8823474A;
    D_880068B4 = D_880068B8 = 1;
    D_8823474C = 2;
    D_8823474D = 0;
    D_889041B8 = 0;
    D_8823474E = 0;
    D_8823474F = 0;
    D_88234740->unk_94 = Font_MeasureString(4, 1, "9");
    D_88234740->unk_95 = Font_MeasureString(4, 1, "99");
    D_88234740->unk_96 = Font_MeasureString(4, 1, "999");
    *(s8 *)(((u8 *)D_88234740) + 0x12C) = 0;
    func_88001C6C(D_88006880, D_88234744, 0xE, 0x93, 0x14, 0xA,
                  (s32)(480.0f / (f32)Display_GetRefreshRate() + ((480.0f / (f32)Display_GetRefreshRate() > 0.0f) ? 0.5f : -0.5f)),
                  0x38, 0x38, 0xF0C, 0x46);
    func_88000288((u8 *)D_88234740 + 0xAC, 0, 0xFF, 0x64, 0,
                  (s32)((f32)10 * Display_GetRefreshRate() / 60.0f + ((Display_GetRefreshRate() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)),
                  0,
                  (s32)((f32)10 * Display_GetRefreshRate() / 60.0f + ((Display_GetRefreshRate() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)));
    func_88000288((u8 *)D_88234740 + 0xB8, 0, 0xFF, 0, 0,
                  (s32)((f32)10 * Display_GetRefreshRate() / 60.0f + ((Display_GetRefreshRate() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)),
                  0,
                  (s32)((f32)10 * Display_GetRefreshRate() / 60.0f + ((Display_GetRefreshRate() * (f32)10 / 60.0f > 0.0f) ? 0.5f : -0.5f)));
    D_8800EF42 = US_JP(0x17C, 0x178);
    D_8800EF44 = 0x11F;
    func_88005B60(0, D_88000E4C, D_88000E4C, D_88000E4C);
}
/* mkdraft:func_88216544 end */

u8 *func_88216D54(s32 arg0) { switch (arg0) { case 0: case 1: return ((u8 *)D_88234740) + 0xC4; case 2: return ((u8 *)D_88234740) + 0xF8; } }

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
            x = US_JP(168, 160);
            width = ((u8 *)D_88234740) + 5 + arg0 * 7;
            // One source line: as1 orders the loop's sltu after the sll by .loc line.
            while (i + 2 < arg1) { i++; x += *width++; }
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
        result = US_JP(0x58, 0x50);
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
        func_88228F30(US_JP(0x17C, 0x178), 0x11F, func_88216520);
        return;
    }
    if (func_88200D04(7) != 0) {
        func_882295E4(US_JP(0x17C, 0x178), 0x11F, func_88216520);
        return;
    }
    func_88228BCC(US_JP(0x17C, 0x178), 0x11F, func_88216520);
}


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

extern void Audio_PlayCue(s32); extern u8 D_882338A4[];
void func_88216F74(void) { Audio_PlayCue(0x4B); if ((*(u16 *)((u8 *)D_80087200 + 8) & 2) != 0) { D_88234746--; if (D_88234746 < 0) D_88234746 = 3; } else if ((*(u16 *)((u8 *)D_80087200 + 8) & 1) != 0) { D_88234746++; if (D_88234746 >= 4) D_88234746 = 0; } if (D_882338A4[D_88234746] + 1 < ((s8 *)D_88234740)[4]) ((u8 *)D_88234740)[4] = D_882338A4[D_88234746] + 1; }



extern s32 func_88202158(u8 *, s32);

extern void func_8822C374(s32);

extern void func_882033B0(u8 *, u8 *);

extern void func_88003A00(u8 *);

extern void func_880020CC(u8 *);


extern void func_882215A8(u8, s16);

extern void func_88221F54(s8, s8);


extern void func_8822AA9C(void *);

extern s32 Item_IsMail(u8);

extern s32 func_8800005C(void);

extern s32 func_88203FB4(void);

extern void func_8821E13C(s32);


extern void func_88903B00(void);

extern void LabPC_OpenMessageDialog(s8 *, s16, s16, s32, u8, u8, u8, u8, u8, s32 *, s32 *, s32 *, void (*)(void));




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
                    if(D_882347B4) {Audio_PlayCue(311);func_8821C39C();}
                    else {Audio_PlayCue(72);func_88216E80();}
                } else func_880020CC(D_88006880);
                goto mode0_done;
            }
            if(*(u16 *)((u8 *)D_80087200+8)&3)func_88216F74();
            if(*(s32 *)D_88234740) {
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                    if(D_88234744==0)Audio_PlayCue(73);
                    else {
                        Audio_PlayCue(71);D_882345F4=entry;
                        D_88234740->unk_98=*(s16 *)(D_88006880+8);
                        func_882215A8(entry[8],*(s16 *)(D_88006880+16));
                    }
                    goto mode0_done;
                }
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&16)) {Audio_PlayCue(309);func_88216EFC(NULL);goto mode0_done;}
                idle=(*(s16 *)(D_88006880+8)==0)?one:0; if(idle) {
                    idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x800)) {Audio_PlayCue(309);func_88216EFC(NULL);((u8 *)D_88234740)[4]=one;goto mode0_done;}
                }
                func_880020CC(D_88006880);
            } else {
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&32)) {Audio_PlayCue(309);func_88216EFC((void *)1);goto mode0_done;}
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && D_88234740->unk_04==1 && (*(u16 *)((u8 *)D_80087200+8)&0x400)) {
                    Audio_PlayCue(309);func_88216EFC((void *)1);
                    *(s16 *)(D_88006880+16)=*(s16 *)(D_88006880+18);goto mode0_done;
                }
                idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                    if(D_88234740->unk_04==0) {Audio_PlayCue(72);func_88216E80();}
                    else {Audio_PlayCue(71);func_88221F54(D_88234746,D_88234740->unk_04);}
                    goto mode0_done;
                }
                func_880020CC(D_88006880);
                key=Input_GetRepeatedDPad();
                switch(key) {
                case 512:
                    Audio_PlayCue(70);(D_88234740->unk_04)--;
                    if(D_88234740->unk_04<0)((u8 *)D_88234740)[4]=D_882338A4[D_88234746]+1;
                    goto mode0_done;
                case 256:
                    Audio_PlayCue(70);(D_88234740->unk_04)++;
                    if(D_882338A4[D_88234746]+1<D_88234740->unk_04)((u8 *)D_88234740)[4]=0;
                    goto mode0_done;
                }
            }
            goto mode0_done;
mode0_done:
            goto finish;
        case 1:
            idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x4000)) {Audio_PlayCue(72);func_8822AA9C(NULL);goto mode1_done;}
            idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                if(D_88234740->unk_98==*(s16 *)(D_88006880+8) || (entry[38]&1)) {Audio_PlayCue(73);goto mode1_done;}
                first=Item_IsMail(D_882345F4[9]);
                second=Item_IsMail(entry[9]);
                first_kind=(**(u8 ***)D_882345F4)[8];
                second_kind=(**(u8 ***)entry)[8];
                if(func_8800005C()==0 && ((first && second_kind==1) || (second && first_kind==1))) {
                    Audio_PlayCue(71);
                    LabPC_OpenMessageDialog(Text_GetString(31,15),US_JP(380, 376),287,4,255,170,140,2,1,&D_880068B4,&D_880068B8,(s32 *)func_88903B00,D_88000E4C);
                    goto mode1_done;
                }
                if(func_8800005C()!=0 && ((first && second_kind!=2) || (second && first_kind!=2))) {
                    Audio_PlayCue(71);
                    LabPC_OpenMessageDialog(Text_GetString(31,16),US_JP(380, 376),287,4,255,170,140,2,1,&D_880068B4,&D_880068B8,(s32 *)func_88903B00,D_88000E4C);
                    goto mode1_done;
                }
                if(func_8800005C()==0 && func_88203FB4()==0 &&
                    ((first_kind==2 && second_kind!=2 && first==0 && second==1) ||
                     (first_kind!=2 && second_kind==2 && first==1 && second==0))) {
                    Audio_PlayCue(71);
                    LabPC_OpenMessageDialog(Text_GetString(31,17),US_JP(380, 376),287,4,255,170,140,2,1,&D_880068B4,&D_880068B8,(s32 *)func_88903B00,D_88000E4C);
                    goto mode1_done;
                }
                request=Util_Malloc(12);
                *(u8 **)request=D_882345F4;
                *(u8 **)(request+4)=entry;
                difference=D_88234740->unk_98-*(s16 *)(D_88006880+10);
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
                Audio_PlayCue(72);func_8821E13C(0);D_88234740->unk_12C=2;goto mode3_done;
            }
            if(*(u16 *)((u8 *)D_80087200+8)&3)func_88216F74();
            idle=(*(s16 *)D_88006880==0 && *(s32 *)(D_88006880+4)==0 && *(s16 *)(D_88006880+34)==0)?one:0; if(idle && (*(u16 *)((u8 *)D_80087200+8)&0x8000)) {
                if(func_88202FD4(entry,D_88234620)==0)Audio_PlayCue(73);
                else {Audio_PlayCue(71);D_882345F4=entry;func_8821E13C(1);D_88234740->unk_12C=1;}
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

void func_88000EC0(s8 *, s16, s32);
s32 func_88216D98(s8, s8);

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
        Font_PrintfAligned(temp_s2, arg1 + 2, 2, Text_GetString(0x25, 0x82));
        return;
    }
    func_88000EC0((s8 *) &sp48, arg2, 0);
    var_s0 = 2;
    var_s1 = (s8 *) &sp48 + 2;
    do {
        temp_v0 = *var_s1;
        if (temp_v0 >= 0) {
            Font_DrawChar(temp_s2 - M2C_FIELD((((u8 *)D_88234740) + var_s0), u8 *, 0x94), arg1 + 2, temp_v0 + 0x30);
        }
        var_s0 -= 1;
        var_s1 -= 1;
    } while (var_s0 >= 0);
}
extern void func_880006E0(Color88217F70 *);
extern s32 Font_MeasureString(s32, s32, const char *);
extern s32 Font_DrawString(u8 *, s32, s32, const char *, s32);
extern void *Text_GetString(s32, s32);
void StorageList_DrawCategoryLabel(s16 x, s16 y, u8 category, u8 ordinal, u8 alpha) {
    const char *text;
    if (alpha == 0) return;
    if (alpha == 255) {
        func_880006E0((Color88217F70 *)&D_88233700[category]);
    } else {
        Font_SetEnvColor(D_88233700[category].r, D_88233700[category].g,
                     D_88233700[category].b, alpha);
    }
    if (category == 0) {
        Font_DrawString((u8 *)D_8800687C, x + US_JP(11, 5), y + 2, (const char *)Text_GetString(37, 9), 1);
    } else {
        text = (const char *)Text_GetString(37, category + 9);
        x += US_JP(11, 5);
        y += 2;
        Font_DrawString((u8 *)D_8800687C, x, y, text, 1);
        x += Font_MeasureString(4, 1, text);
        x += Font_MeasureString(4, 1, " ");
#ifdef VERSION_JP
        Font_DrawChar(x, y, ordinal + 49);
#else
        if (ordinal + 1 >= 10) {
            Font_DrawChar(x, y, 49);
            Font_DrawChar(x + ((u8 *)D_88234740)[148], y, ordinal + 39);
        } else {
            Font_DrawChar(x, y, ordinal + 49);
        }
#endif
    }
}

extern Color88217F70 *func_88000510(Color88217F70 *, s8);
extern void func_880006E0(Color88217F70 *);
void func_88217F70(s16 x, s16 y, u8 move, u8 alpha) {
    Color88217F70 color;

    if (alpha == 0 || move == 0) {
        return;
    }
    func_88000510(&color, move == 252 ? 0 : Move_GetType(move));
    if (alpha == 255) {
        func_880006E0(&color);
    } else {
        Font_SetEnvColor(color.red, color.green, color.blue, alpha);
    }
    Font_DrawString((u8 *)D_8800687C, x + 5, y + 2, (const char *)(move == 252 ? Text_GetString(0x45, 0x13) : Move_GetName(move)), 1);
}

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

s16 Envelope_Advance(void *);
s32 Font_SetLetterSpacing(s32);
s32 Texture_Draw(s32, s32, s32, s32, s32);
s32 Texture_LoadBlock(void *);
s32 Texture_LoadMultiBlock(void *, s32, s32);
s32 TextureFont_Begin(s32, s32);
void TextureFont_SetSpacing(s32);
void TextureFont_Printf(s32, s32, s32, void *, ...);
void * Item_GetName(u8);
u8 Pokemon_GetType1(u8);
u8 Pokemon_GetType2(u8);
s32 Pokemon_IsShinyDvs(s32);
u8 Pokemon_GetPokerusState(u8);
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






extern u16 D_88234758;


#define GX(a, b) { gx = D_800D0510++; gx->words.w0 = (a); gx->words.w1 = (b); }
#define GW(a, b) { Gfx *_g = (Gfx *)(D_800D0510++); _g->words.w0 = (a); _g->words.w1 = (b); }
extern u8 D_88233B6C, D_88233B6D, D_88233B6E, D_88233B6F, D_88233B70, D_88233B71, D_88233B72, D_88233B73, D_88233B74, D_88233B75, D_88233B76, D_88233B77;
#define FILLCOLS(a, b, c) ((((c) >> 2) & 0x3E) | (((a) << 8) & 0xF800) | (((b) << 3) & 0x7C0) | 1)
#define FILLCOLD(k) (((D_88233B60[(k)] << 8) & 0xF800) | ((D_88233B60[(k) + 1] << 3) & 0x7C0) | ((D_88233B60[(k) + 2] >> 2) & 0x3E) | 1)
#define RND(W) ((s32)(Texture_GetWidth(D_8800ECC4) * 1024.0f / (W) + ((Texture_GetWidth(D_8800ECC4) * 1024.0f / (W)) > 0.0f ? 0.5f : -0.5f)))
#define RND2(W) ((s32)(1024.0f * Texture_GetWidth(D_8800ECC4) / (W) + ((Texture_GetWidth(D_8800ECC4) * 1024.0f / (W)) > 0.0f ? 0.5f : -0.5f)))
#define FILLCOL(c) ((((c)[0] << 8) & 0xF800) | (((c)[1] << 3) & 0x7C0) | (((c)[2] >> 2) & 0x3E) | 1)

#define TRF(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(yh, 0, 12) | (_SHIFTL(G_TEXRECTFLIP, 24, 8) | _SHIFTL(xh, 12, 12))); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); gImmp1(pkt, G_RDPHALF_1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF_2, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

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
    Color_RGB8 col;
    s32 c;
    s16 ty;
    s8 buf1DC[8];

    if (D_880068B8 != 0) {
        if (*(s32 *)(D_88234564 + 0x1C) != 2) {
            func_882001E8();
            func_882052F8();
            gSPDisplayList(D_800D0510++, D_80094E38); Texture_LoadMultiBlock(D_8800ECC0, 0x80, 1);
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
            GX(US_JP(0xF629C6A8, 0xF627C6A8), US_JP(0x2981F4, 0x2781F4)); if (D_889041B4 == 3) {
                GX(0xF63F0248, 0xC0244);
            } else {
                gDPFillRectangle(D_800D0510++, 48, 145, 591, 146); }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60) << 16) | FILLCOL(D_88233B60)); if (pp) { } // FAKE
            if (D_889041B4 != 3) {
                if (SB->active == 0 || !(s0 = ((*(s16 *)(D_88006880 + 0xA)) == 0 && (*(s16 *)(D_88006880 + 0x22)) == 0) ? 0 : 1)) { gDPFillRectangle(D_800D0510++, 78, 125, US_JP(165, 157), 144);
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
                        gDPFillRectangle(D_800D0510++, 78, r0, US_JP(165, 157), r1);
                    }
                }
            } else {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) { if ((s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144); } s3 += *s4; } }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 3) << 16) | FILLCOL(D_88233B60 + 3));
            if (SB->active != 0) {
                y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
                for (i = 0; i != n; i++, y += 0x14) {
                    func_882180C4(i, y, &r0, &r1);
                    if ((((*(s16 *)(D_88006880 + 0xA)) + i) & 1) == 0) { gDPFillRectangle(D_800D0510++, 78, r0, US_JP(165, 157), r1);
                    } else {
                        gDPFillRectangle(D_800D0510++, 48, r0, 77, r1); }
                }
            } else {
                gDPFillRectangle(D_800D0510++, 48, 125, 77, 144);
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) { if (!(s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144);
                    }
                    s3 += *s4;
                }
            }
            gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 6) << 16) | (FILLCOL(D_88233B60 + 6) + c * 0)); // FAKE
            if ((SB->active != 0 && (s0 = (*(s16 *)(D_88006880 + 0xA) == 0 && *(s16 *)(D_88006880 + 0x22) == 0) ? 0 : 1)) || D_889041B4 == 3) {
                gDPFillRectangle(D_800D0510++, 78, 125, US_JP(165, 157), 144); }
            if (SB->active != 0) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) { if ((s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144);
                    } s3 += *s4;
                }
            } else {
                y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0; i != n; i++, y += 0x14) {
                    func_882180C4(i, y, &r0, &r1); if ((((*(s16 *)(D_88006880 + 0xA)) + i) & 1) == 0) {
                        gDPFillRectangle(D_800D0510++, 48, r0, 77, r1); } else {
                        gDPFillRectangle(D_800D0510++, 78, r0, US_JP(165, 157), r1); }
                }
            } gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 9) << 16) | FILLCOL(D_88233B60 + 9));
            if (SB->active != 0) {
                gDPFillRectangle(D_800D0510++, 48, 125, 77, 144);
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) { if (!(s2 & 1) && func_88218064(s3, *s4, &r3, &r2)) {
                        gDPFillRectangle(D_800D0510++, r3, 125, r2, 144); }
                    s3 += *s4; }
            } else {
                y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0; i != n; i++, y += 0x14) {
                    func_882180C4(i, y, &r0, &r1);
                    if ((((*(s16 *)(D_88006880 + 0xA)) + i) & 1) != 0) {
                        gDPFillRectangle(D_800D0510++, 48, r0, 77, r1); } else {
                        gDPFillRectangle(D_800D0510++, 78, r0, US_JP(165, 157), r1); }
                }
            } }
        if (D_889041B4 == 3) {
            Gfx_SetScissorRect(&D_800D0510, US_JP(0xA8, 0xA0), 0x93, US_JP(0x55, 0x5D), 0x118);
        } else {
            Gfx_SetScissorRect(&D_800D0510, US_JP(0xA8, 0xA0), 0x93, US_JP(0x1A8, 0x1B0), 0x118);
        } gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 12) << 16) | FILLCOL(D_88233B60 + 12));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) {
    if (s3) { } // FAKE
                    if (!(s2 & 1) && !(((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) {
                        func_88001144(s3, y, *s4, 0x14, 0x300000);
                    }
                    s3 += *s4;
                }
            } gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 15) << 16) | FILLCOL(D_88233B60 + 15));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) { s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) { if (!(s2 & 1) && (((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) {
                        func_88001144(s3, y, *s4, 0x14, 0x300000); }
                    s3 += *s4;
                }
            }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 18) << 16) | FILLCOL(D_88233B60 + 18));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) { if ((s2 & 1) && !(((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) {
                        func_88001144(s3, y, *s4, 0x14, 0x300000);
                    } s3 += *s4; } }
            gDPPipeSync(D_800D0510++);
            gDPSetFillColor(D_800D0510++, (FILLCOL(D_88233B60 + 21) << 16) | FILLCOL(D_88233B60 + 21));
            y = 0x93 - (*(s16 *)(D_88006880 + 0x22));
            for (i = 0; i != n; i++, y += 0x14) {
                s4 = SB->widths[D_88234746];
                for (s2 = 0, s3 = US_JP(0xA8, 0xA0); s2 < D_882338A0[D_88234746]; s2++, s4++) {
                    if ((s2 & 1) && (((*(s16 *)(D_88006880 + 0xA)) + i) & 1)) { func_88001144(s3, y, *s4, 0x14, 0x300000);
                    } s3 += *s4; }
            }
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0); if (D_889041B4 == 1) {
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
                gDPFillRectangle(D_800D0510++, 78, r0, US_JP(165, 157), r1); gDPFillRectangle(D_800D0510++, s3, r0, func_88216E28(3, 5) + s3 - 1, r1);
            }
        }
        func_88005C7C();
        if (D_889041B4 != 4) {
            gSPDisplayList(D_800D0510++, D_80094E38);
            Texture_LoadBlock(D_8800ECC4);
            Texture_LoadMultiBlock(D_8800ECC0, 0x80, 1);
            Texture_LoadMultiBlock(D_8800ECC8, 0x100, 2); func_88002C2C(0xDC, 0xDC, 0xB4); if (D_8823474C != 0 || D_8823474D != 0) {
                if (D_8823474D != 0) {
                    Gfx_SetScissorRect(&D_800D0510, 0x223, 0x4F, SB->pA0[0], (u16)SB->pA0[1]);
                }
                GfxRect_DrawTextured(0x2D, 0x4D, 0x226, 0x1C, 0, 0, RND2(550.0f), 0, 0);
                if (D_8823474D != 0) {
                    Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0);
                } } GfxRect_DrawTextured(0x32, 0x6E, US_JP(0x73, 0x6B), 0xD, 0, 0, RND2(US_JP(115.0f, 107.0f)), 0, 0);
            GfxRect_DrawTextured(US_JP(0xA9, 0xA1), 0x6E, US_JP(0x1A5, 0x1AD), 0xD, 0, 0, RND2(US_JP(421.0f, 429.0f)), 0, 0);
            GfxRect_DrawTextured(0x32, 0x1AD, US_JP(0x73, 0x6B), 0xD, 0, 0, RND2(US_JP(115.0f, 107.0f)), 0, 0);
            if (D_889041B4 == 3) {
                Gfx_SetScissorRect(&D_800D0510, US_JP(0xA7, 0x9F), 0x1AB, US_JP(0x56, 0x5E), 0x11); }
            GfxRect_DrawTextured(US_JP(0xA9, 0xA1), 0x1AD, US_JP(0x1A5, 0x1AD), 0xD, 0, 0, RND2(US_JP(421.0f, 429.0f)), 0, 0);
            if (D_889041B4 == 3) {
                Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0);
            } func_88002BA0(0xDC, 0xDC, 0xB4);
            func_88002CB8(0x28, 0x48, 0x233, 0x17F);
            func_88002EC0(0x2D, 0x69, 0x226, 0x156, 3); func_88002EC0(0x30, 0x6C, US_JP(0x77, 0x6F), 0x11, 2);
            func_88002EC0(US_JP(0xA7, 0x9F), 0x6C, US_JP(0x1A9, 0x1B1), 0x11, 2);
            func_88002EC0(0x30, 0x1AB, US_JP(0x77, 0x6F), 0x11, 2); if (D_889041B4 == 3) {
                Gfx_SetScissorRect(&D_800D0510, US_JP(0xA7, 0x9F), 0x1AB, US_JP(0x56, 0x5E), 0x11); }
            func_88002EC0(US_JP(0xA7, 0x9F), 0x1AB, US_JP(0x1A9, 0x1B1), 0x11, 2);
            if (D_889041B4 == 3) { Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0);
                func_88002CB8(0xFD, 0x7C, 0x156, 0x146);
            }
            gDPPipeSync(D_800D0510++); gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
            if (D_8823474C != 0) {
                s32 w;

                Texture_Draw(0x37, 0x4F, D_8800ECCC, 0, 0);
                Texture_LoadBlock((s32)SB->pA4);
                GfxRect_DrawTextured(0x55, 0x52, SB->pA4[0], SB->pA4[1], -0x10, -0x10, 0x400, 0x400, 0); w = Font_MeasureString(8, 1, Text_GetString(0x25, 1));
                TRF(D_800D0510++, (w + 0x6A) << 2, 0x56 << 2,
                                        ((u16)SB->pA4[1] + w + 0x6A) << 2,
                                        ((u16)SB->pA4[0] + 0x56) << 2, 0, 0xFFF0, 0xFFF0, 0x400, 0x400); Texture_Draw((u16)SB->pA4[1] + w + 0x6E, 0x4F, D_8800ECD0, 0, 0);
            } Texture_Draw(0x37, 0x7F, SB->x9C, 0, 0); Texture_LoadBlock(D_8800ECFC); Texture_LoadMultiBlock(D_8800ED04, 0x20, 1); Texture_LoadMultiBlock(D_8800ED00, 0x40, 2); func_88000C2C((u16)(((*(s16 *)(D_88006880 + 0xA)) == 0 && (*(s16 *)(D_88006880 + 0x22)) == 0) ? 0 : 1), US_JP(0x53, 0x4F), 0x70, US_JP(0x63, 0x5F), 0x70, (((*(u16 *)(D_88006880 + 0xC)) - (*(u8 *)(D_88006880 + 0xE))) == (*(s16 *)(D_88006880 + 0xA))) ? 0 : 1, US_JP(0x63, 0x5F), 0x1AF, US_JP(0x75, 0x71), 0x1AF); gDPPipeSync(D_800D0510++);
            switch (D_889041B4) { case 1: case 2:
                gDPSetEnvColor(D_800D0510++, 100, 100, 100, 255);
                break;
            default: gDPSetEnvColor(D_800D0510++, 255, 255, 0, 255);
                break;
            }
            func_88000A5C(US_JP(0xAC, 0xA8), 0x70, 4);
            func_88000A5C(0x23D, 0x70, 5);
            func_88000A5C(US_JP(0xAC, 0xA8), 0x1AF, 4);
            if (D_889041B4 != 3) { func_88000A5C(0x23D, 0x1AF, 5);
            }
            if (D_8823474C != 0 || D_8823474D != 0) { if (D_882347B4 != 0) {
                    gDPPipeSync(D_800D0510++);
                    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
                    GW(0xE200001C, 0x504240);
                    Texture_Draw(0x223, 0x4F, (s32)SB->pA0, 0, 0);
                    gSPDisplayList(D_800D0510++, D_80094E00); Texture_Draw(0x22B, 0x4F, D_8800ECD8, 0, 0x200000); }
                if (D_8823474C != 0) {
                    if (D_882347B4 == 0) { gSPDisplayList(D_800D0510++, D_80094E00);
                    }
                    s0 = Font_MeasureString(8, 1, Text_GetString(0x25, 2)) >> 1;
                    Texture_Draw(0x172 - s0, 0x4F, D_8800ECE8, 2, 0x200000);
                    Texture_Draw(s0 + 0x17A, 0x4F, D_8800ECEC, 0, 0x200000);
                }
            } gSPDisplayList(D_800D0510++, D_80094F50);
        }
        Font_ResetDrawState();
        func_880006BC(&D_88005FA0);
        if (D_8823474C != 0) {
            Font_SetActive(8, 1);
            Font_DrawString(D_8800687C, 0x66, 0x51, Text_GetString(0x25, 1), 1); Font_DrawAlignedText(0x176, 0x51, 1, Text_GetString(0x25, 2));
        }
        Font_SetActive(4, 1); if (D_889041B4 != 4) {
            Font_DrawAlignedText(US_JP(0x7A, 0x76), 0x7F, 1, Text_GetString(0x25, 3));
            s3 = US_JP(0xA8, 0xA0); if (D_889041B4 == 3) { Gfx_SetScissorRect(&D_800D0510, 0x30, 0x7D, 0xCD, 0x12E);
            } s4 = SB->widths[D_88234746];
            for (s2 = 0; s2 < D_882338A0[D_88234746]; s2++, s4++) { Font_DrawAlignedText((*s4 >> 1) + s3, 0x7F, 1, SB->vals[D_88234746][s2]);
                s3 += *s4;
            }
        }
        switch (D_889041B4) {
        case 3: Gfx_SetScissorRect(&D_800D0510, 0x30, 0x93, 0xCD, 0x118);
            break;
        case 4:
            Gfx_SetScissorRect(&D_800D0510, US_JP(0xA8, 0xA0), 0x93, US_JP(0x1A8, 0x1B0), 0x118);
            break;
        default:
            Gfx_SetScissorRect(&D_800D0510, 0x30, 0x93, 0x220, 0x118);
            break;
        } if ((u32)n >= D_88234744) {
            n = D_88234744;
        } y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; for (i = 0; i != n; i++, pp++, y += 0x14) { if (r0) { } // FAKE
            s5 = *pp; s2 = 0; s3 = US_JP(0xA8, 0xA0);
            if ((*pp)[0x26] & 1) { // FAKE
                s0 = 0xFD; } else { s0 = s5[8];
            } if ((D_889041B4 == 1 && (s5[0x26] & 1)) || (D_889041B4 == 3 && D_88234740->unk_12C == 0 && func_88202FD4(s5, D_88234620) == 0)) { func_880006E0(Color_SetRGB(&col, 150, 150, 150));
            } else if (D_88234758 & 0x20) {
                if (s5[0x25] < ((u8 *)&D_88234758)[0x1C]) { func_880006E0(D_8823370C);
                } else if (((u8 *)&D_88234758)[0x1D] < s5[0x25]) { func_880006E0(D_8823370F);
                } else {
                    func_880006E0(&D_88005FA0);
                } } else {
                func_880006E0(&D_88005FA0); }
            Font_SetLetterSpacing(1);
            s6 = y + 2; Font_DrawString(D_8800687C, US_JP(0x52, 0x50), s6, Species_GetName(s0), 1); switch (D_88234746) { case 0:
            case 1:
            case 3:
                func_880006E0(&D_88005FA0);
                break;
            case 2: Font_SetLetterSpacing(0);
                break;
            } s4 = SB->widths[D_88234746];
            for (; s2 < D_882338A0[D_88234746]; s2++, s4++) {
                u8 *q;

                q = s5 + 8;
                switch (D_88234746) {
                case 0: {
                    StE4 stE4; s32 z;

                    switch (s2) { case 0:
                        Font_DrawString(D_8800687C, s3 + US_JP(0xE, 0x12), s6, s5 + 0x3C, 1);
                        break; case 1: if (!(q[0x1E] & 1) && q[0] != 0xFC) {
                            s1 = func_80064474(q[0], *(u16 *)(q + 0x16));
                            if (s1 != 0) {
                                Font_DrawAlignedText((*s4 >> 1) + s3, s6, 1, Text_GetString(0xD, s1 + 0x1C));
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
                            s1 = Pokemon_GetType1(q[0]); }
                        func_880006E0(func_88000510(&col, (s8)s1)); Font_DrawString(D_8800687C, s3 + 0x11, s6, (q[0] == 0xFC) ? Text_GetString(0xC, 9) : Type_GetName(s1 & 0xFF), 1); break; case 4:
                        if (!(q[0x1E] & 1) && q[0] != 0xFC) {
                            s1 = Pokemon_GetType2(q[0]);
                            if (s1 != Pokemon_GetType1(q[0])) {
                                func_880006E0(func_88000510(&col, (s8)s1));
                                Font_DrawString(D_8800687C, s3 + 0x11, s6, Type_GetName(s1 & 0xFF), 1);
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
                        { s32 t = (q[0x1E] & 1) ? Text_GetString(0x25, 0x29) : (s32)(q + 0x40); Font_DrawString(D_8800687C, s3 + US_JP(0xF, 0x9), s6, t, 1); }
                        break; case 2:
                        if (!(q[0x1E] & 1)) { s1 = (u8)(q[0x1C] / 50);
                            func_880006E0(D_882338A8 + s1 * 3); Font_SetLetterSpacing(0); Font_DrawString(D_8800687C, s3 + US_JP(7, 4), s6, Text_GetString(0x25, s1 + 0x42), 1);
                            Font_SetLetterSpacing(1);
                        }
                        break;
                    case 3:
                        if (!(q[0x1E] & 1) && q[1] != 0 && func_88005CC0(0xE, s5) == 0) {
                            func_880006E0(&D_88005FA0); Font_DrawString(D_8800687C, s3 + 5, s6, Item_GetName(q[1]), 1); }
                        break;
                    } break;
                }
                s3 += *s4;
            }
        }
        func_88005F08(); Font_EndDraw();
        gDPPipeSync(D_800D0510++);
        GX(0xE200001C, 0xF0A7008);
        GW(0xE3000C00, 0);
        if (D_88234746 == 3) {

            f32 f; u8 **pq; Color_RGB8 colAC;

            if (func_880032C4() == 0 || D_889041B4 == 1 || D_889041B4 == 2) {
                s3 = Envelope_Advance(SB->envAC) & 0xFF; s0 = Envelope_Advance(SB->envB8) & 0xFF; } else { s3 = SB->envAC[3]; s0 = SB->envB8[3];
            } f = s0 * 120.0f / 255.0f;
            Color_SetRGB(&colAC, s0, (s32)(f + (0.0f < f ? 0.5f : -0.5f)) & 0xFF, 0);
            Texture_LoadMultiBlock(D_8800ECF4, 0x40, 1);
            Texture_LoadMultiBlock(D_8800ECF8, 0x80, 2);
            gDPSetEnvColor(D_800D0510++, s3, s3, 0, 0xFF); y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0, pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; i != n; i++, y += 0x14, pp++) { if (!((*pp)[0x26] & 1) && Pokemon_IsShinyDvs(*(u16 *)(*pp + 0x1E)) != 0) {
                    GfxRect_DrawTexturedTile(0x220, y + 4, *(s16 *)D_8800ECF4, *(s16 *)(D_8800ECF4 + 2), 0, 0, 0x400, 0x400, 0, 1);
                } } if (D_8800ECF4) { } /* FAKE */ gDPPipeSync(D_800D0510++); GW(0xFC309661, 0x552EFF7F); gDPSetPrimColor(D_800D0510++, 0, 0, 255, 120, 0, 255); y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0, pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; i != n; i++, y += 0x14, pp++) { if (!((*pp)[0x26] & 1)) { s32 k = Pokemon_GetPokerusState((*pp)[0x28]);

                    switch (k) { case 1: case 2: gDPPipeSync(D_800D0510++); if (k == 1) { gDPSetEnvColor(D_800D0510++, colAC.r, colAC.g, colAC.b, 0xFF);
                        } else {
                            gDPSetEnvColor(D_800D0510++, 0, 0, 0, 255);
                        } GfxRect_DrawTexturedTile(0x234, y + 3, *(s16 *)D_8800ECF8, *(s16 *)(D_8800ECF8 + 2), 0, 0, 0x400, 0x400, 0, 2); }
                } }
            gDPPipeSync(D_800D0510++); GW(0xFC129A25, 0xFF37FFFF);
        }
        gDPPipeSync(D_800D0510++); gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
        TextureFont_Begin(0xEF, 0);
        Texture_LoadMultiBlock((s32)SB->pA8, 0x100, 1);
        TextureFont_SetSpacing(1);
        y = 0x93 - (*(s16 *)(D_88006880 + 0x22)); for (i = 0, pp = (*(s16 *)(D_88006880 + 0xA)) + (u8 **)D_88234750; i != n; i++, pp++, y += 0x14) { func_88000EC0(buf1DC, (*(s16 *)(D_88006880 + 0xA)) + i + 1, 1);
            ty = y + 3;
            for (c = 2, s3 = 0x32; c >= 0; c--, s3 += 9) {
                GfxRect_DrawTextured(s3, ty, 8, 0xE, (buf1DC[c] * 8) << 5, 0, 0x400, 0x400, 0);
            } if (D_88234746 == 3) {
                if ((*pp)[0x26] & 1) {
                    for (s2 = 0, s3 = US_JP(0xAC, 0xA4); s2 != 5; s2++, s3 += 9) {
                        GfxRect_DrawTexturedTile(s3, ty, SB->pA8[0], SB->pA8[1], 0, 0, 0x400, 0x400, 0, 1);
                    }
                } else { TextureFont_Printf(US_JP(0xAC, 0xA4), y + 3, 0, "%05d", *(u16 *)(*pp + 0xE));
                }
            }
        }
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0); if (D_889041B4 != 4) {
            GfxRect_DrawTextured(0x168, 0x6D, 8, 0xE, (D_88234746 * 8 + 8) << 5, 0, 0x400, 0x400, 0);
            GfxRect_DrawTextured(0x172, 0x6D, 8, 0xE, 0xA00, 0, 0x400, 0x400, 0);
            GfxRect_DrawTextured(0x17C, 0x6D, 8, 0xE, 0x400, 0, 0x400, 0x400, 0);
            if (SB->active != 0) {
                s3 = 0x4E;
                y = (*(s16 *)(D_88006880 + 0x10));
                w = US_JP(0x58, 0x50); } else {
                s8 m = SB->m;

                y = 0x7D;
                switch (m) {
                case 0: s3 = 0x30;
                    w = 0x1E;
                    break; case 1:
                    s3 = 0x4E;
                    w = US_JP(0x58, 0x50);
                    break;
                default:
                    s3 = US_JP(0xA8, 0xA0); s4 = SB->widths[D_88234746];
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
            if (D_88234740->unk_12C != 0) {
                switch (D_88234740->unk_12C) {
                case 1:
                    func_8821E174(1); break;
                case 2:
                    func_8821E174(0);
                    break;
                }
                D_88234740->unk_12C = 0;
            }
        }
    }
}


