void func_81503F90(s32 tvType, s32 port, OSId thread_id, s32 thread_priority, OSMesgQueue* si_event_queue,
                   u16 (*party_icons)[6][0x640]) {
    GbEmuContext* emu;
    s32 pad;
    s32 i;
    s32 tmp;

    D_8152FC89 = tvType;
    if (D_8152EA6C == NULL) {
        D_8152E950 = func_800071A4(0, 2, 320, 288, 1);
        D_8152E954 = func_800071A4(0, 2, 320, 288, 1);
        D_8152EA60 = 0x180000;
        do {
            D_8152EA6C = (u8*)main_pool_alloc(D_8152EA60 + 0x191AF0, 0);
            if (D_8152EA6C != NULL) {
                break;
            }
            if (D_8152EA60 == 0) {
                D_8152FC54 = 1;
                D_8152EA74 = (OSMesg)4;
                return;
            }
            D_8152EA60 -= 0x4000;
        } while (D_8152EA6C == NULL);
    }
    D_8152EA64 = D_8152EA6C;

    osCreateMesgQueue(&D_8152E958[0].queue, &D_8152E958[0].mesg, 1);
    osCreateMesgQueue(&D_8152E958[1].queue, &D_8152E958[1].mesg, 1);
    D_8152EA5C = 0;

    switch (osTvType) {
        case OS_TV_PAL:
            osViSetMode(&D_800A0080);
            break;
        case OS_TV_MPAL:
            osViSetMode(&osViModeMpalLpn1);
            break;
        case OS_TV_NTSC:
            osViSetMode(&osViModeNtscLpn1);
            break;
    }
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_OFF | OS_VI_DIVOT_OFF);
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_OFF);
    osViBlack(TRUE);

    D_8152FC58 = 0;
    D_8152FC50 = si_event_queue;
    osCreateMesgQueue(&D_8152FC38, D_8152FC28, 4);
    osCreateThread(&D_8152EA78, thread_id, func_815012FC, NULL, D_8152EC28 + sizeof(D_8152EC28), thread_priority);
    osStartThread(&D_8152EA78);

    D_8152EA28 = 0;
    D_8152EA58 = (u8*)(((u32)D_8152EA64 + 0xF) & ~0xF);
    D_8152EA64 += 0xC420;

    for (i = 0; i < 1; i++) {
        emu = (GbEmuContext*)D_8152EA64;
        (&D_8152EA30)[i] = emu;
        bzero(emu, 0x33200);
        D_8152EA64 += 0x33200;
        emu->unk_53C0 = (u8*)(((u32)D_8152EA64 + 0xF) & ~0xF);
        D_8152EA64 += 0x6010;
        if (i == 0) {
            bzero(D_8152EA64, 0xE9A0);
            emu->unk_53B4 = D_8152EA64;
            D_8152EA64 += 0x4DE0;
            emu->unk_53B8 = D_8152EA64;
            D_8152EA64 += 0x4DE0;
            emu->unk_53BC = D_8152EA64;
            D_8152EA64 += 0x4DE0;
            emu->unk_5390 = 0x400;
            if (i == 0) {
                emu->unk_53C8 = (u8*)(((u32)D_8152EA64 + 0xF) & ~0xF);
                D_81530F64 = emu->unk_53C8 + D_8152EA60 + 0x80000;
                D_8152EA64 += D_8152EA60 + 0x88010;
            } else {
                emu->unk_53C8 = D_8152EA30->unk_53C8;
            }
            func_81503C28(emu);
            if ((i == 0) && (port >= 0)) {
                if (port < 4) {
                    emu->unk_5D4A = 1;
                }
                emu->unk_5D4C = port;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            }
        }
    }

    func_81509368(D_8152EA64 + 0xC590);
    func_8000B6C0((void*)((u32)D_8152EA64 + 0xC590), D_8152EA64);
    D_8153108C = D_8152EA64;
    D_8152EA64 += 0xC590;
    D_81531090 = 0;

    for (i = 0; i < 2; i++) {
        D_8152E958[i].task.t.type = 2;
        D_8152E958[i].task.t.flags = 0;
        func_815034AC((u16*)(&D_8152E950)[i]->img_p, party_icons, port, 0);
        D_815310A0[i] = D_81531098;
    }

    func_8150DD20();
    func_815093B0(D_8152EA30->unk_53C8);
    func_8000B6C0(D_8152EA30->unk_53C8, D_8152EA64);
    func_8150FB5C(D_8152EA64);
    func_81510128(0);
    func_8150E04C(0);
    func_8150FAB0();
    func_8150F93C(0xFF26, 0, 0);
    func_8150F93C(0xFF26, 0x8F, 0x10);
    func_8150F93C(0xFF24, 0x77, 0x20);
    func_8150F93C(0xFF25, 0xFF, 0x30);
    func_8150FD60();
    D_8152EA64 += 0x80000;

    D_8152FC78 = 0;
    D_8152FC70 = 0;
    D_8152FC79 = 1;
    D_8152FC90 = 0;
    D_8152FC8B = 0;

    for (i = 0; i < 2; i++) {
        tmp = (s32)D_8152EA64;
        D_8152EA64 += 0xE210;
        D_8152EA38[i] = (u8*)(((s32)tmp + 0xF) & ~0xF);
    }
    for (i = 0; i < 3; i++) {
        bzero(D_8152EA64, 0x2800);
        D_8152EA48[i] = D_8152EA64;
        D_8152EA64 += 0x2800;
    }

    func_815093F8(D_8152EA38[0]);
    func_8000B6C0(D_8152EA38[0], D_8152EA38[1]);
    D_81530F5C = (u8*)(((u32)D_8152EA64 + 0xF) & ~0xF);
    D_8152EA64 += 0x810;
    D_81530F70 = D_8152EA64;
    D_8152EA64 += 0x220;
    D_81530F6C = (u16*)(((u32)D_8152EA64 + 0xF) & ~0xF);
    D_8152EA64 += 0x430;

    while (D_8152EA60 + 0x191AF0 != (D_8152EA64 - D_8152EA6C)) {}

    osWritebackDCacheAll();

    emu = D_8152EA30;
    if (emu->unk_5D4A != 0) {
        while (emu->unk_5D48 != 0) {}
        for (i = ((emu->unk_5D45 != 0) ? 0x600 : 0) / 256; i < 0x200; i++) {
            emu->unk_57B8[i] = 0;
        }
        if ((emu->unk_5D45 != 0) && (emu->unk_5D45 < 5)) {
            for (i = 5; i < 6; i++) {
                emu->unk_57B8[i] = 0;
            }
        }
        if (emu->unk_5D45 >= 5) {
            for (i = 0x18; i < 0x20; i++) {
                emu->unk_57B8[i] = 0xFE;
            }
        }
        if (emu->unk_5D4A == 0) {
            D_8152FC54 = 1;
            D_8152EA74 = (OSMesg)1;
            func_81503E60();
            return;
        }
        if (emu->unk_5D45 == 0) {
            D_8152FC54 = 1;
            D_8152EA74 = (OSMesg)1;
            func_81503E60();
            return;
        }
        if (emu->unk_5D45 >= 5) {
            D_8152FC80 = 1;
            D_8152FC5A = D_8152FC68;
        } else {
            D_8152FC5A = D_8152FC60;
        }
        D_8152FC7C = 0xFF;
        func_81502FBC();
        func_81502E1C(0, 1);
        func_81502E1C(1, 1);
        if (!(emu->cartridgeId.game_title[15] & 0x80) && (emu->unk_5491 == 2)) {
            emu->unk_5491 = 1;
            func_815099E0(emu);
        }
        D_8152FC54 = 5;
        func_815034AC((u16*)D_8152E950->img_p, party_icons, port, (emu->unk_5D45 != 0) ? emu->unk_5D45 - 1 : 0);
        func_815034AC((u16*)D_8152E954->img_p, party_icons, port, (emu->unk_5D45 != 0) ? emu->unk_5D45 - 1 : 0);
    }

    D_815310A8 = osGetCount();
    D_815310B4 = D_815310A8;
    osViSwapBuffer((&D_8152E950)[D_8152EA28]->img_p);
    D_8152EA28 ^= 1;
}
