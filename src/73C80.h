#ifndef _73C80_H_
#define _73C80_H_

#include "global.h"

typedef struct RosterCopy730BC { s32 words[17]; } RosterCopy730BC;

typedef struct { u32 words[US_JP(22, 21)]; } WholeCopySource88;

typedef struct { u32 words[15]; } WholeCopyDestination60;

typedef struct {
    u8 unk_00[US_JP(11, 6)];
    u8 unk_0B;
    u8 unk_0C;
    u8 unk_0D[US_JP(23, 22)];
    u16 unk_24;
#ifndef VERSION_JP
    u8 unk_26[2];
#endif
    WholeCopyDestination60 entries[6];
    RosterCopy730BC unk_190;
    u8 unk_1D4[3];
    u8 unk_1D7;
    u8 unk_1D8[4];
} WholeCopyDestination476;

typedef struct unk_func_80073208 {
    /* 0x000 */ u8 pad_000[2];
    /* 0x002 */ u8 unk_002;
    /* 0x003 */ u8 unk_003;
    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005;
    /* 0x006 */ u8 pad_006[1];
    /* 0x007 */ u8 unk_007;
    /* 0x008 */ u8 unk_008;
    /* 0x009 */ u8 pad_009[1];
    /* 0x00A */ u8 unk_00A;
    /* 0x00B */ u8 pad_00B[0xD];
    /* 0x018 */ WholeCopySource88 unk_018[6];
    /* 0x228 */ u8 pad_228[US_JP(0x264, 0x24C)];
    /* 0x48C */ u8 unk_48C[0xE];
    /* 0x49A */ u8 unk_49A;
    /* 0x49B */ u8 pad_49B[1];
    /* 0x49C */ RosterCopy730BC unk_49C;
} unk_func_80073208;

typedef struct {
    WholeCopyDestination476 sides[2];
    u8 unk_3B8[108];
    RosterCopy730BC config;
} WholeCopyDestination1128;

typedef struct {
    WholeCopySource88 entries[2][6];
    u8 unk_420[US_JP(1060, 1012)];
    RosterCopy730BC *config;
    u8 unk_848[8];
    u8 names[2][12];
    u8 unk_868[24];
    s16 signed_fields[2][2];
    u8 unk_888[12];
    u16 side_fields[2];
} WholeCopySource2200;

typedef char WholeCopySourceSizeCheck[sizeof(WholeCopySource2200)==US_JP(2200, 2104)?1:-1];

typedef char WholeCopyDestinationSizeCheck[sizeof(WholeCopyDestination1128)==US_JP(1128, 1112)?1:-1];

/* Function prototypes */
void func_80073080(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void func_800730BC(WholeCopyDestination1128 *arg0, WholeCopySource2200 *arg1);
void func_80073208(u8 *arg0, u8 *arg1);
void func_80073394(u8 *arg0, u8 *arg1, u8 arg2, u8 arg3);

#endif // _73C80_H_
