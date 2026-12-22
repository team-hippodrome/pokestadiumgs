#include "global.h"
#include "fragment64.h"


extern s32 Audio_GetCurrentBgmId(void);
extern void Audio_FadeOutMusic(s32);
s32 func_87F0F480(State_87F0F480 *arg0) {
    s32 result; s32 count;
    result = Audio_GetCurrentBgmId();
    if (arg0->unk_2184 == 2) {
        count = ((((u32)arg0->unk_21EE >> 15) != 0)
              + (((u32)arg0->unk_21A6 >> 15) != 0)
              + (((u32)arg0->unk_21BE >> 15) != 0)
              + (((u32)arg0->unk_21D6 >> 15) != 0));
        if (count == 1) Audio_FadeOutMusic(0x28);
    } else if (result != 0x48) {
        Audio_FadeOutMusic(0x28);
    }
    return result;
}
