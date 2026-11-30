#ifndef _C890_H_
#define _C890_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    u8 codeOffs[16];
    u16 codesA[16];
    u16 codesB[16];
    u8 *symbols;
} JpegHuffmanTable;

typedef struct {
    u8 *inputBuffer;
    u8 chromaSubsamplingMode;
    u8 subsamplingVariant;
    JpegHuffmanTable *dcLumaTable;
    JpegHuffmanTable *acLumaTable;
    JpegHuffmanTable *dcChromaTable;
    JpegHuffmanTable *acChromaTable;
    s8 unk_18;
} JpegMcuConfig;

typedef struct {
    s32 readOffset;
    u8 bitCount;
    u8 lastByteWasFF;
    u32 bitAccumulator;
    s16 lumaDcPred;
    s16 chromaDcPred1;
    s16 chromaDcPred2;
} JpegMcuState;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 Jpeg_DecodeMcus(JpegMcuConfig* config, s16* output, u32 mcuCount, u8 resume, JpegMcuState* state);
s32 Jpeg_DecodeBlock(JpegHuffmanTable* dcTable, JpegHuffmanTable* acTable, s16* coefficients, s16* dcPredictor);
s32 Jpeg_DecodeHuffmanSymbol(JpegHuffmanTable* hTable, s16* outCoeff, s8* outZeroCount);
#endif

#endif // _C890_H_
