#ifndef _C380_H_
#define _C380_H_

#include "global.h"


typedef struct { u16 table[8 * 8]; } JpegQuantizationTable;

typedef struct { u8 codeOffs[16]; u16 codesA[16]; u16 codesB[16]; u8* symbols; } JpegHuffmanTable;

typedef struct JpegHuffmanTableOld { u8 codeOffs[16]; u16 dcCodes[120]; u16 acCodes[256]; } JpegHuffmanTableOld;


/* Function prototypes */
void JpegUtils_ProcessQuantizationTable(u8* dqt, JpegQuantizationTable* qt, u8 num_tables);
s32 JpegUtils_ParseHuffmanCodesLengths(u8* ptr, u8* codesLengths);
s16 JpegUtils_GetHuffmanCodes(u8* codesLengths, u16* codes);
u16 JpegUtils_SetHuffmanTable(u8* data, JpegHuffmanTable* ht, u16* codes);
u32 JpegUtils_ProcessHuffmanTableImpl(u8* data, JpegHuffmanTable* ht, u8* codesLengths, u16* codes, u8 isAc);
s32 JpegUtils_ProcessHuffmanTable(u8* dht, JpegHuffmanTable* ht, u8* codesLengths, u16* codes, u8 count);
void JpegUtils_SetHuffmanTableOld(u8* data, JpegHuffmanTableOld* ht, u8* codesLengths, u16* codes, s16 count, u8 isAc);
u32 JpegUtils_ProcessHuffmanTableImplOld(u8* dht, JpegHuffmanTableOld* ht, u8* codesLengths, u16* codes);

#endif // _C380_H_
