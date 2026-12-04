// Writes back to the cartridge: either one 256-byte RAM page (staged in D_81530D58, read back
// into D_81530E58 and compared) or, when unk_5D51 is set, the five MBC3 clock registers, which
// are then latched and read back. Returns 0x4D when the clock read-back differs.
s32 func_81500B4C(GbEmuContext* emu) {
    s32 ret;
    u8 buf[32];
    s32 i;
    s32 tries;

    if (emu->unk_5D51 == 0) {
        emu->transferBuffer = D_81530D58;
        ret = func_815008D8(emu, 1);
        if (ret == 0) {
            emu->transferBuffer = D_81530E58;
            ret = func_815008D8(emu, 0);
            if (ret == 0) {
                ret = bcmp(D_81530D58, D_81530E58, 0x100);
                if ((ret == 0) && (emu->unk_59B8[emu->gbAddress >> 8] != 0)) {
                    emu->unk_59B8[emu->gbAddress >> 8] = 2;
                }
            }
        }
        return ret;
    }

    tries = 1;
    ret = func_815005D8(emu);
    if (ret == 0) {
        for (ret = 31; ret >= 0; ret--) {
            buf[ret] = 0xC;
        }
        ret = osGbpakReadWrite(&emu->pfs, 1, 0x4000, buf, sizeof(buf));
        if (ret == 0) {
            for (ret = 31; ret >= 0; ret--) {
                buf[ret] = 0xC1;
            }
            ret = osGbpakReadWrite(&emu->pfs, 1, 0xA000, buf, sizeof(buf));
            if (ret == 0) {
                ret = func_815009E0(emu);
                if ((ret == 0) && (emu->rtcRegisters[4] == 0xC1)) {
                    for (i = 0; i < 5; i++) {
                        for (ret = 31; ret >= 0; ret--) {
                            buf[ret] = i + 8;
                        }
                        ret = osGbpakReadWrite(&emu->pfs, 1, 0x4000, buf, sizeof(buf));
                        if (ret != 0) {
                            break;
                        }
                        for (ret = 31; ret >= 0; ret--) {
                            buf[ret] = emu->unk_5D6D[i];
                        }
                        ret = osGbpakReadWrite(&emu->pfs, 1, 0xA000, buf, sizeof(buf));
                        if (ret != 0) {
                            break;
                        }
                    }
                    if (ret == 0) {
                        ret = func_815009E0(emu);
                        i = 0;
                        if (ret == 0) {
                            do {
                                if (emu->unk_5D6D[i] != emu->rtcRegisters[i]) {
                                    if (--tries == 0) {
                                        ret = 0x4D;
                                        break;
                                    }
                                    i = 0;
                                } else {
                                    i++;
                                }
                            } while ((ret == 0) && (i < 5));
                        }
                        if ((ret == 0) && (emu->unk_59B8[0x100] != 0)) {
                            emu->unk_59B8[0x100] = 2;
                        }
                    }
                }
            }
        }
    }
}
