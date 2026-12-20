#pragma once
#include <globaldefs.h>

namespace cmn {
    // DQ VI (iOS cmn::CommonSoundManager): a jingle played over the map music, which comes back afterwards
    struct CommonSoundManager {
        int interruptMe_;                           // 0x00
        int isPlaySound_;                           // 0x04
        int playSoundNo_;                           // 0x08
        int waitSoundTime_;                         // 0x0C
        int soundCount_;                            // 0x10
        int preSoundIndex_;                         // 0x14
        int afterTime_;                             // 0x18 frames to wait before the map music comes back

        void initialize();
        void setPlaySound(int music);
        int isPlaySound();
        void execSound();
        void setFadeOut(int frame);
    };

    extern CommonSoundManager g_cmnSoundManager;
}
