#include "global.h"
#include "C380.h"


/* mkdraft:JpegUtils_ProcessQuantizationTable begin */

/* Copies num_tables 64-entry quantization tables from a JPEG DQT segment into qt,
 * skipping the one-byte table id before each table. */
void JpegUtils_ProcessQuantizationTable(u8* dqt, JpegQuantizationTable* qt, u8 num_tables) {
    u8 i;

    for (i = 0; i < num_tables; i++) {
        u8 j;

        dqt++;
        for (j = 0; j < 64; j++) {
            qt[i].table[j] = *dqt++;
        }
    }
}
/* mkdraft:JpegUtils_ProcessQuantizationTable end */

/* mkdraft:JpegUtils_ParseHuffmanCodesLengths begin */
/* Expands the 16 code-length counts of a JPEG DHT segment into one length entry per code
 * in codesLengths (zero-terminated). Returns the number of codes. */
s32 JpegUtils_ParseHuffmanCodesLengths(u8* ptr, u8* codesLengths) {
    u8 off = 1;
    s16 count = 0;
    s16 idx = 1;

    while (off < 0x11) {
        while (idx <= ptr[off - 1]) {
            codesLengths[count++] = off;
            idx++;
        }
        idx = 1;
        off++;
    }

    codesLengths[count] = 0;
    return count;
}
/* mkdraft:JpegUtils_ParseHuffmanCodesLengths end */

/* mkdraft:JpegUtils_GetHuffmanCodes begin */
/* Generates canonical Huffman codes for the lengths in codesLengths, incrementing the code
 * and shifting it left whenever the length grows. Returns the number of codes written. */
s16 JpegUtils_GetHuffmanCodes(u8* codesLengths, u16* codes) {
    s16 idx = 0;
    u16 code = 0;
    u8 lastLen = codesLengths[0];

    while (true) {
        while (true) {
            codes[idx++] = code++;

            if (codesLengths[idx] != lastLen) {
                break;
            }
        }

        if (codesLengths[idx] == 0) {
            break;
        }

        while (true) {
            if (code <<= 1, codesLengths[idx] == ++lastLen) {
                break;
            }
        }
    }

    return idx;
}
/* mkdraft:JpegUtils_GetHuffmanCodes end */

/* mkdraft:JpegUtils_SetHuffmanTable begin */

/* Fills ht's per-length first code, last code and code offset tables from the DHT length counts;
 * lengths with no codes get a last code of 0xFFFF. Returns the total code count. */
u16 JpegUtils_SetHuffmanTable(u8* data, JpegHuffmanTable* ht, u16* codes) {
    u8 idx;
    u16 codeOff = 0;

    for (idx = 0; idx < 0x10; idx++) {
        if (data[idx]) {
            ht->codeOffs[idx] = codeOff;
            ht->codesA[idx] = codes[codeOff];
            codeOff += data[idx] - 1;
            ht->codesB[idx] = codes[codeOff];
            codeOff++;
        } else {
            ht->codesB[idx] = 0xFFFF;
        }
    }

    return codeOff;
}
/* mkdraft:JpegUtils_SetHuffmanTable end */

/* mkdraft:JpegUtils_ProcessHuffmanTableImpl begin */

/* Parses one DHT table into ht, rejecting it (returns 0) if it has no codes or more than
 * 256 AC or 16 DC codes. Returns the code count on success. */
u32 JpegUtils_ProcessHuffmanTableImpl(u8* data, JpegHuffmanTable* ht, u8* codesLengths, u16* codes, u8 isAc) {
    s16 ret;
    s32 count = JpegUtils_ParseHuffmanCodesLengths(data, codesLengths);
    s32 temp;

    ret = count;
    if (count == 0 || (isAc && count > 0x100) || (!isAc && count > 0x10)) {
        return 0;
    }
    if (ret != JpegUtils_GetHuffmanCodes(codesLengths, codes)) {
        return 0;
    }
    if (temp = JpegUtils_SetHuffmanTable(data, ht, codes), temp != ret) {
        return 0;
    }

    return ret;
}
/* mkdraft:JpegUtils_ProcessHuffmanTableImpl end */

/* mkdraft:JpegUtils_ProcessHuffmanTable begin */

/* Parses count consecutive DHT tables into ht[], pointing each table's symbols at its value list.
 * Returns 1 on a malformed table, 0 on success. */
s32 JpegUtils_ProcessHuffmanTable(u8* dht, JpegHuffmanTable* ht, u8* codesLengths, u16* codes, u8 count) {
    u8 idx;
    u32 codeCount;

    for (idx = 0; idx < count; idx++) {
        u32 ac = (*dht++ >> 4);

        codeCount = JpegUtils_ProcessHuffmanTableImpl(dht, &ht[idx], codesLengths, codes, ac);
        if (codeCount == 0) {
            return 1;
        }

        dht += 0x10;
        ht[idx].symbols = dht;
        dht += codeCount;
    }
    return 0;
}
/* mkdraft:JpegUtils_ProcessHuffmanTable end */

/* mkdraft:JpegUtils_SetHuffmanTableOld begin */

/* Stores each code and its length in the symbol-indexed lookup arrays of a JpegHuffmanTableOld,
 * using the AC or DC code array depending on isAc.
 * Unreachable in US: only called by JpegUtils_ProcessHuffmanTableImplOld, which has no callers. */
void JpegUtils_SetHuffmanTableOld(u8* data, JpegHuffmanTableOld* ht, u8* codesLengths, u16* codes, s16 count, u8 isAc) {
    s16 idx;
    u8 a;

    for (idx = 0; idx < count; idx++) {
        a = data[idx];
        if (isAc) {
            ht->acCodes[a] = codes[idx];
            ht->codeOffs[a] = codesLengths[idx];
        } else {
            ht->dcCodes[a] = codes[idx];
            ht->codeOffs[a] = codesLengths[idx];
        }
    }
}
/* mkdraft:JpegUtils_SetHuffmanTableOld end */

/* mkdraft:JpegUtils_ProcessHuffmanTableImplOld begin */

/* Parses one DHT table into the symbol-indexed JpegHuffmanTableOld format.
 * Returns 1 on a malformed table, 0 on success.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
u32 JpegUtils_ProcessHuffmanTableImplOld(u8* dht, JpegHuffmanTableOld* ht, u8* codesLengths, u16* codes) {
    u8 isAc = *dht++ >> 4;
    s16 count2;
    s32 count;

    count2 = count = JpegUtils_ParseHuffmanCodesLengths(dht, codesLengths);

    if (count == 0 || (isAc && count > 0x100) || (!isAc && count > 0x10)) {
        return 1;
    }

    if (JpegUtils_GetHuffmanCodes(codesLengths, codes) != count2) {
        return 1;
    }

    JpegUtils_SetHuffmanTableOld(dht + 0x10, ht, codesLengths, codes, count2, isAc);

    return 0;
}
/* mkdraft:JpegUtils_ProcessHuffmanTableImplOld end */
