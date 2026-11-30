#ifndef _C380_H_
#define _C380_H_

#include "global.h"

#ifdef VERSION_US

typedef struct { u16 table[8 * 8]; } JpegQuantizationTable;

typedef struct { u8 codeOffs[16]; u16 codesA[16]; u16 codesB[16]; u8* symbols; } JpegHuffmanTable;

typedef struct JpegHuffmanTableOld { u8 codeOffs[16]; u16 dcCodes[120]; u16 acCodes[256]; } JpegHuffmanTableOld;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_8000B780(u8* dqt, JpegQuantizationTable* qt, u8 num_tables);
s32 func_8000B7E8(u8* ptr, u8* codesLengths);
s16 func_8000B86C(u8* codesLengths, u16* codes);
u16 func_8000B8D8(u8* data, JpegHuffmanTable* ht, u16* codes);
u32 func_8000B980(u8* data, JpegHuffmanTable* ht, u8* codesLengths, u16* codes, u8 isAc);
s32 func_8000BA3C(u8* dht, JpegHuffmanTable* ht, u8* codesLengths, u16* codes, u8 count);
void func_8000BB14(u8* data, JpegHuffmanTableOld* ht, u8* codesLengths, u16* codes, s16 count, u8 isAc);
u32 func_8000BBBC(u8* dht, JpegHuffmanTableOld* ht, u8* codesLengths, u16* codes);
#endif

#endif // _C380_H_
