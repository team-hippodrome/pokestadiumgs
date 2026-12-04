s32 func_81506D9C(s32 emu_index) {
    GbEmuContext* emu = (&D_8152EA30)[emu_index];
    s32 i;
    s32 rtc;
    s32 pages;
    s32 skip;
    u16 sum;
    s32 count;
    u8* entry;
    s32 pressed;
    s32 j;
    s32 total;

    switch (D_8152FC54) {
        case 1:
            if (D_8152EA74 == (OSMesg)4) {
                D_8152EA74 = (OSMesg)3;
                goto restore_video;
            }
            goto shutdown;

        case 0xFF:
            osViBlack(FALSE);
            i = 0;
            do {
                emu->unk_54A8[i] = 0xFF;
            } while (++i < 0x80);
            for (i = 0; i < 0x10; i++) {
                emu->unk_5528[i] = 0xFF;
            }
            D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
            D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA50;
            /* fallthrough */
        case 0:
            if (emu->unk_5D48 == 0) {
                Cont_StartReadInputs();
                if (D_8152FC94 != NULL) {
                    *D_8152FC94 = ((emu->unk_549A >= 2) || (((u8*)emu)[0x790D] == 0xFE && ((u8*)emu)[0x790F] == 0x3B))
                                      ? 0xC3
                                      : 0xCD;
                }
                i = 0;
                if (emu->unk_5D49 == 2) {
                    rtc = emu->unk_539C & 8;
                    pages = emu->unk_53A4 >> 8;

                    if (rtc && (emu->unk_53A4 < 0x10001)) {
                        pages = 0x101;
                    }
                    skip = FALSE;
                    if ((emu->unk_5D45 == 7) && (emu->unk_5D50 == 0)) {
                        skip = TRUE;
                    }
                    for (; i < pages; i++) {
                        if ((emu->unk_59B8[i] < 2) && (emu->unk_57B8[i] == 0)) {
                            if (skip && (i >= 0xA0) && (i < 0xA2)) {
                                continue;
                            }
                            if (rtc && (i == 0x100)) {
                                for (j = 0; j < 5; j++) {
                                    emu->unk_5D6D[j] = emu->unk_5D64[j + 1];
                                }
                                emu->unk_5D51 = 1;
                            } else {
                                emu->unk_5D51 = 0;
                            }
                            _bcopy((u8*)emu + (i << 8) + 0x12F90, D_81530D58, 0x100);
                            emu->gbAddress = i << 8;
                            emu->unk_59B8[i] = 1;
                            i = 0xFFFF;
                            break;
                        }
                    }
                }
                func_80005F0C();
                emu->unk_53FE = (D_80087200->buttonsHeld & 0xCFFF) | ((D_80087200->buttonsHeld & D_8152FCAA) ? 0x1000 : 0) |
                                ((D_80087200->buttonsHeld & D_8152FCAC) ? 0x2000 : 0);
                emu->unk_5402 = D_80087200->buttonsPressed;
                if (emu->unk_5D4A != 0) {
                    if (i == 0xFFFF) {
                        emu->unk_5D47 = 5;
                        osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                        emu->unk_5D50 = 8;
                        func_81510128(0);
                        emu->unk_5D46 = 0;
                        emu->unk_5402 &= 0xDFF7;
                    } else if (((emu->unk_5D50 == 0) || (emu->unk_5D49 != 2)) && (emu->unk_5D54 == 0) &&
                               (emu->unk_5D46 == 0) && (D_8152FC82 != 0xF) && (D_8152FC82 != 0x10)) {
                        emu->unk_5D47 = 7;
                        osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                    } else {
                        if (emu->unk_5D54 != 0) {
                            emu->unk_5D46 = 6;
                            if ((emu->unk_5D48 == 0) && (emu->unk_5CFC != NULL)) {
                                if ((emu->unk_5D45 != 0) && func_81500F7C(emu, emu->unk_5CFC, emu->unk_5D54)) {
                                    emu->unk_5CFC = NULL;
                                    emu->unk_5D46 = 0;
                                    emu->unk_54A8[emu->unk_5D54] = 0xFF;
                                    emu->unk_5D54 = 0;
                                    func_81510128(0);
                                } else {
                                    func_81510128(1);
                                    emu->gbAddress = emu->unk_5D54 << 14;
                                    emu->transferSize = 0x4000;
                                    emu->unk_5D47 = 9;
                                    emu->transferBuffer = emu->unk_5CFC;
                                    osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                                    emu->unk_5CFC = NULL;
                                    emu->unk_5D50 = 0;
                                }
                            }
                        } else if (emu->unk_5D50 != 0) {
                            if ((emu->unk_5D50 -= 1) == 0) {
                                emu->unk_5D47 = 4;
                                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                            }
                        } else if ((emu->unk_5D46 != 0) && (--emu->unk_5D46 == 0)) {
                            emu->unk_5D47 = 4;
                            osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                        }
                        emu->unk_5402 &= 0xDFF7;
                    }
                }
            }
            if (emu->unk_5D49 == 2) {
                if (emu->unk_5D50 != 0) {
                    D_8152EA54 ^= 1;
                    if (!(D_8152FC7C & (1 << D_8152EA54))) {
                        D_8152FC7C |= (1 << D_8152EA54);
                        func_81502E1C(D_8152EA54, 1);
                    }
                    D_8152FC7B++;
                    if (D_8152FC7B >= 11) {
                        D_8152FC7B = 0;
                    }
                    func_81502CC0((u16*)D_8152EA48[D_8152EA54], emu->unk_5D50, D_8152FC7B);
                    D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                    D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
                } else if (emu->unk_5D46 != 0) {
                    D_8152EA54 ^= 1;
                    if (D_8152FC7C & (1 << D_8152EA54)) {
                        D_8152FC7C ^= (1 << D_8152EA54);
                        func_81502E1C(D_8152EA54, 0);
                    }
                    D_8152FC7B++;
                    if (D_8152FC7B >= 11) {
                        D_8152FC7B = 0;
                    }
                    func_81502CC0((u16*)D_8152EA48[D_8152EA54], 0, D_8152FC7B);
                    D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                    D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
                } else {
                    D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                    D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA50;
                }
            }
            break;

        case 2:
        start_transfer:
            D_81530F58 = 0;
            if (emu->unk_5D48 != 0) {
                return 0;
            }
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = (OSMesg)1;
                goto shutdown;
            }
            if (emu->probeValid == 0) {
                emu->unk_5D47 = 8;
                emu->probeAddress = 0;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                return 0;
            }
            func_8150D444(emu, 0);
            func_8150D444(emu, 1);
            emu->romChecksum = 0;
            emu->unk_5D47 = 1;
            emu->transferBuffer = func_8150D444(emu, 0);
            emu->gbAddress = 0;
            emu->transferSize = 0x4000;
            osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            D_8152FC54 = 3;
            if (emu->cartridgeId.rom_size < 8U) {
                emu->unk_53A0 = D_8151092C[emu->cartridgeId.rom_size];
            } else {
                emu->unk_53A0 = 0x8000;
            }
            osViBlack(FALSE);
            if (osTvType == OS_TV_PAL) {
                func_81503EA8(25);
                osViSetYScale(0.798f);
            }
            goto check_present;

        case 3:
            if ((emu->unk_5D48 == 0) && (emu->unk_5D4A != 0)) {
                emu->unk_54A8[emu->gbAddress >> 14] = 0xFF;
                sum = 0xFEFE;
                for (i = 0; i < 0x150; i++) {
                    if ((emu->gbAddress != 0) || ((i != 0x14E) && (i != 0x14F))) {
                        sum += emu->transferBuffer[i];
                    }
                }
                for (; i < 0x2000; i++) {
                    sum += emu->transferBuffer[i];
                }
                D_81530F6C[0x110 + (emu->gbAddress >> 14) * 2] = sum;
                sum = 0xFEFE;
                for (; i < 0x4000; i++) {
                    sum += emu->transferBuffer[i];
                }
                D_81530F6C[0x111 + (emu->gbAddress >> 14) * 2] = sum;
                if (emu->gbAddress == 0) {
                    emu->gbAddress = emu->unk_53A0 - 0x4000;
                } else {
                    emu->gbAddress -= 0x4000;
                    emu->transferBuffer = func_8150D444(emu, emu->gbAddress >> 14);
                    if (func_81500F7C(emu, emu->transferBuffer, emu->gbAddress >> 14)) {
                        sum = 0;
                        for (i = 0x3FFF; i >= 0; i--) {
                            sum += emu->transferBuffer[i];
                        }
                        emu->romChecksum += sum;
                        goto check_present;
                    }
                }
                if (emu->gbAddress == 0) {
                    emu->romChecksum -= (emu->cartridgeId.sum / 256) + (emu->cartridgeId.sum & 0xFF);
                    if (emu->cartridgeId.sum != (emu->romChecksum & 0xFFFF)) {
                        D_8152EA74 = (OSMesg)1;
                        goto shutdown;
                    }
                    func_81503F50(emu, emu->unk_53C8[0x143], 2);
                    emu->unk_539C = D_8151052C[emu->unk_53C8[0x147]];
                    if (emu->unk_53C8[0x149] < 6U) {
                        emu->unk_53A4 = D_8151094C[emu->unk_53C8[0x149]];
                    } else {
                        emu->unk_53A4 = 0;
                    }
                    func_815099E0(emu);
                    emu->unk_5D47 = 2;
                    if (emu->unk_5D45 != 0) {
                        emu->gbAddress = 0x600;
                    } else {
                        emu->gbAddress = 0;
                    }
                    emu->transferBuffer = (u8*)emu + emu->gbAddress + 0x12F90;
                    emu->transferSize = emu->unk_53A4 - emu->gbAddress;
                    D_8152FC54 = 4;
                } else {
                    emu->transferBuffer = func_8150D444(emu, emu->gbAddress >> 14);
                    emu->unk_5D47 = 1;
                }
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            }
            goto check_present;

        case 4:
            if ((emu->unk_5D48 == 0) && (emu->unk_5D4A != 0)) {
                i = 0;
                if (emu->unk_539C & 8) {
                    emu->unk_5398 = D_8152FC98;
                    i = func_815009E0(emu);
                    func_815064D8(emu);
                }
                if (i == 0) {
                func_8150690C(emu);
                emu->unk_5D47 = 4;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                while (emu->unk_5D48 != 0) {}
                i = emu->unk_53A4 >> 13;
                do {
                    i--;
                    emu->unk_5528[i] = 0xFF;
                } while (i != 0);
                emu->unk_5D50 = 1;
                func_81503E60();
                if (osTvType == OS_TV_PAL) {
                    func_81503EA8(25);
                    osViSetYScale(0.798f);
                }
                if (D_8152FC89 == 1) {
                    osViSetXScale(0.888f);
                } else {
                    osViSetXScale(0.813f);
                }
                D_8152FC54 = 0;
                if (emu->unk_5491 == 2) {
                    emu->unk_5491 = 3;
                }
                func_815099E0(emu);
                } else {
                    emu->unk_5D4A = 0;
                }
            }
        check_present:
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = (OSMesg)1;
                goto shutdown;
            }
            if ((D_8152FC54 != 0) && (func_81503AD8((s32)D_815310A0[D_8152EA28], (s32)(&D_8152E950)[D_8152EA28]->img_p) != 0)) {
                osWritebackDCacheAll();
                osViSwapBuffer((&D_8152E950)[D_8152EA28]->img_p);
                D_8152EA28 ^= 1;
            }
            return 0;

        case 5:
            if (emu->unk_5D48 != 0) {
                return 0;
            }
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = (OSMesg)1;
                goto shutdown;
            }
            if (emu->probeValid == 0) {
                emu->unk_5D47 = 8;
                emu->probeAddress = 0;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                return 0;
            }
            func_8150D444(emu, 0);
            func_8150D444(emu, 1);
            if (emu->cartridgeId.rom_size < 8U) {
                emu->unk_53A0 = D_8151092C[emu->cartridgeId.rom_size];
            } else {
                emu->unk_53A0 = 0x8000;
            }
            D_81530F58 = 0;
            func_81509328(0, D_81530F5C, 0x800);
            count = D_81530F5C[3] + (D_81530F5C[2] << 8);
            D_81530F68 = D_81530F5C[1] + (D_81530F5C[0] << 8);
            D_81530F60 = D_81530F5C + 4;
            entry = D_81530F60 + ((D_81530F68 * 6 + 3) & ~3);
            for (i = 0; i < count; i++, entry += 0x20) {
                if ((emu->unk_5D45 == entry[0]) && (_bcmp(entry + 1, emu->cartridgeId.game_title, 0xF) == 0) &&
                    (emu->cartridgeId.country_code == entry[0x10]) && (emu->cartridgeId.version == entry[0x11]) &&
                    (emu->cartridgeId.sum == *(u16*)(entry + 0x12))) {
                    if (emu->cartridgeId.rom_size < 5) {
                        break;
                    }
                    if (_bcmp(entry + 0x14, &emu->unk_5D24[1], 4) == 0) {
                        break;
                    }
                }
            }
            if (i == count) {
                emu->unk_5D47 = 1;
                emu->transferBuffer = D_81530F70;
                emu->transferSize = 0x220;
                emu->gbAddress = emu->unk_53A0 - 0x220;
                D_81530F58 = (emu->unk_53A0 - 0x220) >> 14;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                while (emu->unk_5D48 != 0) {}
                if (emu->unk_5D4A == 0) {
                    D_8152EA74 = (OSMesg)1;
                    goto shutdown;
                }
                if (func_81506968(emu, count) == 1) {
                    goto start_transfer;
                }
                if (D_8152FC8C != 0) {
                    goto start_transfer;
                }
            } else {
                func_81509328(*(s32*)(entry + 0x18), D_81530F6C, 0x420);
                D_8152FC8B = 1;
                if (D_8152FC8C == 0) {
                    D_8152FC90 = *(u16*)(entry + 0x1C);
                }
            }
            emu->unk_5D47 = 6;
            func_81503E60();
            osViSwapBuffer((&D_8152E950)[D_8152EA28]->img_p);
            D_8152EA28 ^= 1;
            osViBlack(FALSE);
            if (D_8152FC89 == 1) {
                osViSetXScale(0.888f);
            } else {
                osViSetXScale(0.813f);
            }
            osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            if (osTvType == OS_TV_PAL) {
                func_81503EA8(25);
                osViSetYScale(0.798f);
            }
            D_8152FC7C = 0;
            func_81502FBC();
            func_81502E1C(0, 0);
            func_81502E1C(1, 0);
            D_8152FC84 = 2;
            D_8152FC54 = 6;
            /* fallthrough */
        case 6:
            if ((emu->unk_5D48 != 0) || (D_8152FC84 < 0x20)) {
                D_8152EA54 ^= 1;
                D_8152FC7B++;
                if (D_8152FC7B >= 11) {
                    D_8152FC7B = 0;
                }
                func_81502CC0((u16*)D_8152EA48[D_8152EA54], 0, D_8152FC7B);
                if ((D_8152FC84 >= 3) && (D_8152FC84 < 0x20)) {
                    D_8152FC84++;
                }
                D_8152E958[D_8152EA28].task.t.ucode_data_size = (D_81510460 & ~0xFF) | (D_8152FC84 / 2);
                D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
            } else {
                D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA50;
                if ((emu->unk_5D47 == 0) && (emu->unk_5D4A != 0)) {
                    if ((emu->unk_5D54 != 0) && (emu->unk_54A8[emu->unk_5D54] != 0)) {
                        emu->unk_5D54 = 0;
                        emu->unk_5CFC = NULL;
                        emu->unk_5D46 = 0;
                    }
                    D_8152FC54 = 0;
                }
            }
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = (OSMesg)1;
                goto shutdown;
            }
            if ((D_8152FC81 == 0) && (emu->unk_54A8[0] != 0) && (emu->unk_54A8[1] != 0) &&
                (!(emu->unk_539C & 4) || (emu->unk_5528[0] != 0)) && (emu->unk_53F4 == 0x100)) {
                if (((emu->unk_5D45 == 5) || (emu->unk_5D45 == 6)) && (emu->cartridgeId.country_code == 0) &&
                    (emu->cartridgeId.version < 2) && (func_815067CC((u8*)emu) == 0) &&
                    (((u8*)emu)[0x1392D] >= 11)) {
                    ((u8*)emu)[0x1392D] = 0;
                    func_81506894((u8*)emu);
                }
                func_8150690C(emu);
                D_8152FC94 = NULL;
                if ((emu->unk_5D45 == 4) && (emu->cartridgeId.country_code == 0)) {
                    if (emu->cartridgeId.version == 0) {
                        D_8152FC94 = emu->unk_53C8 + 0x1F25;
                    } else if (emu->cartridgeId.version == 1) {
                        D_8152FC94 = emu->unk_53C8 + 0x1F2E;
                    }
                }
                D_8152FC84 = 3;
                D_8152FC81 = 1;
                if (emu->unk_5491 != 3) {
                    func_81503F50(emu, emu->unk_53C8[0x143], 2);
                } else if ((D_8152FC8A == 0) && ((emu->cartridgeId.game_title[15] & 0xC0) == 0xC0)) {
                    emu->unk_5491 = 0;
                    emu->unk_5D52 = 1;
                }
                emu->unk_539C = D_8151052C[emu->unk_53C8[0x147]];
                if (emu->unk_53C8[0x148] < 8U) {
                    emu->unk_53A0 = D_8151092C[emu->unk_53C8[0x148]];
                } else {
                    emu->unk_53A0 = 0x8000;
                }
                if (emu->unk_53C8[0x149] < 6U) {
                    emu->unk_53A4 = D_8151094C[emu->unk_53C8[0x149]];
                } else {
                    emu->unk_53A4 = 0;
                }
                func_815099E0(emu);
                func_815064D8(emu);
            }
            break;

        shutdown:
            while (emu->unk_5D48 != 0) {}
            if (emu->unk_5D4A != 0) {
                emu->unk_5D47 = 4;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                while ((emu->unk_5D4A != 0) && ((emu->unk_5D48 != 0) || (emu->unk_5D47 != 0))) {}
            }
            while (emu->unk_5D48 != 0) {}
            osSendMesg(&D_8152FC38, NULL, OS_MESG_BLOCK);
            while (D_8152FC58 != 0) {}
        restore_video:
            if (osTvType == OS_TV_PAL) {
                osViSetYScale(1.0f);
                func_81503EA8(25);
            }
            osViSetXScale(1.0f);
            osViBlack(TRUE);
            D_8152FC80 = 4;
            func_81503EA8(40);
            return -1;
    }

    emu->unk_0000[0x126] = func_8150FD68(0xFF26);
    func_8150E04C(emu->unk_0000[0x14D] >> 7);
    emu->unk_53CC = 0;
    emu->unk_549C = emu->unk_549A;
    if (D_8152FC82 == 0) {
        if (D_8152FC89 != 0) {
            D_8152FCA0 = func_81509FB4(emu, emu->unk_549A * 0x9A);
        } else {
            D_8152FCA0 = func_81509FB4(emu, emu->unk_549A * 0xB8);
        }
    } else if (D_8152EA5C != 0) {
        while (!(IO_READ(SP_STATUS_REG) & SP_STATUS_SIG3)) {}
        IO_WRITE(SP_STATUS_REG, SP_CLR_SIG3);
    }

    func_8150665C(emu);

    if ((D_8152FC94 != NULL) && (emu->unk_5D72 != 0)) {
        emu->unk_5D72 = 0;
        for (j = 0x2598; j < 0x259E; j++) {
            if (((u8*)emu)[0x12F90 + j] == 0x50) {
                goto found;
            }
        }
        if (0) {
        found:
            total = 0;
            for (j = 0x2598; j < 0x3594; j++) {
                total += ((u8*)emu)[0x12F90 + j];
            }
            if (((u8)total ^ 0xFF) == ((u8*)emu)[0x12F90 + j]) {
                if ((((u8*)emu)[0x12F90 + 0x2CA0] == 0xFE) && (((u8*)emu)[0x12F90 + 0x2CA2] == 0x3B) ||
                    (((u8*)emu)[0x12F90 + 0x2CA0] == 0xFF)) {
                    ((u8*)emu)[0x12F90 + 0x271C] = 0;
                    ((u8*)emu)[0x12F90 + 0x2CA0] = 0xFF;
                    ((u8*)emu)[0x12F90 + 0x2CA1] = 0xFF;
                    ((u8*)emu)[0x12F90 + 0x2CA2] = 0x3B;
                    ((u8*)emu)[0x12F90 + 0x2CA3] = 0x3B;
                    total = 0;
                    for (j = 0x2598; j < 0x3594; j++) {
                        total += ((u8*)emu)[0x12F90 + j];
                    }
                    ((u8*)emu)[0x12F90 + j] = total ^ 0xFF;
                }
            }
        }
    }

    func_815049AC(emu);

    if (emu->unk_5491 & 1) {
        D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152D930;
        D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152E390 - (u32)D_8152D930 + 0xF) & ~0xF;
    } else if (emu->unk_5D45 >= 5) {
        D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152CD40;
        D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152D86C - (u32)D_8152CD40 + 0xF) & ~0xF;
    } else {
        D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152C270;
        D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152CC74 - (u32)D_8152C270 + 0xF) & ~0xF;
    }

    if (emu->unk_5491 != 1) {
        emu->unk_5410 = 0;
    } else if ((D_8152FC70 == 0) && (emu->unk_5410 != 0)) {
        func_81509810(emu, D_8152EA38[0]);
        D_8152FC70 = 1;
        D_8152FC7A = 0;
        D_8152FCA8 = -0x40;
    }
    if ((emu->unk_5410 != 0) && ((emu->unk_5D45 == 0) || (D_8152FC70 == 0)) && (D_8152FCA8 == 0x40)) {
        emu->unk_5410 = 0;
        D_8152FC7D = 1;
        D_8152FC70 = 1;
    }
    if (emu->unk_5491 == 7) {
        emu->unk_5491 = 0;
        emu->unk_5D52 = 1;
        func_815099E0(emu);
        _bzero(emu->unk_0790, 0x4000);
        _bzero(emu->unk_0388, 0x400);
        emu->unk_5410 = 0;
        if (emu->unk_540F & 0x80) {
            emu->unk_540F = 0;
            D_8152FC7D = 1;
            D_8152FC7A = 0;
        } else {
            D_8152FC7A = D_8152FC79;
        }
        D_8152FC70 = 1;
        D_8152FCA8 = -0x40;
    }

    if ((D_8152FC82 == 0) && (emu->unk_5D50 == 0)) {
        pressed = emu->unk_5402;
        if ((pressed & 0x2000) && (D_8152FCA8 == 0x40) && (D_8152FC70 != 0) && (D_8152FC5A != 0) &&
            (D_8152FC78 != 0)) {
            D_8152FC7A = D_8152FC79 + 1;
            if (D_8152FC78 < D_8152FC7A) {
                D_8152FC7A = 0;
            }
            D_8152FCA8 = -0x40;
            pressed = emu->unk_5402;
        }
        if (pressed & 1) {
            i = emu->unk_549A;
            switch (i) {
                case 1:
                default:
                    if (D_8152FC5A != 0) {
                        i = 2;
                    } else {
                        i = 1;
                    }
                    break;
                case 2:
                    if (D_8152FC5A == 2) {
                        i = 4;
                        if (emu->unk_5D45 >= 5) {
                            i = 3;
                        }
                        D_8152FC80 = 1;
                    } else {
                        i = 1;
                    }
                    break;
                case 3:
                case 4:
                    i = 1;
                    if (emu->unk_5D45 < 5) {
                        D_8152FC80 = 3;
                    }
                    break;
            }
            if (i != emu->unk_549A) {
                emu->unk_549A = i;
                switch (D_8152FC5A) {
                    case 2:
                        func_81501CDC((u16*)(D_8152EA50 + D_8152FC85 * 2 + 0x520),
                                      (u16*)(((i >= 3) ? 0x98B0 : 0x9910) + D_8153108C), 0, 8, 6);
                        /* fallthrough */
                    case 1:
                        func_81501CDC((u16*)(D_8152EA50 + D_8152FC85 * 2 + 0x510),
                                      (u16*)(((i >= 2) ? 0x98B0 : 0x9910) + D_8153108C), 0, 8, 6);
                        break;
                }
            }
        }
        i = (D_81510460 & 0x7F0000) >> 16;
        D_81510460 &= 0xFF00FFFF;
        if (emu->unk_549A >= 2) {
            if (i >= 0x7C) {
                i = 0x7F;
            } else {
                i += 4;
            }
        } else {
            if (i < 4) {
                i = 0;
            } else {
                i -= 4;
            }
        }
        D_81510460 |= i << 16;
        if (emu->unk_549A != 2) {
            D_81510460 |= 0x800000;
        }
    }

    if (D_8152FCA8 != 0x40) {
        D_8152FCA8++;
        if (D_8152FCA8 == 0) {
            D_8152FC79 = D_8152FC7A;
            if (D_8152FC7D != 0) {
                D_8152FC7D = 0;
                func_81509810(emu, D_8152EA38[D_8152FC79]);
            }
        }
    }
    if (D_8152FCA8 <= 0) {
        emu->unk_5408 = -D_8152FCA8;
    } else {
        emu->unk_5408 = D_8152FCA8;
    }

    if ((D_8152FC82 == 0) && (emu->unk_5409 < 0x40)) {
        emu->unk_5409++;
    }

    if ((D_8152FC54 == 0xFF) && (D_8152FC81 == 0) && (emu->unk_53F4 == 0x100)) {
        D_8152FC81 = 1;
        emu->unk_539C = D_8151052C[emu->unk_53C8[0x147]];
        if (emu->unk_53C8[0x148] < 8U) {
            emu->unk_53A0 = D_8151092C[emu->unk_53C8[0x148]];
        } else {
            emu->unk_53A0 = 0x8000;
        }
        if (emu->unk_53C8[0x149] < 6U) {
            emu->unk_53A4 = D_8151094C[emu->unk_53C8[0x149]];
        } else {
            emu->unk_53A4 = 0;
        }
        func_815099E0(emu);
    }

    if ((emu->unk_5D48 != 0) && (emu->unk_5D47 == 7)) {
        while ((emu->unk_5D48 != 0) && (emu->unk_5D4A != 0) && (emu->unk_5D47 != 0)) {}
    }

    if (emu->unk_5D4A == 0) {
        D_8152EA74 = (OSMesg)1;
        goto shutdown;
    }
    if (emu->unk_5499 != 0) {
        D_8152EA74 = (OSMesg)3;
        goto shutdown;
    }
    if (D_8152FC82 == 0x11) {
        goto shutdown;
    }

    if (emu->unk_5491 == 3) {
        for (i = 0; i < 0x20; i++) {
            emu->unk_53B0[0x520 + i] = 0xFF;
        }
    }
    i = emu->unk_5409 << 16;
    if ((emu->unk_5491 == 2) && (emu->unk_5394 < 0x10)) {
        if (emu->unk_53B0 != NULL) {
            D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152D930;
            D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152E390 - (u32)D_8152D930 + 0xF) & ~0xF;
            _bzero(emu->unk_53B0, 0x480);
        }
        i = 0;
    }
    D_8152E958[D_8152EA28].task.t.dram_stack = (u64*)emu->unk_53C0;
    D_8152E958[D_8152EA28].task.t.output_buff = (u64*)(&D_8152E950)[D_8152EA28]->img_p;
    D_8152E958[D_8152EA28].task.t.output_buff_size = (u64*)D_8152EA58;
    D_8152E958[D_8152EA28].task.t.data_ptr = (u64*)emu->unk_53B0;
    D_8152E958[D_8152EA28].task.t.data_size = (emu->unk_540A << 24) | emu->unk_53A8;
    D_8152E958[D_8152EA28].task.t.yield_data_ptr = (u64*)D_8152EA38[D_8152FC79];
    D_8152E958[D_8152EA28].task.t.yield_data_size =
        (emu->unk_5408 << 24) | i | (emu->unk_53FA << 6) | emu->unk_53FC;
    if ((D_81510460 & 0x7F0000) && (emu->unk_5D45 >= 5)) {
        D_8152E958[D_8152EA28].task.t.yield_data_size &= 0xFFFFFF;
        D_8152E958[D_8152EA28].task.t.yield_data_size |= ((0x7F - ((D_81510460 & 0x7F0000) >> 16)) >> 1) << 24;
    }

    if (D_8152EA5C != 0) {
        osRecvMesg(&D_8152E958[D_8152EA28 ^ 1].queue, NULL, OS_MESG_BLOCK);
        func_8150555C((u16*)(&D_8152E950)[D_8152EA28 ^ 1]->img_p);
    }

    if (D_800CDA58 == 0) {
        osWritebackDCacheAll();
        osViSwapBuffer((&D_8152E950)[D_8152EA28 ^ 1]->img_p);
        if (emu->unk_53B0 != NULL) {
            emu->unk_5390 = 0;
            Sched_SubmitTask(&D_8152E958[D_8152EA28], 0);
        }
        D_8152EA28 ^= 1;
        D_8152EA5C = 1;
    } else {
        D_8152EA5C = 0;
    }
    return 0;
}
