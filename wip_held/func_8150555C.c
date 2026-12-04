void func_8150555C(u16* fb) {
    s32 pad;
    s32 j;
    s32 i;
    s32 c1;
    s32 c2;
    s32 c3;
    s32 y;
    s32 x;
    s32 row;
    u16* p;
    u16* base;

    if (D_8152FC82 == 0) {
        return;
    }
    base = fb;

    switch (D_8152FC82) {
        case 0x13:
        case 0x14:
            i = (D_8152EA30->unk_53FC - func_815091B0(0x14) + 0xA2) / 2;
            func_815090B8(fb + i, 0x14);
            goto transition;
        case 0x15:
            D_8152EA54 ^= 1;
            D_8152FC7B++;
            if (D_8152FC7B >= 11) {
                D_8152FC7B = 0;
            }
            goto transition;
        case 0x16:
            i = (D_8152EA30->unk_53FC - func_815091B0(0x16) + 0xA2) / 2;
            func_815090B8(fb + i, 0x16);
        transition:
            func_81502CC0((u16*)D_8152EA48[D_8152EA54], 1, D_8152FC7B);
            D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
            D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
            D_8152E958[D_8152EA28].task.t.yield_data_size &= 0xFFFF;
            i = (D_8152EA30->unk_53FC - func_815091B0(0x15) + 0xA2) / 2;
            D_8152FC88 = 0xB;
            func_815090B8(fb + i, 0x15);
            return;

        default:
            fb = &base[D_8152EA30->unk_540A * 320 + D_8152EA30->unk_53FC / 2];
            switch (D_8152FC82) {
                case 1:
                case 18:
                    func_81501CDC(fb + 0x1B8A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
                    c3 = 8;
                    c2 = 8;
                    c1 = 0xB;
                    goto draw_items;
                case 2:
                    func_81501CDC(fb + 0x348A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
                case 4:
                case 5:
                    c3 = 8;
                    c2 = 0xB;
                    c1 = 8;
                    goto draw_items;
                case 3:
                    func_81501CDC(fb + 0x4D8A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
                    c3 = 0xB;
                    c2 = 8;
                    c1 = 8;
                draw_items:
                    func_815090B8(fb + (0xA0 - func_815091B0(3)) / 2, 3);
                    D_8152FC88 = c1;
                    func_815090B8(fb, 4);
                    D_8152FC88 = c2;
                    func_815090B8(fb, 6);
                    D_8152FC88 = c3;
                    func_815090B8(fb, 0xC);
                    for (i = 8; i < 0x94; i++) {
                        fb[80 * 320 + i] = 0xFFFF;
                    }
                    break;
            }
            break;
    }

    i = 0;
    for (j = 0; D_81510B74[j] != 0; j++) {
        x = D_81510B74[j];
        x = func_815091B0(x);
        if (i < x) {
            i = x;
        }
    }
    i = (0xA0 - i) / 2;

    switch (D_8152FC82) {
        case 1:
        case 18:
            func_815090B8(fb + i, 5);
            break;
        case 2:
            func_815090B8(fb + i, 7);
            break;
        case 3:
            func_815090B8(fb + i, 0xD);
            break;
        case 4:
            func_81501CDC(fb + 0xA00A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
        case 15:
            c2 = 8;
            c1 = 0xB;
            goto draw_submenu;
        case 5:
            func_81501CDC(fb + 0xA050, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
            c1 = 8;
            c2 = 0xB;
        draw_submenu:
            func_815090B8(fb + i, 8);
            func_815090B8(fb + i, 9);
            D_8152FC88 = c1;
            func_815090B8(fb, 0xA);
            D_8152FC88 = c2;
            func_815090B8(fb, 0xB);
            break;
    }

    switch (D_8152FC82) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            y = 0x4A;
            if (D_8152FC5A != 0) {
                func_815090B8(fb + (0xA0 - func_815091B0(0xE)) / 2, 0xE);
            }
            i = func_815091B0(0x11);
            x = func_815091B0(0x12);
            if (i < x) {
                i = x;
            }
            i = (0xA0 - i) / 2;
            if (D_8152FC5A == 1) {
                func_815090B8(fb + i, 0x11);
            } else if (D_8152FC5A == 2) {
                func_815090B8(fb + i, 0x12);
            } else {
                y = 0x32;
            }
            for (j = 1; j < 0x3F; j++) {
                fb[(y + j) * 320 + 1] = fb[(y + j) * 320 + 2] = fb[(y + j) * 320 + 0x9D] = fb[(y + j) * 320 + 0x9E] =
                    0xFFFF;
            }
            x = func_815091B0(0xF);
            for (i = 2; i < 0x9E; i++) {
                if ((i < 0x14) || (i > x + 0x1C)) {
                    fb[y * 320 + i] = fb[(y + 1) * 320 + i] = 0xFFFF;
                }
                fb[(y + 62) * 320 + i] = fb[(y + 63) * 320 + i] = 0xFFFF;
            }
            func_815090B8(fb + y * 320 - 5 * 320, 0xF);
            func_815090B8(fb + y * 320 + 48 * 320, 0x13);
            break;
    }

    x = 0x28 - D_8152FC83 * 4;
    switch (D_8152FC82) {
        case 8:
        case 9:
        case 10:
            i = 0;
            row = y * 320;
            goto draw_second;
        case 12:
        case 13:
        case 14:
            i = 0;
            row = y * 320;
            goto draw_first;
        case 7:
            i = 0;
            row = y * 320;
            goto draw_cursor;
        case 11:
            i = 0x14;
            row = y * 320;
        draw_cursor:
            func_81501CDC((y + i) * 320 + fb + 0xF14, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
            x = 0x28;
            i = 1;
        draw_first:
            switch (D_8152FC7E[0]) {
                case 0:
                default:
                    j = 0xA290;
                    break;
                case 1:
                    j = 0xA050;
                    break;
                case 2:
                    j = 0xA170;
                    break;
                case 3:
                    j = 0x9E10;
                    break;
                case 4:
                    j = 0x9CF0;
                    break;
            }
            func_81501CDC((((i == 0) ? 0x28 : x) + row) + fb + 0xCBC, (u16*)(D_8153108C + j), 0, 12, 12);
            if (i == 0) {
                break;
            }
        draw_second:
            switch (D_8152FC7E[1]) {
                case 0:
                    j = 0xA290;
                    break;
                case 1:
                default:
                    j = 0xA050;
                    break;
                case 2:
                    j = 0xA170;
                    break;
                case 3:
                    j = 0x9E10;
                    break;
                case 4:
                    j = 0x9CF0;
                    break;
            }
            func_81501CDC((((i == 0) ? 0x28 : x) + row) + fb + 0x25BC, (u16*)(D_8153108C + j), 0, 12, 12);
            break;
    }

    switch (D_8152FC82) {
        case 7:
        case 8:
        case 9:
        case 10:
            i = x + 8;
            row = y * 320;
            j = 0x30;
            goto draw_arrows;
        case 11:
        case 12:
        case 13:
        case 14:
            i = 0x30;
            row = y * 320;
            j = x + 8;
        draw_arrows:
            p = (row + i) + fb;
            func_81501CDC(p + 0xC80, (u16*)(D_8153108C + 0xA5F0), 0, 24, 12);
            func_81501CDC(p + 0xC98, (u16*)(D_8153108C + 0xA970), 0, 16, 12);
            p = (row + j) + fb;
            func_81501CDC(p + 0x257E, (u16*)(D_8153108C + 0xA3B0), 0, 24, 12);
            func_81501CDC(p + 0x2598, (u16*)(D_8153108C + 0xA970), 0, 16, 12);
            break;
    }

    switch (D_8152FC82) {
        case 9:
            j = D_8152FC7E[0];
            i = 0;
            break;
        case 13:
            i = 0x14;
            j = D_8152FC7E[1];
            break;
        default:
            return;
    }
    row = y + i;
    p = row * 320 + fb;
    func_81501CDC(p + 0xCBA, (u16*)(D_8153108C + 0xA290), 0, 12, 12);
    func_81501CDC(p + 0xCCC, (u16*)(D_8153108C + 0xA050), 0, 12, 12);
    func_81501CDC(p + 0xCDE, (u16*)(D_8153108C + 0xA170), 0, 12, 12);
    func_81501CDC(p + 0xCF0, (u16*)(D_8153108C + 0x9E10), 0, 12, 12);
    func_81501CDC(p + 0xD02, (u16*)(D_8153108C + 0x9CF0), 0, 12, 12);
    row += 7;
    x = j * 0x12 + 0x37;
    for (j = 1; j < 0x11; j++) {
        fb[(row + j) * 320 + x] = fb[(row + j) * 320 + x + 1] = fb[(row + j) * 320 + x + 0x10] =
            fb[(row + j) * 320 + x + 0x11] = 0xE71C;
    }
    for (i = 1; i < 0x10; i++) {
        fb[row * 320 + x + i] = fb[(row + 1) * 320 + x + i] = fb[(row + 16) * 320 + x + i] =
            fb[(row + 17) * 320 + x + i] = 0xE71C;
    }
}
