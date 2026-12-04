void func_81509674(GbEmuClient* client) {
    u32 count = (&D_800CDA34)[8];

    if (count == D_81531078 + 1) {
        D_8152FC98++;
    } else if (count == D_81531078 + 2) {
        D_8152FC98 += 2;
    }
    D_81531078 = count;
    if (func_81506D9C(0) != 0) {
        client->buttonBindings = (D_8152FC7E[0] << 8) | ((D_8152FC7E[1] - 1) & 0xFF);
        IO_WRITE(SP_STATUS_REG, 0x8000);
        osSendMesg(&client->queue, D_8152EA74, 0);
    }

    if (D_8152FC80 == 0) {
        if (((D_8152FC54 == 0) || (D_8152FC54 == 6)) && (D_800CDA58 == 0)) {
            func_8150FE44();
        }
    } else if (D_8152FC80 == 1) {
        D_8152FC80 = 2;
    } else if (D_8152FC80 == 3) {
        D_8152FC80 = 0;
    }
}
