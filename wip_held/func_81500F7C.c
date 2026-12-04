// Loads ROM bank `bank` into `dst` from the stored bank images: fill-only banks, or a
// compressed image plus XOR patch records. Each 8 KB half is checksummed; a mismatch hangs.
// Returns the bank, or 0 when it is not stored.
s32 func_81500F7C(GbEmuContext* emu, u8* dst, s32 bank) {
    s32 i;
    s32 entry;
    s32 rec;
    s32 size;
    u8* start = dst;
    u8* patch;
    u8* target;
    s32 count;
    s32 j;

    if (bank == 0) {
        return bank;
    }
    if (D_8152FC8B == 0) {
        count = bank / 8 + 8;
        if ((D_8152FC8E == 0) || !(D_81530F70[count] & (1 << (bank & 7)))) {
            return 0;
        }
    }

    entry = D_81530F6C[bank];
    if (entry >= 0xFF00) {
        for (i = 0; i < 0x4000; i++) {
            *dst++ = entry;
        }
        return bank;
    }
    if (entry < D_81530F68) {
        rec = entry * 6;
        i = (D_81530F60[entry * 6 + 0] << 16) + (D_81530F60[entry * 6 + 1] << 8) + D_81530F60[entry * 6 + 2];
        size = (D_81530F60[entry * 6 + 4] << 8) + D_81530F60[entry * 6 + 5];
        func_81509328(i, D_81530F64, (size + 1) & ~1);
        func_8000B6C0(D_81530F64, dst);
        if (D_81530F60[entry * 6 + 3] != 0) {
            func_81509328((size & ~1) + i, D_81530F64, 0x8000);
            patch = D_81530F64 + (size & 1);
            for (j = 0; j < D_81530F60[rec + 3]; j++) {
                while (*patch != 0xFF) {
                    target = dst + ((patch[0] << 8) + patch[1]);
                    count = patch[2];
                    patch += 3;
                    while (count != 0) {
                        *target++ ^= *patch++;
                        count--;
                    }
                }
                patch++;
            }
        }

        for (i = 0; i < 2; i++) {
            count = 0xFEFE;
            for (j = 0; j < 0x2000; j++) {
                count += *dst++;
            }
            if ((u16)count != D_81530F6C[bank * 2 + i + 0x110]) {
                while (TRUE) {}
            }
        }
        func_81500E44(emu, bank, start);
        return bank;
    }
    return 0;
}
