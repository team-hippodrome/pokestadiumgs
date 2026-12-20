#include "global.h"
#include "72540.h"
#include "3280.h"
#include "3A00.h"
extern void _bzero(s32, s32);


/* Allocates (from pool arg0 when arg1 is NULL) and zeroes a 0xAA8-byte model load table: 227 12-byte entries
 * filled by func_80071984 plus the total bytes loaded at 0xAA4. Returns the table. */
s32 ModelLibrary_InitLoadTable(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        arg1 = MainPool_AllocAligned(arg0, 0xAA8, 4);
    }
    _bzero(arg1, 0xAA8);
    return arg1;
}

extern s32 ModelLibrary_Load(s32);
extern s32 ModelLibrary_GetFirstLayout(s32);
extern s32 WidgetTree_RunMessagePanelSilent(s32, s32);
void func_80071984(s32 arg0, s32 arg1) {
    s32 state;
    s32 before;
    s32 sp24;
    s32 delta;
    unk_func_80071984_entry *entry;

    before = main_pool_get_available();
    ModelLibrary_Load(arg1);
    entry = &((unk_func_80071984 *)arg0)->unk_000[arg1];
    entry->unk_04 = ModelLibrary_GetFirstLayout(arg1);
    state = MainPool_AllocState(main_pool_get_available(), 0);
    entry->unk_00 = WidgetTree_RunMessagePanelSilent(state, arg1);
    entry->unk_08 = before - sp24;
    MainPool_FinalizeAllocation(state);
    delta = before - main_pool_get_available();
    entry->unk_08 = delta;
    ((unk_func_80071984 *)arg0)->unk_AA4 += delta;
}

void func_80071A40(s32 arg0, s16 *arg1) {
    s16 *ptr;

    ptr = arg1;
    while (*ptr >= 0) {
        func_80071984(arg0, *ptr);
        ptr++;
    }
}

s32 func_80071AA0(s32 arg0, s32 arg1)
{
  s32 temp_v1;
  int new_var2;
  s32 *new_var;
  if ((arg1 >= 0) && (arg1 < 0xE3))
  {
    new_var = &((unk_func_80071984 *)arg0)->unk_000[arg1].unk_04;
    temp_v1 = *new_var;
    new_var2 = temp_v1 != 0;
    if (new_var2)
    {
      return temp_v1;
    }
  }
  return 0;
}

s32 func_80071ADC(s32 arg0, s32 arg1) {
    s32 value;

    if ((arg1 >= 0) && (arg1 < 0xE3)) {
        value = ((unk_func_80071984 *)arg0)->unk_000[arg1].unk_00;
        if (value != 0) {
            return value;
        }
    }
    return 0;
}
