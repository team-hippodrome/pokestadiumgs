#include "229E0.h"
#include "35BE0.h"


/* Runs the Game Boy music engine for one tick when it is enabled, then counts
 * the audio frame. */
void GbAudio_Tick(void) {
    if ((s8) D_80090B8C != 0) {
        func_80034DF0();
    }
    D_80094570 += 1;
}

/* Initializes the cartridge ROM PI handle (unless `arg0` is 1) and its message
 * queue. Same as Stadium 1's Rom_InitDevice. */
void Rom_InitDevice(s32 arg0) {
    if (arg0 != 1) {
        D_800D2D78 = osCartRomInit();
    }
    osCreateMesgQueue(&D_800D2D60, &D_800D2D7C, 1);
}

void Audio_ReadRomBlocking(u32 rom, u8 *destination, u32 remaining) {
    OSIoMesg message;
    u32 currentRom = rom;
    u8 *currentDestination = destination;
    u32 chunk;
    while (remaining != 0) {
        if (remaining > 0x4000) chunk = 0x4000;
        else chunk = remaining;
        message.hdr.pri = OS_MESG_PRI_NORMAL;
        message.hdr.retQueue = &D_800D2D60;
        message.dramAddr = currentDestination;
        message.devAddr = currentRom;
        message.size = chunk;
        osInvalDCache(currentDestination, chunk);
        osEPiStartDma(D_800D2D78, &message, OS_READ);
        osRecvMesg(&D_800D2D60, NULL, OS_MESG_BLOCK);
        remaining -= chunk;
        currentRom += chunk;
        currentDestination += chunk;
    }
}

