s32 func_81506968(GbEmuContext* emu, s32 count) {
    u8* tail;
    u8* rec;
    s32 i;
    s32 crc;
    s32 sum;
    s32 flags;
    u8 stored[2];
    s32 ram_size;

    i = 0x218 - (emu->unk_53A0 >> 14) * 4;
    tail = emu->transferBuffer + i;
    if ((tail[0] != 'N') || (tail[1] != '6') || (tail[2] != '4') || (tail[3] != 'P') || (tail[4] != 'S') ||
        (tail[5] != '3')) {
        return 1;
    }
    crc = 0xFEFE;
    for (i = 0; i < (emu->unk_53A0 >> 14) * 4; i++) {
        crc = func_81506444(0xC387, crc, tail[i + 8]);
    }
    if (crc != (tail[6] << 8) + tail[7]) {
        return 1;
    }
    bcopy(tail + 8, D_81530F6C + 0x110, 0x200);
    sum = 0;
    for (i = 0; i < (emu->unk_53A0 >> 14) * 2; i++) {
        sum += D_81530F6C[i + 0x110] - 0xFEFE;
    }
    sum += tail[6];
    sum += tail[7];
    sum += D_81530F6C[i + 0x10F] >> 8;
    sum += D_81530F6C[i + 0x10F] & 0xFF;
    if ((u16)sum != emu->cartridgeId.sum) {
        return 1;
    }

    D_81530F70 = tail - 0x18;
    stored[0] = D_81530F70[6];
    stored[1] = D_81530F70[7];
    D_81530F70[6] = 0x37;
    D_81530F70[7] = 0;
    crc = 0xFEFE;
    for (i = 0; i < 0x18U; i++) {
        crc = func_81506444(0xC387, crc, D_81530F70[i]);
    }
    if (crc == (stored[0] << 8) + stored[1]) {
        rec = D_81530F60 + ((D_81530F68 * 6 + 3) & ~3);
        for (i = 0; i < count; i++, rec += 0x20) {
            if ((bcmp(rec + 0xC, D_81530F70, 4) == 0) && (D_81530F70[4] == rec[0x10]) &&
                (D_81530F70[5] == rec[0x11])) {
                D_8152FC8E = 1;
                func_81509328(*(s32*)(rec + 0x18), D_81530F6C, 0x420);
                bcopy(D_81530F70 + 0x20, D_81530F6C + 0x110, 0x200);
                break;
            }
        }
    }

    D_81530F6C[0x80] = 0;
    D_81530F6C[0x81] = 1;
    i = 2;
    ram_size = 0;
    flags = D_8151052C[emu->cartridgeId.cart_type];
    if (flags & 8) {
        D_81530F6C[0x82] = 0xFEFE;
        i = 3;
    }
    if (flags & 4) {
        if (emu->cartridgeId.ram_size < (sizeof(D_8151094C) / sizeof(D_8151094C[0]))) {
            ram_size = D_8151094C[emu->cartridgeId.ram_size];
            flags = ram_size / 0x2000;
            for (; flags > 0; flags--) {
                D_81530F6C[i++ + 0x80] = (flags - 1) | 0x8000;
            }
        }
    }
    if (emu->unk_53A0 > 0x10000) {
        D_81530F6C[i++ + 0x80] = 2;
        if (ram_size <= 0x8000) {
            D_81530F6C[i++ + 0x80] = 3;
            D_81530F6C[i++ + 0x80] = 4;
        }
    }
    D_81530F6C[i + 0x80] = 0;
    return 0;
}
