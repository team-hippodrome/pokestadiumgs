#include "global.h"
#include "fragment20.h"


extern u32 Math_NextLcg(void);

extern void func_82600A40(s32 *, s32, s32);



void func_82600A40(s32 *output, s32 draw_count, s32 pool_count) {
 s32 i; s32 j; s32 permutation[32]; s32 index; s32 count;
 count = pool_count; pool_count = 0; i = 0;
 if (count > 0) { do { permutation[i] = i; i++; if (i < count) { continue; } break; } while (1); }
 for (i = 0; i < draw_count; i++) {
 if (*(s32 *)((u8 *)D_82615340 + 0x98) == 0) {
 index = guRandom() % (u32)count;
 } else {
 index = Math_NextLcg() % (u32)count;
 }
 output[i] = permutation[index];
 for (j = index; j < count - 1; j++) {
 permutation[j] = permutation[j + 1];
 }
 count--;
 }
}
extern void func_82600A40(s32 *, s32, s32);
void RecordSelection_ChooseSortedIndices(s32 *output, s32 draw_count, s32 pool_count) {
    s32 index;
    s32 minimum;
    s32 scan;
    s32 value;
    s32 last;
    func_82600A40(output, draw_count, pool_count);
    last = draw_count - 1;
    index = 0;
    if (last > 0) {
        do {
            minimum = index;
            for (scan = index + 1; scan < draw_count; scan++) {
                if (output[scan] < output[minimum]) minimum = scan;
            }
            value = output[minimum];
            output[minimum] = output[index];
            output[index] = value;
            index++;
        } while (index != last);
    }
}

extern void Pokemon_RecalcStats(void *);
s32 Pokemon_ExpForLevel(u8, u8, void *);

void func_82600CF4(void *arg0) {
    (*(s32 *)((u8 *)(arg0) + (8))) = Pokemon_ExpForLevel((*(u8 *)((u8 *)(arg0) + (0))), (*(u8 *)((u8 *)(arg0) + (0x1D))), arg0);
    Pokemon_RecalcStats(arg0);
    (*(u16 *)((u8 *)(arg0) + (0x26))) = (u16) (*(u16 *)((u8 *)(arg0) + (0x28)));
}

// Working Pokemon fields unpacked by Pokemon_FromPresetRecord and recalculated by Pokemon_RecalcStats.
//@src/615D0.c
//@src/728D0.c
extern void Math_SeedLcg(u32);
extern s32 BattleSetup_SetSideComHeader(s32, void *);
extern void Pokemon_FromPresetRecord(void *, void *);
// func_80071B58 indexes 152-byte rows; Party_FromPresetRoster reads count and Pokemon.
//@src/72720.c
void RecordSelection_PrepareTwoParties(u8 *context, s32 randomize) {
    u8 row_count;
    u8 *direct_first;
    u8 *direct_second;
    u8 *profiles[3];
    s32 side;
    s32 record;
    s32 selected[6];
    s32 pair_choices[6][2];
    s32 permutation[3];
    u8 divisor;
    RecordPartyPackedRow *row;
    RecordSelectionWorkingEntry *entry;
    row_count = (*(u8 **)(context + 12))[0];
    direct_first = *(u8 **)(context + 12) + 4;
    direct_second = *(u8 **)(context + 12) + 156;
    profiles[0] = *(u8 **)(context + 12) + 308;
    profiles[1] = *(u8 **)(context + 12) + 460;
    profiles[2] = *(u8 **)(context + 12) + 612;
    if (randomize != 0) {
        if (*(u32 *)(context + 152) != 0) Math_SeedLcg(*(u32 *)(context + 152));
        RecordSelection_ChooseSortedIndices(selected, 6, row_count);
        for (record = 0; record < 6; record++) {
            func_82600A40(permutation, 3, 3);
            pair_choices[record][0] = permutation[0];
            pair_choices[record][1] = permutation[1];
        }
    }
    side = 0;
    do {
        if (randomize != 0) {
            record = 0;
            do {
                row = (RecordPartyPackedRow *)(selected[record] * 152 + *(u8 **)(context + 12) + 4);
                entry = &((RecordSelectionWorkingGrid *)*(u8 **)context)->groups[side][record];
                Pokemon_FromPresetRecord(entry, &row->pokemon[pair_choices[record][side]]);
                if ((*(s8 **)context)[side] == -1) {
                    switch ((*(s16 *)(*(u8 **)context + 12))) {
                    case 0: divisor = 4; break;
                    case 1: divisor = 2; break;
                    default: divisor = 1; break;
                    }
                    entry->hp_stat_exp /= divisor;
                    entry->attack_stat_exp /= divisor;
                    entry->defense_stat_exp /= divisor;
                    entry->speed_stat_exp /= divisor;
                    entry->special_stat_exp /= divisor;
                    func_82600CF4(entry);
                }
                record++;
            } while (record != 6);
        }
        if (side == 0) {
            BattleSetup_SetSideComHeader(side, direct_first);
        } else {
            if ((*(s16 *)(*(u8 **)context + 12)) == -1) BattleSetup_SetSideComHeader(side, direct_second);
            else BattleSetup_SetSideComHeader(side, profiles[(*(s16 *)(*(u8 **)context + 12))]);
        }
        side++;
    } while (side != 2);
}

extern void Party_FromPresetRoster(void *, void *);
void RecordSelection_LoadLevelMatchedParties(u8 *context) {
    s32 highest_level;
    s32 side;
    s32 member;
    s32 index;
    s32 level;
    RecordPartyPackedRow *row;
    RecordSelectionWorkingEntry *scan_entry;
    RecordSelectionWorkingEntry *update_entry;
    highest_level = 0;
    side = 0;
    do {
        if ((*(RecordSelectionWorkingGrid **)context)->owners[side] >= 0) {
            for (member = 0; member < 6; member++) {
                scan_entry = &(*(RecordSelectionWorkingGrid **)context)->groups[side][member];
                if (highest_level < scan_entry->level) {
                    highest_level = scan_entry->level;
                }
            }
        }
        side++;
    } while (side < 4);
    side = 0;
    do {
        switch ((*(RecordSelectionWorkingGrid **)context)->owners[side]) {
        case -1:
            index = ((s16 *)(context + 24))[(*(RecordSelectionWorkingGrid **)context)->selection];
            break;
        case -2:
            index = -1;
            break;
        default:
            index = -1;
            break;
        }
        if (index >= 0 && index < (*(u8 **)(context + 12))[0]) {
            row = &((RecordPartyPackedRow *)(*(u8 **)(context + 12) + 4))[index];
            Party_FromPresetRoster(&(*(RecordSelectionWorkingGrid **)context)->groups[side][0], row);
            level = highest_level > 50 ? highest_level : 50;
            for (member = 0; member < 6; member++) {
                update_entry = &(*(RecordSelectionWorkingGrid **)context)->groups[side][member];
                update_entry->level = level;
                func_82600CF4(update_entry);
            }
            BattleSetup_SetSideComHeader(side, row);
        }
        side++;
    } while (side != 2);
}

// Each side's 1,064-byte descriptor starts with its member count and owner bytes.
extern void Save_SetRoundProgress(void *, s32);
extern void Save_CommitTypedRecord(s32, s32);
extern s32 Save_FlushBank(s32);
extern void func_84302148(void *, u8, s32);
extern void _bzero(void *, s32);
extern s8 *HAL_Strcpy(s8 *, s8 *);
extern void *Text_GetString(s32, s32);
// Refresh names and metadata; unassigned parties also receive scaled stat experience.
void RecordSelection_InitializePartyRecords(u8 *context, s32 enabled, s32 suppress_unassigned_flag, s32 profile, s32 update_history) {
    s32 side;
    s32 record;
    s32 member;
    s32 text_table;
    s16 *count;
    u8 *state;
    s32 group;
    s32 unassigned;
    s32 initialize_flag;
    s32 history_index;
    u8 divisor;
    RecordSelectionWorkingEntry *entry;
    s8 *name;
    u8 *descriptor;
    if (enabled != 0) {
        descriptor = context + 176;
        side = 0;
        do {
            count = (s16 *)descriptor;
            if (side == 0) text_table = 70;
            else text_table = 71;
            for (member = 0; member < *count; member++) {
                state = *(u8 **)context;
                if (((s8 *)state)[6] != 0) group = side * 2 + member;
                else group = side;
                unassigned = ((RecordSelectionPartyDescriptor *)count)->owners[member] == -1 ? 1 : 0;
                initialize_flag = suppress_unassigned_flag != 0 ? 0 : unassigned;
                if (unassigned == 0 && *(s16 *)(state + 136) != 0) continue;
                if (unassigned == 0 && state[125] != 0) continue;
                if (update_history != 0 && unassigned == 0 && member == 0) {
                    history_index = *(s16 *)(state + 10) - 1;
                    if (history_index >= 0 && history_index < 4) {
                        if (D_826163A0[history_index + 16] < 250) {
                            D_826163A0[history_index + 16]++;
                            Save_SetRoundProgress(D_826163A0, D_82615344);
                            Save_CommitTypedRecord(20, 0);
                            Save_FlushBank(3);
                            state = *(u8 **)context;
                        }
                    }
                }
                func_84302148(&((RecordSelectionWorkingGrid *)state)->groups[group][0], state[137], initialize_flag);
                for (record = 0; record != 6; record++) {
                    entry = &((RecordSelectionWorkingGrid *)*(u8 **)context)->groups[group][record];
                    if (entry->species > 0 && entry->species < 254) {
                        name = (s8 *)entry + 52;
                        _bzero(name, 12);
                        HAL_Strcpy(name, Text_GetString(text_table, entry->species - 1));
                    }
                    if (unassigned != 0) {
                        switch (profile) {
                        case 0: divisor = 4; break;
                        case 1: divisor = 2; break;
                        default: divisor = 1; break;
                        }
                        entry->hp_stat_exp /= divisor;
                        entry->attack_stat_exp /= divisor;
                        entry->defense_stat_exp /= divisor;
                        entry->speed_stat_exp /= divisor;
                        entry->special_stat_exp /= divisor;
                        func_82600CF4(entry);
                    }
                }
            }
            side++, descriptor += US_JP(1064, 1016);
        } while (side != 2);
    }
}

// Owners -1/-2 select the indexed row or skip it; mode 0x400 selects paired rows.
void RecordSelection_LoadSelectedParties(u8 *context, s32 load_records) {
    s32 side;
    s32 index;
    s32 adjustment;
    int paired_mode;
    RecordSelectedPartyHeader *state;
    RecordPartyPackedRow *row;

    if (*(u8 **)(context + 12) != NULL) {
        side = 0;
        do {
            state = *(RecordSelectedPartyHeader **)context;
            paired_mode = 0x400;
            index = state->owners[side];
            switch (index) {
            case -1:
                index = ((s16 *)(context + 24))[state->selection];
                goto load_selected;
            case -2:
                index = -1;
                goto load_selected;
            default:
                index = state->mode_flags & 0xFF00;
                break;
            }
            if (index == paired_mode) {
                if (side < 2) {
                    adjustment = 1 - (side & 1);
                    index = ((s16 *)(context + 24))[state->selection] - adjustment;
                } else {
                    index = -1;
                }
            } else {
                index = -1;
            }
        load_selected:
            if (index >= 0 && index < (*(u8 **)(context + 12))[0]) {
                row = &((RecordPartyPackedRow *)(*(u8 **)(context + 12) + 4))[index];
                if (load_records != 0) {
                    Party_FromPresetRoster(&((RecordSelectionWorkingGrid *)state)->groups[side][0], row);
                    state = *(RecordSelectedPartyHeader **)context;
                }
                if (state->metadata_layout == 0) {
                    if (side < 2) {
                        BattleSetup_SetSideComHeader(side, row);
                    }
                } else {
                    if (side / 2 < 2) {
                        BattleSetup_SetSideComHeader(side / 2, row);
                    }
                }
            }
            side++;
        } while (side != 4);
    }
}

void func_82601824(void *arg0) {
    u8 *values[4];
    s32 i;

    values[0] = *(u8 **)((u8 *)arg0 + 0xAC) + 0x134;
    values[1] = *(u8 **)((u8 *)arg0 + 0xAC) + 0x1CC;
    values[2] = *(u8 **)((u8 *)arg0 + 0xAC) + 0x264;
    i = 0;
    do {
        if (i != 0) {
            func_8006AF28(i, values[(*(s16 *)(*(u8 **)arg0 + 0xC))]);
        }
        i += 1;
    } while (i != 2);
}

void func_826018BC(void *arg0) {
    u8 *values[4];
    s32 i;
    u8 *temp_v0;

    values[0] = *(u8 **)((u8 *)arg0 + 0xC) + 0x134;
    values[1] = *(u8 **)((u8 *)arg0 + 0xC) + 0x1CC;
    values[2] = *(u8 **)((u8 *)arg0 + 0xC) + 0x264;
    i = 0;
    do {
        temp_v0 = *(u8 **)arg0;
        if (*(s8 *)(temp_v0 + i) == -1) {
            BattleSetup_SetSideComHeader(i, values[(*(s16 *)(temp_v0 + 0xC))]);
        }
        i += 1;
    } while (i != 2);
}

extern void _bcopy(void *, void *, s32);

void RecordText_CopyUnassignedEntries(void *arg0) {
    RecordTextCopyContext *context = (RecordTextCopyContext *)arg0;
    RecordTextSelectionView *selection;
    s8 *records;
    s8 *record;
    u8 *base;
    u8 *table;
    s8 *result;
    s32 inner;
    s32 outer;
    records = context->owners;
    base = context->table;
    selection = (RecordTextSelectionView *)records;
    outer = 0;
    table = base;
    table += *(s16 *)((u8 *)context + selection->selection * 2 + 24) * 152;
    table += 4;
    record = records;
    do {
        inner = 0;
        if (*record == -1) {
            do {
                result = (s8 *)Text_GetString(table[3] + 76, inner + 33);
                if (result != 0 && *result != 0) {
                    _bcopy(result, ((RecordTextGridState *)records)->groups[outer][inner].text, 12);
                }
                inner++;
            } while (inner != 6);
        }
        outer++;
        record++;
    } while (outer != 4);
}

void RecordNames_LoadFourSlots(u8 *context, s32 override_names) {
    s32 index;
    s32 selection;
    u8 *table;
    s8 *state;
    s8 *owner;
    u8 *entry;
    void *name;
    table = *(u8 **)(context + 12);
    state = *(s8 **)context;
    selection = *(s16 *)((u8 *)state + 136);
    if (table != 0) {
        entry = ((u8 (*)[152])table)[((s16 *)context)[selection + 12]] + 4;
        index = 0;
        owner = state;
        do {
            if (*owner >= 0 && override_names) {
                name = Text_GetString(42, 87);
                if (name != 0) {
                    _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
                }
            } else if (*owner == -1) {
                name = Text_GetString(42, entry[1] - 1);
                if (name != 0) {
                    _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
                }
            }
            index++;
            owner++;
        } while (index != 4);
    }
}

extern s32 func_8004C594(s32, s32);
extern void *Text_FormatString(void *, s32, s32, s32);
void RecordNames_FormatTwoSlots(u8 *context) {
    s32 index;
    s32 selection;
    s8 *state;
    u8 *table;
    u8 *record;
    s8 *descriptor;
    u8 *slot_context;
    void *name;
    state = *(s8 **)context;
    selection = *(s16 *)((u8 *)state + 136);
    table = *(u8 **)(context + 12);
    index = 0;
    descriptor = (s8 *)(context + 176);
    slot_context = context;
    record = ((u8 (*)[152])table)[((s16 *)context)[selection + 12]] + 4;
    do {
        if (*(s16 *)(slot_context + 176) < 2) {
            if (descriptor[2] >= 0) {
                func_8004C594(1, descriptor[2] + 1);
                Text_FormatString((u8 *)state + index * 12 + US_JP(2256, 2160), 12, 18, 29);
            } else {
                name = Text_GetString(42, record[1] - 1);
                if (name != 0) {
                    _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
                }
            }
        } else {
            func_8004C594(1, descriptor[2] + 1);
            func_8004C594(2, descriptor[3] + 1);
            Text_FormatString((u8 *)state + index * 12 + US_JP(2256, 2160), 12, 18, 28);
        }
        index++;
        slot_context += US_JP(1064, 1016);
        descriptor += US_JP(1064, 1016);
    } while (index != 2);
}

void RecordNames_LoadTwoSlots(u8 *context) {
    s8 slot;
    u8 *row;
    void *name;
    u8 *teams[2];
    u8 *profiles[3];
    s32 index;
    s8 *state;
    s8 *cursor;
    state = *(s8 **)context;
    teams[0] = *(u8 **)(context + 12) + 4;
    index = 0;
    teams[1] = *(u8 **)(context + 12) + 156;
    profiles[0] = *(u8 **)(context + 12) + 308;
    profiles[1] = *(u8 **)(context + 12) + 460;
    cursor = state;
    profiles[2] = *(u8 **)(context + 12) + 612;
    do {
        slot = *cursor;
        name = 0;
        switch (slot) {
        case -1:
            row = profiles[*(s16 *)(*(u8 **)context + 12)];
            break;
        case -2:
            row = 0;
            break;
        default:
            row = teams[index];
            break;
        }
        if (row != 0) {
            name = Text_GetString(42, row[1] - 1);
        }
        if (name != 0) {
            _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
        }
        index++;
        cursor++;
    } while (index != 2);
}

void RecordNames_LoadSelectedOrDefaultSlots(u8 *context) {
    s32 index;
    s32 selection;
    s8 *state;
    u8 *selected_row;
    u8 *default_row;
    s8 *cursor;
    s8 slot;
    u8 *row;
    void *name;
    default_row = *(u8 **)(context + 12) + 4;
    state = *(s8 **)context;
    index = 0;
    selection = *(s16 *)((u8 *)state + 136);
    selected_row = ((u8 (*)[152])(*(u8 **)(context + 12)))[((s16 *)context)[selection + 12]] + 4;
    cursor = state;
    do {
        slot = *cursor;
        name = 0;
        switch (slot) {
        case -1:
            row = selected_row;
            break;
        case -2:
            row = 0;
            break;
        default:
            row = default_row;
            break;
        }
        if (row != 0) {
            name = Text_GetString(42, row[1] - 1);
        }
        if (name != 0) {
            _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
        }
        index++;
        cursor++;
    } while (index != 2);
}

extern void Text_GetFaceTagArgs(s32 *, s32 *, void *);
void RecordText_SelectAndMeasure(void *context, u8 records[][152]) {
    s32 index;
    s32 width;
    s32 height;
    s32 text_id;
    u8 *cursor;
    u8 *record;
    u8 *dimensions;
    void *resource;
    index = 0;
    cursor = (u8 *)context;
    while (index < *(s16 *)((u8 *)context + 20)) {
        record = records[*(s16 *)(cursor + 24)] + 4;
        if (index < *(s16 *)(*(u8 **)context + 136)) {
            text_id = 39;
        } else {
            text_id = D_82615348[(u32)guRandom() % 3];
        }
        resource = Text_GetString(record[3] + 76, text_id);
        if (resource != 0) {
            *(s16 *)(cursor + 56) = text_id;
            dimensions = (u8 *)context + index * 4;
            Text_GetFaceTagArgs(&width, &height, resource);
            *(s16 *)(dimensions + 88) = width;
            *(s16 *)(dimensions + 90) = height;
        }
        index++;
        cursor += 2;
    }
}

extern void *func_80041C98(u32);
extern void func_80041E2C(void);

extern PokeIconList44300Extern *PokeIcon_CreateRenderList(void *, s32, s32, s32);
extern u8 *PokeIcon_LoadPoseTable(s32);
extern s32 func_8004C4B0(s32);
extern void Save_GetRoundProgress(void *, s32);
extern s32 func_82610C84(s32, s32);


void func_826020C0(u8 *context)
{
  void *load_context;
  u8 *pad1;
  u8 *pad2;
  u8 *pad3;
  u8 *state;
  RecordSelectionWorkingGrid *grid;
  u8 *table;
  u16 mode;
  u16 sub;
  PokeIconList44300Extern *list;
  s16 selection;
  s32 side;
  s32 member;
  s32 scan_record;
  s32 clear_record;
  s32 used;
  s32 icon_count;
  s32 icon_x;
  s32 icon_height;
  s32 update_history;
  RecordSelectionPartyDescriptor *descriptor;
  s8 *member_cursor;
  u8 *row;
  load_context = func_80041C98(1);
  grid = (RecordSelectionWorkingGrid *) (*((u8 **) context));
  state = *((u8 **) context);
  table = *((u8 **) (context + 12));
  mode = (*((u16 *) (state + 8))) & 0xFF00;
  sub = (*((u16 *) (state + 8))) & 0xFF;
  D_82615340 = (Func82615340StateX *) context;
  if (((s8 *) state)[15])
  {
    D_82615344 = 1;
  }
  else
  {
    D_82615344 = 0;
  }
  Save_GetRoundProgress(D_826163A0, D_82615344);
  switch ((*((u16 *) (state + 8))) & 0xFF00)
  {
    case 0x400:

    case 0x600:
      *((s16 *) (context + 20)) = 1;
      selection = *((s16 *) (state + 136));
      if (selection != 0)
    {
      *((s16 *) (context + 24)) = ((s16 *) (context + 24))[selection];
      *((s16 *) (context + 56)) = ((s16 *) (context + 56))[*((s16 *) (state + 136))];
      *((RecordSelectionTextSize *) (context + 88)) = ((RecordSelectionTextSize *) (context + 88))[*((s16 *) (state + 136))];
      *((s16 *) (state + 136)) = 0;
    }
      break;

    case 0x500:
      *((s16 *) (context + 20)) = 1;
      if ((*((s16 *) (state + 136))) != 0)
    {
      *((s16 *) (context + 24)) = ((s16 *) (context + 28))[*((s16 *) ((*((u8 **) context)) + 12))];
      *((s16 *) (context + 56)) = ((s16 *) (context + 60))[*((s16 *) ((*((u8 **) context)) + 12))];
      *((RecordSelectionTextSize *) (context + 88)) = ((RecordSelectionTextSize *) (context + 96))[*((s16 *) ((*((u8 **) context)) + 12))];
      *((s16 *) (state + 136)) = 0;
    }
      break;

    case 0x200:
      *((s16 *) (context + 20)) = 1;
      *((s16 *) (context + 24)) = ((s16 *) (context + 28))[*((s16 *) ((*((u8 **) context)) + 12))];
      *((s16 *) (context + 56)) = ((s16 *) (context + 60))[*((s16 *) ((*((u8 **) context)) + 12))];
      *((RecordSelectionTextSize *) (context + 88)) = ((RecordSelectionTextSize *) (context + 96))[*((s16 *) ((*((u8 **) context)) + 12))];
      *((s16 *) (state + 136)) = 0;
      break;

  }

  *((s16 *) (state + 138)) = *((s16 *) (context + 20));
  side = 0;
  for (; side < (*((s16 *) (context + 20))); side++)
  {
    row = table;
    row += ((s16 *) (context + 24))[side] * 152;
    row += 4;
    func_8004C4B0(row[3] + 76);
  }

  switch (mode)
  {
    case 0x500:
      RecordSelection_PrepareTwoParties(context, (*((s8 *) (state + 14))) == 0);
      RecordNames_LoadTwoSlots(context);
      break;

    case 0x700:
      if ((*((u8 *) (state + 0x7C))) == 3)
    {
      func_82601824(context);
    }
      RecordSelection_LoadSelectedParties(context, 1);
      RecordNames_LoadFourSlots(context, 0);
      break;

    case 0x400:
      RecordSelection_LoadSelectedParties(context, 1);
      RecordNames_LoadSelectedOrDefaultSlots(context);
      break;

    case 0x300:
      RecordSelection_LoadLevelMatchedParties(context);
      RecordNames_LoadFourSlots(context, 0);
      break;

    case 0x200:
      func_826018BC(context);
      RecordSelection_LoadSelectedParties(context, 0);
      RecordNames_FormatTwoSlots(context);
      if (sub == 2)
    {
      RecordSelection_InitializePartyRecords(context, !(*((s8 *) (state + 14))), 1, *((s16 *) ((*((u8 **) context)) + 12)), 0);
    }
      break;

    default:
      if (sub == 2)
    {
      switch (mode)
      {
        case 0:
          RecordNames_LoadFourSlots(context, 1);

        case 0x100:
          if (mode == 0)
        {
          update_history = 1;
        }
        else
        {
          update_history = 0;
        }
          RecordSelection_LoadSelectedParties(context, !(*((s8 *) (state + 14))));
          RecordSelection_InitializePartyRecords(context, !(*((s8 *) (state + 14))), 0, -1, update_history);
          break;

      }

    }
    else
    {
      RecordSelection_LoadSelectedParties(context, 1);
      RecordNames_LoadFourSlots(context, 0);
    }
      break;

  }

  if ((*((u8 **) (context + 12))) != 0)
  {
    RecordText_CopyUnassignedEntries(context);
    RecordText_SelectAndMeasure(context, *((u8 **) (context + 12)));
  }
  func_80041E2C();
  side = 0;
  do
  {
    used = 0;
    member = 0;
    descriptor = &((RecordSelectionPartyDescriptor *) (context + 176))[side];
    member_cursor = (s8 *) descriptor;
    do
    {
      member_cursor[4] = 0;
      for (scan_record = 0; scan_record < 6; scan_record++)
      {
        if (((RecordSelectionWorkingEntry *) ((u8 *) state + 144 + (((side * 2) + member) * US_JP(528, 504))))[scan_record].species != 0)
        {
          member_cursor[4]++;
#ifdef VERSION_JP
          descriptor->entries[used++] = ((RecordSelectionWorkingEntry *) ((u8 *) state + 144 + (((side * 2) + member) * US_JP(528, 504))))[scan_record];
#else
          descriptor->entries[used] = ((RecordSelectionWorkingEntry *) ((u8 *) state + 144 + (((side * 2) + member) * US_JP(528, 504))))[scan_record];
          used++;
#endif
        }
      }

    }
    while (((member_cursor++, ++member)) < 2);
    for (clear_record = used; clear_record < 12; clear_record++)
    {
      _bzero(&descriptor->entries[clear_record], sizeof(RecordSelectionWorkingEntry));
    }

    side++;
  }
  while (side < 2);
  *((s16 *) (context + 18)) = 0;
  side = 0;
  do
  {
    if ((*((s16 *) ((context + (side * US_JP(1064, 1016))) + 176))) >= 2)
    {
      *((s16 *) (context + 18)) = 1;
    }
    side++;
  }
  while (side != 2);
  if ((*((s16 *) (context + 18))) != 0)
  {
    icon_count = 24;
    icon_x = 89;
    icon_height = 49;
  }
  else
  {
    icon_count = 12;
    icon_x = 118;
    icon_height = 78;
  }
  list = PokeIcon_CreateRenderList(load_context, icon_count, icon_x, icon_height);
  *((PokeIconList44300Extern **) (context + 4)) = list;
  *((u16 *) list) |= 0x4;
  *((u8 **) (context + 8)) = PokeIcon_LoadPoseTable(0);
  func_82610C84((s32) context, 0);
}


void func_826026E8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    *(u16 *)(arg0 + 0xA0) = (u16)1;
    *(u16 *)(arg0 + 0xA4) = (u16)arg1;
    *(u16 *)(arg0 + 0xA6) = (u16)arg2;
    *(u16 *)(arg0 + 0xA8) = (u16)arg3;
    *(u16 *)(arg0 + 0xAA) = (u16)arg4;
}

void func_82602708(u8 *arg0) {
    *(u16 *)(arg0 + 0xA0) = 0;
}

extern void GfxImage_FillCurrent(Gfx **, u16);
extern void func_80007444(Gfx **, s32, s32, s32, s32, s32);
void func_82602710(u8 *arg0) {
    struct CutoutRect {
        s16 enabled;
        s16 pad;
        s16 x;
        s16 y;
        s16 w;
        s16 h;
    } *rect;
    s32 pad[1];
    s32 w1;
    s32 h1;
    s32 w2;
    s32 h2;
    s32 w3;
    s32 h3;
    s32 w4;
    s32 h4;

    rect = (struct CutoutRect *)(arg0 + 0xA0);
    if (rect->enabled == 0) {
        GfxImage_FillCurrent(&D_800D0510, 1);
        return;
    }
    w1 = 640;
    h1 = rect->y;
    w2 = rect->x;
    h2 = rect->h;
    w3 = 640 - rect->x - rect->w;
    h3 = rect->h;
    w4 = 640;
    h4 = 480 - rect->y - rect->h;
    if (w1 >= 0 && h1 >= 0) {
        func_80007444(&D_800D0510, 0, 0, w1, h1, 1);
    }
    if (w2 >= 0 && h2 >= 0) {
        func_80007444(&D_800D0510, 0, rect->y, w2, h2, 1);
    }
    if (w3 >= 0 && h3 >= 0) {
        func_80007444(&D_800D0510, rect->x + rect->w, rect->y, w3, h3, 1);
    }
    if (w4 >= 0 && h4 >= 0) {
        func_80007444(&D_800D0510, 0, rect->y + rect->h, w4, h4, 1);
    }
}
extern void func_82602710(u8 *);
extern void BgStage_DrawFrame(void);
extern void func_826042A0(void);
extern void func_82614BD0(void);
extern void BgStage_AdvanceFrame(void);

void func_82602888(void) {
    PokeIcon_UpdateListLoads(D_82615340->unk_04, 0);
    BgStage_DrawFrame();
    func_82602710(D_82615340);
    func_826042A0();
    func_82614BD0();
    BgStage_AdvanceFrame();
}


extern s32 BattleSetup_GetStageForRoom(u16, s16, s16);
extern s32 Save_IsStageUnlocked(s32);
extern void Save_UnlockStage(s32);

void func_826028E0(Func826028E0StateX *arg0) {
    s32 value;
    value = BattleSetup_GetStageForRoom(arg0->unk_08, arg0->unk_0A, arg0->unk_88);
    if (value != -1) {
        if (Save_IsStageUnlocked(value) == 0) {
            Save_UnlockStage(value);
        }
    }
}


extern u8 StageContext_GetFadeMode(void);
extern s32 func_800355E4(s32);
extern s32 PokeIcon_IsListIdle(void *);
extern s32 func_82614F0C(void);

s32 func_82602930(s32 arg0) {
    s32 result = arg0;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) result = 1;
        break;
    case 1:
        if (PokeIcon_IsListIdle(D_82615340->unk_04) != 0) {
            result = 2;
            func_82614CE0();
            func_800355E4(0x28);
        }
        break;
    case 2:
        if (func_82614F0C() != 0) {
            result = 3;
            StageContext_SetClearColor(1);
            StageFade_StartFromTransparent(5);
            Audio_PlayCue(0x65);
        }
        break;
    case 3:
        if (StageContext_GetFadeMode() == 1) result = 4;
        break;
    }
    return result;
}

extern void StageLoader_RunFrames(s32);
extern void StageFade_StartFromOpaque(s32);
extern void Game_ReadInputs(void);
extern void func_82604170(void);
extern void func_82613814(void);
void func_82602A0C(void) {
    Func826028E0StateX *sp24;
    u16 sp22;
    s32 temp_v0_2;
    s32 var_s0;

    sp24 = (Func826028E0StateX *)*(void **)D_82615340;
    var_s0 = 0;
    sp22 = sp24->unk_08 & 0xFF00;
    if (StageContext_GetFadeMode() != 0) {
        StageLoader_RunFrames(2);
        StageFade_StartFromOpaque(5);
    }
    do {
        Game_ReadInputs();
        func_82604170();
        func_82613814();
        func_82602888();
        temp_v0_2 = func_82602930(var_s0);
        var_s0 = temp_v0_2;
    } while (temp_v0_2 != 4);
    if ((sp22 == 0x300) || (sp22 == 0x600)) {
        func_826028E0(sp24);
    }
}

void RecordNames_LoadUnassignedFourSlots(u8 *context) {
    s32 index;
    s32 selection;
    s8 *state;
    s8 *cursor;
    u8 *base;
    u8 *record;
    void *name;
    state = *(s8 **)context;
    selection = *(s16 *)((u8 *)state + 136);
    base = *(u8 **)(context + 12);
    index = 0;
    cursor = state;
    record = ((u8 (*)[152])base)[((s16 *)context)[selection + 12]] + 4;
    do {
        if (*cursor == -1) {
            name = Text_GetString(42, record[1] - 1);
            if (name != 0) {
                _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
            }
        }
        index++;
        cursor++;
    } while (index != 4);
}

void RecordNames_LoadTwoSlotsOptionalDefaults(u8 *context, s32 use_defaults) {
    s8 slot;
    u8 *row;
    void *name;
    u8 *teams[2];
    u8 *profiles[3];
    s32 index;
    s8 *state;
    s8 *cursor;
    state = *(s8 **)context;
    teams[0] = *(u8 **)(context + 12) + 4;
    index = 0;
    teams[1] = *(u8 **)(context + 12) + 156;
    profiles[0] = *(u8 **)(context + 12) + 308;
    profiles[1] = *(u8 **)(context + 12) + 460;
    cursor = state;
    profiles[2] = *(u8 **)(context + 12) + 612;
    do {
        slot = *cursor;
        name = 0;
        switch (slot) {
        case -1:
            row = profiles[*(s16 *)(*(u8 **)context + 12)];
            break;
        case -2:
            row = 0;
            break;
        default:
            row = use_defaults != 0 ? teams[index] : 0;
            break;
        }
        if (row != 0) {
            name = Text_GetString(42, row[1] - 1);
        }
        if (name != 0) {
            _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
        }
        index++;
        cursor++;
    } while (index != 2);
}

void RecordNames_LoadSelectedOrDefaultPair(u8 *context) {
    s32 index;
    s32 selection;
    s8 *state;
    u8 *selected_row;
    u8 *default_row;
    s8 *cursor;
    s8 slot;
    u8 *row;
    void *name;
    default_row = *(u8 **)(context + 12) + 4;
    state = *(s8 **)context;
    index = 0;
    selection = *(s16 *)((u8 *)state + 136);
    selected_row = ((u8 (*)[152])(*(u8 **)(context + 12)))[((s16 *)context)[selection + 12]] + 4;
    cursor = state;
    do {
        slot = *cursor;
        name = 0;
        switch (slot) {
        case -1:
            row = selected_row;
            break;
        case -2:
            row = 0;
            break;
        default:
            row = default_row;
            break;
        }
        if (row != 0) {
            name = Text_GetString(42, row[1] - 1);
        }
        if (name != 0) {
            _bcopy(name, (u8 *)state + index * 12 + US_JP(2256, 2160), 12);
        }
        index++;
        cursor++;
    } while (index != 2);
}

void func_82602E14(void *arg0) {
    s32 selection;
    u8 *record;
    s32 i;
    s32 mode;
    s32 width;
    s32 height;
    u8 *base;
    void *resource;
    u8 *root;

    root = *(u8 **)arg0;
    base = *(u8 **)((u8 *)arg0 + 0xC);
    mode = root[7];
    for (i = 0; i < *(s16 *)((u8 *)arg0 + 0x14); i++) {
        record = base;
        record += *(s16 *)((u8 *)arg0 + 0x18 + i * 2) * 0x98;
        record += 4;
        if (i == *(s16 *)(*(u8 **)arg0 + 0x88)) {
            switch (mode) {
                case 0:
                case 4:
                    selection = D_82615390[guRandom() % 3U];
                    break;
                case 3:
                    selection = 0x20;
                    break;
                case 1:
                    selection = D_82615384[guRandom() % 3U];
                    break;
                default:
                    selection = 0x1F;
                    break;
            }
        } else if (i < *(s16 *)(*(u8 **)arg0 + 0x88)) {
            selection = 0x27;
        } else {
            selection = D_82615378[guRandom() % 3U];
        }
        resource = Text_GetString(record[3] + 0x4C, selection);
        if (resource != 0) {
            *(s16 *)((u8 *)arg0 + 0x38 + i * 2) = selection;
            Text_GetFaceTagArgs(&width, &height, resource);
            *(s16 *)((u8 *)arg0 + 0x58 + i * 4) = width;
            *(s16 *)((u8 *)arg0 + 0x5A + i * 4) = height;
        }
    }
}


// Returns 1 if none of the team's mons (sum of the header's group sizes) has
// hp == 0.  The mon records overlay the same buffer as the header.
s32 func_82602FE8(void *arg0) {
    s32 ok;
    s32 total;
    s32 j;
    s32 i;

    ok = 1;
    total = 0;
    // FAKE: dead store; keeps the register allocation of the target.
    j = 0;
    for (i = 0; i < ((Hdr_82602FE8 *)arg0)->count; i++) {
        total += ((Hdr_82602FE8 *)arg0)->sizes[i];
    }
    for (j = 0; j < total; j++) {
        if (((Mon_82602FE8 *)arg0)[j].hp == 0) {
            ok = 0;
        }
    }
    return ok;
}

#include "229E0.h"
extern PokeIconList44300 *PokeIcon_CreateRenderList(void *, s32, s32, s32);
extern u8 *PokeIcon_LoadPoseTable(s32);
extern s32 func_8004C4B0(s32);
extern void Save_GetRoundProgress(void *, s32);
extern s32 func_826058CC(s32);
extern s32 func_82610C84(s32, s32);
extern Func82615340StateX *D_82615370;
// Initialize row selection, names, compact party descriptors, and icon resources.
void RecordSelection_InitializeDisplayContext(u8 *context) {
    SceneLoadContext *load_context;
    u8 *state;
    u8 *table;
    PokeIconList44300 *list;
    u16 mode;
    s32 name_mode;
    s16 selection;
    s32 category;
    s32 side;
    s32 member;
    s32 sum_member;
    s32 scan_record;
    s32 clear_record;
    s32 group_count;
    s32 used;
    s32 total;
    s32 icon_count;
    s32 icon_height;
    RecordSelectionPartyDescriptor *descriptor;
    s8 *member_cursor;
    u8 *row;
    load_context = PokeIcon_AllocLoadContext(1);
    state = *(u8 **)context;
    table = *(u8 **)(context + 12);
    mode = *(u16 *)(state + 8) & 0xFF00;
    D_82615370 = (Func82615340StateX *)context;
    if (((s8 *)state)[15] != 0) D_82615374 = 1;
    else D_82615374 = 0;
    Save_GetRoundProgress(&D_826163C0, D_82615374);

    // Select the active row and preserve the entry mode for the final history update.
    switch (mode) {
    case 0x400:
    case 0x600:
        *(s16 *)(context + 20) = 1;
        selection = *(s16 *)(state + 136);
        if (selection != 0) {
            *(s16 *)(context + 24) = ((s16 *)(context + 24))[selection];
            *(s16 *)(context + 56) = ((s16 *)(context + 56))[*(s16 *)(state + 136)];
            *(RecordSelectionTextSize *)(context + 88) = ((RecordSelectionTextSize *)(context + 88))[*(s16 *)(state + 136)];
            *(s16 *)(state + 136) = 0;
        }
        break;
    case 0x500:
        *(s16 *)(context + 20) = 1;
        if (*(s16 *)(state + 136) != 0) {
            *(s16 *)(context + 24) = ((s16 *)(context + 28))[*(s16 *)(*(u8 **)context + 12)];
            *(s16 *)(context + 56) = ((s16 *)(context + 60))[*(s16 *)(*(u8 **)context + 12)];
            *(RecordSelectionTextSize *)(context + 88) = ((RecordSelectionTextSize *)(context + 96))[*(s16 *)(*(u8 **)context + 12)];
            *(s16 *)(state + 136) = 0;
        }
        break;
    case 0x200:
        *(s16 *)(context + 20) = 1;
            *(s16 *)(context + 24) = ((s16 *)(context + 28))[*(s16 *)(*(u8 **)context + 12)];
            *(s16 *)(context + 56) = ((s16 *)(context + 60))[*(s16 *)(*(u8 **)context + 12)];
            *(RecordSelectionTextSize *)(context + 88) = ((RecordSelectionTextSize *)(context + 96))[*(s16 *)(*(u8 **)context + 12)];
        *(s16 *)(state + 136) = 0;
        break;
    }
    *(s16 *)(state + 138) = *(s16 *)(context + 20);
    category = func_826058CC(state[7]);
    if (category >= 0 && category < 2) {
        if (((s16 *)(state + US_JP(2304, 2208)))[category] < 99) ((s16 *)(state + US_JP(2304, 2208)))[category]++;
    }
    side = 0;
    for (; side < *(s16 *)(context + 20); side++) {
        row = table;
        row += ((s16 *)(context + 24))[side] * 152;
        row += 4;
        func_8004C4B0(row[3] + 76);
    }
    side = 0;
    // Name loaders and archive initialization precede display-record compaction.
    name_mode = *(u16 *)(*(u8 **)context + 8) & 0xFF00;
    switch (name_mode) {
    case 0x500: RecordNames_LoadTwoSlotsOptionalDefaults(context, 1); break;
    case 0x200: RecordNames_FormatTwoSlots(context); break;
    case 0x400: RecordNames_LoadSelectedOrDefaultPair(context); break;
    default:
        if (*(u8 **)(context + 12) != NULL) RecordNames_LoadUnassignedFourSlots(context);
        break;
    }
    if (*(u8 **)(context + 12) != NULL) func_82602E14(context);
    PokeIcon_InitResourceArchives();
    if (((s8 *)state)[6] != 0) group_count = 2;
    else group_count = 1;
    do {
        used = 0;
        member = 0;
        if (group_count > 0) {
            descriptor = &((RecordSelectionPartyDescriptor *)(context + 176))[side];
            member_cursor = (s8 *)descriptor;
            do {
                member_cursor[4] = 0;
                for (scan_record = 0; scan_record < 6; scan_record++) {
                    if (((RecordSelectionWorkingGrid *)state)->groups[side * group_count + member][scan_record].species != 0) {
                        member_cursor[4]++;
#ifdef VERSION_JP
                        descriptor->entries[used++] = ((RecordSelectionWorkingGrid *)state)->groups[side * group_count + member][scan_record];
#else
                        descriptor->entries[used] = ((RecordSelectionWorkingGrid *)state)->groups[side * group_count + member][scan_record];
                        used++;
#endif
                    }
                }
            } while ((member_cursor++, ++member) < group_count);
        }
        for (clear_record = used; clear_record < 12; clear_record++) {
            _bzero(&((RecordSelectionPartyDescriptor *)(context + 176))[side].entries[clear_record], sizeof(RecordSelectionWorkingEntry));
        }
        side++;
    } while (side < 2);
    // Four or more occupied entries select the twelve-icon resource layout.
    *(s16 *)(context + 18) = 0;
    side = 0;
    do {
        total = 0;
        descriptor = &((RecordSelectionPartyDescriptor *)(context + 176))[side];
        for (sum_member = 0; sum_member != 2; sum_member++) {
            total += descriptor->member_sizes[sum_member];
        }
        if (total >= 4) *(s16 *)(context + 18) = 1;
        side++;
    } while (side != 2);
    if (*(s16 *)(context + 18) != 0) { icon_count = 12; icon_height = 78; }
    else { icon_count = 6; icon_height = 144; }
    list = PokeIcon_CreateRenderList(load_context, icon_count, 118, icon_height);
    *(PokeIconList44300 **)(context + 4) = list;
    *(u16 *)list |= 0x4;
    *(u8 **)(context + 8) = PokeIcon_LoadPoseTable(0);
    *(s16 *)(context + 16) = 0;
    if (mode == 0 && func_826058CC(state[7]) == 0 && func_82602FE8(context + 176) != 0) {
        *(s16 *)(context + 16) = 1;
        if (*(s16 *)(state + 140) < 99) (*(s16 *)(state + 140))++;
    }
    func_82610C84((s32)context, 1);
}

void func_82603684(void) {
    PokeIcon_UpdateListLoads(D_82615370->unk_04, 0);
    BgStage_DrawFrame();
    func_82602710(D_82615370);
    func_826042A0();
    func_82614BD0();
    BgStage_AdvanceFrame();
}

extern s32 BattleSetup_GetCastleRegion(s32);
extern s32 BattleSetup_IsLastBattleIndex(s32, s32);
extern u16 Save_GetCastleRoomClearBit(s32);
void func_826036DC(void *arg0) {
    s32 temp_a0;
    s32 sp24;
    u16 sp1E;
    s32 temp_v0;

    temp_a0 = *(s16 *)((u8 *)arg0 + 0xA);
    sp24 = temp_a0;
    BattleSetup_GetCastleRegion(temp_a0);
    if (BattleSetup_IsLastBattleIndex(*(s16 *)((u8 *)arg0 + 0x88), *(s16 *)((u8 *)arg0 + 0x8A)) != 0) {
        sp1E = Save_GetCastleRoomClearBit(sp24);
        temp_v0 = BattleSetup_GetCastleRegion(sp24);
        switch (temp_v0) {
        case 0:
            (*(u16 *)((u8 *)&D_826163C0 + 0x0)) |= sp1E;
            break;
        case 1:
            (*(u16 *)((u8 *)&D_826163C0 + 0x4)) |= sp1E;
            break;
        case 2:
            (*(u16 *)((u8 *)&D_826163C0 + 0x2)) |= sp1E;
            break;
        }
        if (sp1E != 0) {
            Save_SetRoundProgress((s32 *)&D_826163C0, D_82615374);
        }
    }
}

void func_826037BC(void *arg0) {
    BattleSetup_GetCastleRegion(*(s16 *)((u8 *)(arg0) + (0xA)));
    if (BattleSetup_IsLastBattleIndex(*(s16 *)((u8 *)(arg0) + (0x88)), *(s16 *)((u8 *)(arg0) + (0x8A))) != 0) {
        (*(s8 *)((u8 *)(&D_826163C0) + (0xA))) = 1;
        Save_SetRoundProgress(&D_826163C0, D_82615374);
    }
}

s32 RecordOwners_AnyUnassigned(void) {
    s32 result;
    s32 index;
    s8 *owners;
    owners = *(s8 **)D_82615370;
    result = 0;
    for (index = 0; index < 4; index++) {
        if (owners[index] == -1) {
            result = 1;
        }
    }
    return result;
}
/* mkdraft:func_82603870 begin */


s32 func_82603870(s32 arg0) {
    u8 *state;
    s32 result;

    state = *(u8 **)D_82615370;
    result = arg0;
    // FAKE: two names for one address. The target materialises D_826153A0's
    // address twice in this block (lui t7 + lw, then lui at + sw); IDO 7.1 emits
    // one lui/addiu pair when a block references a symbol twice, so the store is
    // spelled through D_82615390 + 0x10, which links to D_826153A0.
    // Score as D_826153A0++: 430.
    D_82615390[4] = D_826153A0 + 1;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) result = 1;
        break;
    case 1:
        if (PokeIcon_IsListIdle(D_82615370->unk_04) != 0) {
            result = 2;
            func_82614CE0();
            if (RecordOwners_AnyUnassigned() != 0 && func_826058CC(state[7]) != 0) {
                func_800355E4(78);
            } else {
                func_800355E4(39);
            }
        }
        break;
    case 2:
        if (func_82614F0C() != 0) {
            result = 3;
            StageContext_SetClearColor(1);
            StageFade_StartFromTransparent(5);
            Audio_PlayCue(101);
            Audio_FadeOutAllForStage(10);
        }
        break;
    case 3:
        if (StageContext_GetFadeMode() == 1) result = 4;
        break;
    }
    return result;
}
/* mkdraft:func_82603870 end */

extern s32 func_82603870(s32);
void RecordSelection_RunPhaseLoop(void) {
    s32 mode_category;
    u8 *state;
    u16 mode_group;
    s32 next_phase;
    s32 phase;
    state = *(u8 **)D_82615370;
    phase = 0;
    mode_group = *(u16 *)(state + 8) & 0xFF00;
    if (StageContext_GetFadeMode() != 0) {
        StageLoader_RunFrames(2);
        StageFade_StartFromOpaque(5);
    }
    do {
        Game_ReadInputs();
        func_82604170();
        func_82613814();
        func_82603684();
        next_phase = func_82603870(phase);
        phase = next_phase;
    } while (next_phase != 4);
    StageLoader_RunFrames(2);
    mode_category = func_826058CC(state[7]);
    if (mode_category == 0) {
        switch (mode_group) {
        case 0x300:
            func_826036DC(state);
            break;
        case 0x600:
            func_826037BC(state);
            break;
        }
    }
}
