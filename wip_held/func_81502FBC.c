void func_81502FBC(void) {
    u16 color;
    s32 version;
    u8* image;
    s32 width;
    s32 extra;
    s32 total;
    s32 lamp;
    s32 x;
    s32 tier;

    version = D_8152EA30->unk_5D45;
    total = (version != 0) ? (version - 1) : 0;
    color = D_81510B64[total];
    image = D_8152EA50;
    width = func_815091B0(0);
    tier = D_8152FC5A;
    if (tier != 0) {
        if (D_8152FC5A == 1) {
            lamp = 0x18;
            extra = 0x10;
        } else {
            lamp = 0x18;
            extra = 0x18;
        }
    } else {
        D_8152FC5A = 0;
        lamp = 0;
        extra = 0;
    }
    total = width + lamp + extra;
    x = (D_8152EA30->unk_53FC - total + 0x9A) / 2;
    D_8152FC85 = x + lamp + 4;
    width = total + 8;
    func_81502BBC((s32)(image + x * 2), color, width);
    D_8152FC87 = 2;
    func_815090B8((u16*)(image + (D_8152FC85 + extra) * 2), 0);
    switch (D_8152FC5A) {
        case 2:
            func_81501CDC((u16*)(image + (D_8152FC85 - lamp) * 2 + 0x4FC), (u16*)(D_8153108C + 0x9640), 0, 0x18, 0xD);
            func_81501CDC((u16*)(image + D_8152FC85 * 2 + 0x1684), (u16*)(D_8153108C + 0x9240), 0, 0x18, 5);
            func_81501CDC((u16*)(image + D_8152FC85 * 2 + 0x520), (u16*)(D_8153108C + 0x9910), 0, 8, 6);
            break;
        case 1:
            func_81501CDC((u16*)(image + (D_8152FC85 - lamp) * 2 + 0x4FC), (u16*)(D_8153108C + 0x93D0), 0, 0x18, 0xD);
            func_81501CDC((u16*)(image + D_8152FC85 * 2 + 0x1684), (u16*)(D_8153108C + 0x9330), 0, 0x10, 5);
            break;
        default:
            return;
    }
    func_81501CDC((u16*)(image + D_8152FC85 * 2 + 0x510), (u16*)(D_8153108C + 0x9910), 0, 8, 6);
    func_81501CDC((u16*)(image + D_8152FC85 * 2 + 0x500), (u16*)(D_8153108C + 0x98B0), 0, 8, 6);
}
