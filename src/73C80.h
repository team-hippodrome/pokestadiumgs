#ifndef _73C80_H_
#define _73C80_H_

#include "global.h"

#ifdef VERSION_US

typedef struct RosterCopy730BC { s32 words[17]; } RosterCopy730BC;

typedef struct { u32 words[22]; } WholeCopySource88;

typedef struct { u32 words[15]; } WholeCopyDestination60;

typedef struct {
    u8 unk_00[11];
    u8 unk_0B;
    u8 unk_0C;
    u8 unk_0D[23];
    u16 unk_24;
    u8 unk_26[2];
    WholeCopyDestination60 entries[6];
    u8 unk_190[76];
} WholeCopyDestination476;

typedef struct {
    WholeCopyDestination476 sides[2];
    u8 unk_3B8[108];
    RosterCopy730BC config;
} WholeCopyDestination1128;

typedef struct {
    WholeCopySource88 entries[2][6];
    u8 unk_420[1060];
    RosterCopy730BC *config;
    u8 unk_848[8];
    u8 names[2][12];
    u8 unk_868[24];
    s16 signed_fields[2][2];
    u8 unk_888[12];
    u16 side_fields[2];
} WholeCopySource2200;

typedef char WholeCopySourceSizeCheck[sizeof(WholeCopySource2200)==2200?1:-1];

typedef char WholeCopyDestinationSizeCheck[sizeof(WholeCopyDestination1128)==1128?1:-1];

typedef struct Copy73394 {
    s32 words[17];
} Copy73394;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_80073080(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void func_800730BC(WholeCopyDestination1128 *arg0, WholeCopySource2200 *arg1);
void func_80073208(u8 *arg0, u8 *arg1);
void func_80073394(u8 *arg0, u8 *arg1, u8 arg2, u8 arg3);
#endif

#endif // _73C80_H_
