#ifndef _FRAGMENT7_H_
#define _FRAGMENT7_H_

#include "global.h"

typedef struct { void *record; u8 reason; u8 flags[3]; } Fragment7CheckResult;

typedef struct { u8 header[16]; u8 entries[6][US_JP(88, 84)]; } Fragment7RuleDeck;

typedef struct { u8 bytes[8200]; } Fragment7TeamVisualSlot;

typedef struct {
    u8 unk_00[US_JP(11, 6)];
    u8 resource;
    u8 entry;
    u8 unk_0D[US_JP(476 - 13, 468 - 8)];
} Fragment7TeamRecordPart;

typedef struct {
    Fragment7TeamRecordPart parts[2];
    u8 unk_3B8[US_JP(1168, 1152) - US_JP(952, 936)];
} Fragment7TeamVisualRecord;

typedef struct {
    u8 capacity;
    u8 count;
    u8 unk_02[2];
    Fragment7TeamVisualRecord records[6];
} Fragment7TeamVisualBank;

typedef struct {
    u8 unk_00[96];
    Fragment7TeamVisualSlot visuals[2][6][2];
    u8 unk_30120[US_JP(0x3A290, 0x3A050) - 96 - 2 * 6 * 2 * 8200];
    Fragment7TeamVisualBank teams[2];
} Fragment7TeamVisualState;

typedef struct {
    u8 species;
    u8 unk_01[29];
    u8 flags;
    u8 unk_1F;
    u32 payload[US_JP(14, 13)];
} Fragment7DeckEntry;

typedef struct { u8 bytes[3200]; } Fragment7DeckVisual;

typedef struct {
    u8 unk_00000[60];
    u8 controller;
    u8 unk_0003D[US_JP(0x3FB60, 0x3F6E0) - 61];
    Fragment7DeckEntry entries[6];
    u8 unk_3FD70[US_JP(0x3FF08, 0x3FA70) - US_JP(0x3FD70, 0x3F8D8)];
    u8 identity[16];
    u8 unk_3FF18[US_JP(0x3FF30, 0x3FA98) - US_JP(0x3FF18, 0x3FA80)];
    s32 panel_open;
    u8 unk_3FF34[US_JP(0x49538, 0x490A0) - US_JP(0x3FF34, 0x3FA9C)];
    Fragment7DeckVisual visuals[6];
} Fragment7DeckReadState;

typedef struct {
    s16 archive;
    s16 entry;
    s16 x;
    s16 y;
    u8 text_settings[8];
    s32 blend;
    void *styles[3];
} Fragment7TextRecord;

typedef struct { s16 x, y, width, height; } Fragment7ListRect;

typedef struct {
    u8 unk_00000[22];
    u16 buttons;
    u8 unk_00018[51];
    u8 row;
    u8 unk_0004C[11];
    u8 current;
    u8 target;
    u8 unk_00059[US_JP(0x4E03C, 0x4DBA4) - 89];
    f32 progress;
} Fragment7GridScrollState;

typedef struct Rect02424 { s16 x, y, w, h; } Rect02424;

typedef struct {
    u8 unk_00[31];
    u8 mode;
    u8 unk_20[70 - 32];
    u8 operation;
    u8 unk_47[75 - 71];
    u8 row;
    u8 unk_4C[82 - 76];
    u8 selection;
    u8 unk_53[87 - 83];
    u8 scroll, target_scroll;
    u8 unk_59[US_JP(0x3BDF4, 0x3BB54) - 89];
    Fragment7TeamVisualBank bank;
    u8 unk_3D958[US_JP(0x4E03C, 0x4DBA4) - US_JP(0x3D958, 0x3D658)];
    f32 progress;
} Fragment7SecondTeamPanelState;

typedef struct {
    u8 text[62];
    s16 resource_id;
    u8 unk_40[4];
} Fragment7RuleDrawRecord;

typedef struct {
    u8 unk_00[81];
    u8 selection;
    u8 unk_52[US_JP(0x3A06D, 0x39E2D) - 82];
    u8 saved_count;
    u8 unk_3A06E[2];
    Fragment7RuleDrawRecord saved[8];
    u8 unk_3A290[US_JP(0x3FD74, 0x3F8DC) - US_JP(0x3A290, 0x3A050)];
    Fragment7RuleDrawRecord fixed[4];
    u8 unk_3FE84[US_JP(0x3FED0, 0x3FA38) - US_JP(0x3FE84, 0x3F9EC)];
    s32 fixed_status[4];
    s32 saved_status[8];
} Fragment7RuleDrawState;

typedef struct { u32 w : 16; u32 h : 16; } F7DescA;

typedef struct { u32 pad : 5; u32 flag : 1; u32 rest : 26; } F7TeamFlagsA;

typedef struct { u8 bytes[52]; } Fragment7ProfileRowDefinition;

typedef struct { u8 name[12]; u16 trainer_id; u8 unk_0E[2]; Fragment7DeckEntry entries[6]; } Fragment7ProfileDisplayRecord;

typedef struct { u8 capacity, count; u16 flags; Fragment7ProfileDisplayRecord records[8]; } Fragment7ProfileDisplayBank;

typedef struct { u8 unk_00[31]; u8 mode; u8 unk_20[31]; u8 bank; u8 unk_40[US_JP(0x3D958, 0x3D658)-64]; Fragment7ProfileDisplayBank banks[2]; } Fragment7ProfileDisplayState;

typedef struct { s32 value; s8 unk4[4]; } F7TextSlot;

typedef struct { u8 b[US_JP(0x490, 0x480)]; } T490;

typedef struct { u8 b[US_JP(0x1B64, 0x1B04)]; } T1B64;

typedef struct { u8 b[0x4010]; } T4010;

typedef struct { u8 b[US_JP(0x1DC, 0x1D4)]; } T1DC;

typedef struct { u8 b[0x4B00]; } T4B00;

typedef struct { u8 b[0xC80]; } TC80;

typedef struct { u8 species; u8 item; u8 pad2[0x1B]; u8 level; u8 pad1E[6]; char name[0x18]; } F7Mon;

typedef struct {
    u8 hdr[US_JP(0x24, 0x1E)];
    u16 u24;
#ifndef VERSION_JP
    u8 pad26[2];
#endif
    F7Mon mons[6];
    u8 rest[0x4C];
} F7Slot;

typedef struct {
    u8 capacity, count;
    u16 flags;
    u8 records[6][US_JP(1168, 1152)];
} Fragment7TeamRenderBank;

typedef struct {
    u8 unk_00[28];
    u8 previous_mode, target_mode, mode, mode_selector;
    u8 unk_20[30];
    u8 bank;
    u8 unk_3F[89 - 63];
    u8 scroll, target_scroll;
    u8 unk_5B[96 - 91];
    Fragment7TeamVisualSlot visuals[2][6][2];
    u8 unk_30120[US_JP(0x3A290, 0x3A050) - 0x30120];
    Fragment7TeamRenderBank banks[2];
    u8 unk_3D958[US_JP(0x4E03C, 0x4DBA4) - US_JP(0x3D958, 0x3D658)];
    f32 scroll_progress;
} Fragment7TeamRenderState;

typedef struct {
    u8 unk_00000[31];
    u8 mode;
    u8 unk_00020[31];
    u8 bank;
    u8 unk_00040[3];
    u8 row;
    u8 unk_00044[13];
    u8 selection;
    u8 unk_00052[US_JP(0x3A06D, 0x39E2D) - 82];
    u8 saved_count;
} Fragment7RecordComparisonState;

typedef struct { u8 b[4]; } F7Head4;

typedef struct {
    u8 unk_00[30];
    u8 target_mode;
    u8 unk_1F[69 - 31];
    u8 category, operation;
    u8 unk_47[74 - 71];
    u8 team_source, team_target, rule_source, rule_target;
    u8 unk_4E[80 - 78];
    u8 profile_target;
    u8 unk_51[87 - 81];
    u8 scroll;
    u8 unk_58[US_JP(0x4E040, 0x4DBA8) - 88];
    s32 validation_status;
} Fragment7BankTransferState;

typedef struct { s32 x; s32 y; } Pair;

typedef struct { u8 unk_00[8]; s16 coord_08; } Fragment7PanelNode;

typedef struct {
    u8 unk_00000[28];
    u8 mode;
    u8 unk_0001D[33];
    u8 source_bank;
    u8 other_bank;
    u8 source_row;
    u8 unk_00041[2];
    u8 other_row;
    u8 unk_00044[21];
    u8 record_scroll;
    u8 unk_0005A[US_JP(0x3FF00, 0x3FA68) - 90];
    Fragment7PanelNode *panel;
    u8 unk_3FF04[US_JP(0x3FF30, 0x3FA98) - US_JP(0x3FF04, 0x3FA6C)];
    s32 panel_open;
} Fragment7PanelOpenState;

typedef struct { u32 words[17]; } Fragment7ActionRule;

typedef struct { u32 words[US_JP(119, 117)]; } Fragment7SwapPart;

typedef struct {
    Fragment7SwapPart parts[2];
    u8 unk_3B8[US_JP(0x424, 0x414) - US_JP(952, 936)];
    Fragment7ActionRule rule;
    u8 unk_468[US_JP(1168, 1152) - US_JP(0x468, 0x458)];
} Fragment7ActionTeam;

typedef struct { u8 header[4]; Fragment7ActionTeam teams[6]; } Fragment7ActionBank;

typedef struct {
    Fragment7ActionTeam *team;
    u8 unk_04[12];
    s32 changed;
} Fragment7ActionPanel;

typedef struct {
    u8 unk_00[30];
    u8 mode;
    u8 unk_1F[56 - 31];
    Fragment7ActionPanel *panel;
    u8 unk_3C[2];
    u8 bank;
    u8 unk_3F;
    u8 row;
    u8 unk_41[78 - 65];
    u8 side;
    u8 unk_4F[89 - 79];
    u8 scroll;
    u8 unk_5A[US_JP(0x3A290, 0x3A050) - 90];
    Fragment7ActionBank banks[2];
    u8 unk_3D958[US_JP(0x3FE84, 0x3F9EC) - US_JP(0x3D958, 0x3D658)];
    Fragment7ActionRule edit_rule;
    s32 rule_flags;
    u8 rule_pending;
    u8 team_pending;
} Fragment7TeamActionState;

typedef struct { u8 species; u8 unk_01[59]; } Fragment7ExportEntry;

typedef struct {
    u8 name[US_JP(11, 6)];
    u8 flags;
    u8 active;
    u8 label[US_JP(23, 22)];
    u16 trainer_id;
#ifndef VERSION_JP
    u8 unk_26[2];
#endif
    Fragment7ExportEntry entries[6];
} Fragment7ExportTeam;

typedef Fragment7DeckReadState Fragment7ExportSource;

typedef Fragment7ActionTeam Fragment7SwapTeam;

typedef struct {
    u8 unk_00000[79];
    u8 record_group;
    u8 unk_00050[US_JP(0x3FF00, 0x3FA68) - 80];
    s16 *panel;
    u8 unk_3FF04[US_JP(0x4E038, 0x4DBA0) - US_JP(0x3FF04, 0x3FA6C)];
    u8 current;
    u8 target;
    u8 unk_4E03A[2];
    f32 progress;
} Fragment7PanelPositionState;

typedef struct { u32 words[US_JP(292, 288)]; } Fragment7TeamRecord;

typedef struct {
    u8 unk_00000[22];
    u16 buttons;
    u8 unk_00018[6];
    u8 mode;
    u8 unk_0001F[29];
    u8 controller;
    u8 unk_0003D;
    u8 source_bank;
    u8 other_bank;
    u8 source_row;
    u8 unk_00041[6];
    u8 selection;
    u8 unk_00048[15];
    u8 team_scroll;
    u8 target_team_scroll;
    u8 record_scroll;
    u8 target_record_scroll;
    u8 unk_0005B[US_JP(0x3FF1C, 0x3FA84) - 91];
    u8 message_selector;
    u8 unk_3FF1D[US_JP(0x4E03C, 0x4DBA4) - US_JP(0x3FF1D, 0x3FA85)];
    f32 scroll_progress;
} Fragment7NavigationState;

typedef struct { u32 words[US_JP(22, 21)]; } Fragment7RuleRow;

typedef struct { u8 header[16]; Fragment7RuleRow rows[6]; } Fragment7RuleDeckView;

typedef struct { u8 unk_00000[US_JP(0x3FB60, 0x3F6E0)]; Fragment7RuleRow rows[6]; } Fragment7RuleCheckView;

typedef struct { u8 value; } Fragment7RuleByte;

typedef Fragment7ProfileDisplayRecord Fragment7OtherRecord;

typedef Fragment7OtherRecord Fragment7ActionOtherRecord;

typedef struct { u8 header[4]; Fragment7ActionOtherRecord records[8]; } Fragment7ActionOtherBank;

typedef struct {
    u8 unk_00[4];
    void *profile;
    Fragment7ActionOtherRecord *record;
    Fragment7ActionRule *rule;
    s32 changed;
    u8 unk_14[4];
    s32 side;
} Fragment7OtherActionPanel;

typedef struct {
    u8 unk_00[30];
    u8 mode;
    u8 unk_1F[56 - 31];
    Fragment7OtherActionPanel *panel;
    u8 unk_3C[3];
    u8 bank;
    u8 unk_40[3];
    u8 record;
    u8 unk_44[81 - 68];
    u8 selection;
    u8 unk_52[US_JP(0x3A070, 0x39E30) - 82];
    Fragment7ActionRule saved_rules[8];
    u8 unk_3A290[US_JP(0x3D958, 0x3D658) - US_JP(0x3A290, 0x3A050)];
    Fragment7ActionOtherBank banks[2];
    u8 unk_3FB60[US_JP(0x3FD74, 0x3F8DC) - US_JP(0x3FB60, 0x3F6E0)];
    Fragment7ActionRule fixed_rules[4];
    u8 unk_3FE84[US_JP(0x3FECD, 0x3FA35) - US_JP(0x3FE84, 0x3F9EC)];
    u8 team_pending;
} Fragment7OtherActionState;

typedef struct { u8 data[5][8]; } Table088A0;

typedef struct {
    u8 capacity;
    u8 count;
    u16 flags;
    Fragment7ActionRule records[8];
} Fragment7SavedRecordList;

typedef struct {
    u8 unk_00000[30];
    u8 mode;
    u8 unk_0001F[US_JP(0x39E48, 0x39C08) - 31];
    Fragment7SavedRecordList lists[2];
    u8 unk_3A290[US_JP(0x3FE84, 0x3F9EC) - US_JP(0x3A290, 0x3A050)];
    Fragment7ActionRule selected_record;
    s32 action;
    u8 active;
} Fragment7RecordSelectionState;

typedef struct {
    u8 unk_00000[62];
    u8 source_bank;
    u8 unk_0003F[26];
    u8 scroll;
    u8 unk_0005A[US_JP(0x3BDF4, 0x3BB54) - 90];
    u8 header0;
    u8 count;
} Fragment7ListIndicatorState;

typedef struct {
    u8 unk_00;
    u8 count;
    u8 unk_02[2];
    Fragment7OtherRecord records[8];
} Fragment7OtherRecordList;

typedef struct { u8 header[4]; Fragment7TeamRecord records[6]; } Fragment7TeamRecordList;

typedef struct {
    Fragment7SavedRecordList saved[2];
    Fragment7TeamRecordList teams[2];
    Fragment7OtherRecordList other[2];
} Fragment7RecordCollections;

typedef struct { u8 unk_00[20]; s32 flag; } Fragment7RecordParent;

typedef struct {
    u8 unk_00000[56];
    Fragment7RecordParent *parent;
    u8 controller;
    u8 unk_0003D[0x34130 - 61];
    Fragment7RecordCollections snapshot;
    Fragment7RecordCollections collections;
    u8 unk_3FB60[US_JP(0x3FD70, 0x3F8D8) - US_JP(0x3FB60, 0x3F6E0)];
    u8 *title;
} Fragment7RecordInitializeState;

typedef struct {
    u8 controller;
    u8 unk_01[21];
    u8 unk_16;
    u8 unk_17[3];
    u8 mode;
    u8 unk_1B;
    u8 selection_scroll;
    u8 team_scroll;
    u8 target_team_scroll;
} Fragment7PanelSavedSettings;

typedef struct {
    u8 unk_00[16]; s32 changed; u8 unk_14[8];
    Fragment7PanelSavedSettings settings;
} Fragment7ResumePanel;

typedef struct {
    u8 unk_00[28]; u8 previous_mode, target_mode, mode, mode_selector;
    u8 unk_20[24]; Fragment7ResumePanel *panel;
    Fragment7PanelSavedSettings settings;
    u8 unk_5B[US_JP(0x3FD74, 0x3F8DC)-91]; Fragment7ActionRule fixed_rules[4];
    u8 unk_3FE84[US_JP(0x3FECC, 0x3FA34)-US_JP(0x3FE84, 0x3F9EC)]; u8 rule_pending, team_pending;
    u8 unk_3FECE[US_JP(0x3FF2C, 0x3FA94)-US_JP(0x3FECE, 0x3FA36)]; s32 pending;
    u8 unk_3FF30[US_JP(0x4E03C, 0x4DBA4)-US_JP(0x3FF30, 0x3FA98)]; f32 scroll_progress;
    u8 unk_4E040[US_JP(0x4E060, 0x4DBC8)-US_JP(0x4E040, 0x4DBA8)]; s32 invalid_controller; u32 controller_flags; u32 controller_mask, result_mask;
} Fragment7PanelInitializeState;

typedef struct {
    u8 pad_00[0x1C];
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 pad_1F[0x19];
    u8 *unk_38;
} Fragment7WidgetState;

typedef struct {
    u8 pad_0000[US_JP(0xE040, 0xDBA8)];
    s32 unk_E040;
    u8 pad_E044[8];
    s32 unk_E04C;
} Fragment7StageArena;

typedef struct {
    u32 capacity : 8;
    u32 count : 8;
    u32 expanded : 1;
    u32 source : 2;
    u32 unk_13 : 13;
} Fragment7BankHeader;

typedef struct {
    u8 species;
    u8 unk_01[28];
    u8 level, flags, unk_1F;
    u32 payload[US_JP(14, 13)];
} Fragment7ProfilePokemon;

typedef struct {
    u8 name[12];
    u16 trainer_id;
    u8 unk_0E[2];
    Fragment7ProfilePokemon pokemon[6];
} Fragment7ProfileRecord;

typedef struct { Fragment7BankHeader header; Fragment7TeamRecord records[6]; } Fragment7TeamBank;

typedef struct { Fragment7BankHeader header; Fragment7ProfileRecord records[8]; } Fragment7ProfileBank;

/* Function prototypes */
void func_83000020(s32 arg0);
s32 func_83000058(void *arg0);
s32 func_83000BC0(u8 arg0, u8 arg1);
void func_83000E38(void);
void func_83000F98(s32 arg0, s32 arg1, s32 arg2);
void Fragment7_LoadTeamVisualResources(Fragment7TeamVisualState *state);
void Fragment7_LoadControllerDeck(Fragment7DeckReadState *state);
void func_8300136C(s32 arg0, s32 arg1, s32 arg2);
void Fragment7_DrawModeHeader(s32 definition, u8 *state, Vec2s *origin);
void func_830016BC(void *arg0, s32 arg1);
void func_83001788(void *arg0, s32 arg1);
void Fragment7_DrawSavedRecordList(u8 *records, s32 x, s32 y, f32 weight);
void Fragment7_DrawFirstRecordListPanel(s32 definition, void *memory, Vec2s *origin);
void Fragment7_DrawSecondRecordListPanel(s32 definition, void *memory, Vec2s *origin);
void func_83001DAC(void *arg0, s32 arg1);
void func_83001E78(void *arg0, s32 arg1);
void func_83001FA4(void *arg0, s32 arg1);
s32 Fragment7_HandleTeamGridScroll(void *definition, Fragment7GridScrollState *state);
void func_83002424(s32 arg0, void *arg1, void *arg2);
void Fragment7_DrawSecondTeamListPanel(s32 definition, void *memory, Vec2s *origin);
void Fragment7_DrawRecordSummary(void *definition, u8 *state, Vec2s *origin);
void func_83002ADC(s32 arg0, void *arg1, Vec2s *arg2);
void func_83002F50(void *arg0, s32 arg1);
void Fragment7_DrawRuleSelectionList(s32 definition, void *memory, void *origin_memory);
void func_83003320(void *arg0, void *arg1);
void Fragment7_DrawProfileRecordRow(Fragment7ProfileRowDefinition *definition, void *memory, void *origin_memory);
void func_83004218(s32 a,u8 *b,u8 *c);
void func_830042F0(s32 arg0, void *arg1, u8 *arg2);
void Fragment7_DrawTeamListRows(s32 definition, Fragment7TeamRenderState *state, void *origin_memory);
void func_83004FC0(s32 definition, void *memory, Vec2s *origin);
void func_83005740(s32 definition, void *memory, Vec2s *origin);
void Fragment7_RefreshRecordCompatibility(s32 definition, void *memory);
void func_83006308(s32 arg0, s32 arg1);
void func_83006330(void *arg0, s32 arg1);
void func_83006798(s32 definition, u8 *state, s32 origin);
void func_83006AF0(s32 arg0, s32 arg1, s32 arg2);
void Fragment7_HandleBankTransferActions(void *memory, s32 event);
void func_83006EB0(void *arg0, s32 arg1);
void func_83006F30(s32 arg0, void *arg1, u8 *arg2);
void func_83006FDC(s32 arg0, s32 arg1, s32 arg2);
void func_83007044(void *arg0, s32 arg1);
void func_83007100(s32 arg0, void *arg1, void *arg2);
void func_83007160(void *arg0, s32 arg1);
void func_83007218(void *arg0, s32 arg1);
void func_83007318(void *arg0, s32 arg1);
void func_830073F8(void *arg0, s32 arg1);
void func_830074C8(void *arg0, s32 arg1);
void Fragment7_HandleTeamActions(Fragment7TeamActionState *state, s32 selection);
void Fragment7_BuildControllerTeam(Fragment7ExportTeam *destination, Fragment7ExportSource *source, void *unused_rule);
void Fragment7_HandleTeamPartActions(void *memory, s32 selection);
void func_83007BE4(void *arg0, s32 arg1);
void func_83007C5C(s32 arg0, void *arg1, void *arg2);
void func_83007D10(void *arg0, s32 arg1);
void Fragment7_DrawSlidingRecordPanel(s32 definition, void *memory, void *origin);
s32 func_83007ECC(s32 arg0, void *arg1);
void func_83008070(void *arg0, s32 arg1);
void func_830080AC(s32 arg0, void *arg1, void *arg2);
void func_8300814C(void *arg0, s32 arg1);
void Fragment7_DrawSelectedRecordView(void *definition, u8 *state, void *origin);
void func_83008290(void *arg0v, void *arg1v);
void Fragment7_HandleRecordActions(Fragment7OtherActionState *state, s32 selection);
void func_83008700(void *arg0, s32 arg1);
void Fragment7_DrawRecordStatus(s32 definition, void *memory, void *origin);
s32 func_83008844(s32 arg0, u8 arg1);
void func_830088A0(s32 arg0, void *arg1, u8 *arg2);
void func_83008960(void *arg0, s32 arg1);
void Fragment7_SelectTeamRecord(Fragment7NavigationState *state, s32 selected);
s32 Fragment7_HandleTeamListScroll(void *definition, Fragment7NavigationState *state);
void func_83008D18(s32 arg0, void *arg1, void *arg2);
void Fragment7_SelectSavedRecord(Fragment7RecordSelectionState *state, s32 selected);
s32 Fragment7_HandleRecordListScroll(void *definition, void *memory);
void Fragment7_DrawRecordListIndicators(s32 definition, void *memory, void *origin);
void func_830094C8(void *arg0, s32 arg1);
void Fragment7_SelectOtherRecord(void *memory, s32 selected);
void Fragment7_InitializeRecordCollections(Fragment7RecordInitializeState *state);
void func_83009EC4(void *arg0);
void func_8300A6B0(s32 arg0, s32 arg1);
void func_8300A71C(s32 arg0, s32 arg1);
s32 func_8300A754(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8300A858(void);
s32 Fragment7_RunSelectionMenu(s32 definition, void *memory);
void func_8300A9E0(void *arg0);
void Fragment7_InitializeRuleBank(void *bank, s32 expanded, s32 source);
void func_8300AAD4(void *arg0, void *arg1);
void Fragment7_RemoveRuleRecord(void *bank, s32 selected);
void Fragment7_SwapRuleRecords(void *bank, s32 first, s32 second);
void Fragment7_SaveRuleBank(void *bank);
void Fragment7_LoadRuleBank(void *bank);
s32 func_8300AED8(void *arg0);
void Fragment7_InitializeTeamBank(void *bank, s32 expanded, s32 source);
void func_8300AF68(void *arg0, void *arg1);
void Fragment7_RemoveTeamRecord(void *bank, s32 selected);
void Fragment7_SwapTeamRecords(void *bank, s32 first, s32 second);
void Fragment7_SaveTeamBank(void *bank);
void Fragment7_TeamBankNoOp(void *bank);
void Fragment7_LoadTeamBank(void *bank);
s32 func_8300B31C(void *arg0);
void Fragment7_InitializeProfileBank(void *bank, s32 expanded, s32 source);
void func_8300B3A8(void *arg0, void *arg1);
void Fragment7_RemoveProfileRecord(void *bank, s32 selected);
s32 Fragment7_IsValidProfilePokemon(Fragment7ProfilePokemon *pokemon);
void Fragment7_ValidateProfileEntries(void *profile);
void Fragment7_SwapProfileRecords(void *bank, s32 first, s32 second);
void Fragment7_SaveProfileBank(void *bank);
void Fragment7_LoadProfileBank(void *bank);
s32 func_8300B988(void *arg0);


void func_8300021C(s32 arg0);
s32 func_83000274(void *arg0, void *arg1, void *arg2);
void func_830009D8(s32 arg0, void *arg1, void *arg2);
s32 Fragment7_ClassifyHeldItem(u8 item);
void func_83000E40(s32 arg0, s32 arg1);
void func_83000F04(s32 arg0, s32 arg1, s32 arg2);
void func_830020CC(void *arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4);
void func_830034C8(u8 *state, u8 *record, Vec2s *origin, f32 weight);
void func_830043F0(void *state, void *team, void *visual, Vec2s *origin, f32 weight, s32 compact);
void Fragment7_InitializeRecordPanel(void *memory, s32 parent, void *panel_memory, s32 controller);
void Fragment7_OpenRecordPanel(Fragment7PanelOpenState *state, s32 resource_id);
void func_8300A208(void);
void func_8300A45C(s32 arg0);
void func_8300A4BC(s32 arg0, s32 arg1);
void func_8300A5B4(s32 arg0, s32 arg1);
void func_8300A81C(s32 arg0, s32 arg1, s32 arg2);
void func_8300AB58(void *arg0, void *arg1, s32 arg2);
void func_8300AFD8(void *arg0, void *arg1, s32 arg2);
void func_8300B410(void *arg0, void *arg1, s32 arg2);


extern u8 D_8300F82C[];
extern u8 D_8300FD00;
extern u8 D_8304FBCC;

#endif // _FRAGMENT7_H_
