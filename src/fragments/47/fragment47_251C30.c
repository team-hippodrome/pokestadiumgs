#include "global.h"


#ifdef VERSION_US

extern void func_8600B610(void);
extern s32 func_87F04314(s16, s8, s8, s32, s8, s8, s8, s8, s8, void *, void *, void *);
void func_8600B610(void) {
    *(s32 *)(D_8600DE30 + 0x0) = 6;
    *(f64 *)(D_8600DE30 + 0x8) = 1.0;
    *(f64 *)(D_8600DE30 + 0x10) = 100.0;
    *(f64 *)(D_8600DE30 + 0x50) = 2.0;
    *(f64 *)(D_8600DE30 + 0x18) = 500.0;
    *(f64 *)(D_8600DE30 + 0x20) = *(f64 *)(D_8600DE30 + 0x10) * 6000.0 / *(f64 *)(D_8600DE30 + 0x8);
    *(f64 *)(D_8600DE30 + 0x290) = *(f64 *)(D_8600DE30 + 0x10) * 7000.0 / *(f64 *)(D_8600DE30 + 0x8);
    *(f64 *)(D_8600DE30 + 0x298) = *(f64 *)(D_8600DE30 + 0x10) * 20000.0 / *(f64 *)(D_8600DE30 + 0x8);
    *(f64 *)(D_8600DE30 + 0x2A0) = *(f64 *)(D_8600DE30 + 0x10) * 80000.0 / *(f64 *)(D_8600DE30 + 0x8);
    *(f64 *)(D_8600DE30 + 0x30) = *(f64 *)(D_8600DE30 + 0x10) * 2600000.0 / *(f64 *)(D_8600DE30 + 0x8);
    *(f64 *)(D_8600DE30 + 0x28) = *(f64 *)(D_8600DE30 + 0x10) * 160.0 / *(f64 *)(D_8600DE30 + 0x8);
    *(f64 *)(D_8600DE30 + 0x80) = 20000.00;
    *(f64 *)(D_8600DE30 + 0x88) = 0.5;
    *(f64 *)(D_8600DE30 + 0x90) = 0.2;
    *(f64 *)(D_8600DE30 + 0x98) = 67.0;
    *(f64 *)(D_8600DE30 + 0xA0) = 0.0;
    *(f64 *)(D_8600DE30 + 0x60) = 0.00;
    *(f64 *)(D_8600DE30 + 0xA8) = 160.00;
    *(f64 *)(D_8600DE30 + 0xB0) = 800.0;
    *(f64 *)(D_8600DE30 + 0xB8) = 4000.0;
    *(f64 *)(D_8600DE30 + 0xC8) = 1.5;
    *(f64 *)(D_8600DE30 + 0xC0) = 0.4;
    *(f64 *)(D_8600DE30 + 0xE0) = 0.25;
    *(f64 *)(D_8600DE30 + 0xF8) = 135.0;
    *(f64 *)(D_8600DE30 + 0x100) = 85.0;
    *(f64 *)(D_8600DE30 + 0x108) = 10.0;
    *(f64 *)(D_8600DE30 + 0x110) = 90.0;
    *(f64 *)(D_8600DE30 + 0xE8) = 1.2;
    *(f64 *)(D_8600DE30 + 0xF0) = 0.5;
    *(f64 *)(D_8600DE30 + 0x118) = 3.0;
    *(f64 *)(D_8600DE30 + 0x70) = 3400.0;
    *(f64 *)(D_8600DE30 + 0x78) = 10000.0;
    *(f64 *)(D_8600DE30 + 0xD8) = 5.0;
    *(f64 *)(D_8600DE30 + 0x58) = 0.3;
    *(f64 *)(D_8600DE30 + 0x40) = 300.0;
    *(f64 *)(D_8600DE30 + 0x48) = 27.0;
    *(f64 *)(D_8600DE30 + 0x38) = 1.4;
    *(f64 *)(D_8600DE30 + 0x140) = 0.04;
    *(f64 *)(D_8600DE30 + 0x148) = 0.1;
    *(f64 *)(D_8600DE30 + 0x158) = 0.50;
    *(f64 *)(D_8600DE30 + 0x150) = 0.20;
    *(f64 *)(D_8600DE30 + 0x170) = 0.0;
    *(f64 *)(D_8600DE30 + 0x120) = 0.000;
    *(f64 *)(D_8600DE30 + 0x128) = 0.000;
    *(f64 *)(D_8600DE30 + 0x138) = 0.000;
    *(f64 *)(D_8600DE30 + 0x130) = 0.000;
    *(f64 *)(D_8600DE30 + 0x168) = 5.00;
    *(f64 *)(D_8600DE30 + 0x1D8) = 5.000;
    *(f64 *)(D_8600DE30 + 0x1C8) = -0.3;
    *(f64 *)(D_8600DE30 + 0x1D0) = 0.5;
    *(f64 *)(D_8600DE30 + 0x1A8) = 30.0;
    *(f64 *)(D_8600DE30 + 0x1B0) = 40.0;
    *(f64 *)(D_8600DE30 + 0x1B8) = -300.0;
    *(f64 *)(D_8600DE30 + 0x1C0) = 6500.0;
    *(s32 *)(D_8600DE30 + 0x208) = 0;
    *(s32 *)(D_8600DE30 + 0x210) = 5;
    *(s32 *)(D_8600DE30 + 0x20C) = 60;
    *(s32 *)(D_8600DE30 + 0x214) = 4;
    *(s32 *)(D_8600DE30 + 0x218) = 0;
    *(f64 *)(D_8600DE30 + 0x160) = 50.0;
    *(f64 *)(D_8600DE30 + 0x1E8) = 10.00;
    *(f64 *)(D_8600DE30 + 0x1E0) = 1.40;
    *(f64 *)(D_8600DE30 + 0x1F8) = 80.0;
    *(f64 *)(D_8600DE30 + 0x1F0) = 0.35;
    *(f64 *)(D_8600DE30 + 0x2B8) = 6.0;
    *(f64 *)(D_8600DE30 + 0x2C8) = 5.5;
    *(f64 *)(D_8600DE30 + 0x2C0) = 1.50;
    *(f64 *)(D_8600DE30 + 0x2B0) = 6.00;
    *(f64 *)(D_8600DE30 + 0x200) = 1.00;
    *(f64 *)(D_8600DE30 + 0x220) = 0.8;
    *(f64 *)(D_8600DE30 + 0x228) = 0.01;
    *(f64 *)(D_8600DE30 + 0x230) = 0.10;
    *(f64 *)(D_8600DE30 + 0x238) = 0.80;
    *(f64 *)(D_8600DE30 + 0x240) = 4.0;
    *(f64 *)(D_8600DE30 + 0x248) = 0.10;
    *(f64 *)(D_8600DE30 + 0x250) = 0.10;
    *(f64 *)(D_8600DE30 + 0x258) = 0.09;
    *(f64 *)(D_8600DE30 + 0x260) = 0.200;
    *(f64 *)(D_8600DE30 + 0x268) = 0.10;
    *(f64 *)(D_8600DE30 + 0x270) = 0.42;
    *(f64 *)(D_8600DE30 + 0x278) = 0.000;
    *(f64 *)(D_8600DE30 + 0x280) = 0.15;
    *(f64 *)(D_8600DE30 + 0x288) = 0.150;
    *(s32 *)(D_8600DE30 + 0x2A8) = 1;
    *(s32 *)(D_8600DE30 + 0x2AC) = 1;
    *(f64 *)(D_8600DE30 + 0x2D0) = 0.5333333333333333;
    *(f64 *)(D_8600DE30 + 0xD0) = 0.0;
    *(f64 *)(D_8600DE30 + 0x2D8) = 0.40;
}

extern u8 D_8600DE60[];
extern u8 D_8600DEA0[];
extern u8 D_8600DEA8[];
extern u8 D_8600DEB0[];
extern u8 D_8600DEF0[];
extern u8 D_8600DEF8[];
extern u8 D_8600DF10[];
extern u8 D_8600DF00[];
extern u8 D_8600DF18[];
extern u8 D_8600DF20[];
extern u8 D_8600E0DC[];
extern u8 D_87F0FB30[];
extern u8 D_8600E100[];
extern u8 D_8600DED8[];
extern u8 D_8600DEE0[];
extern u8 D_8600DED0[];
extern u8 D_8600DE58[];
extern u8 D_8600DFF8[];
extern u8 D_8600E000[];
extern u8 D_8600E038[];
extern u8 D_8600E03C[];

void func_8600BA50(void) {
    s32 row;
    s32 page;
    s8 index;
    s16 group;

    func_8600B610();
    page = 0;
    group = page;
    row = 0;
    func_87F04314(group, 0, (s8)row, (s32)D_8600D9F0, 28, (s8)row++, 11, 16, 0, D_8600DE50, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600D9FC, 28, (s8)row++, 11, 16, 0, D_8600DE60, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA08, 28, (s8)row++, 11, 13, 3, D_8600DF48, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA18, 28, (s8)row++, 11, 13, 3, D_8600DF98, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA2C, 28, (s8)row++, 11, 13, 3, D_8600DFA0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA40, 28, (s8)row++, 11, 13, 3, D_8600DFA0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA54, 28, (s8)row++, 11, 16, 0, D_8600DEA0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA60, 28, (s8)row++, 11, 16, 0, D_8600DEA8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA74, 28, (s8)row++, 11, 16, 0, D_8600DEB0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA88, 28, (s8)row++, 11, 13, 3, D_8600DEF0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DA94, 28, (s8)row++, 11, 13, 3, D_8600DEF8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DAA4, 28, (s8)row++, 11, 16, 1, D_8600DF08, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DAB4, 28, (s8)row++, 11, 13, 3, D_8600DF10, D_8600D4C0, D_87F0FB98);
    page++;
    group = page;
    row = 0;
    func_87F04314(group, 0, (s8)row, (s32)D_8600DAC4, 28, (s8)row++, 11, 13, 3, D_8600DF00, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DAD4, 28, (s8)row++, 11, 13, 3, D_8600DF18, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DAE0, 28, (s8)row++, 11, 13, 3, D_8600DF20, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DAEC, 28, (s8)row++, 11, 3, 5, D_8600E0E0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DAF8, 28, (s8)row++, 11, 3, 5, D_8600E0E8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB04, 28, (s8)row++, 11, 3, 5, D_8600E0F0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB14, 28, (s8)row++, 11, 3, 5, D_8600E0F8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB28, 28, (s8)row++, 6, 16, 0, D_8600E0DC, D_87F0FB30, D_87F0FB34);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB30, 28, (s8)row++, 11, 3, 5, D_8600E100, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB3C, 28, (s8)row++, 11, 3, 5, D_8600E108, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB48, 28, (s8)row++, 11, 16, 0, D_8600DED8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB58, 28, (s8)row++, 11, 16, 0, D_8600DEE0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB68, 28, (s8)row++, 11, 16, 0, D_8600DEE8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB78, 25, (s8)row++, 6, 16, 0, D_8600DE30, D_87F0FB30, D_87F0FB2C);
    row++;
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB8C, 25, (s8)row++, 11, 14, 1, D_8600DEB8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DB98, 25, (s8)row++, 11, 14, 1, D_8600DEC0, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DBAC, 25, (s8)row++, 11, 14, 1, D_8600DEC8, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DBBC, 25, (s8)row++, 11, 14, 1, D_8600DED0, D_87F0FB90, D_87F0FB88);
    page++;
    group = page;
    row = 0;
    func_87F04314(group, 0, (s8)row, (s32)D_8600DBCC, 28, (s8)row++, 11, 16, 0, D_8600DF28, D_87F0FB98, D_8600D4A0);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DBD8, 28, (s8)row++, 11, 16, 0, D_8600DE58, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DBE4, 28, (s8)row++, 11, 13, 5, D_8600DFF8, D_8600D490, D_8600D498);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DBF4, 28, (s8)row++, 11, 13, 5, D_8600E000, D_87F0FB90, D_87F0FB98);
    row++;
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC08, 28, (s8)row++, 11, 1, 4, D_8600DF78, D_87F0FB90, D_8600E008);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC18, 28, (s8)row++, 11, 1, 4, D_8600DF70, D_87F0FB90, D_8600E008);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC28, 28, (s8)row++, 11, 1, 4, D_8600DF88, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC34, 28, (s8)row++, 11, 1, 4, D_8600DF80, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC40, 28, (s8)row++, 11, 1, 4, D_8600DF50, D_87F0FB90, D_8600E008);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC58, 28, (s8)row++, 11, 1, 4, D_8600DF58, D_87F0FB90, D_8600E008);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC70, 28, (s8)row++, 11, 1, 4, D_8600DF68, D_87F0FB90, D_87F0FB88);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC84, 28, (s8)row++, 11, 1, 4, D_8600DF60, D_87F0FB90, D_87F0FB88);
    row++;
    func_87F04314(group, 0, (s8)row, (s32)D_8600DC98, 25, (s8)row++, 6, 16, 0, D_8600E040, D_87F0FB30, D_87F0FB2C);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DCA8, 28, (s8)row++, 6, 16, 0, D_8600E038, D_87F0FB30, D_87F0FB2C);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DCB8, 25, (s8)row++, 6, 16, 0, D_8600E03C, D_87F0FB30, D_8600D4A8);
    func_87F04314(group, 0, (s8)row, (s32)D_8600DCC4, 25, (s8)row++, 6, 16, 0, D_8600E044, D_87F0FB34, D_8600D4AC);
}

#include "color_adjustment.h"
extern s32 main_pool_get_available(void);
extern u8 *MainPool_AllocState(s32, s32);
extern void MainPool_FinalizeAllocation(void *);
extern s32 func_8004DDF4(s32);
extern void *func_8004DFEC(s32, s32, ColorAdjustment);
extern ColorAdjustment func_87F0AD50(s32, s32, s32);
void func_8600CD10(void **arg0, s32 arg1) {
    u8 *pool;
    s32 i;

    for (i = 0; i < 4; i++) {
        func_8004DDF4(0x73);
        pool = MainPool_AllocState(main_pool_get_available(), 0);
        arg0[i] = func_8004DFEC((s32)pool, 0x73, func_87F0AD50(arg1, 1, i));
        MainPool_FinalizeAllocation(pool);
    }
}
#endif
