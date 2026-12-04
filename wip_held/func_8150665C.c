void func_8150665C(GbEmuContext* emu) {
    u8 mode;

    if (!(emu->unk_5D64[5] & 0x40)) {
        if (D_8152FC98 == D_8152FC9C + 1) {
            D_8152FCA4 += 0x53;
        } else if (D_8152FC98 == D_8152FC9C + 2) {
            D_8152FCA4 += 0xA6;
        }
        mode = D_8152FC89;
        if (((mode != 0) && (D_8152FCA4 >= 0x1366)) || ((mode == 0) && (D_8152FCA4 >= 0x1030))) {
            D_8152FCA4 -= (mode != 0) ? 0x1366 : 0x1030;
            emu->unk_5D64[1]++;
            emu->unk_5D64[1] &= 0x3F;
            if (emu->unk_5D64[1] == 60) {
                emu->unk_5D64[1] = 0;
                emu->unk_5D64[2]++;
                emu->unk_5D64[2] &= 0x3F;
                if (emu->unk_5D64[2] == 60) {
                    emu->unk_5D64[2] = 0;
                    emu->unk_5D64[3]++;
                    emu->unk_5D64[3] &= 0x1F;
                    if (emu->unk_5D64[3] == 24) {
                        emu->unk_5D64[3] = 0;
                        emu->unk_5D64[4]++;
                        if (emu->unk_5D64[4] == 0) {
                            emu->unk_5D64[5]++;
                            if (emu->unk_5D64[5] & 2) {
                                emu->unk_5D64[5] = 0x80;
                            }
                        }
                    }
                }
            }
        }
    }
    D_8152FC9C = D_8152FC98;
}
