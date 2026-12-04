void func_815049AC(GbEmuContext* emu) {
    u8 sel;

    switch (emu->unk_5D49) {
        case 8:
            D_8152FC82 = 0x13;
            break;
        case 9:
            D_8152FC82 = 0x14;
            break;
        case 10:
            D_8152FC82 = 0x15;
            break;
        case 11:
            D_8152FC82 = 0x16;
            break;
        default:
            goto update_menu;
    }

    func_81510128(1);
    func_81510134(1);
    D_8152FC7E[0] = (D_8152FCAA == 0x20)   ? 1
                    : (D_8152FCAA == 0x10) ? 2
                    : (D_8152FCAA == 2)    ? 3
                    : (D_8152FCAA == 4)    ? 4
                                           : 0;
    D_8152FC7E[1] = (D_8152FCAA == 0x1000) ? 0
                    : (D_8152FCAA == 0x10) ? 2
                    : (D_8152FCAA == 2)    ? 3
                    : (D_8152FCAA == 4)    ? 4
                                           : 1;
    if (D_8152FC7E[0] == D_8152FC7E[1]) {
        D_8152FC7E[0] = 0;
        D_8152FC7E[1] = 1;
    }
    return;

update_menu:
    if ((D_8152FC82 == 0x13) || (D_8152FC82 == 0x14) || (D_8152FC82 == 0x15) || (D_8152FC82 == 0x16)) {
        func_81510134(1);
        func_81510128(0);
        D_8152FC82 = 0;
        return;
    }
    if (D_8152FC82 == 0) {
        if ((emu->unk_5402 & 8) && (emu->unk_5D50 == 0) && ((D_8152FC54 == 0) || (D_8152FC54 == 0xFF)) &&
            (D_8152FCA8 == 0x40)) {
            emu->unk_5409 = 0x40;
            func_81510128(1);
            func_81510134(1);
            D_8152FC82 = 1;
        }
        return;
    }

    D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460 & 0xFFFF0000;

    switch (D_8152FC82) {
        case 1:
            emu->unk_5409 -= 4;
            if (emu->unk_5409 > 0) {
                break;
            }
            emu->unk_5409 = 0;
            if (D_80087200->buttonsPressed & 0xD000) {
            exit_menu:
                D_8152FC82 = 0x12;
            } else if (D_80087200->buttonsPressed & 0x800) {
            select_3:
                func_81510134(7);
                D_8152FC82 = 3;
            } else if (D_80087200->buttonsPressed & 0x400) {
            select_2:
                func_81510134(7);
                D_8152FC82 = 2;
            }
            break;

        case 18:
            if (D_80087200->buttonsHeld == 0) {
                func_815048A0();
                emu->unk_5409 = 0x40;
                func_81510134(1);
                func_81510128(0);
                D_8152FC82 = 0;
            }
            break;

        case 2:
            if (D_80087200->buttonsPressed & 0x800) {
            select_1:
                func_81510134(7);
                D_8152FC82 = 1;
            } else if (D_80087200->buttonsPressed & 0x400) {
                goto select_3;
            } else if (D_80087200->buttonsPressed & 0x9000) {
                func_81510134(2);
                D_8152FC82 = 5;
            } else if (D_80087200->buttonsPressed & 0x4000) {
                goto exit_menu;
            }
            break;

        case 3:
            if (D_80087200->buttonsPressed & 0x800) {
                goto select_2;
            } else if (D_80087200->buttonsPressed & 0x400) {
                goto select_1;
            } else if (D_80087200->buttonsPressed & 0x9000) {
                func_81510134(6);
                D_8152FC82 = 7;
            } else if (D_80087200->buttonsPressed & 0x4000) {
                goto exit_menu;
            }
            break;

        case 4:
        case 5:
            if (D_80087200->buttonsPressed & 0x4000) {
                func_81510134(8);
                D_8152FC82 = 2;
            } else if (D_80087200->buttonsPressed & 0x300) {
                func_81510134(5);
                D_8152FC82 = (D_8152FC82 == 4) ? 5 : 4;
            } else if (D_80087200->buttonsPressed & 0x9000) {
                if (D_8152FC82 == 4) {
                    func_81510134(2);
                    D_8152FC82 = 6;
                    D_8152FC8D = 10;
                } else {
                    D_8152FC82 = 1;
                }
            }
            break;

        case 6:
            if (D_8152FC8D != 0) {
                D_8152FC8D--;
            } else {
                D_8152FC82 = 0x10;
            }
            break;

        case 7:
            switch (D_80087200->buttonsPressed) {
                case 0x4000:
                back_to_menu:
                    func_81510134(8);
                    D_8152FC82 = 3;
                    break;
                case 0x8000:
                    func_81510134(6);
                    D_8152EA68 = D_8152FC7E[0];
                    D_8152FC83 = 0;
                    D_8152FC82 = 8;
                    break;
                case 0x1000:
                    sel = 0;
                    goto set_sel0;
                case 0x20:
                    sel = 1;
                    goto set_sel0;
                case 0x10:
                    sel = 2;
                    goto set_sel0;
                case 2:
                    sel = 3;
                    goto set_sel0;
                case 4:
                    sel = 4;
                set_sel0:
                    if (sel == D_8152FC7E[1]) {
                        func_81510134(3);
                    } else {
                        D_8152FC7E[0] = sel;
                        func_81510134(6);
                        if (D_8152FC82 == 9) {
                            D_8152FC82 = 10;
                        }
                    }
                    break;
                case 0x800:
                case 0x400:
                    func_81510134(7);
                    D_8152FC82 = 0xB;
                    break;
            }
            break;

        case 11:
            switch (D_80087200->buttonsPressed) {
                case 0x4000:
                    goto back_to_menu;
                case 0x8000:
                    func_81510134(6);
                    D_8152FC83 = 0;
                    D_8152EA68 = D_8152FC7E[1];
                    D_8152FC82 = 0xC;
                    break;
                case 0x1000:
                    sel = 0;
                    goto set_sel1;
                case 0x20:
                    sel = 1;
                    goto set_sel1;
                case 0x10:
                    sel = 2;
                    goto set_sel1;
                case 2:
                    sel = 3;
                    goto set_sel1;
                case 4:
                    sel = 4;
                set_sel1:
                    if (sel == D_8152FC7E[0]) {
                        func_81510134(3);
                    } else {
                        D_8152FC7E[1] = sel;
                        func_81510134(6);
                        if (D_8152FC82 == 0xD) {
                            D_8152FC82 = 0xE;
                        }
                    }
                    break;
                case 0x800:
                case 0x400:
                    func_81510134(7);
                    D_8152FC82 = 7;
                    break;
            }
            break;

        case 8:
        case 12:
            if (D_8152FC83 < 10) {
                D_8152FC83++;
            } else if (D_8152FC82 == 8) {
                D_8152FC82 = 9;
            } else {
                D_8152FC82 = 0xD;
            }
            break;

        case 9:
            switch (D_80087200->buttonsPressed) {
                case 0x4000:
                    func_81510134(8);
                    D_8152FC7E[0] = D_8152EA68;
                    D_8152FC82 = 0xA;
                    break;
                case 0x8000:
                    if (D_8152FC7E[1] == D_8152FC7E[0]) {
                        func_81510134(3);
                    } else {
                        func_81510134(6);
                        D_8152FC82 = 0xA;
                    }
                    break;
                case 0x200:
                    D_8152FC7E[0]--;
                    if ((D_8152FC7E[0] < 0) || (D_8152FC7E[0] >= 5)) {
                        D_8152FC7E[0] = 0;
                    }
                    func_81510134(5);
                    break;
                case 0x100:
                    D_8152FC7E[0]++;
                    if (D_8152FC7E[0] >= 5) {
                        D_8152FC7E[0] = 4;
                    }
                    func_81510134(5);
                    break;
                case 0x1000:
                    sel = 0;
                    goto set_sel0;
                case 0x20:
                    sel = 1;
                    goto set_sel0;
                case 0x10:
                    sel = 2;
                    goto set_sel0;
                case 2:
                    sel = 3;
                    goto set_sel0;
                case 4:
                    sel = 4;
                    goto set_sel0;
            }
            break;

        case 13:
            switch (D_80087200->buttonsPressed) {
                case 0x4000:
                    func_81510134(8);
                    D_8152FC7E[1] = D_8152EA68;
                    D_8152FC82 = 0xE;
                    break;
                case 0x8000:
                    if (D_8152FC7E[1] == D_8152FC7E[0]) {
                        func_81510134(3);
                    } else {
                        func_81510134(6);
                        D_8152FC82 = 0xE;
                    }
                    break;
                case 0x200:
                    D_8152FC7E[1]--;
                    if ((D_8152FC7E[1] < 0) || (D_8152FC7E[1] >= 5)) {
                        D_8152FC7E[1] = 0;
                    }
                    func_81510134(5);
                    break;
                case 0x100:
                    D_8152FC7E[1]++;
                    if (D_8152FC7E[1] >= 5) {
                        D_8152FC7E[1] = 4;
                    }
                    func_81510134(5);
                    break;
                case 0x1000:
                    sel = 0;
                    goto set_sel1;
                case 0x20:
                    sel = 1;
                    goto set_sel1;
                case 0x10:
                    sel = 2;
                    goto set_sel1;
                case 2:
                    sel = 3;
                    goto set_sel1;
                case 4:
                    sel = 4;
                    goto set_sel1;
            }
            break;

        case 10:
        case 14:
            if (D_8152FC83 != 0) {
                D_8152FC83--;
            } else if (D_8152FC82 == 10) {
                D_8152FC82 = 7;
            } else {
                D_8152FC82 = 0xB;
            }
            break;

        case 15:
            if (D_80087200->buttonsHeld == 0) {
                func_815048A0();
                D_8152FC82 = 0x10;
            }
            break;

        case 16:
            D_8152FCA8 -= 4;
            if (D_8152FCA8 > 0) {
                break;
            }
            D_8152FCA8 = 0;
            D_8152FC82 = 0x11;
            /* fallthrough */
        case 17:
            func_81510134(1);
            func_81510128(0);
            func_8150FAB0();
            break;
    }
}
