void func_81502E1C(s32 overlay_index, s32 text_offset) {
    s32 x;
    s32 version;
    s32 end;
    u8* fb;
    s32 text;
    s32 width;
    u8* pos;
    s32 i;
    s32 count;

    fb = D_8152EA48[overlay_index];
    bzero(D_8152EA48[overlay_index], 0x2800);

    version = D_8152EA30->unk_5D45;
    if (version != 0) {
        version--;
    }
    if (text_offset != 0) {
        text = 2;
    } else {
        text = 1;
    }
    width = func_815091B0(text);
    x = (D_8152EA30->unk_53FC - width + 0x68) / 2;
    func_81502BBC((s32)(fb + x * 2), D_81510B64[version], width + 0x3A);
    D_8152FC87 = 2;
    func_815090B8((u16*)(fb + x * 2 + 8), text);
    end = x + width;
    pos = fb + end * 2;
    func_81501CDC((u16*)(pos + 0x790), (u16*)(D_8153108C + 0x9970), 0, 0x10, 0xA);
    count = version * 0x90;
    func_81501CDC((u16*)(pos + 0x554), (u16*)(count * 2 + D_8153108C + 0xBDB0), 0, 0xC, 0xC);
    D_8152FC86 = end + 0x1A;
    D_8152FC7B = 0;
    func_81502CC0((u16*)fb, text_offset, 0);
}
