#ifndef _4420_H_
#define _4420_H_

#include "global.h"


typedef struct S1_JpegMarkerState4420 {
    u8 chromaSubsamplingMode;
    u8 hasRestartMarkers;
    u8 pad02[2];
    s16 width;
    s16 height;
    u8 *quantization_table;
    u8 *huffman_table;
    u8 *start_of_frame;
    u8 *start_of_scan;
} S1_JpegMarkerState4420;

typedef struct PresJpegHeader {
    /* 0x00 */ u32 magic[2]; // 'PRES', 'JPEG'
    /* 0x08 */ s32 dataOffset; // offset of the JPEG data from the header start
    /* 0x0C */ s32 outputSize; // decode buffer size before the 0x100 margin func_800040C4 adds
} PresJpegHeader;

typedef void (*S1_ret_func_80004454)(void);

typedef struct S1_JpegHuffmanTable {
    u8 codeOffs[16];
    u16 codesA[16];
    u16 codesB[16];
    u8 *symbols;
} S1_JpegHuffmanTable;

typedef struct S1_unk_func_80003680_sp27 {
    u32 unk_00;
    u8 chromaSubsamplingMode;
    u8 subsamplingVariant;
    S1_JpegHuffmanTable *dcLumaTable;
    S1_JpegHuffmanTable *acLumaTable;
    S1_JpegHuffmanTable *dcChromaTable;
    S1_JpegHuffmanTable *acChromaTable;
    s8 unk_18;
} S1_unk_func_80003680_sp27;

typedef struct S1_PERSSZP {
    /* 0x00 */ char magic[0x8];
    /* 0x08 */ u32 header_size;
    /* 0x0C */ u32 decompressed_size1;
    /* 0x10 */ u32 decompressed_size2;
    /* 0x14 */ u32 relocationCount;
} S1_PERSSZP;

typedef struct S1_Fragment {
    u32 inst[2];
    union {
        char magic[8];
        u32 magicWords[2];
    };
    u32 headerSize;
    u32 relocOffset;
    u32 sizeInRom;
    u32 sizeInRam;
    char data[1];
} S1_Fragment;

typedef struct S1_BinArchiveFile4420 {
    u32 offset;
    u32 size;
    u32 cachedPtr;
    u32 pad;
} S1_BinArchiveFile4420;

typedef struct { u32 offset; u32 size; s32 cachedPtr; u32 pad; } BinFile;

typedef struct { u32 raw0; u32 romStart; u32 total_size; u32 num_files; BinFile files[1]; } BinArchive;


/* Function prototypes */
u16 Jpeg_ReadBigEndianU16(const u8 *arg0);
void Jpeg_ParseStreamMarkers(S1_JpegMarkerState4420 *arg0, u8 *arg1);
void Jpeg_InitializeDspTask(S1_UnkStruct80001380 *arg0, void *arg1);
void Jpeg_BuildDspInput(u8 *arg0, u8 *arg1, u8 *arg2);
void Dma_InitializeCompletionQueue(void);
void Dma_ReadChunks(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Flash_TransferPages(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Flash_EraseSector(s32 arg0);
void Dma_CopyChunks(u8 *arg0, u8 *arg1, u8 *arg2);
s32 func_800040C4(u8 *arg0);
s32 Jpeg_LoadDecodedImage(void *pool, void *src, PresJpegHeader *file, s32 side);
u8 * Yay0_LoadDecompressedAsset(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3);
u8 * Asset_CopyUncompressed(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5);
u8 * Asset_LoadCompressedToPool(s32 arg0, u8 *arg1, u8 *arg2);
u8 * Asset_LoadToSegment(s32 id, u8 *rom_start, u8 *rom_end, s32 arg3);
void Fragment_FreeCallback(u32 base_addr, u32 addr);
void Fragment_Register(s32 arg0, u8 *arg1);
void BinArchive_Free(void);
void func_80004B78(void);
s32 BinArchive_GetCachedFile(BinArchive *archive, s32 file_number);


void Dma_ReadRomChunks(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3);
u8 * Asset_LoadCompressed(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
void Memmap_ClearSegmentOnBlockFree(void *base_addr, u32 addr);
void * BinArchive_GetFile(s32 arg0, s32 arg1);

#endif // _4420_H_
