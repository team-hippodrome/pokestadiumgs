#ifndef _FRAGMENT87_H_
#define _FRAGMENT87_H_

#include "global.h"


typedef struct Fragment87MapObjectTemplate {
    u8 bytes[16];
} Fragment87MapObjectTemplate;

typedef struct Fragment87ActorTemplate {
    u8 bytes[40];
} Fragment87ActorTemplate;


/* Function prototypes */
void RoomDecor_SetBed_fragment87(u8 slot, u8 decoration, s32 update_map);
void RoomDecor_SetCarpet_fragment87(u8 slot, u8 decoration, s32 update_map);
void RoomDecor_SetPlant_fragment87(u8 slot, u8 decoration, s32 update_map);
void RoomDecor_SetPoster_fragment87(u8 slot, u8 decoration, s32 update_map);
void func_81B002EC(u8 arg0, u8 arg1, s32 arg2);
void func_81B003EC(u8 arg0, u8 arg1, s32 arg2);
void func_81B004EC(u8 arg0, u8 arg1, s32 arg2);
void func_81B005EC(u8 arg0, u8 arg1, s32 arg2);
s32 func_81B006EC(u8 arg0);
s32 func_81B00728(u8 arg0);
s32 func_81B00764(u8 arg0);
void RoomDecor_RestoreSavedView_fragment87(u8 slot);
void RoomDecor_SetByCategory_fragment87(u8 slot, u8 category, u8 decoration);
void func_81B00F78(u8 arg0);


void RoomDecor_RebuildObjects_fragment87(u8 slot);

#endif // _FRAGMENT87_H_
