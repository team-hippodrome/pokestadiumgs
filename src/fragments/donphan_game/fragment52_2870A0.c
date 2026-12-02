#include "global.h"
#include "fragment52.h"


void func_86408BE0(void) {
    ((BE0State *)D_86416C00)->a = 0;
    ((BE0State *)D_86416C00)->b = 0;
    ((BE0State *)D_86416C00)->c = 0;
    ((BE0State *)D_86416C00)->d = 0;
}

extern void func_80021ED8(s32);
void func_86408C1C(void) {
    if (((BE0State *)D_86416C00)->a == ((BE0State *)D_86416C00)->b) {
        return;
    }
    ((BE0State *)D_86416C00)->c++;
    if (((BE0State *)D_86416C00)->c <= ((BE0State *)D_86416C00)->d) {
        return;
    }
    ((BE0State *)D_86416C00)->a = ((BE0State *)D_86416C00)->b;
    func_80021ED8(((BE0State *)D_86416C00)->a);
}

extern void func_800225C4(s32);
void func_86408CA0(s32 arg0, s32 arg1) {
    func_800225C4(arg1);
    ((BE0State *)D_86416C00)->b = arg0;
    ((BE0State *)D_86416C00)->c = 0;
    ((BE0State *)D_86416C00)->d = arg1;
}
