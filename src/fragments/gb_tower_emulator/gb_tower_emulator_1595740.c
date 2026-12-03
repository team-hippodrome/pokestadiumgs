#include "global.h"


// The fragment's private copy of libultra's osAiSetNextBuffer (same body, including the
// 8 KB-boundary hardware bug workaround), without the __osAiDeviceBusy check.
s32 func_8150DFA0(void* bufPtr, u32 size) {
    static u8 hdwrBugFlag = FALSE; // set when the previous buffer ended on an 8 KB boundary
    char* bptr;
    s32 status;

    bptr = bufPtr;

    if (hdwrBugFlag) {
        bptr = (u8*)bufPtr - 0x2000;
    }

    if ((((u32)bufPtr + size) & 0x1FFF) == 0) {
        hdwrBugFlag = TRUE;
    } else {
        hdwrBugFlag = FALSE;
    }

    status = IO_READ(AI_STATUS_REG);
    if (status & AI_STATUS_FIFO_FULL) {
        return -1;
    }

    IO_WRITE(AI_DRAM_ADDR_REG, OS_PHYSICAL_TO_K0(bptr));
    IO_WRITE(AI_LEN_REG, size);
    return 0;
}
