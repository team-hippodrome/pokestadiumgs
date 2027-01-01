#include "global.h"
#include "gb_tower_emulator.h"
#include "controller.h"

void _bcopy(void* src, void* dst, s32 size);

extern u8 D_81530D18[32];
extern u8 D_81530D38[32];
extern u8 D_81530D58[0x100];
extern u8 D_81530E58[0x100];
s32 func_815009E0(GbEmuContext* emu);
extern u8 D_815109A6[]; // last of the seven supported cartridge titles, 11 bytes each
extern u8 D_815109B4[];
extern u8 D_815109B8[];
extern u8 D_815109C8[];
extern u8 D_815109D4[];
extern u8 D_8152FC8B;
extern u8 D_8152FC8E;
extern u8* D_81530F60; // stored bank records, 6 bytes each
extern u8* D_81530F64; // staging buffer
extern s32 D_81530F68; // number of stored bank records
extern u16* D_81530F6C; // per-bank record index (0xFFxx = filled with xx), then checksums
extern u8* D_81530F70;
extern u8* D_8153108C; // UI graphics
extern u16 D_815109E4[16]; // text palettes 0-11
extern u16 D_81510A04[16];
extern u16 D_81510A24[16];
extern u16 D_81510A44[16];
extern u16 D_81510A64[16];
extern u16 D_81510A84[16];
extern u16 D_81510AA4[16];
extern u16 D_81510AC4[16];
extern u16 D_81510AE4[16];
extern u16 D_81510B04[16];
extern u16 D_81510B24[16];
extern u16 D_81510B44[16];
extern u8* D_8152EA70; // from Font_LoadAnkTables
extern u8 D_8152FC87; // text draw mode: 0 draw, 1 measure only, 2 additive blend
extern u8 D_8152FC88; // palette swapped in by the \\R escape
extern u8* D_8153107C; // glyph widths, 10-pixel font
extern u8* D_81531080; // glyph widths, other font
extern u8* D_81531084; // glyph bitmaps, 10-pixel font
extern u8* D_81531088; // glyph bitmaps, other font
s32 Font_GetGlyphIndex(s32 c);
void func_81509328(s32 romOffset, void* dst, s32 size);
void func_8000B6C0(void* src, void* dst);
void func_815092BC(s32 romAddress, void* dst, s32 size);
s32 RomTable_GetArchiveAddress(s32 arg0);
void Dma_ReadRomChunks(u8* dst, u8* romStart, u8* romEnd, s32 arg3);
extern GfxImage* D_8152E950; // framebuffers
extern GfxImage* D_8152E954;
extern u8 D_1600010[];
extern u8 D_1600630[];
extern u8 D_16061C0[];
s32 GbSave_GetActivePort(void);
s32 func_8005DF48(s32 index);
s32 func_8150FE44(void);
void func_81502FBC(void);
extern u8 D_8152FC5A;
extern u8* D_8152EA50;
extern u8 D_8152FC80;
extern s32 D_8152FC54;
s32 ResourceManager_Init(u16 flags);
s32 func_8004C4B0(s32 value);
void* Text_GetString(s32 arg0, s32 arg1);
void func_8004C398(void);
extern s8 D_8152FCB0[]; // strings copied from the message table
extern s8* D_81530CB0[0x18];
typedef struct {
    /* 0x00 */ u16* x;
    /* 0x04 */ u8* y;
    /* 0x08 */ s8* lineHeight;
    /* 0x0C */ s8* fontSize;
    /* 0x10 */ s8* palette;
} GbTextLayout;
extern GbTextLayout* D_81530F74;
extern u8 D_81530F78[];
s32 func_81501DCC(u16* fb, s32 x, s32 y, s32 lineHeight, s32 fontSize, s32 palette, u8* str);
void func_81502698(s32 dst, u16* src, s32 color, s32 width, s32 height);
extern u8 D_8152FC7E[2];
extern u16 D_8152FCAA;
extern u16 D_8152FCAC;
extern s32 D_81531090;
extern s32 D_81531094;
extern u32 D_815310A8;
extern u32 D_815310AC;
extern u32 D_815310B0;
extern u32 D_815310B4;
extern u8 D_815310B8;
extern u8 D_815310B9; // active controller port
extern u8* D_81531098; // loading screen origin for the active port
extern u8* D_8152EA64; // emulator heap cursor
void func_815024B8(u16* dst);
void func_8150327C(s32 dst, s32 frame);
void func_815039B4(u16* src, u16* overlay, s16* dst, s32 height, s32 scroll_x);
extern u8 D_8152FC86;
extern GbEmuContext* D_8152EA30;
extern u8* D_8152EA48[3]; // access overlay images, then the status bar image
extern u16 D_81510B64[]; // cartridge version colors
extern u8 D_8152FC7B;
extern u8 D_8152FC85;
extern u8 D_81510464[]; // boot logo tiles
extern u8 D_8152FC89;
extern s32 D_8152EA60;
void func_815099E0(GbEmuContext* emu);
s32 func_815090B8(u16* fb, s32 index);
s32 func_815091B0(s32 index);
typedef struct {
    /* 0x0000 */ u8 unk_0000[0x21E4];
    /* 0x21E4 */ OSMesgQueue queue; // carries the fragment id to load on exit (0 = back to the menu)
    /* 0x21FC */ u8* font1;
    /* 0x2200 */ u8* font2;
    /* 0x2204 */ u16 (*partyIcons)[6][0x640];
    /* 0x2208 */ s16 buttonBindings; // launch parameters: 8 bytes copied in by GbTower_Start, out by GbTower_Stop
    /* 0x220A */ u8 unk_220A;
    /* 0x220B */ u8 unk_220B;
    /* 0x220C */ u8 unk_220C;
} GbEmuClient;
extern GbTextLayout D_81511088;
extern GbTextLayout D_8151109C;
extern GbTextLayout D_815110B0;
extern GbTextLayout D_815110C4;
extern GbTextLayout D_815110D8;
extern GbTextLayout D_815110EC;
extern u8 D_8152FC8C;
extern u8 D_8152FC60;
extern u8 D_8152FC68;
extern u8 D_8152FC7C;
s32 Game_GetLanguageMode(void);
u8* Font_LoadAnkTables(void);
void func_81503F90(s32 tvType, s32 port, OSId thread_id, s32 thread_priority, OSMesgQueue* si_event_queue,
                   u16 (*party_icons)[6][0x640]);
void func_81502E1C(s32 overlay_index, s32 text_offset);
void func_81502FBC(void);
extern u32 D_81531078;
extern s32 D_8152FC98;
extern s32 D_8152FC9C; // D_8152FC98 at the last clock tick
extern u32 D_8152FCA4; // clock tick accumulator
extern s32 D_8152EA74;
extern u8* D_8152EA6C; // emulator heap start
extern S1_UnkStruct80001380 D_8152E958[2]; // RSP render tasks
extern s32 D_8152EA5C;
extern OSViMode D_800A0080;
extern volatile u8 D_8152FC58;
extern OSMesgQueue* D_8152FC50;
extern OSMesgQueue D_8152FC38; // Transfer Pak thread queue
extern OSMesg D_8152FC28[4]; // its messages; the thread's stack ends here
extern OSThread D_8152EA78; // Transfer Pak thread
extern u8 D_8152EC28[0x1000]; // Transfer Pak thread stack
extern s32 D_8152EA28; // framebuffer index
extern u8* D_8152EA58;
extern u8* D_815310A0[2];
extern u8 D_8152FC78;
extern u8 D_8152FC70;
extern u8 D_8152FC79;
extern u16 D_8152FC90;
extern u8* D_8152EA38[2]; // border images
extern u8* D_81530F5C;
void func_815012FC(void* arg);
void func_81509368(u8* dst);
void func_815093B0(u8* dst);
void func_815093F8(u8* dst);
void func_8150DD20(void);
void func_8150FB5C(u8* noise_table);
void func_81510128(s32 enabled);
void func_8150E04C(s32 double_speed);
void func_8150FAB0(void);
void func_8150F93C(u16 address, u8 value, u16 time);
void func_8150FD60(void);
void* GfxImage_Allocate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 main_pool_alloc(s32 arg0, s32 arg1);
s32 func_81506D9C(s32 arg0);


// Returns 99 when osGbpakCheckConnector succeeds but the status lacks bits 0 and 3.
s32 func_81500020(GbEmuContext* emu) {
    s32 result;

    result = osGbpakCheckConnector(&emu->pfs, &emu->status);
    if ((result == 0) && ((emu->status & 9) != 9)) {
        return 99;
    }
    return result;
}

// Fills a 32-byte block with one value and writes it to a cartridge address; MBC register
// writes go through the Transfer Pak this way.
s32 func_81500078(GbEmuContext* emu, u16 address, s32 value) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_81530D18[i] = value;
    }
    return osGbpakReadWrite(&emu->pfs, 1, address, D_81530D18, 32);
}

// Puts the cartridge MBC into a known state (RAM enable, bank 0, ROM banking mode,
// ROM bank 1) and records the banks it selected.
s32 func_815000DC(GbEmuContext* emu) {
    s32 ret;

    if (!(ret = func_81500078(emu, 0, 0xA)) && !(ret = func_81500078(emu, 0x6000, 1)) &&
        !(ret = func_81500078(emu, 0x4000, 0)) && !(ret = func_81500078(emu, 0x6000, 0)) &&
        !(ret = func_81500078(emu, 0x4000, 0)) && !(ret = func_81500078(emu, 0x2100, 1))) {
        emu->pakRomBank = 1;
        emu->pakRamBank = 0;
        emu->pakMbcMode = 0;
    }

    return ret;
}

// Reads the Transfer Pak status; returns 0 only when bit 7 is set and bit 6 is clear.
s32 func_8150019C(GbEmuContext* emu) {
    s32 ret;

    ret = osGbpakGetStatus(&emu->pfs, &emu->status);
    if (ret == 0) {
        ret = (emu->status & 0xC0) ^ 0x80;
    }
    return ret;
}

// Selects the MBC ROM bank through the Transfer Pak, switching to ROM banking mode and
// writing the upper bank bits (bank / 32) when they change.
s32 func_815001E4(GbEmuContext* emu, s32 rom_bank) {
    s32 upper_bank;
    s32 ret;

    ret = 0;
    emu->pakRamBank = 0xFF;
    if (emu->pakMbcMode != 0) {
        emu->pakRomBank = 0xFFFFU;
        ret = func_81500078(emu, 0x6000, 0);
        if (ret == 0) {
            emu->pakMbcMode = 0U;
        }
    }
    if (ret == 0) {
        if (rom_bank != emu->pakRomBank) {
            upper_bank = rom_bank / 32;
            if (upper_bank != ((s32)emu->pakRomBank / 32)) {
                emu->pakRomBank = 0xFFFEU;
                ret = func_81500078(emu, 0x4000, upper_bank);
            }
            if (ret == 0) {
                emu->pakRomBank = 0xFFFDU;
                ret = func_81500078(emu, 0x2100, rom_bank);
                if (ret == 0) {
                    emu->pakRomBank = (u16)rom_bank;
                }
            }
        }
    }
    return ret;
}

// Selects a cartridge RAM bank through the Transfer Pak (MBC RAM banking mode).
s32 func_815002BC(GbEmuContext* emu, s32 ram_bank) {
    s32 ret;

    ret = 0;
    emu->pakRomBank = 0xFFFF;
    if (emu->pakMbcMode != 1) {
        emu->pakRamBank = 0xFFU;
        ret = func_81500078(emu, 0x6000, 1);
        if (ret == 0) {
            emu->pakMbcMode = 1U;
        }
    }
    if ((ret == 0) && (ram_bank != emu->pakRamBank)) {
        ret = func_81500078(emu, 0x4000, ram_bank);
        if (ret == 0) {
            emu->pakRamBank = ram_bank;
        }
    }
    return ret;
}

// Reads the 32-byte probe block back from cartridge RAM and compares it with probePattern.
s32 func_81500358(GbEmuContext* emu) {
    s32 ret;

    ret = func_815002BC(emu, emu->probeAddress / 8192);
    if (ret == 0) {
        ret = osGbpakReadWrite(&emu->pfs, 0, ((emu->probeAddress & 0x1FFF) | 0xA000), D_81530D38,
                               sizeof(D_81530D38));
        if (ret == 0) {
            ret = bcmp(D_81530D38, emu->probePattern, sizeof(D_81530D38));
        }
    }
    return ret;
}

// Fills probePattern for the writable-RAM probe: mode 3 all zeros, mode 2 all ones,
// mode 1 DP counters and osGetCount values so the pattern differs each run.
void func_815003EC(GbEmuContext* emu, s32 mode) {
    s32 i;

    switch (mode) {
        case 3:
            for (i = 0; i < 8; i++) {
                emu->probePattern[i] = 0;
            }
            break;
        case 2:
            for (i = 0; i < 8; i++) {
                emu->probePattern[i] = -1;
            }
            break;
        case 1:
            osDpGetCounters(&emu->probePattern[0]);
            emu->probePattern[3] = osGetCount();
            osWritebackDCacheAll();
            osDpGetCounters(&emu->probePattern[4]);
            emu->probePattern[7] = osGetCount();
            break;
    }
}

// Writes the probe block to cartridge RAM and verifies the readback three times (zeros,
// ones, counters) to confirm that the cartridge RAM is present and writable.
s32 func_815004B8(GbEmuContext* emu) {
    s32 ret;
    s32 count;

    count = 3;
    do {
        func_815003EC(emu, count);
        ret = func_815002BC(emu, emu->probeAddress / 8192);
        if (ret == 0) {
            ret = osGbpakReadWrite(&emu->pfs, 1, ((emu->probeAddress & 0x1FFF) | 0xA000), emu->probePattern,
                                   sizeof(D_81530D38));
            if (ret == 0) {
                ret = osGbpakReadWrite(&emu->pfs, 0, ((emu->probeAddress & 0x1FFF) | 0xA000), D_81530D38,
                                       sizeof(D_81530D38));
                if (ret == 0) {
                    ret = bcmp(D_81530D38, emu->probePattern, sizeof(D_81530D38));
                    if (ret == 0) {
                        count -= 1;
                        if (count == 0) {
                            emu->probeValid = 1;
                            break;
                        }
                    }
                }
            }
        }
    } while (ret == 0);
    return ret;
}

// Before each transfer: checks the connector, resets the mapper, re-reads the cartridge
// header and compares it with cartridgeId (detects a swapped cartridge), then re-verifies
// the RAM probe block if one was written.
s32 func_815005D8(GbEmuContext* emu) {
    s32 ret;

    ret = 0;
    bzero(&emu->gbpakId, sizeof(emu->gbpakId));
    if (!(emu->status & 1)) {
        ret = func_81500020(emu);
        if (ret == 0) {
            ret = func_815000DC(emu);
            if (ret == 0) {
                ret = osGbpakReadId(&emu->pfs, &emu->gbpakId, &emu->status);
                if (ret == 0) {
                    ret = bcmp(&emu->cartridgeId, &emu->gbpakId, sizeof(emu->cartridgeId));
                    if ((ret == 0) && (emu->probeValid != 0)) {
                        emu->probeValid = 0U;
                        ret = func_81500358(emu);
                        if (ret == 0) {
                            ret = func_815004B8(emu);
                        }
                        emu->probeValid = 1U;
                    }
                }
            }
        }
    }
    if (ret != 0) {
        emu->status = (u8)(emu->status & 0xFFFE);
    }
    return ret;
}

// Reads transferSize bytes of cartridge ROM at gbAddress into transferBuffer in 16 KB bank
// steps and adds every byte to romChecksum.
s32 func_815006BC(GbEmuContext* emu) {
    s32 checksum = 0;
    s32 chunk_size;
    s32 bank_chunk_size;
    s32 remaining;
    s32 ret;
    u32 rom_address;
    u8* dst;
    u32 offset;
    u32 temp;

    ret = func_815005D8(emu);
    dst = emu->transferBuffer;
    rom_address = emu->gbAddress;
    remaining = emu->transferSize;

    if (ret == 0 && rom_address < 0x4000U) {
        temp = rom_address;
        temp += remaining;
        if (temp >= 0x4001U) {
            chunk_size = 0x4000 - rom_address;
        } else {
            chunk_size = remaining;
        }

        ret = osGbpakReadWrite(&emu->pfs, 0, rom_address, dst, chunk_size);

        if (ret == 0) {
            ret = chunk_size;

            while (ret != 0) {
                checksum += *dst;
                dst++;
                ret--;
            }
            remaining -= chunk_size;
            rom_address = 0x4000;
        }
    }

    while (ret == 0 && remaining != 0) {
        ret = func_815001E4(emu, rom_address >> 14);
        if (ret == 0) {
            offset = rom_address & 0x3FFF;
            temp = offset;
            temp += remaining;
            if (temp >= 0x4001U) {
                bank_chunk_size = 0x4000 - offset;
            } else {
                bank_chunk_size = remaining;
            }

            ret = osGbpakReadWrite(&emu->pfs, 0, (offset | 0x4000), dst, bank_chunk_size);

            if (ret == 0) {
                ret = bank_chunk_size;

                while (ret != 0) {
                    checksum += *dst;
                    dst++;
                    ret--;
                }

                remaining -= bank_chunk_size;
                rom_address = (rom_address + 0x4000) & ~0x3FFF;
            }
        }
    }

    if (ret == 0) {
        ret = func_8150019C(emu);
        if (ret == 0) {
            emu->romChecksum += checksum;
        }
    }

    return ret;
}

// Reads (is_write == 0) or writes (is_write != 0) transferSize bytes of banked cartridge RAM
// at gbAddress, selecting each 8 KB bank as it goes.
s32 func_815008D8(GbEmuContext* emu, s32 is_write) {
    s32 bank_offset;
    s32 chunk_size;
    s32 remaining;
    u8* buffer;
    s32 var_v0;
    s32 var_v1;
    u32 ram_address;

    var_v0 = func_815005D8(emu);
    var_v1 = var_v0;
    buffer = emu->transferBuffer;
    ram_address = emu->gbAddress;
    remaining = emu->transferSize;
    while ((var_v0 == 0) && (remaining != 0)) {
        var_v0 = func_815002BC(emu, ram_address >> 13);
        var_v1 = var_v0;
        if (var_v0 == 0) {
            bank_offset = ram_address & 0x1FFF;
            if ((u32)(bank_offset + remaining) >= 0x2001U) {
                chunk_size = 0x2000 - bank_offset;
            } else {
                chunk_size = remaining;
            }
            var_v0 = osGbpakReadWrite(&emu->pfs, is_write, (bank_offset | 0xA000) & 0xFFFF, buffer, chunk_size);
            var_v1 = var_v0;
            buffer += chunk_size;
            remaining -= chunk_size;
            ram_address = (ram_address + 0x2000) & ~0x1FFF;
        }
    }
    if (var_v0 == 0) {
        var_v1 = func_8150019C(emu);
    }
    return var_v1;
}

// Latches the cartridge MBC3 clock (write 0 then 1 to 0x6000), then reads clock registers
// 0x08-0x0C into rtcRegisters. The pass is repeated once if the seconds read back as 0.
s32 func_815009E0(GbEmuContext* emu) {
    s32 ret;
    u8 buf[32];
    s32 i;
    s32 retry;

    ret = func_815005D8(emu);
    if (ret == 0) {
        for (ret = 0x1F; ret >= 0; ret--) {
            buf[ret] = ret >> 4;
        }
        ret = osGbpakReadWrite(&emu->pfs, 1, 0x6000, buf, 0x20);
        i = 5;
        retry = 5;
        if (ret == 0) {
            do {
                do {
                    for (ret = 0x1F; ret >= 0; ret--) {
                        buf[ret] = i + 7;
                    }
                    ret = osGbpakReadWrite(&emu->pfs, 1, 0x4000, buf, 0x20);
                    if (ret != 0) {
                        break;
                    }
                    ret = osGbpakReadWrite(&emu->pfs, 0, 0xA000, buf, 0x20);
                    if (ret != 0) {
                        break;
                    }
                    emu->rtcRegisters[i - 1] = buf[0x1F];
                    i--;
                    if (i == 0) {
                        if (emu->rtcRegisters[0] == 0 && !(emu->rtcRegisters[4] & 0x40)) {
                            i = retry;
                            retry = 0;
                        }
                    }
                } while (ret == 0 && i != 0);
            } while (0);
        }
    }
    emu->pakRomBank = 0xFFFF;
    emu->pakRamBank = 0xFF;
    emu->pakMbcMode = 1;
    return ret;
}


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

// Matches an 11-byte cartridge title against the seven supported games. Returns 1-7, or 0.
s32 func_81500DD8(u8* title) {
    u8* entry = D_815109A6;
    s32 i;

    for (i = 7; i != 0; i--) {
        if (bcmp(entry, title, 11) == 0) {
            return i;
        }
        entry -= 11;
    }
    return i;
}

// Patches three ROM banks of early Japanese cartridge revisions (version 0-1) as they are
// loaded.
void func_81500E44(GbEmuContext* emu, s32 bank, u8* data) {
    if (emu->cartridgeId.country_code != 0) {
        return;
    }
    if ((emu->unk_5D45 != 5) && (emu->unk_5D45 != 6)) {
        return;
    }
    if (emu->cartridgeId.version >= 2) {
        return;
    }
    if ((emu->cartridgeId.version == 0) && (bank == 0x23)) {
        bcopy(D_815109B4, data + 0x1032, 3);
        bcopy(D_815109B8, data + 0x3FF0, 15);
    }
    if ((emu->cartridgeId.version < 2) && (bank == 0xA)) {
        bcopy(D_815109B4, data + 0x270B, 3);
        bcopy(D_815109C8, data + 0x3FF0, 9);
    }
    if ((emu->cartridgeId.version < 2) && (bank == 0xD)) {
        bcopy(D_815109B4, data + 0x51A, 3);
        bcopy(D_815109D4, data + 0x3FF0, 15);
    }
}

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

#ifdef VERSION_JP
    if (D_8152FC8B == 0) {
        return 0;
    }
#endif
    if (bank == 0) {
        return bank;
#ifndef VERSION_JP
    }
    if (D_8152FC8B == 0) {
        count = bank / 8 + 8;
        if ((D_8152FC8E == 0) || !(D_81530F70[count] & (1 << (bank & 7)))) {
            return 0;
        }
#endif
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

        for (size = 0; size < 2; size++) {
            rec = 0xFEFE;
            for (entry = 0; entry < 0x2000; entry++) {
                rec += *dst++;
            }
            if ((u16)rec != D_81530F6C[bank * 2 + size + 0x110]) {
                while (TRUE) {}
            }
        }
        func_81500E44(emu, bank, start);
        return bank;
    }
    return 0;
}

extern s32 D_81530F58; // fast-boot bank whose last four checksummed bytes are patched in place
u8* func_8150D444(GbEmuContext* emu, s32 bank);
s32 func_81500B4C(GbEmuContext* emu);

void func_815012FC(void* arg) {
    s32 pad;
    s32 retries;
    GbEmuContext* emu;
    u16 sum;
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
        if ((emu->unk_5D4A == 0) && (emu->pakPort < 4)) {
            emu->unk_5D47 = 0;
            emu->unk_5D48 = 0;
            continue;
        }

        emu->unk_5D4D = 0x49;
        // FAKE: this one-pass do-while only adds uopt basic blocks. Without them the address of
        // D_8152FC50 and the constant 2 take s7/fp instead of count and its doubled table offset.
        do {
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
                    if (osGbpakInit(D_8152FC50, &emu->pfs, emu->pakPort) != 0) {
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
                                    sum = 0xFEFE;
                                    ptr = emu->transferBuffer;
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
                                        sum -= emu->transferBuffer[i];
                                        sum -= emu->transferBuffer[i + 1];
                                        sum -= emu->transferBuffer[0x3FFE];
                                        sum -= emu->transferBuffer[0x3FFF];
                                    }
                                    if (sum != D_81530F6C[bank * 2 + 0x111]) {
                                        goto retry;
                                    }
                                    func_81500E44(emu, bank, emu->transferBuffer);
                                    emu->unk_54A8[bank] = 0xFF;
                                }
                                count++;
                            } while (((D_8152FC90 == 0) || (count < D_8152FC90)) &&
                                     (D_81530F6C[count + 0x80] != 0) && (emu->unk_5D7C != emu->unk_5D7A));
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
                            sum = 0xFEFE;
                            ptr = emu->transferBuffer;
                            for (i = 0; i < 0x2000; i++) {
                                sum += *ptr;
                                ptr++;
                            }
                            if (sum == D_81530F6C[emu->unk_5D54 * 2 + 0x110]) {
                                sum = 0xFEFE;
                            } else {
                                goto retry;
                            }
                            for (i = 0; i < 0x2000; i++) {
                                sum += *ptr;
                                ptr++;
                            }
                            if ((D_81530F58 != 0) && (D_81530F58 == emu->unk_5D54)) {
                                i = 0x3FFA - D_81530F58 * 4;
                                sum -= emu->transferBuffer[i];
                                sum -= emu->transferBuffer[i + 1];
                                sum -= emu->transferBuffer[0x3FFE];
                                sum -= emu->transferBuffer[0x3FFF];
                            }
                            if (sum != D_81530F6C[emu->unk_5D54 * 2 + 0x111]) {
                                goto retry;
                            }
                            func_81500E44(emu, emu->unk_5D54, emu->transferBuffer);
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
                    if (osGbpakInit(D_8152FC50, &emu->pfs, emu->pakPort) != 0) {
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
        } while (0);
        emu->unk_5D48 = 0;
    }
}


s32 func_81501C50(s32 dst, s32 src) {
    return (src & 1) ? src : dst;
}

s32 func_81501C6C(s32 dst, s32 src) {
    return (src & 1) ? dst : src;
}

s32 func_81501C88(s32 dst, s32 src) {
    return (((s32)((dst & 0xF800) + (src & 0xF800)) >> 1) & 0xF800) |
           (((s32)((dst & 0x7C0) + (src & 0x7C0)) >> 1) & 0x7C0) |
           (((s32)((dst & 0x3E) + (src & 0x3E)) >> 1) & 0x3E);
}

s32 func_81501CD0(UNUSED s32 dst, s32 src) {
    return src;
}

void func_81501CDC(u16* dst, u16* src, s32 mode, s32 width, s32 height) {
    s32 (*operation)(s32, s32);
    s32 row;
    s32 col;
    width = ((width + 3) & 0xFFC);
    switch (mode) {
        case 0:
            operation = func_81501C50;
            break;
        case 1:
            operation = func_81501C6C;
            break;
        case 2:
            operation = func_81501C88;
            break;
        default:
            operation = func_81501CD0;
            break;
    }

    for (row = 0; row != height; row++) {
        for (col = 0; col != width; col++) {
            *dst = operation(*dst, *src);
            dst++;
            src++;
        }
        dst = dst - width + 0x140;
    }
}

s32 func_81501DCC(u16* fb, s32 x, s32 y, s32 lineHeight, s32 fontSize, s32 palette, u8* str) {
    s32 glyph;
    s32 blended;
    u16* row;
    u8* glyphs;
    s32 channel;
    u16* icon;
    u8* widths;
    u16* dst;
    s32 c;
    u16* pal;
    s32 col;
    u8* src;
    s32 maxX;
    s32 curX;
    s32 rows;
    u16* altPal;
    u16* p;
    s32 alpha;

    maxX = x;
    curX = x;
    row = (u16*)((u8*)fb + y * 640);

    switch (D_8152FC88) {
        case 1: altPal = D_81510A04; break;
        case 2: altPal = D_81510A24; break;
        case 3: altPal = D_81510A44; break;
        case 4: altPal = D_81510A64; break;
        case 5: altPal = D_81510A84; break;
        case 6: altPal = D_81510AA4; break;
        case 7: altPal = D_81510AC4; break;
        case 8: altPal = D_81510AE4; break;
        case 9: altPal = D_81510B04; break;
        case 10: altPal = D_81510B24; break;
        case 11: altPal = D_81510B44; break;
        case 0:
        default: altPal = D_815109E4; break;
    }

    if (fontSize == 10) {
        widths = D_8153107C;
    } else {
        widths = D_81531080;
    }
    if (fontSize == 10) {
        glyphs = D_81531084;
    } else {
        glyphs = D_81531088;
    }

    switch (palette) {
        case 1: pal = D_81510A04; break;
        case 2: pal = D_81510A24; break;
        case 3: pal = D_81510A44; break;
        case 4: pal = D_81510A64; break;
        case 5: pal = D_81510A84; break;
        case 6: pal = D_81510AA4; break;
        case 7: pal = D_81510AC4; break;
        case 8: pal = D_81510AE4; break;
        case 9: pal = D_81510B04; break;
        case 10: pal = D_81510B24; break;
        case 11: pal = D_81510B44; break;
        case 0:
        default: pal = D_815109E4; break;
    }

loop:
    c = *str;
    switch (*str) {
        case 0:
            goto end;
        case '\n':
        newline:
            row += lineHeight * 320;
            if (maxX < curX) {
                maxX = curX;
            }
            curX = x;
            str++;
            break;
        case '\\':
            switch (str[1]) {
                case 'n':
                    str++;
                    goto newline;
                case 'C':
                    switch (str[2]) {
                        case 'U':
                            icon = (u16*)(D_8153108C + 0x9BD0);
                            break;
                        case 'R':
                            icon = (u16*)(D_8153108C + 0x9F30);
                            break;
                        default:
                            goto skip;
                    }
                draw_icon:
                    if (D_8152FC87 != 1) {
                        func_81501CDC(row + curX, icon, 0, 12, 12);
                    }
                    curX += 14;
                    str += 3;
                    break;
                case 'B':
                    icon = (u16*)(D_8153108C + 0x9AB0);
                    str--;
                    goto draw_icon;
                case 'R':
                    icon = pal;
                    pal = altPal;
                    altPal = icon;
                    str += 2;
                    break;
                default:
                    goto skip;
            }
            break;
        default:
            dst = row + curX;
            if ((*D_8152EA70 == 1) || (c < 0x80)) {
                glyph = Font_GetGlyphIndex(*str);
            } else {
                glyph = Font_GetGlyphIndex(((c << 8) | str[1]) & 0xFFFF);
                str++;
            }
            src = glyphs + glyph * fontSize * 16;
            p = dst;
            if (D_8152FC87 == 0) {
                for (rows = fontSize; rows != 0; rows--) {
                    for (col = widths[glyph]; col != 0; col--) {
                        if (pal[*src & 0xFU] != 0) {
                            *p = pal[*src & 0xFU];
                        }
                        p++;
                        src++;
                    }
                    p = p - widths[glyph] + 320;
                    src = src - widths[glyph] + 16;
                }
            } else if (D_8152FC87 == 2) {
                for (rows = fontSize; rows != 0; rows--) {
                    for (col = widths[glyph]; col != 0; col--) {
                        alpha = *src & 0xF;
                        blended = (((pal[*src & 0xF] & 0xF800) * alpha) / 15 & 0xF800) + (*p & 0xF800);
                        if (blended > 0xF800) {
                            blended = 0xF800;
                        }
                        channel = (((pal[*src & 0xF] & 0x7C0) * alpha) / 15 & 0x7C0) + (*p & 0x7C0);
                        if (channel > 0x7C0) {
                            channel = 0x7C0;
                        }
                        blended |= channel;
                        channel = (((pal[*src & 0xF] & 0x3E) * alpha) / 15 & 0x3E) + (*p & 0x3E);
                        if (channel > 0x3E) {
                            channel = 0x3E;
                        }
                        *p = blended | channel;
                        p++;
                        src++;
                    }
                    p = p - widths[glyph] + 320;
                    src = src - widths[glyph] + 16;
                }
            }
            curX += widths[glyph];
        skip:
            str++;
            break;
    }
    goto loop;

end:
    if (maxX < curX) {
        maxX = curX;
    }
    D_8152FC87 = 0;
    return maxX - x;
}


void func_815024B0(void) {
}

void func_815024B8(u16* dst) {
    s32 i;
    s32 y;

    for (i = 1; i < 5; i++) {
        func_81501CDC(dst + i * 8, (u16*)(D_8153108C + 0x80), 0xFFFF, 8, 8);
        func_81501CDC(dst + 38 * 320 + i * 8, (u16*)(D_8153108C + 0x300), 0xFFFF, 8, 8);
        func_81501CDC(dst + i * 8 * 320, (u16*)(D_8153108C + 0x180), 0xFFFF, 8, 8);
        func_81501CDC(dst + i * 8 * 320 + 38, (u16*)(D_8153108C + 0x200), 0xFFFF, 8, 8);
    }

    func_81501CDC(dst, (u16*)(D_8153108C + 0x0), 0, 8, 8);
    func_81501CDC(dst + 38, (u16*)(D_8153108C + 0x100), 0, 8, 8);
    func_81501CDC(dst + 38 * 320, (u16*)(D_8153108C + 0x280), 0, 8, 8);
    func_81501CDC(dst + 38 * 320 + 38, (u16*)(D_8153108C + 0x380), 0, 8, 8);

    for (y = 0; y < 30; y++) {
        for (i = 0; i < 30; i++) {
            dst[(y + 8) * 320 + (i + 8)] = 0xC14;
        }
    }
}

void func_81502698(s32 dst, u16* src, s32 color, s32 width, s32 height) {
    s32 x;
    s32 y;
    s32 intensity;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            intensity = (src[y * width + x] & 0x3E) >> 1;
            ((u16*)dst)[y * 320 + x] = ((((color & 0xF800) * intensity) / 31) & 0xF800) |
                                       ((((color & 0x7C0) * intensity) / 31) & 0x7C0) |
                                       ((((color & 0x3E) * intensity) / 31) & 0x3E);
        }
    }
}

void func_81502BB4(void) {
}

void func_81502BBC(s32 dst, s32 color, s32 width) {
    s32 i;

    for (i = 8; i < width - 8; i += 8) {
        func_81502698(dst + i * 2, (u16*)(D_8153108C + 0x84E8), color, 8, 0x10);
    }
    func_81502698(dst, (u16*)(D_8153108C + 0x83E8), color, 8, 0x10);
    func_81502698(dst + (width - 8) * 2, (u16*)(D_8153108C + 0x85E8), color, 8, 0x10);
}

void func_81502CC0(u16* dst, s32 direction, s32 frame) {
    u16* src;
    s32 off;
    s32 row;
    s32 col;
    u16 val;

    dst += D_8152FC86;
    off = frame * 132;
    if (direction != 0) {
        src = (u16*)(off * 2 + D_8153108C + 0x86E8);
        direction = 1;
    } else {
        src = (u16*)(off * 2 + D_8153108C + 0x87EE);
        direction = -1;
    }

    for (row = 0; row < 11; row++) {
        for (col = 0; col < 12; col++) {
            val = *src;
            if (val & 1) {
                dst[row * 320 + col + 640] = val;
            }
            src += direction;
        }
    }
}

void func_81502E1C(s32 overlay_index, s32 text_offset) {
    s32 x;
    s32 version;
    s32 unused;
    u8* fb;
    s32 text;
    s32 width;
    s32 count;
    s32 tmp;
    u8* pos;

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
    tmp = (s32)(fb + x * 2);
    func_81502BBC(tmp, D_81510B64[version], width + 0x3A);
    D_8152FC87 = 2;
    func_815090B8((u16*)(tmp + 8), text);
    tmp = x + width;
    pos = fb + tmp * 2;
    func_81501CDC((u16*)(pos + 0x790), (u16*)(D_8153108C + 0x9970), 0, 0x10, 0xA);
    count = version * 0x90;
    func_81501CDC((u16*)(pos + 0x554), (u16*)(count * 2 + D_8153108C + 0xBDB0), 0, 0xC, 0xC);
    D_8152FC86 = tmp + 0x1A;
    D_8152FC7B = 0;
    func_81502CC0((u16*)fb, text_offset, 0);
}

void func_81502FBC(void) {
    u16 color;
    s32 version;
    u8* image;
    s32 width;
    s32 extra;
    s32 total;
    s32 lamp;
    s32 boxWidth;

    version = D_8152EA30->unk_5D45;
    width = (version != 0) ? (version - 1) : 0;
    color = D_81510B64[width];
    image = D_8152EA50;
    width = func_815091B0(0);
    if (D_8152FC5A != 0) {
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
    boxWidth = total + 8;
    width = (D_8152EA30->unk_53FC - total + 0x9A) / 2;
    D_8152FC85 = width + lamp + 4;
    func_81502BBC((s32)(image + width * 2), color, boxWidth);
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


void func_8150327C(s32 dst, s32 frame) {
    s32 strip_offset;
    s32 tile_offset;
    s32 i;

    strip_offset = (frame * 0x28) << 1;
    for (i = 0; i < 6; i++) {
        func_81501CDC((u16*)dst, (u16*)(strip_offset + D_8153108C + 0x7568), 0, 8, 5);
        dst += 0x10;
    }
    tile_offset = frame << 6;
    tile_offset <<= 1;
    func_81501CDC((u16*)dst, (u16*)(tile_offset + D_8153108C + 0x7BE8), 0, 8, 8);
    dst += 0x1406;
    for (i = 0; i < 5; i++) {
        func_81501CDC((u16*)dst, (u16*)(tile_offset + D_8153108C + 0x6CE8), 0, 8, 8);
        dst += 0x1400;
    }
    func_81501CDC((u16*)dst, (u16*)(tile_offset + D_8153108C + 0x7168), 0, 8, 8);
    dst += 0x10;
    switch (D_815310B9) {
        case 1:
            i = 7;
            break;
        case 2:
            i = 0xA;
            break;
        case 3:
            i = 0xB;
            break;
        default:
            i = 6;
            break;
    }
    while (i > 0) {
        func_81501CDC((u16*)(dst + 0x780), (u16*)(strip_offset + D_8153108C + 0x7568), 0, 8, 5);
        dst += 0x10;
        i--;
    }
    func_81501CDC((u16*)dst, (u16*)(tile_offset + D_8153108C + 0x77E8), 0, 8, 8);
    dst -= 0x13FA;
    func_81501CDC((u16*)dst, (u16*)(tile_offset + D_8153108C + 0x7FE8), 0, 8, 8);
    dst -= 0x1400;
    func_81501CDC((u16*)dst, (u16*)(tile_offset + D_8153108C + 0x7FE8), 0, 8, 8);
    dst -= 0x1400;
    func_81501CDC((u16*)dst, (u16*)(D_8153108C + 0x70E8), 0, 8, 8);
}

void func_815034AC(u16* dst, u16 (*party_icons)[6][0x640], s32 port, s32 version_index) {
    s32 x;
    s32 y;
    s32 step;
    u16* row;
    s32 j;

    step = 0x5000;
    for (y = 0; y < 0x14000; y += step) {
        row = dst + y;
        for (x = 0; x != 320u; x += 64) {
            func_81501CDC(row, (u16*)(D_8153108C + 0x400), 0xFFFF, 64, (y == 0xF000) ? 48 : 64);
            row += 64;
        }
    }

    if (D_81531090 == 0) {
        D_81531090 = (s32)D_8152EA64;
        D_8152EA64 += 0x2580;
        _bcopy(dst + 0x10540, (void*)D_81531090, 0x2580);
        D_81531094 = (s32)D_8152EA64;
        D_8152EA64 += 0x2580;
        bzero((void*)D_81531094, 0x2580);
        D_8152FC87 = 2;
        func_815090B8((u16*)D_81531094, 0x17);
    }

    for (x = 0; x < 6; x++) {
        func_815024B8(dst + 0xB916 + x * 46);
        if (party_icons != NULL) {
            osInvalDCache((*party_icons) + (0, x), sizeof((*party_icons)[x]));
            func_81501CDC(dst + 0xBCD9 + x * 46, (*party_icons) + (0, x), 0, 40, 40);
        }
    }

    for (j = 0; j < 6; j++) {
        for (x = 0; x < 320; x++) {
            dst[(j + 27) * 320 + x] = 0x25A;
            dst[(j + 121) * 320 + x] = 0x25A;
        }
    }

    for (x = 0; x < 320; x += 8) {
        func_81501CDC(dst + 33 * 320 + x, (u16*)(D_8153108C + 0x2400), 0xFFFF, 8, 8);
        func_81501CDC(dst + 113 * 320 + x, (u16*)(D_8153108C + 0x2480), 0xFFFF, 8, 8);
    }

    for (j = 0; j < 72; j++) {
        for (x = 0; x < 320; x++) {
            dst[(j + 41) * 320 + x] = 0x2BA4;
        }
    }

    switch (port) {
        case 1:
            D_81531098 = (u8*)dst + 2;
            break;
        case 2:
            D_81531098 = (u8*)dst + 4;
            break;
        case 3:
            D_81531098 = (u8*)dst + 6;
            break;
        default:
            D_81531098 = (u8*)dst;
            break;
    }

    func_81501CDC(dst + 0x4E38, (u16*)(D_8153108C + 0x2500), 0, 0x56, 0x21);
    func_81501CDC((u16*)(D_81531098 + 0x61E0), (u16*)(D_8153108C + 0x3BB0), 0, 0x3C, 0x4B);

    switch (version_index) {
        case 0:
            func_81501CDC((u16*)(D_81531098 + 0x6706), (u16*)(D_8153108C + 0x5ED8), 0, 0x17, 0x19);
            break;
        case 1:
            func_81501CDC((u16*)(D_81531098 + 0x6706), (u16*)(D_8153108C + 0xAAF0), 0, 0x17, 0x19);
            break;
        case 2:
            func_81501CDC((u16*)(D_81531098 + 0x6706), (u16*)(D_8153108C + 0x6388), 0, 0x17, 0x19);
            break;
        case 3:
            func_81501CDC((u16*)(D_81531098 + 0x6706), (u16*)(D_8153108C + 0x6838), 0, 0x17, 0x19);
            break;
        case 4:
            func_81501CDC((u16*)(D_81531098 + 0x6706), (u16*)(D_8153108C + 0xAFA0), 0, 0x17, 0x19);
            break;
        case 5:
            func_81501CDC((u16*)(D_81531098 + 0x6706), (u16*)(D_8153108C + 0xB450), 0, 0x17, 0x19);
            break;
        case 6:
            func_81501CDC((u16*)(D_81531098 + 0x6706), (u16*)(D_8153108C + 0xB900), 0, 0x17, 0x19);
            break;
    }

    D_815310B9 = port;
    func_8150327C((s32)(D_81531098 + 0x87BA), 0);
    D_815310B8 = 0;
    D_815310B0 = 0x800000;
    D_815310AC = 0xA0;
}

void func_815039B4(u16* src, u16* overlay, s16* dst, s32 height, s32 scroll_x) {
    s32 i;
    s32 j;
    s32 channel;
    s32 blended;

    for (j = 0; j < height; j++) {
        for (i = 0; i < 320; i++) {
            channel = (src[(j * 320) + ((scroll_x + i) % 320)] & 0xF800) + (overlay[(j * 320) + i] & 0xF800);
            if (channel > 0xF800) {
                channel = 0xF800;
            }
            blended = channel;
            channel = (src[(j * 320) + ((scroll_x + i) % 320)] & 0x7C0) + (overlay[(j * 320) + i] & 0x7C0);
            if (channel > 0x7C0) {
                channel = 0x7C0;
            }
            blended |= channel;
            channel = (src[(j * 320) + ((scroll_x + i) % 320)] & 0x3E) + (overlay[(j * 320) + i] & 0x3E);
            if (channel > 0x3E) {
                channel = 0x3E;
            }
            dst[(j * 320) + i] = blended | channel;
        }
    }
}

s32 func_81503AD8(s32 screen_base, s32 framebuffer) {
    s32 redraw;

    redraw = 0;
    if (D_815310B0 < (osGetCount() - D_815310B4)) {
        redraw = 1;
        D_815310B4 = osGetCount();
        D_815310B8 = (D_815310B8 + 1) & 7;
        if (D_815310B0 >= 0x80001U) {
            D_815310B0 -= D_815310B0 >> 8;
        }
    }
    if ((osGetCount() - D_815310A8) >= 0x200001U) {
        redraw = 1;
        D_815310A8 = osGetCount();
        D_815310AC++;
        if (D_815310AC >= 0x140U) {
            D_815310AC = 0;
        }
    }
    if (redraw != 0) {
        func_8150327C(screen_base + 0x87BA, D_815310B8);
        func_815039B4((u16*)D_81531094, (u16*)D_81531090, (s16*)(framebuffer + 0x20A80), 0xF, D_815310AC);
    }
    return redraw;
}

void func_81503C28(GbEmuContext* emu) {
    s32 i;
    s32 var_a0;

    bzero(emu->unk_0000, 0x208);
    bzero(emu->unk_0208, 0x40);
    bzero(emu->unk_0248, 0x40);
    bzero(emu->unk_0388, 0x400);
    bzero(emu->unk_0790, 0x4000);
    bzero(emu->unk_54A8, 0x80);
    bzero(emu->unk_5528, 0x10);
    bzero(emu->unk_5538, 0x40);
    bzero(emu->unk_5578, 0x40);
    bzero(emu->unk_57B8, 0x200);
    bzero(emu->unk_59B8, 0x200);
    bzero(emu->unk_55B8, 0x200);
    bzero(emu->unk_53C0, 0x6000);

    for (i = 0; i < 0x200; i++) {
        emu->unk_57B8[i] = 0xFE;
        emu->unk_59B8[i] = 0xFF;
    }

    for (i = 0; i < 0x400; i++) {
        emu->unk_0388[i] = 0xFF;
    }

    var_a0 = 0;
    for (i = 0x10; i < 0x1A0; i += 2) {
        emu->unk_0790[i] = D_81510464[var_a0];
        var_a0++;
    }

    var_a0 = 1;
    for (i = 0x1904; i < 0x1910; i++) {
        emu->unk_0790[i] = var_a0;
        emu->unk_0790[i + 32] = var_a0 + 0xC;
        var_a0 += 1;
    }
    emu->unk_0790[i] = 0x19;

    for (i = 1; i < 0x1A; i++) {
        emu->unk_0388[i] = 0;
    }

    for (i = 0x190; i < 0x193; i++) {
        emu->unk_0388[i] = 0;
    }

    emu->unk_53A8 = 0x25800;
    emu->unk_5408 = 0;
    emu->unk_5409 = 0;
    emu->unk_53FA = 0x140;
    if (D_8152FC89 != 0) {
        emu->unk_540A = 0x30;
        emu->unk_53FC = 0x7C;
    } else {
        emu->unk_540A = 0x2C;
        emu->unk_53FC = 0x60;
    }
    emu->unk_5491 = 2;
    emu->unk_539C = 0;
    emu->unk_549A = 1;
    emu->unk_53A0 = 0x8000;
    emu->unk_53A4 = 0x20000;
    emu->unk_5D7C = 2;
    emu->unk_5D7A = (D_8152EA60 + 0x80000) / 0x4000;

    func_815099E0(emu);
}

void func_81503E60(void) {
    bzero(D_8152E950->img_p, 0x2D000);
    bzero(D_8152E954->img_p, 0x2D000);
}

void func_81503EA8(OSTime milliseconds) {
    OSMesgQueue queue;
    void* msg;
    OSTimer timer;

    osCreateMesgQueue(&queue, &msg, 1);
    osSetTimer(&timer, (1000 * milliseconds) * 64 / 3, 0, &queue, NULL);
    osRecvMesg(&queue, NULL, 1);
}

void func_81503F50(GbEmuContext* emu, s32 value, s32 bank) {
    switch (value & 0xC0) {
        case 0:
        default:
            emu->unk_5491 = 1;
            return;
        case 0x80:
            emu->unk_5491 = bank;
            return;
        case 0xC0:
            emu->unk_5D52 = 1;
            emu->unk_5491 = 0;
            return;
    }
}

void func_81503F90(s32 tvType, s32 port, OSId thread_id, s32 thread_priority, OSMesgQueue* si_event_queue,
                   u16 (*party_icons)[6][0x640]) {
    GbEmuContext* emu;
    s32 pad[2];
    s32 i;

    D_8152FC89 = tvType;
    if (D_8152EA6C == NULL) {
        D_8152E950 = GfxImage_Allocate(0, 2, 320, 288, 1);
        D_8152E954 = GfxImage_Allocate(0, 2, 320, 288, 1);
        D_8152EA60 = 0x180000;
        do {
            D_8152EA6C = (u8*)main_pool_alloc(D_8152EA60 + US_JP(0x191AF0, 0x1918D0), 0);
            if (D_8152EA6C != NULL) {
                break;
            }
            if (D_8152EA60 == 0) {
                D_8152FC54 = 1;
                D_8152EA74 = 4;
                return;
            }
            D_8152EA60 -= 0x4000;
        } while (D_8152EA6C == NULL);
    }
    D_8152EA64 = D_8152EA6C;

    osCreateMesgQueue(&D_8152E958[0].queue, &D_8152E958[0].mesg, 1);
    osCreateMesgQueue(&D_8152E958[1].queue, &D_8152E958[1].mesg, 1);
    D_8152EA5C = 0;

    switch (osTvType) {
        case OS_TV_PAL:
            osViSetMode(&D_800A0080);
            break;
        case OS_TV_MPAL:
            osViSetMode(&osViModeMpalLpn1);
            break;
        case OS_TV_NTSC:
            osViSetMode(&osViModeNtscLpn1);
            break;
    }
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_OFF | OS_VI_DIVOT_OFF);
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_OFF);
    osViBlack(TRUE);

    D_8152FC58 = 0;
    D_8152FC50 = si_event_queue;
    osCreateMesgQueue(&D_8152FC38, D_8152FC28, 4);
    osCreateThread(&D_8152EA78, thread_id, func_815012FC, NULL, D_8152EC28 + sizeof(D_8152EC28), thread_priority);
    osStartThread(&D_8152EA78);

    D_8152EA28 = 0;
    D_8152EA58 = (u8*)(((s32)D_8152EA64 + 0xF) & ~0xF);
    D_8152EA64 += 0xC420;

    for (i = 0; i < 1; i++) {
        emu = (GbEmuContext*)D_8152EA64;
        (&D_8152EA30)[i] = emu;
        bzero(emu, 0x33200);
        D_8152EA64 += 0x33200;
        emu->unk_53C0 = (u8*)(((s32)D_8152EA64 + 0xF) & ~0xF);
        D_8152EA64 += 0x6010;
        if (i == 0) {
            bzero(D_8152EA64, 0xE9A0);
            emu->unk_53B4 = D_8152EA64;
            D_8152EA64 += 0x4DE0;
            emu->unk_53B8 = D_8152EA64;
            D_8152EA64 += 0x4DE0;
            emu->unk_53BC = D_8152EA64;
            D_8152EA64 += 0x4DE0;
            emu->unk_5390 = 0x400;
            if (i == 0) {
                emu->unk_53C8 = (u8*)(((u32)D_8152EA64 + 0xF) & ~0xF);
                D_81530F64 = emu->unk_53C8 + D_8152EA60 + 0x80000;
                D_8152EA64 += D_8152EA60 + 0x88010;
            } else {
                emu->unk_53C8 = D_8152EA30->unk_53C8;
            }
            func_81503C28(emu);
            if ((i == 0) && (port >= 0)) {
                if (port < 4) {
                    emu->unk_5D4A = 1;
                }
                emu->pakPort = port;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            }
        }
    }

    func_81509368(D_8152EA64 + 0xC590);
    func_8000B6C0((void*)((u32)D_8152EA64 + 0xC590), D_8152EA64);
    D_8153108C = D_8152EA64;
    D_8152EA64 += 0xC590;
    D_81531090 = 0;

    for (i = 0; i < 2; i++) {
        D_8152E958[i].task.t.type = 2;
        D_8152E958[i].task.t.flags = 0;
        func_815034AC((u16*)(&D_8152E950)[i]->img_p, party_icons, port, 0);
        D_815310A0[i] = D_81531098;
    }

    func_8150DD20();
    func_815093B0(D_8152EA30->unk_53C8);
    func_8000B6C0(D_8152EA30->unk_53C8, D_8152EA64);
    func_8150FB5C(D_8152EA64);
    func_81510128(0);
    func_8150E04C(0);
    func_8150FAB0();
    func_8150F93C(0xFF26, 0, 0);
    func_8150F93C(0xFF26, 0x8F, 0x10);
    func_8150F93C(0xFF24, 0x77, 0x20);
    func_8150F93C(0xFF25, 0xFF, 0x30);
    func_8150FD60();
    D_8152EA64 += 0x80000;

    D_8152FC78 = 0;
    D_8152FC70 = 0;
    D_8152FC79 = 1;
    D_8152FC90 = 0;
    D_8152FC8B = 0;

    for (i = 0; i < 2; i++, D_8152EA64 += 0xE210) {
        D_8152EA38[i] = (u8*)(((u32)D_8152EA64 + 0xF) & ~0xF);
    }
    for (i = 0; i < 3; i++) {
        bzero(D_8152EA64, 0x2800);
        D_8152EA48[i] = D_8152EA64;
        D_8152EA64 += 0x2800;
    }

    func_815093F8(D_8152EA38[0]);
    func_8000B6C0(D_8152EA38[0], D_8152EA38[1]);
    D_81530F5C = (u8*)(((u32)D_8152EA64 + 0xF) & ~0xF);
    D_8152EA64 += 0x810;
#ifndef VERSION_JP
    D_81530F70 = D_8152EA64;
    D_8152EA64 += 0x220;
#endif
    D_81530F6C = (u16*)(((u32)D_8152EA64 + 0xF) & ~0xF);
    D_8152EA64 += 0x430;

    while (D_8152EA60 + US_JP(0x191AF0, 0x1918D0) != (D_8152EA64 - D_8152EA6C)) {}

    osWritebackDCacheAll();

    emu = D_8152EA30;
    if (emu->unk_5D4A != 0) {
        while (emu->unk_5D48 != 0) {}
        for (i = ((emu->unk_5D45 != 0) ? 0x600 : 0) / 256; i < 0x200; i++) {
            emu->unk_57B8[i] = 0;
        }
        if ((emu->unk_5D45 != 0) && (emu->unk_5D45 < 5)) {
            for (i = 5; i < 6; i++) {
                emu->unk_57B8[i] = 0;
            }
        }
        if (emu->unk_5D45 >= 5) {
            for (i = 0x18; i < 0x20; i++) {
                emu->unk_57B8[i] = 0xFE;
            }
        }
        if (emu->unk_5D4A == 0) {
            D_8152FC54 = 1;
            D_8152EA74 = 1;
            func_81503E60();
            return;
        }
        if (emu->unk_5D45 == 0) {
            D_8152FC54 = 1;
            D_8152EA74 = 1;
            func_81503E60();
            return;
        }
        if (emu->unk_5D45 >= 5) {
            D_8152FC80 = 1;
            D_8152FC5A = D_8152FC68;
        } else {
            D_8152FC5A = D_8152FC60;
        }
        D_8152FC7C = 0xFF;
        func_81502FBC();
        func_81502E1C(0, 1);
        func_81502E1C(1, 1);
        if (!(emu->cartridgeId.game_title[15] & 0x80) && (emu->unk_5491 == 2)) {
            emu->unk_5491 = 1;
            func_815099E0(emu);
        }
        D_8152FC54 = 5;
        func_815034AC((u16*)D_8152E950->img_p, party_icons, port, (emu->unk_5D45 != 0) ? emu->unk_5D45 - 1 : 0);
        func_815034AC((u16*)D_8152E954->img_p, party_icons, port, (emu->unk_5D45 != 0) ? emu->unk_5D45 - 1 : 0);
    }

    D_815310A8 = osGetCount();
    D_815310B4 = D_815310A8;
    osViSwapBuffer((&D_8152E950)[D_8152EA28]->img_p);
    D_8152EA28 ^= 1;
}


void func_815048A0(void) {
    if ((D_8152FC7E[0] == D_8152FC7E[1]) || (D_8152FC7E[0] >= 5) || (D_8152FC7E[1] >= 5)) {
        D_8152FC7E[0] = 0;
        D_8152FC7E[1] = 1;
    }
    D_8152FCAA = (D_8152FC7E[0] == 1)   ? 0x20
                 : (D_8152FC7E[0] == 2) ? 0x10
                 : (D_8152FC7E[0] == 3) ? 2
                 : (D_8152FC7E[0] == 4) ? 4
                                        : 0x1000;
    D_8152FCAC = (D_8152FC7E[1] == 0)   ? 0x1000
                 : (D_8152FC7E[1] == 2) ? 0x10
                 : (D_8152FC7E[1] == 3) ? 2
                 : (D_8152FC7E[1] == 4) ? 4
                                        : 0x20;
}

extern u8 D_8152FC82; // pause menu state
extern u8 D_8152FC83; // button config blink timer
extern u8 D_8152FC8D; // quit countdown
extern s16 D_8152FCA8; // border fade level
extern s32 D_8152EA68; // binding before an edit
extern u32 D_81510460;
void func_81510134(s32 sound);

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


extern s32 D_8152EA54; // shown access overlay
extern u8 D_81510B74[]; // pause help text ids

void func_8150555C(u16* fb) {
    s32 box_y;
    s32 j;
    s32 w;
    s32 row;
    s32 c2;
    s32 c3;
    s32 y;
    s32 x;
    s32 i;
    u16* p;
    u16* base;

    if (D_8152FC82 == 0) {
        return;
    }

    base = fb;
    switch (D_8152FC82) {
        case 0x13:
        case 0x14:
            i = ((D_8152EA30->unk_53FC - func_815091B0(0x14)) + 0xA2) / 2;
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
            i = ((D_8152EA30->unk_53FC - func_815091B0(0x16)) + 0xA2) / 2;
            func_815090B8(fb + i, 0x16);
        transition:
            func_81502CC0((u16*)D_8152EA48[D_8152EA54], 1, D_8152FC7B);
            D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
            D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
            D_8152E958[D_8152EA28].task.t.yield_data_size &= 0xFFFF;
            i = ((D_8152EA30->unk_53FC - func_815091B0(0x15)) + 0xA2) / 2;
            D_8152FC88 = 0xB;
            func_815090B8(fb + i, 0x15);
            return;

        default:
            fb = &base[(D_8152EA30->unk_540A * 320) + (D_8152EA30->unk_53FC / 2)];
            switch (D_8152FC82) {
                case 1:
                case 18:
                    func_81501CDC(fb + 0x1B8A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
                    c2 = 8; c3 = 8; row = 0xB;
                    goto draw_items;

                case 2:
                    func_81501CDC(fb + 0x348A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
                case 4:
                case 5:
                    row = 8; c2 = 0xB; c3 = 8;
                    goto draw_items;

                case 3:
                    func_81501CDC(fb + 0x4D8A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
                    c2 = 8; c3 = 0xB; row = 8;
                draw_items:
                    func_815090B8(fb + ((0xA0 - func_815091B0(3)) / 2), 3);
                    D_8152FC88 = row;
                    func_815090B8(fb, 4);
                    D_8152FC88 = c2;
                    func_815090B8(fb, 6);
                    D_8152FC88 = c3;
                    func_815090B8(fb, 0xC);
                    for (i = 8; i < 0x94; i++) {
                        fb[(80 * 320) + i] = 0xFFFF;
                    }
                    break;
            }
            break;
    }

    w = 0;
    for (i = 0; D_81510B74[i] != 0; i++) {
        x = D_81510B74[i];
        x = func_815091B0(x);
        if (w < x) {
            w = x;
        }
    }

    w = (0xA0 - w) / 2;
    switch (D_8152FC82) {
        case 1:
        case 18:
            func_815090B8(fb + w, 5);
            break;

        case 2:
            func_815090B8(fb + w, 7);
            break;

        case 3:
            func_815090B8(fb + w, 0xD);
            break;

        case 4:
            func_81501CDC(fb + 0xA00A, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
        case 15:
            c2 = 8;
            row = 0xB;
            goto draw_submenu;

        case 5:
            func_81501CDC(fb + 0xA050, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
            row = 8;
            c2 = 0xB;
        draw_submenu:
            func_815090B8(fb + w, 8);
            func_815090B8(fb + w, 9);
            D_8152FC88 = row;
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
                func_815090B8(fb + ((0xA0 - func_815091B0(0xE)) / 2), 0xE);
            }
            w = func_815091B0(0x11);
            x = func_815091B0(0x12);
            if (w < x) {
                w = x;
            }
            w = (0xA0 - w) / 2;
            if (D_8152FC5A == 1) {
                func_815090B8(fb + w, 0x11);
            } else if (D_8152FC5A == 2) {
                func_815090B8(fb + w, 0x12);
            } else {
                y = 0x32;
            }
            for (j = 1; j < 0x3F; j++) {
                fb[((y + j) * 320) + 1] = fb[((y + j) * 320) + 2] = fb[((y + j) * 320) + 0x9D] =
                    fb[((y + j) * 320) + 0x9E] = 0xFFFF;
            }

            x = func_815091B0(0xF);
            for (i = 2; i < 0x9E; i++) {
                if ((i < 0x14) || (i > (x + 0x1C))) {
                    fb[(y * 320) + i] = fb[((y + 1) * 320) + i] = 0xFFFF;
                }
                fb[((y + 62) * 320) + i] = fb[((y + 63) * 320) + i] = 0xFFFF;
            }

            func_815090B8((fb + (y * 320)) - (5 * 320), 0xF);
            func_815090B8((fb + (y * 320)) + (48 * 320), 0x13);
            break;
    }

    x = 0x28 - (D_8152FC83 * 4);
    switch (D_8152FC82) {
        case 8:
        case 9:
        case 10:
            w = 0;
            row = y * 320;
            goto draw_second;

        case 12:
        case 13:
        case 14:
            w = 0;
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
            func_81501CDC((((y + i) * 320) + fb) + 0xF14, (u16*)(D_8153108C + 0xA830), 0, 16, 10);
            x = 0x28;
            w = 1;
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
            func_81501CDC((((w == 0) ? 0x28 : x) + row + fb) + 0xCBC, (u16*)(D_8153108C + j), 0, 12, 12);
            if (w == 0) {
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
            func_81501CDC((((w == 0) ? 0x28 : x) + row + fb) + 0x25BC, (u16*)(D_8153108C + j), 0, 12, 12);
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

    box_y = y + i;
    p = (box_y * 320) + fb;
    func_81501CDC(p + 0xCBA, (u16*)(D_8153108C + 0xA290), 0, 12, 12);
    func_81501CDC(p + 0xCCC, (u16*)(D_8153108C + 0xA050), 0, 12, 12);
    func_81501CDC(p + 0xCDE, (u16*)(D_8153108C + 0xA170), 0, 12, 12);
    func_81501CDC(p + 0xCF0, (u16*)(D_8153108C + 0x9E10), 0, 12, 12);
    func_81501CDC(p + 0xD02, (u16*)(D_8153108C + 0x9CF0), 0, 12, 12);
    box_y += 7;
    x = (j * 0x12) + 0x37;
    for (j = 1; j < 0x11; j++) {
        fb[((box_y + j) * 320) + x] = fb[(((box_y + j) * 320) + x) + 1] = fb[(((box_y + j) * 320) + x) + 0x10] =
            fb[(((box_y + j) * 320) + x) + 0x11] = 0xE71C;
    }

    for (i = 1; i < 0x10; i++) {
        fb[((box_y * 320) + x) + i] = fb[(((box_y + 1) * 320) + x) + i] = fb[(((box_y + 16) * 320) + x) + i] =
            fb[(((box_y + 17) * 320) + x) + i] = 0xE71C;
    }
}

s32 func_815090B8(u16 *fb, s32 index);
s32 func_815091B0(s32 index);

s32 func_81506360(void) {
    s32 i;
    s8* src;
    s8* dst;

    if (ResourceManager_Init(2) == 0) {
        return 0;
    }
    if (func_8004C4B0(0x3E) == 0) {
        return 0;
    }
    dst = D_8152FCB0;
    for (i = 0; i < 0x18; i++) {
        src = Text_GetString(0x3E, i);
        if (src == NULL) {
            return 0;
        }
        D_81530CB0[i] = dst;
        while (*src != 0) {
            *dst++ = *src++;
        }
        *dst++ = 0;
    }
    func_8004C398();
    return 1;
}

s32 func_81506444(s32 poly, s32 crc, s32 data) {
    s32 i;

    for (i = 8; i != 0; i--) {
        if ((crc ^ data) & 1) {
            crc >>= 1;
            crc ^= poly;
        } else {
            crc >>= 1;
        }
        data >>= 1;
    }
    return crc;
}

void func_815064D8(GbEmuContext* emu) {
    s32 i;
    s32 elapsed;
    s32 day;

    if (emu->rtcRegisters[4] & 0x40) {
        for (i = 0; i < 5; i++) {
            emu->unk_5D64[i + 1] = emu->rtcRegisters[i];
        }
        return;
    }
    elapsed = D_8152FC98 - emu->unk_5398;
    emu->unk_5D64[2] = elapsed / 3600;
    elapsed %= 3600;
    emu->unk_5D64[1] = elapsed / 60;
    emu->unk_5D64[0] = elapsed % 60;
    emu->unk_5D64[1] += emu->rtcRegisters[0];
    if (emu->unk_5D64[1] >= 60) {
        emu->unk_5D64[1] = 0;
        emu->unk_5D64[2]++;
    }
    emu->unk_5D64[2] += emu->rtcRegisters[1];
    emu->unk_5D64[3] = emu->rtcRegisters[2];
    if (emu->unk_5D64[2] >= 60) {
        emu->unk_5D64[2] = 0;
        emu->unk_5D64[3]++;
    }
    day = emu->rtcRegisters[3];
    if (emu->unk_5D64[3] >= 24) {
        emu->unk_5D64[3] = 0;
        day++;
    }
    emu->unk_5D64[4] = day;
    emu->unk_5D64[5] = emu->rtcRegisters[4];
    if (day >= 0x100) {
        emu->unk_5D64[5]++;
        if (emu->unk_5D64[5] & 2) {
            emu->unk_5D64[5] = 0x80;
        }
        emu->unk_5D64[5] &= 0x81;
    }
}

// Advances the emulated cartridge clock (MBC3 registers in unk_5D64) from the frame counter D_8152FC98;
// clock ticks accumulate in D_8152FCA4. Skipped while the clock halt flag (0x40 of the day-high register) is set.
void func_8150665C(GbEmuContext* emu) {
    u32* tickAccum;
    s32* lastTick;

    tickAccum = &D_8152FCA4;
    lastTick = &D_8152FC9C;
    if (!(emu->unk_5D64[5] & 0x40)) {
        if (*lastTick + 1 == D_8152FC98) {
            *tickAccum += 0x53;
        } else if (*lastTick + 2 == D_8152FC98) {
            *tickAccum += 0xA6;
        }
        if (((D_8152FC89 != 0) && (*tickAccum >= 0x1366)) || ((D_8152FC89 == 0) && (*tickAccum >= 0x1030))) {
            *tickAccum -= (D_8152FC89 != 0) ? 0x1366 : 0x1030;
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
    *lastTick = D_8152FC98;
}


void func_815067C4(void) {
}

s32 func_815067CC(u8* arg0) {
    s32 i;
    u16 sum;
    s32 pressed;
    u16 stored;
    u8* p;

    p = arg0 + 0x14F9B;
    for (i = 0; i < 6; i++, p++) {
        if (*p == 0x50) {
            break;
        }
    }
    if (i == 6) {
        return i;
    }
    stored = arg0[0x15C9D] | (arg0[0x15C9E] << 8);
    sum = 0;
    p = arg0 + 0x14F99;
    for (i = 0xA009; i < 0xAC8C; i++) {
        sum += *p++;
    }
    return sum - stored;
}

void func_81506894(u8* arg0) {
    u16 sum = 0;
    s32 i;
    u8* p = arg0 + 0x14F99;

    for (i = 0xA009; i < 0xAC8C; i++) {
        sum += *p++;
    }
    arg0[0x15C9D] = sum;
    arg0[0x15C9E] = sum >> 8;
}

void func_8150690C(GbEmuContext* emu) {
    if (emu->unk_5D45 >= 5) {
        if (func_8005DF48(GbSave_GetActivePort()) == 0) {
            D_8152FC5A = 0;
            bzero(D_8152EA50, 0x2800);
            func_81502FBC();
        }
    }
}

extern s32 D_8151052C[]; // per cartridge type: 8 = has clock, 4 = has RAM
extern s32 D_8151094C[6]; // RAM size in bytes per header RAM size code

#ifndef VERSION_JP
s32 func_81506968(GbEmuContext* emu, s32 count) {
    u8* tail;
    u8* rec;
    s32 i;
    s32 crc;
    s32 sum;
    s32 flags;
    u8 stored[2];
    s32 ram_size;
    s32 n;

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
    flags = D_8151052C[emu->cartridgeId.cart_type];
    if (flags & 8) {
        D_81530F6C[0x82] = 0xFEFE;
        i = 3;
    }
    if ((flags & 4) && (emu->cartridgeId.ram_size < (sizeof(D_8151094C) / sizeof(D_8151094C[0])))) {
        ram_size = D_8151094C[emu->cartridgeId.ram_size];
        for (n = ram_size / 0x2000; n > 0; n--) {
            D_81530F6C[i + 0x80] = (n - 1) | 0x8000;
            i++;
        }
    } else {
        ram_size = 0;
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
#endif


void Cont_StartReadInputs(void);
void Cont_ReadInputs(void);
void Sched_SubmitTask(void* task, s32 arg1);
s32 _bcmp(void* a, void* b, s32 size);
void _bzero(void* dst, s32 size);
s32 func_81500F7C(GbEmuContext* emu, u8* dst, s32 bank);
s32 func_81506968(GbEmuContext* emu, s32 count);
u8 func_8150FD68(u16 address);
s32 func_81509FB4(GbEmuContext* emu, s32 cycles);
void func_8150665C(GbEmuContext* emu);
void func_815049AC(GbEmuContext* emu);
s32 func_81509810(GbEmuContext* emu, u8* border);
extern u8* D_8152FC94; // byte in the cartridge ROM image patched every frame
extern u32 D_8151092C[8]; // cartridge ROM sizes by header code
extern u8 D_8152FC84;
extern u8 D_8152FC81;
extern u8 D_8152FC8A;
extern s32 D_8152FCA0;
extern u8 D_8152FC7A;
extern u8 D_8152FC7D;
extern u8 D_8152C270[];
extern u8 D_8152CC74[];
extern u8 D_8152CD40[];
extern u8 D_8152D86C[];
extern u8 D_8152D930[];
extern u8 D_8152E390[];

s32 func_81506D9C(s32 emu_index) {
    GbEmuContext* emu = (&D_8152EA30)[emu_index];
    s32 i;
    s32 rtc;
    s32 pages;
    s32 skip;
    u8 sel;
    u16 sum;
    s32 count;
    u8* entry;
    s32 pressed;
#ifdef VERSION_JP
    u8* tail;
#endif
    s32 j;
    s32 total;
#ifdef VERSION_JP
    s32 crc;
    s32 flags;
    s32 ram_size;
    s32 n;
#endif

    switch (D_8152FC54) {
        case 1:
            if (D_8152EA74 == 4) {
                D_8152EA74 = 3;
                goto restore_video;
            }
            goto shutdown;

        case 0xFF:
            osViBlack(FALSE);
            i = 0;
            do {
                emu->unk_54A8[i] = 0xFF;
            } while (++i < 0x80);
            for (i = 0; i < 0x10; i++) {
                emu->unk_5528[i] = 0xFF;
            }
            D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
            D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA50;
            /* fallthrough */
        case 0:
            if (emu->unk_5D48 == 0) {
                Cont_StartReadInputs();
                if (D_8152FC94 != NULL) {
                    *D_8152FC94 = ((emu->unk_549A >= 2) || (((u8*)emu)[0x790D] == 0xFE && ((u8*)emu)[0x790F] == 0x3B))
                                      ? 0xC3
                                      : 0xCD;
                }
                i = 0;
                if (emu->unk_5D49 == 2) {
                    rtc = emu->unk_539C & 8;
                    pages = emu->unk_53A4 >> 8;

                    if (rtc && (emu->unk_53A4 < 0x10001)) {
                        pages = 0x101;
                    }
                    skip = FALSE;
                    if ((emu->unk_5D45 == 7) && (emu->unk_5D50 == 0)) {
                        skip = TRUE;
                    }
                    for (; i < pages; i++) {
                        if ((emu->unk_59B8[i] < 2) && (emu->unk_57B8[i] == 0)) {
                            if (skip && (i >= 0xA0) && (i < 0xA2)) {
                                continue;
                            }
                            if (rtc && (i == 0x100)) {
                                for (j = 0; j < 5; j++) {
                                    emu->unk_5D6D[j] = emu->unk_5D64[j + 1];
                                }
                                emu->unk_5D51 = 1;
                            } else {
                                emu->unk_5D51 = 0;
                            }
                            _bcopy((u8*)emu + (i << 8) + 0x12F90, D_81530D58, 0x100);
                            emu->gbAddress = i << 8;
                            emu->unk_59B8[i] = 1;
                            i = 0xFFFF;
                            break;
                        }
                    }
                }
                Cont_ReadInputs();
                emu->unk_53FE = (D_80087200->buttonsHeld & 0xCFFF) | ((D_80087200->buttonsHeld & D_8152FCAA) ? 0x1000 : 0) |
                                ((D_80087200->buttonsHeld & D_8152FCAC) ? 0x2000 : 0);
                emu->unk_5402 = D_80087200->buttonsPressed;
                if (emu->unk_5D4A != 0) {
                    if (i == 0xFFFF) {
                        emu->unk_5D47 = 5;
                        osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                        emu->unk_5D50 = 8;
                        func_81510128(0);
                        emu->unk_5D46 = 0;
                        emu->unk_5402 &= 0xDFF7;
                    } else if (((emu->unk_5D50 == 0) || (emu->unk_5D49 != 2)) && (emu->unk_5D54 == 0) &&
                               (emu->unk_5D46 == 0) && (D_8152FC82 != 0xF) && (D_8152FC82 != 0x10)) {
                        emu->unk_5D47 = 7;
                        osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                    } else {
                        if (emu->unk_5D54 != 0) {
                            emu->unk_5D46 = 6;
                            if ((emu->unk_5D48 == 0) && (emu->unk_5CFC != NULL)) {
                                if ((emu->unk_5D45 != 0) && func_81500F7C(emu, emu->unk_5CFC, emu->unk_5D54)) {
                                    emu->unk_5CFC = NULL;
                                    emu->unk_5D46 = 0;
                                    emu->unk_54A8[emu->unk_5D54] = 0xFF;
                                    emu->unk_5D54 = 0;
                                    func_81510128(0);
                                } else {
                                    func_81510128(1);
                                    emu->transferBuffer = emu->unk_5CFC;
                                    emu->gbAddress = emu->unk_5D54 << 14;
                                    emu->transferSize = 0x4000;
                                    emu->unk_5D47 = 9;
                                    osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                                    emu->unk_5CFC = NULL;
                                    emu->unk_5D50 = 0;
                                }
                            }
                        } else if (emu->unk_5D50 != 0) {
                            if ((emu->unk_5D50 -= 1) == 0) {
                                emu->unk_5D47 = 4;
                                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                            }
                        } else if ((emu->unk_5D46 != 0) && (--emu->unk_5D46 == 0)) {
                            emu->unk_5D47 = 4;
                            osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                        }
                        emu->unk_5402 &= 0xDFF7;
                    }
                }
            }
            if (emu->unk_5D49 == 2) {
                if (emu->unk_5D50 != 0) {
                    D_8152EA54 ^= 1;
                    if (!(D_8152FC7C & (1 << D_8152EA54))) {
                        D_8152FC7C |= (1 << D_8152EA54);
                        func_81502E1C(D_8152EA54, 1);
                    }
                    D_8152FC7B++;
                    if (D_8152FC7B >= 11) {
                        D_8152FC7B = 0;
                    }
                    func_81502CC0((u16*)D_8152EA48[D_8152EA54], emu->unk_5D50, D_8152FC7B);
                    D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                    D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
                } else if (emu->unk_5D46 != 0) {
                    D_8152EA54 ^= 1;
                    if (D_8152FC7C & (1 << D_8152EA54)) {
                        D_8152FC7C ^= (1 << D_8152EA54);
                        func_81502E1C(D_8152EA54, 0);
                    }
                    D_8152FC7B++;
                    if (D_8152FC7B >= 11) {
                        D_8152FC7B = 0;
                    }
                    func_81502CC0((u16*)D_8152EA48[D_8152EA54], 0, D_8152FC7B);
                    D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                    D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
                } else {
                    D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                    D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA50;
                }
            }
            break;

        case 2:
        start_transfer:
            D_81530F58 = 0;
            if (emu->unk_5D48 != 0) {
                return 0;
            }
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = 1;
                goto shutdown;
            }
            if (emu->probeValid == 0) {
                emu->unk_5D47 = 8;
                emu->probeAddress = 0;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                return 0;
            }
            func_8150D444(emu, 0);
            func_8150D444(emu, 1);
            emu->romChecksum = 0;
            emu->unk_5D47 = 1;
            emu->transferBuffer = func_8150D444(emu, 0);
            emu->gbAddress = 0;
            emu->transferSize = 0x4000;
            osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            D_8152FC54 = 3;
            if (emu->cartridgeId.rom_size < 8U) {
                emu->unk_53A0 = D_8151092C[emu->cartridgeId.rom_size];
            } else {
                emu->unk_53A0 = 0x8000;
            }
            osViBlack(FALSE);
            if (osTvType == OS_TV_PAL) {
                func_81503EA8(25);
                osViSetYScale(0.798f);
            }
            goto check_present;

        case 3:
            if ((emu->unk_5D48 == 0) && (emu->unk_5D4A != 0)) {
                emu->unk_54A8[emu->gbAddress >> 14] = 0xFF;
                sum = 0xFEFE;
                for (i = 0; i < 0x150; i++) {
                    if ((emu->gbAddress != 0) || ((i != 0x14E) && (i != 0x14F))) {
                        sum += emu->transferBuffer[i];
                    }
                }
                for (; i < 0x2000; i++) {
                    sum += emu->transferBuffer[i];
                }
                D_81530F6C[0x110 + (emu->gbAddress >> 14) * 2] = sum;
                sum = 0xFEFE;
                for (; i < 0x4000; i++) {
                    sum += emu->transferBuffer[i];
                }
                D_81530F6C[0x111 + (emu->gbAddress >> 14) * 2] = sum;
                if (emu->gbAddress == 0) {
                    emu->gbAddress = emu->unk_53A0 - 0x4000;
                } else {
                    emu->gbAddress -= 0x4000;
#ifndef VERSION_JP
                    emu->transferBuffer = func_8150D444(emu, emu->gbAddress >> 14);
                    if (func_81500F7C(emu, emu->transferBuffer, emu->gbAddress >> 14)) {
                        sum = 0;
                        for (i = 0x3FFF; i >= 0; i--) {
                            sum += emu->transferBuffer[i];
                        }
                        emu->romChecksum += sum;
                        goto check_present;
                    }
#endif
                }
                if (emu->gbAddress == 0) {
                    emu->romChecksum -= (emu->cartridgeId.sum / 256) + (emu->cartridgeId.sum & 0xFF);
                    if ((emu->romChecksum & 0xFFFF) != emu->cartridgeId.sum) {
#ifdef VERSION_JP
                        osSyncPrintf("pak: checksum (0x%x) differs from 0x%x\n", emu->romChecksum,
                                     emu->cartridgeId.sum);
#endif
                        D_8152EA74 = 1;
                        goto shutdown;
                    }
                    func_81503F50(emu, emu->unk_53C8[0x143], 2);
                    emu->unk_539C = D_8151052C[emu->unk_53C8[0x147]];
                    if (emu->unk_53C8[0x149] < 6U) {
                        emu->unk_53A4 = D_8151094C[emu->unk_53C8[0x149]];
                    } else {
                        emu->unk_53A4 = 0;
                    }
                    func_815099E0(emu);
                    emu->unk_5D47 = 2;
                    if (emu->unk_5D45 != 0) {
                        emu->gbAddress = 0x600;
                    } else {
                        emu->gbAddress = 0;
                    }
                    emu->transferBuffer = (u8*)emu + emu->gbAddress + 0x12F90;
                    emu->transferSize = emu->unk_53A4 - emu->gbAddress;
                    D_8152FC54 = 4;
                } else {
                    emu->transferBuffer = func_8150D444(emu, emu->gbAddress >> 14);
                    emu->unk_5D47 = 1;
                }
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            }
            goto check_present;

        case 4:
            if ((emu->unk_5D48 == 0) && (emu->unk_5D4A != 0)) {
                i = 0;
                if (emu->unk_539C & 8) {
                    emu->unk_5398 = D_8152FC98;
                    i = func_815009E0(emu);
                    func_815064D8(emu);
                }
                if (i == 0) {
                func_8150690C(emu);
                emu->unk_5D47 = 4;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                while (emu->unk_5D48 != 0) {}
                i = emu->unk_53A4 >> 13;
                do {
                    i--;
                    emu->unk_5528[i] = 0xFF;
                } while (i != 0);
                emu->unk_5D50 = 1;
                func_81503E60();
                if (osTvType == OS_TV_PAL) {
                    func_81503EA8(25);
                    osViSetYScale(0.798f);
                }
                if (D_8152FC89 == 1) {
                    osViSetXScale(0.888f);
                } else {
                    osViSetXScale(0.813f);
                }
                D_8152FC54 = 0;
                if (emu->unk_5491 == 2) {
                    emu->unk_5491 = 3;
                }
                func_815099E0(emu);
                } else {
                    emu->unk_5D4A = 0;
                }
            }
        check_present:
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = 1;
                goto shutdown;
            }
            if ((D_8152FC54 != 0) && (func_81503AD8((s32)D_815310A0[D_8152EA28], (s32)(&D_8152E950)[D_8152EA28]->img_p) != 0)) {
                osWritebackDCacheAll();
                osViSwapBuffer((&D_8152E950)[D_8152EA28]->img_p);
                D_8152EA28 ^= 1;
            }
            return 0;

        case 5:
            if (emu->unk_5D48 != 0) {
                return 0;
            }
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = 1;
                goto shutdown;
            }
            if (emu->probeValid == 0) {
                emu->unk_5D47 = 8;
                emu->probeAddress = 0;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                return 0;
            }
            func_8150D444(emu, 0);
            func_8150D444(emu, 1);
            if (emu->cartridgeId.rom_size < 8U) {
                emu->unk_53A0 = D_8151092C[emu->cartridgeId.rom_size];
            } else {
                emu->unk_53A0 = 0x8000;
            }
            D_81530F58 = 0;
            func_81509328(0, D_81530F5C, 0x800);
            count = (D_81530F5C[2] << 8) + D_81530F5C[3];
            D_81530F68 = (D_81530F5C[0] << 8) + D_81530F5C[1];
            D_81530F60 = D_81530F5C + 4;
            entry = D_81530F60 + ((D_81530F68 * 6 + 3) & ~3);
            for (i = 0; i < count; i++, entry += 0x20) {
                if ((emu->unk_5D45 == entry[0]) && (_bcmp(entry + 1, emu->cartridgeId.game_title, 0xF) == 0) &&
                    (emu->cartridgeId.country_code == entry[0x10]) && (emu->cartridgeId.version == entry[0x11]) &&
                    (emu->cartridgeId.sum == *(u16*)(entry + 0x12))) {
                    if (emu->cartridgeId.rom_size < 5) {
                        break;
                    }
                    if (_bcmp(entry + 0x14, &emu->unk_5D24[1], 4) == 0) {
                        break;
                    }
                }
            }
            if (i == count) {
#ifdef VERSION_JP
                if (D_8152FC8C != 0) {
                    goto start_transfer;
                }
                n = 0x3FF8 - (emu->unk_53A0 >> 14) * 4;
#endif
                emu->unk_5D47 = 1;
#ifdef VERSION_JP
                emu->transferBuffer = (u8*)D_81530F6C - (n & 0x1F) + 0x218;
                emu->transferSize = (n & 0x1F) - n + 0x4000;
                emu->gbAddress = emu->unk_53A0 - emu->transferSize;
                D_81530F58 = emu->gbAddress >> 14;
#else
                emu->transferBuffer = D_81530F70;
                emu->transferSize = 0x220;
                emu->gbAddress = emu->unk_53A0 - 0x220;
                D_81530F58 = (emu->unk_53A0 - 0x220) >> 14;
#endif
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                while (emu->unk_5D48 != 0) {}
                if (emu->unk_5D4A == 0) {
                    D_8152EA74 = 1;
                    goto shutdown;
                }
#ifdef VERSION_JP
                tail = emu->transferBuffer + (n & 0x1F);
                if ((tail[0] != 'N') || (tail[1] != '6') || (tail[2] != '4') || (tail[3] != 'P') || (tail[4] != 'S') ||
                    (tail[5] != '3')) {
#else
                if (func_81506968(emu, count) == 1) {
#endif
                    goto start_transfer;
                }
#ifdef VERSION_JP
                crc = 0xFEFE;
                for (i = 0; i < (emu->unk_53A0 >> 14) * 4; i++) {
                    crc = func_81506444(0xC387, crc, tail[i + 8]);
                }
                if (crc != (tail[6] << 8) + tail[7]) {
#else
                if (D_8152FC8C != 0) {
#endif
                    goto start_transfer;
                }
#ifdef VERSION_JP
                n = 0;
                for (i = 0; i < (emu->unk_53A0 >> 14) * 2; i++) {
                    n += D_81530F6C[i + 0x110] - 0xFEFE;
                }
                n += tail[6];
                n += tail[7];
                n += D_81530F6C[i + 0x10F] >> 8;
                n += D_81530F6C[i + 0x10F] & 0xFF;
                if ((u16)n != emu->cartridgeId.sum) {
                    goto start_transfer;
                }
                D_81530F6C[0x80] = 0;
                D_81530F6C[0x81] = 1;
                i = 2;
                flags = D_8151052C[emu->cartridgeId.cart_type];
                if (flags & 8) {
                    D_81530F6C[0x82] = 0xFEFE;
                    i = 3;
                }
                if ((flags & 4) && (emu->cartridgeId.ram_size < (sizeof(D_8151094C) / sizeof(D_8151094C[0])))) {
                    ram_size = D_8151094C[emu->cartridgeId.ram_size];
                    for (n = ram_size / 0x2000; n > 0; n--) {
                        D_81530F6C[i + 0x80] = (n - 1) | 0x8000;
                        i++;
                    }
                } else {
                    ram_size = 0;
                }
                if (emu->unk_53A0 > 0x10000) {
                    D_81530F6C[i++ + 0x80] = 2;
                    if (ram_size <= 0x8000) {
                        D_81530F6C[i++ + 0x80] = 3;
                        D_81530F6C[i++ + 0x80] = 4;
                    }
                }
                D_81530F6C[i + 0x80] = 0;
#endif
            } else {
                func_81509328(*(s32*)(entry + 0x18), D_81530F6C, 0x420);
                D_8152FC8B = 1;
                if (D_8152FC8C == 0) {
                    D_8152FC90 = *(u16*)(entry + 0x1C);
                }
            }
            emu->unk_5D47 = 6;
            func_81503E60();
            osViSwapBuffer((&D_8152E950)[D_8152EA28]->img_p);
            D_8152EA28 ^= 1;
            osViBlack(FALSE);
            if (D_8152FC89 == 1) {
                osViSetXScale(0.888f);
            } else {
                osViSetXScale(0.813f);
            }
            osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
            if (osTvType == OS_TV_PAL) {
                func_81503EA8(25);
                osViSetYScale(0.798f);
            }
            D_8152FC7C = 0;
            func_81502FBC();
            func_81502E1C(0, 0);
            func_81502E1C(1, 0);
            D_8152FC84 = 2;
            D_8152FC54 = 6;
            /* fallthrough */
        case 6:
            if ((emu->unk_5D48 != 0) || (D_8152FC84 < 0x20)) {
                D_8152EA54 ^= 1;
                D_8152FC7B++;
                if (D_8152FC7B >= 11) {
                    D_8152FC7B = 0;
                }
                func_81502CC0((u16*)D_8152EA48[D_8152EA54], 0, D_8152FC7B);
                if ((D_8152FC84 >= 3) && (D_8152FC84 < 0x20)) {
                    D_8152FC84++;
                }
                D_8152E958[D_8152EA28].task.t.ucode_data_size = (D_81510460 & ~0xFF) | (D_8152FC84 / 2);
                D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA48[D_8152EA54];
            } else {
                D_8152E958[D_8152EA28].task.t.ucode_data_size = D_81510460;
                D_8152E958[D_8152EA28].task.t.ucode_data = (u64*)D_8152EA50;
                if ((emu->unk_5D47 == 0) && (emu->unk_5D4A != 0)) {
                    if ((emu->unk_5D54 != 0) && (emu->unk_54A8[emu->unk_5D54] != 0)) {
                        emu->unk_5D54 = 0;
                        emu->unk_5CFC = NULL;
                        emu->unk_5D46 = 0;
                    }
                    D_8152FC54 = 0;
                }
            }
            if (emu->unk_5D4A == 0) {
                D_8152EA74 = 1;
                goto shutdown;
            }
            if ((D_8152FC81 == 0) && (emu->unk_54A8[0] != 0) && (emu->unk_54A8[1] != 0) &&
                (!(emu->unk_539C & 4) || (emu->unk_5528[0] != 0)) && (emu->unk_53F4 == 0x100)) {
                if (((emu->unk_5D45 == 5) || (emu->unk_5D45 == 6)) && (emu->cartridgeId.country_code == 0) &&
                    (emu->cartridgeId.version < 2) && (func_815067CC((u8*)emu) == 0) &&
                    (((u8*)emu)[0x1392D] >= 11)) {
                    ((u8*)emu)[0x1392D] = 0;
                    func_81506894((u8*)emu);
                }
                func_8150690C(emu);
                D_8152FC94 = NULL;
                if ((emu->unk_5D45 == 4) && (emu->cartridgeId.country_code == 0)) {
                    if (emu->cartridgeId.version == 0) {
                        D_8152FC94 = emu->unk_53C8 + 0x1F25;
                    } else if (emu->cartridgeId.version == 1) {
                        D_8152FC94 = emu->unk_53C8 + 0x1F2E;
                    }
                }
                D_8152FC84 = 3;
                D_8152FC81 = 1;
                if (emu->unk_5491 != 3) {
                    func_81503F50(emu, emu->unk_53C8[0x143], 2);
                } else if ((D_8152FC8A == 0) && ((emu->cartridgeId.game_title[15] & 0xC0) == 0xC0)) {
                    emu->unk_5491 = 0;
                    emu->unk_5D52 = 1;
                }
                emu->unk_539C = D_8151052C[emu->unk_53C8[0x147]];
                if (emu->unk_53C8[0x148] < 8U) {
                    emu->unk_53A0 = D_8151092C[emu->unk_53C8[0x148]];
                } else {
                    emu->unk_53A0 = 0x8000;
                }
                if (emu->unk_53C8[0x149] < 6U) {
                    emu->unk_53A4 = D_8151094C[emu->unk_53C8[0x149]];
                } else {
                    emu->unk_53A4 = 0;
                }
                func_815099E0(emu);
                func_815064D8(emu);
            }
            break;

        shutdown:
            while (emu->unk_5D48 != 0) {}
            if (emu->unk_5D4A != 0) {
                emu->unk_5D47 = 4;
                osSendMesg(&D_8152FC38, emu, OS_MESG_BLOCK);
                while ((emu->unk_5D4A != 0) && ((emu->unk_5D48 != 0) || (emu->unk_5D47 != 0))) {}
            }
            while (emu->unk_5D48 != 0) {}
            osSendMesg(&D_8152FC38, NULL, OS_MESG_BLOCK);
            while (D_8152FC58 != 0) {}
        restore_video:
            if (osTvType == OS_TV_PAL) {
                osViSetYScale(1.0f);
                func_81503EA8(25);
            }
            osViSetXScale(1.0f);
            osViBlack(TRUE);
            D_8152FC80 = 4;
            func_81503EA8(40);
            return -1;
    }

    emu->unk_0000[0x126] = func_8150FD68(0xFF26);
    func_8150E04C(emu->unk_0000[0x14D] >> 7);
    emu->unk_53CC = 0;
    emu->unk_549C = emu->unk_549A;
    if (D_8152FC82 == 0) {
        if (D_8152FC89 != 0) {
            D_8152FCA0 = func_81509FB4(emu, emu->unk_549A * 0x9A);
        } else {
            D_8152FCA0 = func_81509FB4(emu, emu->unk_549A * 0xB8);
        }
    } else if (D_8152EA5C != 0) {
        while (!(IO_READ(SP_STATUS_REG) & SP_STATUS_SIG3)) {}
        IO_WRITE(SP_STATUS_REG, SP_CLR_SIG3);
    }

    func_8150665C(emu);

    if ((D_8152FC94 != NULL) && (emu->unk_5D72 != 0)) {
        emu->unk_5D72 = 0;
        for (j = 0x2598; j < 0x259E; j++) {
            if (((u8*)emu)[0x12F90 + j] == 0x50) {
                goto found;
            }
        }
        if (0) {
        found:
            total = 0;
            for (j = 0x2598; j < 0x3594; j++) {
                total += ((u8*)emu)[0x12F90 + j];
            }
            if (((u8)total ^ 0xFF) == ((u8*)emu)[0x12F90 + j]) {
                if ((((u8*)emu)[0x12F90 + 0x2CA0] == 0xFE) && (((u8*)emu)[0x12F90 + 0x2CA2] == 0x3B) ||
                    (((u8*)emu)[0x12F90 + 0x2CA0] == 0xFF)) {
                    ((u8*)emu)[0x12F90 + 0x271C] = 0;
                    ((u8*)emu)[0x12F90 + 0x2CA0] = 0xFF;
                    ((u8*)emu)[0x12F90 + 0x2CA1] = 0xFF;
                    ((u8*)emu)[0x12F90 + 0x2CA2] = 0x3B;
                    ((u8*)emu)[0x12F90 + 0x2CA3] = 0x3B;
                    total = 0;
                    for (j = 0x2598; j < 0x3594; j++) {
                        total += ((u8*)emu)[0x12F90 + j];
                    }
                    ((u8*)emu)[0x12F90 + j] = total ^ 0xFF;
                }
            }
        }
    }

    func_815049AC(emu);

    if (emu->unk_5491 & 1) {
        D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152D930;
        D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152E390 - (u32)D_8152D930 + 0xF) & ~0xF;
    } else if (emu->unk_5D45 >= 5) {
        D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152CD40;
        D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152D86C - (u32)D_8152CD40 + 0xF) & ~0xF;
    } else {
        D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152C270;
        D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152CC74 - (u32)D_8152C270 + 0xF) & ~0xF;
    }

    if (emu->unk_5491 != 1) {
        emu->unk_5410 = 0;
    } else if ((D_8152FC70 == 0) && (emu->unk_5410 != 0)) {
        func_81509810(emu, D_8152EA38[0]);
        D_8152FC70 = 1;
        D_8152FC7A = 0;
        D_8152FCA8 = -0x40;
    }
    if ((emu->unk_5410 != 0) && ((emu->unk_5D45 == 0) || (D_8152FC70 == 0)) && (D_8152FCA8 == 0x40)) {
        emu->unk_5410 = 0;
        D_8152FC7D = 1;
        D_8152FC70 = 1;
    }
    if (emu->unk_5491 == 7) {
        emu->unk_5491 = 0;
        emu->unk_5D52 = 1;
        func_815099E0(emu);
        _bzero(emu->unk_0790, 0x4000);
        _bzero(emu->unk_0388, 0x400);
        emu->unk_5410 = 0;
        if (emu->unk_540F & 0x80) {
            emu->unk_540F = 0;
            D_8152FC7D = 1;
            D_8152FC7A = 0;
        } else {
            D_8152FC7A = D_8152FC79;
        }
        D_8152FC70 = 1;
        D_8152FCA8 = -0x40;
    }

    if ((D_8152FC82 == 0) && (emu->unk_5D50 == 0)) {
        pressed = emu->unk_5402;
        if ((pressed & 0x2000) && (D_8152FCA8 == 0x40) && (D_8152FC70 != 0) && (D_8152FC5A != 0) &&
            (D_8152FC78 != 0)) {
            D_8152FC7A = D_8152FC79 + 1;
            if (D_8152FC78 < D_8152FC7A) {
                D_8152FC7A = 0;
            }
            D_8152FCA8 = -0x40;
            pressed = emu->unk_5402;
        }
        if (pressed & 1) {
            i = emu->unk_549A;
            switch (i) {
                case 1:
                default:
                    if (D_8152FC5A != 0) {
                        i = 2;
                    } else {
                        i = 1;
                    }
                    break;
                case 2:
                    if (D_8152FC5A == 2) {
                        i = 4;
                        if (emu->unk_5D45 >= 5) {
                            i = 3;
                        }
                        D_8152FC80 = 1;
                    } else {
                        i = 1;
                    }
                    break;
                case 3:
                case 4:
                    i = 1;
                    if (emu->unk_5D45 < 5) {
                        D_8152FC80 = 3;
                    }
                    break;
            }
            if (i != emu->unk_549A) {
                emu->unk_549A = i;
                sel = D_8152FC5A;
                switch (sel) {
                    case 2:
                        func_81501CDC((u16*)D_8152EA50 + D_8152FC85 + 0x290, (u16*)(((i >= 3) ? 0x98B0 : 0x9910) + D_8153108C), 0, 8, 6);
                        /* fallthrough */
                    case 1:
                        func_81501CDC((u16*)D_8152EA50 + D_8152FC85 + 0x288, (u16*)(((i >= 2) ? 0x98B0 : 0x9910) + D_8153108C), 0, 8, 6);
                        break;
                }
            }
        }
        i = (D_81510460 & 0x7F0000) >> 16;
        D_81510460 &= 0xFF00FFFF;
        if (emu->unk_549A >= 2) {
            if (i >= 0x7C) {
                i = 0x7F;
            } else {
                i += 4;
            }
        } else {
            if (i < 4) {
                i = 0;
            } else {
                i -= 4;
            }
        }
        D_81510460 |= i << 16;
        if (emu->unk_549A != 2) {
            D_81510460 |= 0x800000;
        }
    }

    if (D_8152FCA8 != 0x40) {
        D_8152FCA8++;
        if (D_8152FCA8 == 0) {
            D_8152FC79 = D_8152FC7A;
            if (D_8152FC7D != 0) {
                D_8152FC7D = 0;
                func_81509810(emu, D_8152EA38[D_8152FC79]);
            }
        }
    }
    if (D_8152FCA8 <= 0) {
        emu->unk_5408 = -D_8152FCA8;
    } else {
        emu->unk_5408 = D_8152FCA8;
    }

    if ((D_8152FC82 == 0) && (emu->unk_5409 < 0x40)) {
        emu->unk_5409++;
    }

    if ((D_8152FC54 == 0xFF) && (D_8152FC81 == 0) && (emu->unk_53F4 == 0x100)) {
        D_8152FC81 = 1;
        emu->unk_539C = D_8151052C[emu->unk_53C8[0x147]];
        if (emu->unk_53C8[0x148] < 8U) {
            emu->unk_53A0 = D_8151092C[emu->unk_53C8[0x148]];
        } else {
            emu->unk_53A0 = 0x8000;
        }
        if (emu->unk_53C8[0x149] < 6U) {
            emu->unk_53A4 = D_8151094C[emu->unk_53C8[0x149]];
        } else {
            emu->unk_53A4 = 0;
        }
        func_815099E0(emu);
    }

    if ((emu->unk_5D48 != 0) && (emu->unk_5D47 == 7)) {
        while ((emu->unk_5D48 != 0) && (emu->unk_5D4A != 0) && (emu->unk_5D47 != 0)) {}
    }

    if (emu->unk_5D4A == 0) {
        D_8152EA74 = 1;
        goto shutdown;
    }
    if (emu->unk_5499 != 0) {
        D_8152EA74 = 3;
        goto shutdown;
    }
    if (D_8152FC82 == 0x11) {
        goto shutdown;
    }

    if (emu->unk_5491 == 3) {
        for (i = 0; i < 0x20; i++) {
            emu->unk_53B0[0x520 + i] = 0xFF;
        }
    }
    i = emu->unk_5409 << 16;
    if ((emu->unk_5491 == 2) && (emu->unk_5394 < 0x10)) {
        if (emu->unk_53B0 != NULL) {
            D_8152E958[D_8152EA28].task.t.ucode_boot = (u64*)D_8152D930;
            D_8152E958[D_8152EA28].task.t.ucode_boot_size = ((u32)D_8152E390 - (u32)D_8152D930 + 0xF) & ~0xF;
            _bzero(emu->unk_53B0, 0x480);
        }
        i = 0;
    }
    D_8152E958[D_8152EA28].task.t.dram_stack = (u64*)emu->unk_53C0;
    D_8152E958[D_8152EA28].task.t.output_buff = (u64*)(&D_8152E950)[D_8152EA28]->img_p;
    D_8152E958[D_8152EA28].task.t.output_buff_size = (u64*)D_8152EA58;
    D_8152E958[D_8152EA28].task.t.data_ptr = (u64*)emu->unk_53B0;
    D_8152E958[D_8152EA28].task.t.data_size = (emu->unk_540A << 24) | emu->unk_53A8;
    D_8152E958[D_8152EA28].task.t.yield_data_ptr = (u64*)D_8152EA38[D_8152FC79];
    D_8152E958[D_8152EA28].task.t.yield_data_size =
        (emu->unk_5408 << 24) | i | (emu->unk_53FA << 6) | emu->unk_53FC;
    if ((D_81510460 & 0x7F0000) && (emu->unk_5D45 >= 5)) {
        D_8152E958[D_8152EA28].task.t.yield_data_size &= 0xFFFFFF;
        D_8152E958[D_8152EA28].task.t.yield_data_size |= ((0x7F - ((D_81510460 & 0x7F0000) >> 16)) >> 1) << 24;
    }

    if (D_8152EA5C != 0) {
        osRecvMesg(&D_8152E958[D_8152EA28 ^ 1].queue, NULL, OS_MESG_BLOCK);
        func_8150555C((u16*)(&D_8152E950)[D_8152EA28 ^ 1]->img_p);
    }

    if (D_800CDA58 == 0) {
        osWritebackDCacheAll();
        osViSwapBuffer((&D_8152E950)[D_8152EA28 ^ 1]->img_p);
        if (emu->unk_53B0 != NULL) {
            emu->unk_5390 = 0;
            Sched_SubmitTask(&D_8152E958[D_8152EA28], 0);
        }
        D_8152EA28 ^= 1;
        D_8152EA5C = 1;
    } else {
        D_8152EA5C = 0;
    }
    return 0;
}


s32 func_815090B8(u16* fb, s32 index) {
    if (index < 0) {
        return func_81501DCC(fb, *(D_81530F74->x - index), *(D_81530F74->y - index), *(D_81530F74->lineHeight - index),
                      *(D_81530F74->fontSize - index), *(D_81530F74->palette - index), D_81530F78);
    } else {
        return func_81501DCC(fb, D_81530F74->x[index], D_81530F74->y[index], D_81530F74->lineHeight[index],
                      D_81530F74->fontSize[index], D_81530F74->palette[index], (u8*)D_81530CB0[index]);
    }
}

s32 func_815091B0(s32 index) {
    D_8152FC87 = 1;
    if (index < 0) {
        return func_81501DCC(NULL, *(D_81530F74->x - index), *(D_81530F74->y - index), *(D_81530F74->lineHeight - index),
                             *(D_81530F74->fontSize - index), *(D_81530F74->palette - index), D_81530F78);
    } else {
        return func_81501DCC(NULL, D_81530F74->x[index], D_81530F74->y[index], D_81530F74->lineHeight[index],
                             D_81530F74->fontSize[index], D_81530F74->palette[index], (u8*)D_81530CB0[index]);
    }
}

void func_815092BC(s32 romAddress, void* dst, s32 size) {
    if ((u32)size < 0x2000) {
        osWritebackDCache(dst, size);
        osInvalDCache(dst, size);
    } else {
        osWritebackDCacheAll();
    }
    Dma_ReadRomChunks(dst, (u8*)romAddress, (u8*)(romAddress + size), 0);
}

void func_81509328(s32 romOffset, void* dst, s32 size) {
    func_815092BC(RomTable_GetArchiveAddress(9) + romOffset, dst, size);
}

void func_81509368(u8* dst) {
    osWritebackDCacheAll();
    Dma_ReadRomChunks(dst, D_1600630, (u8*)(((u32)D_16061C0 + 1) & ~1), 0);
}

void func_815093B0(u8* dst) {
    osWritebackDCacheAll();
    Dma_ReadRomChunks(dst, D_15B9B60, (u8*)(((u32)D_1600010 + 1) & ~1), 0);
}

void func_815093F8(u8* dst) {
    osWritebackDCacheAll();
    Dma_ReadRomChunks(dst, D_1600010, (u8*)(((u32)D_1600630 + 1) & ~1), 0);
}

void func_81509440(GbEmuClient* client) {
#ifdef VERSION_JP
    D_81530F74 = &D_81511088;
#else
    switch (Game_GetLanguageMode()) {
        case 1:
            D_81530F74 = &D_8151109C;
            break;
        case 2:
            D_81530F74 = &D_815110B0;
            break;
        case 3:
            D_81530F74 = &D_815110C4;
            break;
        case 4:
            D_81530F74 = &D_815110D8;
            break;
        case 5:
            D_81530F74 = &D_815110EC;
            break;
        case 0:
        default:
            D_81530F74 = &D_81511088;
            break;
    }
#endif
    D_8152FC80 = 0;
    D_8152FC8C = client->unk_220C;
    switch (client->unk_220A) {
        case 1:
        case 2:
            D_8152FC60 = client->unk_220A;
            break;
        default:
            D_8152FC60 = 0;
            break;
    }
    switch (client->unk_220B) {
        case 1:
        case 2:
            D_8152FC68 = client->unk_220B;
            break;
        default:
            D_8152FC68 = 0;
            break;
    }
    D_8152FC7E[0] = (client->buttonBindings & 0xFF00) >> 8;
    D_8152FC7E[1] = (client->buttonBindings + 1) & 0xFF;
    func_815048A0();
    D_8152EA70 = Font_LoadAnkTables();
    D_8153107C = client->font1;
    D_81531080 = client->font2;
    if (*D_8152EA70 == 0) {
        D_81531084 = D_8153107C + 0x100;
        D_81531088 = D_81531080 + 0x100;
    } else {
        D_81531084 = D_8153107C + US_JP(0xB0, 0x90);
        D_81531088 = D_81531080 + US_JP(0xB0, 0x90);
    }
    func_81506360();
    func_81503F90(osTvType, GbSave_GetActivePort(), 5, 0x50, &D_800CE100, client->partyIcons);
    D_8152FC7C = 0xFF;
    func_81502FBC();
    func_81502E1C(0, 1);
    func_81502E1C(1, 1);
}

void func_81509674(GbEmuClient* client) {
    u32 count;
    u32 now = (&D_800CDA34)[8];

    count = now;
    if (count == D_81531078 + 1) {
        D_8152FC98++;
    } else if (count == D_81531078 + 2) {
        D_8152FC98 += 2;
    }
    D_81531078 = count;
    if (func_81506D9C(0) != 0) {
        client->buttonBindings = (D_8152FC7E[0] << 8) | ((D_8152FC7E[1] - 1) & 0xFF);
        IO_WRITE(SP_STATUS_REG, 0x8000);
        osSendMesg(&client->queue, (OSMesg)D_8152EA74, 0);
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

void func_815097B0(UNUSED s32 arg0) {
    if ((D_800CDA58 == 0) && (D_8152FC80 == 2) && ((D_8152FC54 == 0) || (D_8152FC54 == 6))) {
        func_8150FE44();
    }
}
