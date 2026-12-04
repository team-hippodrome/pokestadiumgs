void func_815012FC(void* arg) {
    s32 pad;
    s32 retries;
    GbEmuContext* emu;
    u16 sum;
    u8* data;
    u8* ptr;
    s32 bank;
    s32 ram_bank;
    s32 count;
    s32 i;

    D_8152FC58 = 1;

    for (;;) {
        osRecvMesg(&D_8152FC38, (OSMesg*)&emu, OS_MESG_BLOCK);
        if (emu == NULL) {
            D_8152FC58 = 0;
            osDestroyThread(NULL);
        }
        emu->unk_5D48 = 1;
        if ((emu->unk_5D4A == 0) && (emu->unk_5D4C < 4)) {
            emu->unk_5D47 = 0;
            emu->unk_5D48 = 0;
            continue;
        }

        emu->unk_5D4D = 0x49;
    retry:
        emu->unk_5D4D--;
        if (emu->unk_5D4D <= 0) {
            goto disconnect;
        }
        switch (emu->unk_5D49) {
            case 0:
                emu->unk_5D49 = 1;
                bzero(&emu->cartridgeId, sizeof(emu->cartridgeId));
                /* fallthrough */
            case 1:
                emu->unk_5D4D -= 9;
                if (osGbpakInit(D_8152FC50, &emu->pfs, emu->unk_5D4C) != 0) {
                    goto retry;
                }
                if (osGbpakReadId(&emu->pfs, &emu->cartridgeId, &emu->status) != 0) {
                    goto retry;
                }
                if (func_81500020(emu) != 0) {
                    goto retry;
                }
                if (func_815000DC(emu) != 0) {
                    goto retry;
                }
                emu->transferBuffer = emu->unk_5D24;
                emu->gbAddress = 0x9C000;
                emu->transferSize = 0x20;
                if (func_815006BC(emu) != 0) {
                    goto retry;
                }
                if (!(emu->status & 1)) {
                    goto retry;
                }
                emu->unk_5D45 = func_81500DD8(emu->cartridgeId.game_title);
                emu->unk_5D49 = 2;
                /* fallthrough */
            case 2:
                switch (emu->unk_5D47) {
                    case 1:
                        emu->unk_5D4D -= 0x17;
                        if (func_815006BC(emu) != 0) {
                            goto retry;
                        }
                        break;
                    case 2:
                        emu->unk_5D4D -= 0x17;
                        if (func_815008D8(emu, 0) != 0) {
                            goto retry;
                        }
                        break;
                    case 3:
                        emu->unk_5D4D -= 0x17;
                        if (func_815008D8(emu, 1) != 0) {
                            goto retry;
                        }
                        break;
                    case 5:
                        emu->transferSize = 0x100;
                        if (func_81500B4C(emu) == 0) {
                            break;
                        }
                        emu->status &= ~1;
                        osGbpakPower(&emu->pfs, 0);
                        retries = 0x3C;
                        emu->unk_5D49 = 8;
                        goto retry;
                    case 6:
                        emu->unk_5D4D -= 2;
                        count = 0;
                        do {
                            bank = D_81530F6C[count + 0x80];
                            if (bank & 0x8000) {
                                if (bank == 0xFEFE) {
                                    emu->unk_5398 = D_8152FC98;
                                    if (func_815009E0(emu) != 0) {
                                        goto retry;
                                    }
                                } else {
                                    ram_bank = bank & 0xF;
                                    if (emu->unk_5528[ram_bank] == 0) {
                                        emu->gbAddress = ram_bank << 13;
                                        emu->transferBuffer = (u8*)emu + emu->gbAddress + 0x12F90;
                                        emu->transferSize = 0x2000;
                                        if (func_815008D8(emu, 0) != 0) {
                                            goto disconnect;
                                        }
                                        emu->unk_5528[ram_bank] = 0xFF;
                                    }
                                }
                            } else if (emu->unk_54A8[bank] == 0) {
                                emu->gbAddress = bank << 14;
                                emu->transferBuffer = func_8150D444(emu, bank);
                                emu->transferSize = 0x4000;
                                if (func_815006BC(emu) != 0) {
                                    goto retry;
                                }
                                data = emu->transferBuffer;
                                sum = 0xFEFE;
                                ptr = data;
                                for (i = 0; i < 0x150; i++) {
                                    if ((bank != 0) || ((i != 0x14E) && (i != 0x14F))) {
                                        sum += *ptr;
                                    }
                                    ptr++;
                                }
                                for (; i < 0x2000; i++) {
                                    sum += *ptr;
                                    ptr++;
                                }
                                if (sum != D_81530F6C[bank * 2 + 0x110]) {
                                    goto retry;
                                }
                                sum = 0xFEFE;
                                for (i = 0; i < 0x2000; i++) {
                                    sum += *ptr;
                                    ptr++;
                                }
                                if ((D_81530F58 != 0) && (bank == D_81530F58)) {
                                    i = 0x3FFA - D_81530F58 * 4;
                                    sum -= data[i];
                                    sum -= data[i + 1];
                                    sum -= data[0x3FFE];
                                    sum -= data[0x3FFF];
                                }
                                if (sum != D_81530F6C[bank * 2 + 0x111]) {
                                    goto retry;
                                }
                                func_81500E44(emu, bank, data);
                                emu->unk_54A8[bank] = 0xFF;
                            }
                            count++;
                        } while (((D_8152FC90 == 0) || (count < D_8152FC90)) &&
                                 (D_81530F6C[count + 0x80] != 0) && (emu->unk_5D7A != emu->unk_5D7C));
                        emu->status &= ~1;
                        if (osGbpakPower(&emu->pfs, 0) != 0) {
                            goto disconnect;
                        }
                        break;
                    case 9:
                        emu->unk_5D4D -= 0x17;
                        if (func_815006BC(emu) != 0) {
                            goto retry;
                        }
                        data = emu->transferBuffer;
                        sum = 0xFEFE;
                        ptr = data;
                        for (i = 0; i < 0x2000; i++) {
                            sum += *ptr;
                            ptr++;
                        }
                        if (sum != D_81530F6C[emu->unk_5D54 * 2 + 0x110]) {
                            goto retry;
                        }
                        sum = 0xFEFE;
                        for (i = 0; i < 0x2000; i++) {
                            sum += *ptr;
                            ptr++;
                        }
                        if ((D_81530F58 != 0) && (D_81530F58 == emu->unk_5D54)) {
                            i = 0x3FFA - D_81530F58 * 4;
                            sum -= data[i];
                            sum -= data[i + 1];
                            sum -= data[0x3FFE];
                            sum -= data[0x3FFF];
                        }
                        if (sum != D_81530F6C[emu->unk_5D54 * 2 + 0x111]) {
                            goto retry;
                        }
                        func_81500E44(emu, emu->unk_5D54, data);
                        emu->unk_54A8[emu->unk_5D54] = 0xFF;
                        emu->unk_5D54 = 0;
                        func_81510128(0);
                        emu->status &= ~1;
                        if (osGbpakPower(&emu->pfs, 0) != 0) {
                            goto disconnect;
                        }
                        break;
                    case 8:
                        emu->probeValid = 0;
                        if (func_815005D8(emu) != 0) {
                            goto retry;
                        }
                        if (func_815004B8(emu) != 0) {
                            goto retry;
                        }
                        break;
                    case 7:
                        if (func_8150019C(emu) != 0) {
                            goto retry;
                        }
                        break;
                    case 4:
                        emu->unk_5D4D -= 0x17;
                        emu->status &= ~1;
                        if (osGbpakPower(&emu->pfs, 0) != 0) {
                            goto retry;
                        }
                        break;
                    case 0:
                    default:
                        break;
                }
                emu->unk_5D47 = 0;
                break;
            case 8:
            case 11:
                if (emu->unk_5D47 != 7) {
                    break;
                }
                if (func_8150019C(emu) != 0) {
                    if (--retries == 0) {
                        retries = 5;
                        emu->unk_5D49 = 9;
                    }
                } else {
                    retries = 0x3C;
                }
                break;
            case 9:
                if (osGbpakInit(D_8152FC50, &emu->pfs, emu->unk_5D4C) != 0) {
                    retries = 5;
                } else if (func_8150019C(emu) == 0) {
                    if (--retries == 0) {
                        i = func_815005D8(emu);
                        if (i != 0) {
                            goto power_off;
                        } else if (i == 0) {
                            emu->unk_5D49 = 10;
                        }
                    }
                } else {
                    retries = 5;
                }
                break;
            case 10:
                if (func_81500B4C(emu) == 0) {
                    emu->unk_5D49 = 2;
                    emu->unk_5D47 = 0;
                    break;
                }
            power_off:
                retries = 0x3C;
                emu->status &= ~1;
                osGbpakPower(&emu->pfs, 0);
                emu->unk_5D49 = 11;
                break;
            default:
            disconnect:
                emu->unk_5D4A = 0;
                break;
        }
        emu->unk_5D48 = 0;
    }
}
