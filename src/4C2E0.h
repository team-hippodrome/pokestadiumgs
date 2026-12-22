#ifndef _4C2E0_H_
#define _4C2E0_H_

#include "global.h"

typedef struct unk_D_801270B0 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u32 unk_0C;
} unk_D_801270B0;

typedef struct unk_func_8004BAE8 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 pad_09[3];
} unk_func_8004BAE8;

/* Function prototypes */
s32 SpeciesModel_LoadTable(void);
void * Species_GetName(s32 arg0);
s32 SpeciesModel_GetPosition(s32 arg0, Vec3f *arg1);
f32 SpeciesModel_GetScale(s32 arg0);
s32 func_8004B8E4(s32 arg0);
s16 SpeciesTable_GetNicknameHueLimit(s32 arg0, s32 arg1);
s32 SpeciesTable_GetShinyModelVariant(s32 arg0);
Result_8004B9E0 SpeciesTable_GetShinyColorAdjustment(s32 arg0);
s32 SpeciesModel_GetFrame(s32 arg0);
u8 * PokeIcon_LoadPoseTable(s32 arg0);
f32 IconPose_GetScale(s32 arg0, s32 arg1);
s16 IconPose_GetRotationY(s32 arg0, s32 arg1);
s32 IconPose_GetPosition(s32 arg0, s32 arg1, Vec3f *arg2);
s32 IconPose_GetFrame(s32 arg0, s32 arg1);
void SpeciesModel_SetPosition(s32 arg0, s32 arg1);
void SpeciesModel_SetScale(s32 arg0, f32 arg1);
void SpeciesModel_SetFrame(s32 a, s16 b);
void SpeciesTable_SetNicknameHueLimit(s32 arg0, s32 arg1, s16 arg2);
void SpeciesTable_SetShinyColorAdjustment(s32 a, s32 b);
void SpeciesModel_WriteTableToRom(void);
void IconPose_SetScale(s32 arg0, s32 arg1, f32 arg2);
void IconPose_SetRotationY(s32 arg0, s32 arg1, s16 arg2);
void IconPose_SetPosition(s32 arg0, s32 arg1, s32 arg2);
void IconPose_SetFrame(s32 arg0, s32 arg1, s16 arg2);


s32 SpeciesTable_GetIndex(s32 a);

#endif // _4C2E0_H_
