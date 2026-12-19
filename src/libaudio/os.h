#ifndef _LIBAUDIO_OS_H_
#define _LIBAUDIO_OS_H_

#include "global.h"

/* Function prototypes */
void Audio_InvalDCache(void* buf, s32 size);
void Audio_WritebackDCache(void* buf, s32 size);
s32 Audio_AiSetNextBuffer(void* buf_ptr, s32 size);
void AudioDisk_SelectDiskType(s32 disk_type);
s32 AudioDisk_GetLbaByteSize(s32 lba);
s32 AudioDisk_AdvanceLbaByBytes(s32* lba, s32* byte_offset);

#endif // _LIBAUDIO_OS_H_
